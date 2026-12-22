#pragma once
#include <QString>
#include <QSqlQueryModel>

// Traçabilité des livraisons (exigence non fonctionnelle « Traçabilité » du cahier) :
// chaque création, modification de statut, optimisation de tournée, alerte client
// ou suppression est enregistrée avec sa date et son auteur.
class HistoriqueLivraison
{
public:
    // Vérifie (lecture seule) que les objets SQL du module existent : tables, séquences, colonnes.
    // Rien n'est créé par l'application : le schéma vient des scripts sql/ (09_correction_livraison.sql).
    static bool verifierSchema(QString *erreur = nullptr);
    static bool disponible();

    // Enregistre une action (à appeler dans la même transaction que la modification).
    static bool enregistrer(int idLivraison, const QString &action,
                            const QString &ancienStatut = QString(),
                            const QString &nouveauStatut = QString(),
                            const QString &details = QString());

    // Lecture : idLivraison = 0 -> toutes les livraisons ; texte = recherche libre
    static QSqlQueryModel *afficher(int idLivraison = 0, const QString &texte = QString());

private:
    // Vrai si la requête COUNT(*) (paramètre :n) renvoie au moins une ligne
    static bool existe(const QString &sql, const QString &nom);

    static bool m_disponible;                 // table + séquence présentes (lu par disponible())
};
