-- 7) Intégration du module Personnel (Dhia) : comptes de connexion dans la table EMPLOYE.
--    NE SUPPRIME RIEN (contrairement à l'ancien script de Dhia 04_migration_employe_securite.sql,
--    qui vidait EMPLOYE, LIVRAISON, REGROUPE et MANT).
--    L'application ajoute aussi ces colonnes toute seule au démarrage (Employe::preparerSchema).
--      set NLS_LANG=.AL32UTF8
--      sqlplus wf/<mdp>@localhost:1521/XE @07_comptes_employes.sql
--
-- À exécuter APRÈS 02_schema.sql, 03_donnees_test.sql et 06_attribution_auto.sql
-- (03 insère dans EMPLOYE sans liste de colonnes). Peut être relancé sans risque.

-- 1) Colonnes du compte (NULL autorisé : un employé sans mot de passe ne peut simplement pas se connecter)
DECLARE
  PROCEDURE ajouter_colonne(p_nom VARCHAR2, p_type VARCHAR2) IS
    n NUMBER;
  BEGIN
    SELECT COUNT(*) INTO n FROM user_tab_columns WHERE table_name = 'EMPLOYE' AND column_name = p_nom;
    IF n = 0 THEN
      EXECUTE IMMEDIATE 'ALTER TABLE EMPLOYE ADD (' || p_nom || ' ' || p_type || ')';
    END IF;
  END;
BEGIN
  ajouter_colonne('MOT_DE_PASSE',      'VARCHAR2(64)');    -- SHA-256 du mot de passe
  ajouter_colonne('QUESTION_SECURITE', 'VARCHAR2(200)');
  ajouter_colonne('REPONSE_SECURITE',  'VARCHAR2(64)');    -- SHA-256 de la réponse (minuscules, sans espaces autour)
  ajouter_colonne('ZONE_LIVREUR',      'VARCHAR2(100)');   -- attribution automatique (déjà créée par 06)
END;
/

-- 2) E-mail unique (identifiant de connexion). Ignoré si des doublons existent déjà.
DECLARE n NUMBER;
BEGIN
  SELECT COUNT(*) INTO n FROM user_constraints WHERE table_name = 'EMPLOYE' AND constraint_name = 'UQ_EMPLOYE_MAIL';
  IF n = 0 THEN
    EXECUTE IMMEDIATE 'ALTER TABLE EMPLOYE ADD CONSTRAINT uq_employe_mail UNIQUE (MAIL)';
  END IF;
EXCEPTION
  WHEN OTHERS THEN DBMS_OUTPUT.PUT_LINE('Contrainte UQ_EMPLOYE_MAIL non créée : ' || SQLERRM);
END;
/

-- 3) Départements des données de test -> sections du menu (Personnel, Équipements,
--    Production & stocks, Commandes, Livraisons). L'application comprend aussi les anciens libellés.
UPDATE EMPLOYE SET DEPARTEMENT = 'Livraisons'          WHERE DEPARTEMENT = 'Logistique';
UPDATE EMPLOYE SET DEPARTEMENT = 'Équipements'         WHERE DEPARTEMENT = 'Maintenance';
UPDATE EMPLOYE SET DEPARTEMENT = 'Production & stocks' WHERE DEPARTEMENT = 'Production';
-- Dhia (id 1) gère le personnel dans la démo
UPDATE EMPLOYE SET DEPARTEMENT = 'Personnel'           WHERE ID_EMPLOYE = 1;

-- 4) Comptes de démonstration pour les employés de test qui n'en ont pas encore :
--      mot de passe : waterflow
--      question     : Quelle est votre ville de naissance ?   réponse : tunis
--    ATTENTION : le code de vérification part à l'e-mail de l'employé. Les adresses @waterflow.tn
--    sont fictives : mettez votre vraie adresse sur un employé (module Personnel) pour tester la connexion.
UPDATE EMPLOYE
   SET MOT_DE_PASSE      = '6443f713aa5dbb63c3be5cb51df60a5c6f6fbb840ac808001b64007edd65f6c4',
       QUESTION_SECURITE = 'Quelle est votre ville de naissance ?',
       REPONSE_SECURITE  = '8a61db0590ce9ed7ae779dc39aaff2aece6bb0eb490e159ff44f4c7aa8e50b0c'
 WHERE MOT_DE_PASSE IS NULL AND MAIL IS NOT NULL;

COMMIT;

-- Vérification
SELECT ID_EMPLOYE, NOM, PRENOM, POSTE, DEPARTEMENT, MAIL, ZONE_LIVREUR,
       CASE WHEN MOT_DE_PASSE IS NULL THEN 'non' ELSE 'oui' END AS COMPTE
  FROM EMPLOYE ORDER BY ID_EMPLOYE;
