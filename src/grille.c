#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grille.h"
#include "utils.h"

/* Enregistre un navire dans une configuration de grille. */
static void definir_navire_config(ConfigGrille *cfg, int indice, const char *nom, int taille)
{
    strcpy(cfg->noms[indice], nom);
    cfg->tailles[indice] = taille;
}

/* Remet toutes les cases de la grille a l'eau sans toucher a la flotte. */
static void vider_cases_grille(Grille *g)
{
    int i, j;

    for (i = 0; i < TAILLE_GRILLE_MAX; i++) {
        for (j = 0; j < TAILLE_GRILLE_MAX; j++) {
            g->cases[i][j] = CASE_EAU;
            g->id_navire[i][j] = -1;
        }
    }
}

void grille_config_predefinie(ConfigGrille *cfg, int format)
{
    memset(cfg, 0, sizeof(ConfigGrille));

    if (format == FORMAT_RAPIDE) {
        cfg->nb_lignes = 6;
        cfg->nb_colonnes = 6;
        cfg->nb_navires = 4;
        definir_navire_config(cfg, 0, "Croiseur", 4);
        definir_navire_config(cfg, 1, "Sous-marin", 3);
        definir_navire_config(cfg, 2, "Contre-torpilleur", 2);
        definir_navire_config(cfg, 3, "Torpilleur", 2);
    } else {
        cfg->nb_lignes = (format == FORMAT_MOYEN) ? 8 : 10;
        cfg->nb_colonnes = cfg->nb_lignes;
        cfg->nb_navires = 5;
        definir_navire_config(cfg, 0, "Porte-avions", 5);
        definir_navire_config(cfg, 1, "Croiseur", 4);
        definir_navire_config(cfg, 2, "Contre-torpilleur", 3);
        definir_navire_config(cfg, 3, "Sous-marin", 3);
        definir_navire_config(cfg, 4, "Torpilleur", 2);
    }
}

/* Demande une configuration personnalisee en garantissant que la flotte tient
   toujours sur la grille (occupation maximale de 40 % des cases). */
static void configurer_personnalise(ConfigGrille *cfg)
{
    int budget_total, budget_restant, max_navires;
    int max_dim, max_taille_grille, max_budget, taille_max;
    int i, restants;
    char prompt[100];

    memset(cfg, 0, sizeof(ConfigGrille));

    cfg->nb_lignes = lire_entier("Nombre de lignes (5 a 12) : ",
                                 TAILLE_GRILLE_MIN, TAILLE_GRILLE_MAX);
    cfg->nb_colonnes = lire_entier("Nombre de colonnes (5 a 12) : ",
                                   TAILLE_GRILLE_MIN, TAILLE_GRILLE_MAX);

    budget_total = (cfg->nb_lignes * cfg->nb_colonnes * 40) / 100;
    max_navires = budget_total / TAILLE_NAVIRE_MIN;
    if (max_navires > NB_NAVIRES_MAX) {
        max_navires = NB_NAVIRES_MAX;
    }

    printf("Espace disponible pour la flotte : %d cases maximum.\n", budget_total);
    sprintf(prompt, "Nombre de navires (1 a %d) : ", max_navires);
    cfg->nb_navires = lire_entier(prompt, 1, max_navires);

    max_dim = (cfg->nb_lignes > cfg->nb_colonnes) ? cfg->nb_lignes : cfg->nb_colonnes;
    max_taille_grille = (max_dim < TAILLE_NAVIRE_MAX) ? max_dim : TAILLE_NAVIRE_MAX;
    budget_restant = budget_total;

    for (i = 0; i < cfg->nb_navires; i++) {
        restants = cfg->nb_navires - 1 - i;
        max_budget = budget_restant - restants * TAILLE_NAVIRE_MIN;
        taille_max = (max_budget < max_taille_grille) ? max_budget : max_taille_grille;

        sprintf(cfg->noms[i], "Navire %d", i + 1);
        sprintf(prompt, "Taille du %s (%d a %d cases, budget restant : %d) : ",
                cfg->noms[i], TAILLE_NAVIRE_MIN, taille_max, budget_restant);
        cfg->tailles[i] = lire_entier(prompt, TAILLE_NAVIRE_MIN, taille_max);
        budget_restant -= cfg->tailles[i];
    }
}

void grille_choisir_config(ConfigGrille *cfg)
{
    int choix;

    printf("Choisissez le format de la partie :\n");
    printf("  1. Rapide       : grille 6x6, 4 navires\n");
    printf("  2. Moyen        : grille 8x8, 5 navires\n");
    printf("  3. Classique    : grille 10x10, 5 navires\n");
    printf("  4. Personnalise : dimensions et flotte au choix\n");
    choix = lire_entier("Votre choix : ", FORMAT_RAPIDE, FORMAT_PERSONNALISE);

    if (choix == FORMAT_PERSONNALISE) {
        configurer_personnalise(cfg);
    } else {
        grille_config_predefinie(cfg, choix);
    }
}

void grille_initialiser(Grille *g, const ConfigGrille *cfg)
{
    int i;

    /* Mise a zero complete : aucun octet aleatoire si la grille est sauvegardee */
    memset(g, 0, sizeof(Grille));
    g->nb_lignes = cfg->nb_lignes;
    g->nb_colonnes = cfg->nb_colonnes;
    g->nb_navires = cfg->nb_navires;

    vider_cases_grille(g);

    for (i = 0; i < g->nb_navires; i++) {
        strcpy(g->flotte[i].nom, cfg->noms[i]);
        g->flotte[i].taille = cfg->tailles[i];
        g->flotte[i].touches = 0;
    }
}

int coordonnees_valides(const Grille *g, int ligne, int colonne)
{
    return ligne >= 0 && ligne < g->nb_lignes
        && colonne >= 0 && colonne < g->nb_colonnes;
}

int placement_valide(const Grille *g, int taille, int ligne, int colonne, int horizontal)
{
    int k, l, c;

    for (k = 0; k < taille; k++) {
        l = horizontal ? ligne : ligne + k;
        c = horizontal ? colonne + k : colonne;
        if (!coordonnees_valides(g, l, c) || g->cases[l][c] != CASE_EAU) {
            return 0;
        }
    }
    return 1;
}

void placer_navire(Grille *g, int indice, int ligne, int colonne, int horizontal)
{
    int k, l, c;

    for (k = 0; k < g->flotte[indice].taille; k++) {
        l = horizontal ? ligne : ligne + k;
        c = horizontal ? colonne + k : colonne;
        g->cases[l][c] = CASE_NAVIRE;
        g->id_navire[l][c] = indice;
    }
}

void placement_manuel(Grille *g)
{
    int i, ligne, colonne, horizontal, taille;
    int fin_ligne, fin_colonne;
    int place;

    for (i = 0; i < g->nb_navires; i++) {
        taille = g->flotte[i].taille;
        place = 0;

        while (!place) {
            printf("\n");
            grille_afficher_proprietaire(g);
            printf("Placement du %s (%d cases)\n", g->flotte[i].nom, taille);
            lire_coordonnee("Case de depart (ex : B3) : ",
                            g->nb_lignes, g->nb_colonnes, &ligne, &colonne);
            horizontal = (lire_entier("Orientation (1 = horizontal, 2 = vertical) : ", 1, 2) == 1);

            if (placement_valide(g, taille, ligne, colonne, horizontal)) {
                placer_navire(g, i, ligne, colonne, horizontal);
                place = 1;
            } else {
                fin_ligne = horizontal ? ligne : ligne + taille - 1;
                fin_colonne = horizontal ? colonne + taille - 1 : colonne;
                if (!coordonnees_valides(g, fin_ligne, fin_colonne)) {
                    printf("Placement impossible : le navire sort de la grille.\n");
                } else {
                    printf("Placement impossible : le navire chevauche un autre navire.\n");
                }
            }
        }
    }
    printf("\nFlotte placee :\n");
    grille_afficher_proprietaire(g);
}

void placement_automatique(Grille *g)
{
    const int max_essais_navire = 200;
    const int max_essais_grille = 100;
    int essai_grille = 0;
    int reussi = 0;
    int i, essais, valide, ligne, colonne, horizontal;

    while (!reussi && essai_grille < max_essais_grille) {
        vider_cases_grille(g);
        reussi = 1;

        for (i = 0; i < g->nb_navires && reussi; i++) {
            essais = 0;
            valide = 0;
            while (!valide && essais < max_essais_navire) {
                ligne = rand() % g->nb_lignes;
                colonne = rand() % g->nb_colonnes;
                horizontal = rand() % 2;
                valide = placement_valide(g, g->flotte[i].taille,
                                          ligne, colonne, horizontal);
                essais++;
            }

            if (valide) {
                placer_navire(g, i, ligne, colonne, horizontal);
            } else {
                /* Placement bloque : on recommence toute la grille a zero */
                reussi = 0;
            }
        }
        essai_grille++;
    }

    /* Secours deterministe au cas ou le hasard n'a pas suffi */
    if (!reussi) {
        int l, c, h, place;

        vider_cases_grille(g);
        for (i = 0; i < g->nb_navires; i++) {
            place = 0;
            for (h = 1; h >= 0 && !place; h--) {
                for (l = 0; l < g->nb_lignes && !place; l++) {
                    for (c = 0; c < g->nb_colonnes && !place; c++) {
                        if (placement_valide(g, g->flotte[i].taille, l, c, h)) {
                            placer_navire(g, i, l, c, h);
                            place = 1;
                        }
                    }
                }
            }
        }
    }
}

int case_deja_jouee(const Grille *g, int ligne, int colonne)
{
    return g->cases[ligne][colonne] == CASE_TOUCHE
        || g->cases[ligne][colonne] == CASE_MANQUE;
}

ResultatTir tirer(Grille *g, int ligne, int colonne)
{
    int indice;

    if (g->cases[ligne][colonne] == CASE_NAVIRE) {
        g->cases[ligne][colonne] = CASE_TOUCHE;
        indice = g->id_navire[ligne][colonne];
        g->flotte[indice].touches++;
        if (navire_est_coule(&g->flotte[indice])) {
            return RESULTAT_COULE;
        }
        return RESULTAT_TOUCHE;
    }

    g->cases[ligne][colonne] = CASE_MANQUE;
    return RESULTAT_MANQUE;
}

int navire_est_coule(const Navire *n)
{
    return n->touches >= n->taille;
}

int flotte_detruite(const Grille *g)
{
    int i;

    for (i = 0; i < g->nb_navires; i++) {
        if (!navire_est_coule(&g->flotte[i])) {
            return 0;
        }
    }
    return 1;
}

/* Affichage commun aux deux vues ; cacher_navires vaut 1 pour l'adversaire. */
static void afficher_grille(const Grille *g, int cacher_navires)
{
    int i, j;
    char symbole;

    printf("   ");
    for (j = 0; j < g->nb_colonnes; j++) {
        printf("%3d", j + 1);
    }
    printf("\n");

    for (i = 0; i < g->nb_lignes; i++) {
        printf(" %c ", 'A' + i);
        for (j = 0; j < g->nb_colonnes; j++) {
            switch (g->cases[i][j]) {
                case CASE_NAVIRE:
                    symbole = cacher_navires ? '.' : '#';
                    break;
                case CASE_TOUCHE:
                    symbole = 'X';
                    break;
                case CASE_MANQUE:
                    symbole = 'o';
                    break;
                default:
                    symbole = cacher_navires ? '.' : '~';
                    break;
            }
            printf("%3c", symbole);
        }
        printf("\n");
    }
}

void grille_afficher_proprietaire(const Grille *g)
{
    afficher_grille(g, 0);
    printf("Legende : ~ eau   # navire   X touche   o manque\n");
}

void grille_afficher_adversaire(const Grille *g)
{
    afficher_grille(g, 1);
    printf("Legende : . inconnu   X touche   o manque\n");
}

void afficher_etat_flotte(const Grille *g)
{
    int i;
    const Navire *n;

    printf("Etat de la flotte :\n");
    for (i = 0; i < g->nb_navires; i++) {
        n = &g->flotte[i];
        printf("  %-18s (%d cases) : ", n->nom, n->taille);
        if (navire_est_coule(n)) {
            printf("COULE\n");
        } else {
            printf("%d/%d touche(s)\n", n->touches, n->taille);
        }
    }
}
