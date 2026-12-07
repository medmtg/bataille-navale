#ifndef SCORES_H
#define SCORES_H

#include "constantes.h"

/* Donnees d'un score (aucun pointeur : format texte dans data/scores.txt) */
typedef struct {
    char pseudo[TAILLE_PSEUDO];
    int  score;
    int  nb_tours;          /* nombre de tirs effectues par ce joueur */
    int  precision;         /* pourcentage de touches (0 a 100) */
} Score;

/* Noeud de l'Arbre Binaire de Recherche (ABR) classe par score */
typedef struct NoeudScore {
    Score              donnee;
    struct NoeudScore *fils_gauche;     /* scores strictement inferieurs */
    struct NoeudScore *fils_droit;      /* scores superieurs ou egaux */
} NoeudScore;

/* Calcule le score de fin de partie :
   (victoire ? 1000 : 200) + 10 * precision - 5 * nb_tours, borne a 0 minimum. */
int calculer_score(int victoire, int nb_tours, int precision);

/* Insere un score dans l'ABR (insertion recursive) et retourne la racine. */
NoeudScore *abr_inserer(NoeudScore *racine, Score s);

/* Retourne le noeud de score maximal (le plus a droite), ou NULL si l'ABR est vide. */
const NoeudScore *abr_maximum(const NoeudScore *racine);

/* Affiche les scores par ordre decroissant (parcours infixe inverse : droit, racine, gauche). */
void abr_afficher_decroissant(const NoeudScore *racine, int *rang);

/* Libere entierement l'ABR (parcours postfixe). */
void abr_liberer(NoeudScore *racine);

/* Charge les scores depuis le fichier texte dans un ABR.
   Si le fichier n'existe pas, retourne NULL sans message d'erreur. */
NoeudScore *scores_charger(const char *chemin);

/* Ajoute un score en fin de fichier texte. Retourne 1 si reussi, 0 sinon. */
int scores_ajouter_fichier(const char *chemin, Score s);

/* Affiche le tableau complet du classement (ou un message s'il est vide). */
void scores_afficher_classement(const NoeudScore *racine);

/* Affiche le meilleur score enregistre (ou un message s'il n'y en a aucun). */
void scores_afficher_meilleur(const NoeudScore *racine);

#endif
