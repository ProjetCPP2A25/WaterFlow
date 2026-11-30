-- 6) Attribution automatique du livreur (répartition de charge, 6 h de travail max par jour).
--    L'application ajoute la colonne EMPLOYE.ZONE_LIVREUR automatiquement au premier lancement
--    (HistoriqueLivraison::preparerSchema). Ce script l'ajoute aussi (s'il le faut) et, surtout,
--    renseigne la zone de travail de chaque livreur. Il peut être relancé sans risque.
--      set NLS_LANG=.AL32UTF8
--      sqlplus wf/<mdp>@localhost:1521/XE @06_attribution_auto.sql
--
-- ATTENTION : à exécuter APRÈS 02_schema.sql et 03_donnees_test.sql (03 insère dans EMPLOYE
-- sans liste de colonnes : il échouerait si la colonne ZONE_LIVREUR existait déjà).

-- 1) Zone de travail du livreur (une des zones de l'application : Tunis Centre, Tunis Nord, Ariana,
--    La Marsa, Ben Arous, Manouba, Nabeul, Bizerte, Sousse, Sfax)
DECLARE
  n NUMBER;
BEGIN
  SELECT COUNT(*) INTO n FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'EMPLOYE' AND COLUMN_NAME = 'ZONE_LIVREUR';
  IF n = 0 THEN
    EXECUTE IMMEDIATE 'ALTER TABLE EMPLOYE ADD (ZONE_LIVREUR VARCHAR2(100))';
  END IF;
  SELECT COUNT(*) INTO n FROM USER_INDEXES WHERE INDEX_NAME = 'IDX_LIVRAISON_STATUT_EMPLOYE';
  IF n = 0 THEN
    EXECUTE IMMEDIATE 'CREATE INDEX IDX_LIVRAISON_STATUT_EMPLOYE ON LIVRAISON (STATUT, ID_EMPLOYE)';
  END IF;
END;
/

-- 2) Données de test (03_donnees_test.sql) : deux livreurs sur Tunis Nord pour montrer la répartition
UPDATE EMPLOYE SET ZONE_LIVREUR = 'Tunis Nord' WHERE ID_EMPLOYE IN (3, 5);   -- Ali BEN SALAH, Nizar GHARBI
UPDATE EMPLOYE SET ZONE_LIVREUR = 'Ariana'     WHERE ID_EMPLOYE = 4;         -- Sami TRABELSI
UPDATE EMPLOYE SET ZONE_LIVREUR = 'Ben Arous'  WHERE ID_EMPLOYE = 6;         -- Karim MEJRI (en congé)

-- 3) Autres livreurs sans zone : zone où ils ont le plus livré
UPDATE EMPLOYE E SET ZONE_LIVREUR = (
         SELECT STATS_MODE(L.ZONE_GEOGRAPHIQUE)            -- valeur la plus fréquente
           FROM LIVRAISON L WHERE L.ID_EMPLOYE = E.ID_EMPLOYE AND L.ZONE_GEOGRAPHIQUE IS NOT NULL)
 WHERE E.ZONE_LIVREUR IS NULL AND LOWER(TRIM(E.POSTE)) = 'livreur';

COMMIT;

-- 4) Vérification : la requête utilisée par l'application (Livraison::attribuerLivreur),
--    ici pour une livraison à Tunis Nord demain de 14:00 à 16:00 (120 minutes).
--    1re ligne = livreur attribué. COUNT + GROUP BY + HAVING (6 h) + ORDER BY (charge).
SELECT E.ID_EMPLOYE, E.PRENOM || ' ' || E.NOM AS LIVREUR, E.ZONE_LIVREUR,
       COUNT(CASE WHEN L.STATUT IN ('Planifiée', 'En cours', 'Retardée') THEN 1 END) AS NB_EN_COURS,
       NVL(SUM(CASE WHEN L.DATE_DEPART_PREVUE >= TRUNC(SYSDATE) + 1 AND L.DATE_DEPART_PREVUE < TRUNC(SYSDATE) + 2
                    THEN ROUND((CAST(L.DATE_LIVRAISON_PREVUE AS DATE) - CAST(L.DATE_DEPART_PREVUE AS DATE)) * 1440)
               END), 0) AS MINUTES_JOUR
  FROM EMPLOYE E
  LEFT JOIN LIVRAISON L ON L.ID_EMPLOYE = E.ID_EMPLOYE AND L.STATUT <> 'Échouée'
 WHERE LOWER(TRIM(E.POSTE)) = 'livreur' AND E.STATUT = 'Actif'
   AND (E.ZONE_LIVREUR = 'Tunis Nord'
        OR (E.ZONE_LIVREUR IS NULL AND EXISTS (SELECT 1 FROM LIVRAISON Z
             WHERE Z.ID_EMPLOYE = E.ID_EMPLOYE AND Z.ZONE_GEOGRAPHIQUE = 'Tunis Nord')))
   AND NOT EXISTS (SELECT 1 FROM LIVRAISON O WHERE O.ID_EMPLOYE = E.ID_EMPLOYE
        AND O.STATUT IN ('Planifiée', 'En cours', 'Retardée')
        AND O.DATE_DEPART_PREVUE < TRUNC(SYSDATE) + 1 + 16/24
        AND O.DATE_LIVRAISON_PREVUE > TRUNC(SYSDATE) + 1 + 14/24)
 GROUP BY E.ID_EMPLOYE, E.PRENOM, E.NOM, E.ZONE_LIVREUR
HAVING NVL(SUM(CASE WHEN L.DATE_DEPART_PREVUE >= TRUNC(SYSDATE) + 1 AND L.DATE_DEPART_PREVUE < TRUNC(SYSDATE) + 2
                    THEN ROUND((CAST(L.DATE_LIVRAISON_PREVUE AS DATE) - CAST(L.DATE_DEPART_PREVUE AS DATE)) * 1440)
               END), 0) + 120 <= 360
 ORDER BY NB_EN_COURS ASC, MINUTES_JOUR ASC, E.ID_EMPLOYE ASC;

exit
