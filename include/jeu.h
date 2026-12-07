#ifndef JEU_H
#define JEU_H

#include "constantes.h"
#include "grille.h"
#include "historique.h"

/* Etat d'un joueur (aucun pointeur : peut etre ecrit sur disque) */
typedef struct {
    char   pseudo[TAILLE_PSEUDO];
    Grille grille;
    int    nb_tirs;
    int    nb_touches;
    int    est_ia;          /* 0 = humain, 1 = IA */
} Joueur;

/* Etat complet d'une partie (contient des pointeurs : ne jamais ecrire en bloc) */
typedef struct {
    Joueur          joueurs[2];
    int             mode;           /* MODE_JOUEUR_VS_IA ou MODE_JOUEUR_VS_JOUEUR */
    int             difficulte;     /* IA_FACILE ou IA_DIFFICILE */
    int             joueur_courant; /* 0 ou 1 */
    int             tour;           /* numero du prochain tir (commence a 1) */
    HistoriqueCoup *historique;     /* liste chainee des tirs */
} Partie;

/* Initialise les champs d'une partie a des valeurs propres (historique a NULL). */
void partie_initialiser(Partie *p);

/* Configure une nouvelle partie (format de grille, pseudos, placement des flottes). */
void partie_nouvelle(Partie *p);

/* Execute la boucle de jeu. Retourne 1 si la partie est terminee, 0 si quittee. */
int partie_jouer(Partie *p);

/* Joue le tour d'un joueur humain. Retourne 1 apres un tir, 0 si le joueur quitte. */
int tour_humain(Partie *p);

/* Effectue un tir, met a jour les statistiques et ajoute le coup a l'historique. */
ResultatTir effectuer_tir(Partie *p, int ligne, int colonne);

/* Libere toute la memoire dynamique associee a la partie. */
void partie_liberer(Partie *p);

#endif
