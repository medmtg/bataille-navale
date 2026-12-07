#include <stdio.h>
#include <stdlib.h>
#include "historique.h"

/* Retourne le libelle lisible d'un resultat de tir. */
static const char *libelle_resultat(ResultatTir resultat)
{
    if (resultat == RESULTAT_TOUCHE) {
        return "Touche";
    }
    if (resultat == RESULTAT_COULE) {
        return "Coule";
    }
    return "Manque";
}

HistoriqueCoup *historique_ajouter_fin(HistoriqueCoup *tete, Coup coup)
{
    HistoriqueCoup *nouveau;
    HistoriqueCoup *courant;

    nouveau = (HistoriqueCoup *) malloc(sizeof(HistoriqueCoup));
    if (nouveau == NULL) {
        printf("Erreur memoire : impossible d'enregistrer le coup dans l'historique.\n");
        return tete;
    }

    nouveau->coup = coup;
    nouveau->suivant = NULL;

    if (tete == NULL) {
        return nouveau;
    }

    courant = tete;
    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouveau;
    return tete;
}

void historique_afficher(const HistoriqueCoup *tete,
                         const char *pseudo0, const char *pseudo1)
{
    const HistoriqueCoup *courant;
    const char *nom;

    if (tete == NULL) {
        printf("Aucun tir effectue pour le moment.\n");
        return;
    }

    printf("\nHistorique des tirs :\n");
    printf("  %-5s %-20s %-6s %s\n", "Tour", "Joueur", "Case", "Resultat");
    for (courant = tete; courant != NULL; courant = courant->suivant) {
        nom = (courant->coup.joueur == 0) ? pseudo0 : pseudo1;
        printf("  #%-4d %-20s %c%-5d %s\n",
               courant->coup.tour,
               nom,
               'A' + courant->coup.ligne,
               courant->coup.colonne + 1,
               libelle_resultat(courant->coup.resultat));
    }
}

int historique_taille(const HistoriqueCoup *tete)
{
    int nb = 0;
    const HistoriqueCoup *courant;

    for (courant = tete; courant != NULL; courant = courant->suivant) {
        nb++;
    }
    return nb;
}

void historique_liberer(HistoriqueCoup *tete)
{
    HistoriqueCoup *courant = tete;
    HistoriqueCoup *suivant;

    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}
