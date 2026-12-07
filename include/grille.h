#ifndef GRILLE_H
#define GRILLE_H

#include "constantes.h"

/* Un navire de la flotte (aucun pointeur : peut etre ecrit sur disque) */
typedef struct {
    char nom[TAILLE_NOM];
    int  taille;
    int  touches;           /* coule quand touches == taille */
} Navire;

/* Configuration d'une grille et de sa flotte (aucun pointeur).
   Permet d'initialiser les deux joueurs avec exactement les memes regles. */
typedef struct {
    int  nb_lignes;
    int  nb_colonnes;
    int  nb_navires;
    char noms[NB_NAVIRES_MAX][TAILLE_NOM];
    int  tailles[NB_NAVIRES_MAX];
} ConfigGrille;

/* Grille d'un joueur avec sa flotte (aucun pointeur).
   Les tableaux ont la taille maximale ; seule la zone
   [0..nb_lignes-1][0..nb_colonnes-1] et [0..nb_navires-1] est utilisee. */
typedef struct {
    int      nb_lignes;     /* 5 a 12 */
    int      nb_colonnes;   /* 5 a 12 */
    int      nb_navires;    /* 1 a 8 */
    EtatCase cases[TAILLE_GRILLE_MAX][TAILLE_GRILLE_MAX];
    int      id_navire[TAILLE_GRILLE_MAX][TAILLE_GRILLE_MAX];  /* -1 = eau, sinon indice dans flotte */
    Navire   flotte[NB_NAVIRES_MAX];
} Grille;

/* Remplit cfg pour un format predefini (FORMAT_RAPIDE, FORMAT_MOYEN, FORMAT_CLASSIQUE). */
void grille_config_predefinie(ConfigGrille *cfg, int format);

/* Affiche les 4 formats et remplit cfg (predefini ou personnalise). */
void grille_choisir_config(ConfigGrille *cfg);

/* Remplit la grille d'eau et cree la flotte a partir de cfg. */
void grille_initialiser(Grille *g, const ConfigGrille *cfg);

int coordonnees_valides(const Grille *g, int ligne, int colonne);

/* Retourne 1 si le navire tient dans la grille sans chevaucher un autre. */
int placement_valide(const Grille *g, int taille, int ligne, int colonne, int horizontal);

/* Pose le navire d'indice donne (le placement doit etre valide). */
void placer_navire(Grille *g, int indice, int ligne, int colonne, int horizontal);

/* Placement de toute la flotte sur une grille initialisee. */
void placement_manuel(Grille *g);
void placement_automatique(Grille *g);

int case_deja_jouee(const Grille *g, int ligne, int colonne);

/* Tire sur une case valide et pas encore jouee. */
ResultatTir tirer(Grille *g, int ligne, int colonne);

int navire_est_coule(const Navire *n);
int flotte_detruite(const Grille *g);

/* Vue du proprietaire : les navires sont visibles. */
void grille_afficher_proprietaire(const Grille *g);

/* Vue de l'adversaire : seuls les tirs sont visibles. */
void grille_afficher_adversaire(const Grille *g);

void afficher_etat_flotte(const Grille *g);

#endif
