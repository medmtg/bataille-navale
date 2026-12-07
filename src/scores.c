/* Persistance texte : seuls les 4 champs de la structure Score (sans pointeur)
   sont ecrits dans data/scores.txt, a raison d'une partie par ligne :
       pseudo score nb_tours precision
   L'Arbre Binaire de Recherche (NoeudScore) est entierement reconstruit en
   memoire par abr_inserer() a chaque chargement. */

#include <stdio.h>
#include <stdlib.h>
#include "scores.h"

int calculer_score(int victoire, int nb_tours, int precision)
{
    int base = victoire ? 1000 : 200;
    int score = base + 10 * precision - 5 * nb_tours;

    if (score < 0) {
        return 0;
    }
    return score;
}

NoeudScore *abr_inserer(NoeudScore *racine, Score s)
{
    NoeudScore *nouveau;

    if (racine == NULL) {
        nouveau = (NoeudScore *) malloc(sizeof(NoeudScore));
        if (nouveau == NULL) {
            printf("Erreur memoire : impossible d'inserer le score dans le classement.\n");
            return NULL;
        }
        nouveau->donnee = s;
        nouveau->fils_gauche = NULL;
        nouveau->fils_droit = NULL;
        return nouveau;
    }

    if (s.score < racine->donnee.score) {
        racine->fils_gauche = abr_inserer(racine->fils_gauche, s);
    } else {
        racine->fils_droit = abr_inserer(racine->fils_droit, s);
    }
    return racine;
}

const NoeudScore *abr_maximum(const NoeudScore *racine)
{
    const NoeudScore *courant = racine;

    if (courant == NULL) {
        return NULL;
    }
    while (courant->fils_droit != NULL) {
        courant = courant->fils_droit;
    }
    return courant;
}

void abr_afficher_decroissant(const NoeudScore *racine, int *rang)
{
    if (racine == NULL) {
        return;
    }

    abr_afficher_decroissant(racine->fils_droit, rang);
    printf("  %-5d %-20s %-8d %-7d %d %%\n",
           *rang,
           racine->donnee.pseudo,
           racine->donnee.score,
           racine->donnee.nb_tours,
           racine->donnee.precision);
    (*rang)++;
    abr_afficher_decroissant(racine->fils_gauche, rang);
}

void abr_liberer(NoeudScore *racine)
{
    if (racine == NULL) {
        return;
    }
    abr_liberer(racine->fils_gauche);
    abr_liberer(racine->fils_droit);
    free(racine);
}

NoeudScore *scores_charger(const char *chemin)
{
    FILE *f;
    NoeudScore *racine = NULL;
    Score s;

    f = fopen(chemin, "r");
    if (f == NULL) {
        return NULL;
    }

    while (fscanf(f, "%19s %d %d %d",
                  s.pseudo, &s.score, &s.nb_tours, &s.precision) == 4) {
        racine = abr_inserer(racine, s);
    }

    fclose(f);
    return racine;
}

int scores_ajouter_fichier(const char *chemin, Score s)
{
    FILE *f;

    f = fopen(chemin, "a");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir '%s' pour enregistrer le score.\n", chemin);
        return 0;
    }

    if (fprintf(f, "%s %d %d %d\n", s.pseudo, s.score, s.nb_tours, s.precision) < 0) {
        fclose(f);
        printf("Erreur d'ecriture dans le fichier des scores.\n");
        return 0;
    }

    if (fclose(f) != 0) {
        printf("Erreur lors de la fermeture du fichier des scores.\n");
        return 0;
    }
    return 1;
}

void scores_afficher_classement(const NoeudScore *racine)
{
    int rang = 1;

    printf("\n=== CLASSEMENT DES SCORES ===\n");
    if (racine == NULL) {
        printf("Aucun score enregistre pour le moment.\n");
        return;
    }

    printf("  %-5s %-20s %-8s %-7s %s\n",
           "Rang", "Joueur", "Score", "Tours", "Precision");
    abr_afficher_decroissant(racine, &rang);
}

void scores_afficher_meilleur(const NoeudScore *racine)
{
    const NoeudScore *meilleur = abr_maximum(racine);

    printf("\n=== MEILLEUR SCORE ===\n");
    if (meilleur == NULL) {
        printf("Aucun score enregistre pour le moment.\n");
        return;
    }

    printf("Joueur    : %s\n", meilleur->donnee.pseudo);
    printf("Score     : %d points\n", meilleur->donnee.score);
    printf("Tours     : %d\n", meilleur->donnee.nb_tours);
    printf("Precision : %d %%\n", meilleur->donnee.precision);
}
