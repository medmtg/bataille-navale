#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include "constantes.h"

/* Donnees d'un tir (aucun pointeur : peut etre ecrit sur disque) */
typedef struct {
    int         tour;       /* numero global du tir : 1, 2, 3... */
    int         joueur;     /* 0 ou 1 */
    int         ligne;
    int         colonne;
    ResultatTir resultat;
} Coup;

/* Noeud de la liste chainee d'historique */
typedef struct HistoriqueCoup {
    Coup                   coup;
    struct HistoriqueCoup *suivant;
} HistoriqueCoup;

/* Ajoute un coup en fin de liste (ordre chronologique) et retourne la tete.
   En cas d'echec de malloc, affiche un message et retourne tete sans la modifier. */
HistoriqueCoup *historique_ajouter_fin(HistoriqueCoup *tete, Coup coup);

/* Affiche tous les tirs de la partie dans l'ordre chronologique. */
void historique_afficher(const HistoriqueCoup *tete,
                         const char *pseudo0, const char *pseudo1);

/* Retourne le nombre de coups enregistres dans la liste. */
int historique_taille(const HistoriqueCoup *tete);

/* Libere entierement la liste chainee. */
void historique_liberer(HistoriqueCoup *tete);

#endif
