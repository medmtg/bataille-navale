#ifndef CONSTANTES_H
#define CONSTANTES_H

/* Bornes des grilles et des flottes (tableaux a taille fixe, sans pointeurs) */
#define TAILLE_GRILLE_MIN   5
#define TAILLE_GRILLE_MAX   12
#define NB_NAVIRES_MAX      8
#define TAILLE_NAVIRE_MIN   2
#define TAILLE_NAVIRE_MAX   5
#define TAILLE_NOM          20      /* nom d'un navire */
#define TAILLE_PSEUDO       20      /* 19 caracteres + '\0' */
#define MAX_COUPS           (2 * TAILLE_GRILLE_MAX * TAILLE_GRILLE_MAX)

/* Formats de partie (taille de grille et flotte) */
#define FORMAT_RAPIDE       1       /* 6x6, 4 navires    */
#define FORMAT_MOYEN        2       /* 8x8, 5 navires    */
#define FORMAT_CLASSIQUE    3       /* 10x10, 5 navires  */
#define FORMAT_PERSONNALISE 4       /* choix du joueur   */

/* Fichiers de persistance (chemins relatifs a la racine du projet) */
#define NB_EMPLACEMENTS_SAUVEGARDE 3
#define MODELE_FICHIER_SAUVEGARDE  "data/sauvegarde_%d.dat"
#define TAILLE_CHEMIN              64
#define FICHIER_SCORES             "data/scores.txt"

/* Modes de jeu et niveaux de l'IA */
#define MODE_JOUEUR_VS_IA      1
#define MODE_JOUEUR_VS_JOUEUR  2
#define IA_FACILE              1
#define IA_DIFFICILE           2

/* Etat d'une case de la grille */
typedef enum {
    CASE_EAU,
    CASE_NAVIRE,
    CASE_TOUCHE,
    CASE_MANQUE
} EtatCase;

/* Resultat d'un tir */
typedef enum {
    RESULTAT_MANQUE,
    RESULTAT_TOUCHE,
    RESULTAT_COULE
} ResultatTir;

#endif
