-- 9) CORRECTION DU MODÈLE PHYSIQUE « LIVRAISON » — à exécuter UNE FOIS sur une base existante.
--    (Une base neuve créée avec 02_schema.sql est déjà dans l'état corrigé.)
--
--    Faites d'abord une sauvegarde (SQL Developer : clic droit sur la connexion > Exporter).
--    Exécution : SQL Developer > ouvrir ce fichier > « Exécuter le script » (F5),
--                ou  sqlplus waterflow/<mdp>@localhost:1521/XE @09_correction_livraison.sql
--
--    Ce que fait le script :
--      1. crée les objets que l'application créait elle-même au démarrage (si absents) ;
--      2. remplace la table d'association REGROUPE par la clé étrangère LIVRAISON.ID_COMMANDE ;
--      3. supprime la colonne redondante TRANSPORTEUR_CHAUFFEUR (le nom vient d'EMPLOYE) ;
--      4. ajoute les contraintes NOT NULL / CHECK manquantes (si les données le permettent) ;
--      5. crée la séquence SEQ_LIVRAISON (fin du « MAX(ID) + 1 »).
--    Le script peut être relancé sans erreur : chaque étape vérifie d'abord l'état de la base.

SET SERVEROUTPUT ON

------------------------------------------------------------------------------------ 1. Objets du module
DECLARE
  PROCEDURE si_absent(p_test VARCHAR2, p_ddl VARCHAR2) IS
    n NUMBER;
  BEGIN
    EXECUTE IMMEDIATE p_test INTO n;
    IF n = 0 THEN
      EXECUTE IMMEDIATE p_ddl;
      DBMS_OUTPUT.PUT_LINE('Créé : ' || SUBSTR(p_ddl, 1, 70));
    END IF;
  END;
BEGIN
  -- Traçabilité
  si_absent('SELECT COUNT(*) FROM USER_SEQUENCES WHERE SEQUENCE_NAME = ''SEQ_HISTORIQUE_LIVRAISON''',
            'CREATE SEQUENCE SEQ_HISTORIQUE_LIVRAISON START WITH 1 INCREMENT BY 1 NOCACHE');
  si_absent('SELECT COUNT(*) FROM USER_TABLES WHERE TABLE_NAME = ''HISTORIQUE_LIVRAISON''',
            'CREATE TABLE HISTORIQUE_LIVRAISON ('
            || ' ID_HISTORIQUE  NUMBER CONSTRAINT PK_HISTORIQUE_LIVRAISON PRIMARY KEY,'
            || ' ID_LIVRAISON   NUMBER NOT NULL,'
            || ' DATE_ACTION    TIMESTAMP DEFAULT SYSTIMESTAMP NOT NULL,'
            || ' UTILISATEUR    VARCHAR2(50 CHAR),'
            || ' ACTION         VARCHAR2(30 CHAR) NOT NULL,'
            || ' ANCIEN_STATUT  VARCHAR2(20 CHAR),'
            || ' NOUVEAU_STATUT VARCHAR2(20 CHAR),'
            || ' DETAILS        VARCHAR2(400 CHAR))');
  si_absent('SELECT COUNT(*) FROM USER_INDEXES WHERE INDEX_NAME = ''IDX_HIST_LIVRAISON''',
            'CREATE INDEX IDX_HIST_LIVRAISON ON HISTORIQUE_LIVRAISON (ID_LIVRAISON, DATE_ACTION)');
  -- Tournée
  si_absent('SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = ''LIVRAISON'' AND COLUMN_NAME = ''ORDRE_TOURNEE''',
            'ALTER TABLE LIVRAISON ADD (ORDRE_TOURNEE NUMBER(3))');
  -- Attribution automatique : zone de travail du livreur
  si_absent('SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = ''EMPLOYE'' AND COLUMN_NAME = ''ZONE_LIVREUR''',
            'ALTER TABLE EMPLOYE ADD (ZONE_LIVREUR VARCHAR2(100))');
  -- Badge RFID
  si_absent('SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = ''EMPLOYE'' AND COLUMN_NAME = ''CARTE_RFID''',
            'ALTER TABLE EMPLOYE ADD (CARTE_RFID VARCHAR2(20))');
  si_absent('SELECT COUNT(*) FROM USER_INDEXES WHERE INDEX_NAME = ''UQ_EMPLOYE_CARTE_RFID''',
            'CREATE UNIQUE INDEX UQ_EMPLOYE_CARTE_RFID ON EMPLOYE (CARTE_RFID)');
  si_absent('SELECT COUNT(*) FROM USER_SEQUENCES WHERE SEQUENCE_NAME = ''SEQ_POINTAGE_RFID''',
            'CREATE SEQUENCE SEQ_POINTAGE_RFID START WITH 1 INCREMENT BY 1 NOCACHE');
  si_absent('SELECT COUNT(*) FROM USER_TABLES WHERE TABLE_NAME = ''POINTAGE_RFID''',
            'CREATE TABLE POINTAGE_RFID ('
            || ' ID_POINTAGE NUMBER CONSTRAINT PK_POINTAGE_RFID PRIMARY KEY,'
            || ' UID_CARTE   VARCHAR2(20) NOT NULL,'
            || ' ID_EMPLOYE  NUMBER CONSTRAINT FK_POINTAGE_EMPLOYE REFERENCES EMPLOYE (ID_EMPLOYE) ON DELETE SET NULL,'
            || ' DATE_SCAN   TIMESTAMP DEFAULT SYSTIMESTAMP NOT NULL,'
            || ' RESULTAT    VARCHAR2(30))');
  si_absent('SELECT COUNT(*) FROM USER_INDEXES WHERE INDEX_NAME = ''IDX_POINTAGE_RFID_DATE''',
            'CREATE INDEX IDX_POINTAGE_RFID_DATE ON POINTAGE_RFID (DATE_SCAN, ID_EMPLOYE)');
  -- Performance
  si_absent('SELECT COUNT(*) FROM USER_INDEXES WHERE INDEX_NAME = ''IDX_LIVRAISON_EMPLOYE_DATE''',
            'CREATE INDEX IDX_LIVRAISON_EMPLOYE_DATE ON LIVRAISON (ID_EMPLOYE, DATE_DEPART_PREVUE)');
  si_absent('SELECT COUNT(*) FROM USER_INDEXES WHERE INDEX_NAME = ''IDX_LIVRAISON_STATUT_EMPLOYE''',
            'CREATE INDEX IDX_LIVRAISON_STATUT_EMPLOYE ON LIVRAISON (STATUT, ID_EMPLOYE)');
  -- Nouvelle colonne : la commande livrée
  si_absent('SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = ''LIVRAISON'' AND COLUMN_NAME = ''ID_COMMANDE''',
            'ALTER TABLE LIVRAISON ADD (ID_COMMANDE NUMBER)');
END;
/

-- ---------------------------------------------------------------------------------- 2. REGROUPE -> ID_COMMANDE
DECLARE
  n NUMBER;
  sans_commande NUMBER;
BEGIN
  SELECT COUNT(*) INTO n FROM USER_TABLES WHERE TABLE_NAME = 'REGROUPE';
  IF n > 0 THEN
    -- recopie du lien (une seule commande par livraison dans l'application)
    EXECUTE IMMEDIATE 'UPDATE LIVRAISON L SET ID_COMMANDE = '
                   || '(SELECT MIN(R.ID_COMMANDE) FROM REGROUPE R WHERE R.ID_LIVRAISON = L.ID_LIVRAISON) '
                   || 'WHERE L.ID_COMMANDE IS NULL';
    COMMIT;
  END IF;

  SELECT COUNT(*) INTO sans_commande FROM LIVRAISON WHERE ID_COMMANDE IS NULL;
  IF sans_commande > 0 THEN
    DBMS_OUTPUT.PUT_LINE('ARRÊT : ' || sans_commande || ' livraison(s) sans commande. '
                         || 'Rattachez-les (UPDATE LIVRAISON SET ID_COMMANDE = ...) ou supprimez-les, '
                         || 'puis relancez le script. REGROUPE est conservée.');
    RETURN;
  END IF;

  SELECT COUNT(*) INTO n FROM USER_CONSTRAINTS WHERE CONSTRAINT_NAME = 'FK_LIVRAISON_COMMANDE';
  IF n = 0 THEN
    EXECUTE IMMEDIATE 'ALTER TABLE LIVRAISON MODIFY (ID_COMMANDE NOT NULL)';
    EXECUTE IMMEDIATE 'ALTER TABLE LIVRAISON ADD CONSTRAINT FK_LIVRAISON_COMMANDE '
                   || 'FOREIGN KEY (ID_COMMANDE) REFERENCES COMMANDE (ID_COMMANDE)';
    DBMS_OUTPUT.PUT_LINE('Clé étrangère LIVRAISON.ID_COMMANDE créée.');
  END IF;
  SELECT COUNT(*) INTO n FROM USER_INDEXES WHERE INDEX_NAME = 'IDX_LIVRAISON_COMMANDE';
  IF n = 0 THEN
    EXECUTE IMMEDIATE 'CREATE INDEX IDX_LIVRAISON_COMMANDE ON LIVRAISON (ID_COMMANDE)';
  END IF;

  SELECT COUNT(*) INTO n FROM USER_TABLES WHERE TABLE_NAME = 'REGROUPE';
  IF n > 0 THEN
    EXECUTE IMMEDIATE 'DROP TABLE REGROUPE CASCADE CONSTRAINTS PURGE';
    DBMS_OUTPUT.PUT_LINE('Table REGROUPE supprimée (remplacée par LIVRAISON.ID_COMMANDE).');
  END IF;
END;
/

-- ---------------------------------------------------------------------------------- 3. Colonne redondante
DECLARE
  n NUMBER;
BEGIN
  SELECT COUNT(*) INTO n FROM USER_TAB_COLUMNS
   WHERE TABLE_NAME = 'LIVRAISON' AND COLUMN_NAME = 'TRANSPORTEUR_CHAUFFEUR';
  IF n > 0 THEN
    EXECUTE IMMEDIATE 'ALTER TABLE LIVRAISON DROP COLUMN TRANSPORTEUR_CHAUFFEUR';
    DBMS_OUTPUT.PUT_LINE('Colonne TRANSPORTEUR_CHAUFFEUR supprimée (nom du livreur lu dans EMPLOYE).');
  END IF;
END;
/

-- ---------------------------------------------------------------------------------- 4. Contraintes
DECLARE
  n NUMBER;
  PROCEDURE non_nul(p_col VARCHAR2) IS
    nb_null NUMBER;
    deja    VARCHAR2(1);
  BEGIN
    SELECT NULLABLE INTO deja FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'LIVRAISON' AND COLUMN_NAME = p_col;
    IF deja = 'N' THEN RETURN; END IF;
    EXECUTE IMMEDIATE 'SELECT COUNT(*) FROM LIVRAISON WHERE ' || p_col || ' IS NULL' INTO nb_null;
    IF nb_null = 0 THEN
      EXECUTE IMMEDIATE 'ALTER TABLE LIVRAISON MODIFY (' || p_col || ' NOT NULL)';
      DBMS_OUTPUT.PUT_LINE(p_col || ' : NOT NULL ajouté.');
    ELSE
      DBMS_OUTPUT.PUT_LINE('À corriger : ' || nb_null || ' livraison(s) avec ' || p_col || ' vide.');
    END IF;
  END;
BEGIN
  non_nul('VEHICULE');
  non_nul('ZONE_GEOGRAPHIQUE');
  non_nul('ADRESSE_DEPART');
  non_nul('ADRESSE_LIVRAISON');
  non_nul('DATE_DEPART_PREVUE');
  non_nul('DATE_LIVRAISON_PREVUE');
  non_nul('STATUT');

  -- Véhicule : 20 caractères suffisent (« 123 TUN 4567 », « RS 123456 »)
  SELECT COUNT(*) INTO n FROM LIVRAISON WHERE LENGTH(VEHICULE) > 20;
  IF n = 0 THEN
    EXECUTE IMMEDIATE 'ALTER TABLE LIVRAISON MODIFY (VEHICULE VARCHAR2(20))';
  ELSE
    DBMS_OUTPUT.PUT_LINE('À corriger : ' || n || ' véhicule(s) de plus de 20 caractères.');
  END IF;

  SELECT COUNT(*) INTO n FROM USER_CONSTRAINTS WHERE CONSTRAINT_NAME = 'CK_LIVRAISON_ORDRE';
  IF n = 0 THEN
    EXECUTE IMMEDIATE 'ALTER TABLE LIVRAISON ADD CONSTRAINT CK_LIVRAISON_ORDRE '
                   || 'CHECK (ORDRE_TOURNEE IS NULL OR ORDRE_TOURNEE > 0)';
  END IF;
END;
/

-- ---------------------------------------------------------------------------------- 5. Séquence
DECLARE
  n NUMBER;
  depart NUMBER;
BEGIN
  SELECT COUNT(*) INTO n FROM USER_SEQUENCES WHERE SEQUENCE_NAME = 'SEQ_LIVRAISON';
  IF n = 0 THEN
    -- on démarre après le plus grand numéro déjà utilisé (y compris dans l'historique des supprimées)
    SELECT GREATEST(NVL((SELECT MAX(ID_LIVRAISON) FROM LIVRAISON), 0),
                    NVL((SELECT MAX(ID_LIVRAISON) FROM HISTORIQUE_LIVRAISON), 0)) + 1
      INTO depart FROM DUAL;
    EXECUTE IMMEDIATE 'CREATE SEQUENCE SEQ_LIVRAISON START WITH ' || depart || ' INCREMENT BY 1 NOCACHE';
    DBMS_OUTPUT.PUT_LINE('Séquence SEQ_LIVRAISON créée (départ : ' || depart || ').');
  END IF;
END;
/

PROMPT Correction du modèle LIVRAISON terminée. Lisez les messages « À corriger » éventuels ci-dessus.
