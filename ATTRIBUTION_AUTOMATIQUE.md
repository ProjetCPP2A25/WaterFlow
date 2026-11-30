# Attribution automatique du livreur

Quand on clique sur **Planifier** (nouvelle livraison), l'application choisit elle-même le livreur.
Le choix du livreur dans le formulaire est grisé en création ; le livreur retenu s'affiche dès la saisie,
à côté de l'estimation du trajet (« Livreur attribué : … »).

## Règles appliquées (une seule requête SQL)

1. **Disponible** : employé au poste « Livreur », statut « Actif », et aucune livraison active
   (Planifiée, En cours, Retardée) qui chevauche le créneau départ → arrivée.
2. **Même zone** : `EMPLOYE.ZONE_LIVREUR` = zone de la livraison. Si la zone du livreur n'est pas
   renseignée, il est accepté s'il a déjà livré dans cette zone.
3. **6 h maximum** : minutes déjà planifiées ce jour-là + durée de la nouvelle livraison ≤ 360 (`HAVING`).
4. **Répartition de charge** : `ORDER BY` nombre de livraisons en cours (`COUNT … GROUP BY`), puis
   minutes déjà planifiées dans la journée, puis identifiant. La 1re ligne est le livreur attribué.

```sql
SELECT E.ID_EMPLOYE, E.PRENOM || ' ' || E.NOM,
       COUNT(CASE WHEN L.STATUT IN ('Planifiée','En cours','Retardée') THEN 1 END) AS NB_EN_COURS,
       NVL(SUM(CASE WHEN <départ le même jour> THEN <durée en minutes> END), 0) AS MINUTES_JOUR
FROM EMPLOYE E
LEFT JOIN LIVRAISON L ON L.ID_EMPLOYE = E.ID_EMPLOYE AND L.STATUT <> 'Échouée'
WHERE <livreur actif> AND <même zone> AND NOT EXISTS (<livraison qui chevauche>)
GROUP BY E.ID_EMPLOYE, E.PRENOM, E.NOM
HAVING MINUTES_JOUR + :duree <= 360
ORDER BY NB_EN_COURS, MINUTES_JOUR, E.ID_EMPLOYE
```

La limite de 6 h est aussi contrôlée à chaque enregistrement (création et modification d'une
livraison active), donc une réaffectation manuelle en modification ne peut pas la dépasser.

## Fichiers modifiés

| Fichier | Changement |
|---|---|
| `livraison.h` / `livraison.cpp` | `Livraison::attribuerLivreur()` (la requête), `minutesTravailJour()`, `affecterLivreur()`, constante `MAX_MINUTES_TRAVAIL_JOUR = 360`, contrôle des 6 h dans `enregistrer()` |
| `livraisons.h` / `livraisons.cpp` | `ajouter()` attribue le livreur avant l'enregistrement et explique le choix ; `proposerLivreur()` affiche le livreur retenu pendant la saisie ; liste des livreurs grisée en création |
| `historiquelivraison.cpp` | `preparerSchema()` ajoute la colonne `EMPLOYE.ZONE_LIVREUR` et l'index `IDX_LIVRAISON_STATUT_EMPLOYE` s'ils manquent |
| `sql/06_attribution_auto.sql` | **nouveau** : colonne + zones des livreurs de test + requête de vérification |
| `tests/test_integration.cpp` | section « 4 bis » : 7 vérifications (zone, charge, chevauchement, 6 h) |
| `README_LIVRAISONS.md` | ligne « Attribution automatique » + étape de démo |

## À exécuter en base (Oracle XE)

```
set NLS_LANG=.AL32UTF8
sqlplus wf/<mdp>@localhost:1521/XE @sql/06_attribution_auto.sql
```

À lancer après `02_schema.sql` et `03_donnees_test.sql`. Si `03` est relancé plus tard, relancer
`02` avant, car `03` insère dans `EMPLOYE` sans liste de colonnes.

Zones de test : Ali BEN SALAH et Nizar GHARBI → Tunis Nord, Sami TRABELSI → Ariana,
Karim MEJRI → Ben Arous (en congé, donc jamais choisi). Pour un nouveau livreur, renseigner sa zone :
`UPDATE EMPLOYE SET ZONE_LIVREUR = 'Sousse' WHERE ID_EMPLOYE = 7; COMMIT;`

## Comment tester

1. Recompiler et lancer l'application, onglet *Livraisons > Planification*, cliquer **Nouveau**.
2. Zone **Tunis Nord**, départ demain 14:00, arrivée 16:00 : « Livreur attribué : Nizar GHARBI »
   (0 livraison en cours, alors qu'Ali en a déjà une). **Planifier** → le message explique le choix.
3. Refaire une livraison Tunis Nord demain 17:00 → 18:00 : les deux ont 1 livraison en cours,
   Nizar a 2 h ce jour-là contre 3 h pour Ali → Nizar est encore choisi (moins d'heures).
4. Une livraison de 5 h sur Tunis Nord le même jour → refusée : « Aucun livreur disponible… 6 h ».
5. Zone sans livreur (ex. Sfax) → message « Aucun livreur disponible ».
6. Test automatique : `tests/test_integration.pro` (section 4 bis).

## Hypothèses

- « Heures de travail » = somme des durées prévues (départ → arrivée prévue) des livraisons non
  échouées qui partent le même jour. Les livraisons livrées de la journée comptent aussi.
- « En cours » = statuts Planifiée, En cours, Retardée.
- Le shift (Matin / Après-midi / Nuit) n'est pas pris en compte.
- La zone du livreur se saisit en SQL : le formulaire Personnel n'a pas été modifié.
