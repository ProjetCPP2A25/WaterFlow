-- 4) Évolutions du module Livraisons (traçabilité, tournées, performance) — schéma wf.
--    À exécuter une seule fois après 02_schema.sql : l'application ne crée plus
--    aucune table elle-même (elle vérifie seulement leur présence au démarrage).
--      set NLS_LANG=.AL32UTF8
--      sqlplus wf/<mdp>@localhost:1521/XE @04_livraison_avance.sql

-- Traçabilité : qui a fait quoi, quand, sur quelle livraison.
-- Pas de clé étrangère vers LIVRAISON : l'historique d'une livraison supprimée est conservé.
CREATE SEQUENCE SEQ_HISTORIQUE_LIVRAISON START WITH 1 INCREMENT BY 1 NOCACHE;

CREATE TABLE HISTORIQUE_LIVRAISON (
  ID_HISTORIQUE  NUMBER CONSTRAINT PK_HISTORIQUE_LIVRAISON PRIMARY KEY,
  ID_LIVRAISON   NUMBER NOT NULL,
  DATE_ACTION    TIMESTAMP DEFAULT SYSTIMESTAMP NOT NULL,
  UTILISATEUR    VARCHAR2(50 CHAR),
  ACTION         VARCHAR2(30 CHAR) NOT NULL,     -- Création, Changement de statut, Itinéraire optimisé, Alerte client...
  ANCIEN_STATUT  VARCHAR2(20 CHAR),
  NOUVEAU_STATUT VARCHAR2(20 CHAR),
  DETAILS        VARCHAR2(400 CHAR)
);
CREATE INDEX IDX_HIST_LIVRAISON ON HISTORIQUE_LIVRAISON (ID_LIVRAISON, DATE_ACTION);

-- (ORDRE_TOURNEE fait désormais partie de CREATE TABLE LIVRAISON, voir 02_schema.sql)

-- Performance (exigence non fonctionnelle « requêtes indexées »)
CREATE INDEX IDX_LIVRAISON_EMPLOYE_DATE ON LIVRAISON (ID_EMPLOYE, DATE_DEPART_PREVUE);

exit
