/* Programme de test du jalon 1 : placement de la flotte puis tirs
   sur sa propre grille jusqu'a destruction complete.
   Ce fichier sera remplace par le menu principal au jalon 2. */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grille.h"
#include "utils.h"

int main(void)
{
    ConfigGrille config;
    Grille grille;
    int ligne, colonne;
    int nb_tirs = 0;
    ResultatTir resultat;

    srand((unsigned int) time(NULL));

    printf("=== Bataille navale - test du jalon 1 ===\n\n");
    grille_choisir_config(&config);
    grille_initialiser(&grille, &config);

    if (lire_entier("Placement : 1 = manuel, 2 = automatique : ", 1, 2) == 1) {
        placement_manuel(&grille);
    } else {
        placement_automatique(&grille);
        if (lire_oui_non("Afficher la flotte placee (o/n) ? ")) {
            grille_afficher_proprietaire(&grille);
        }
    }

    while (!flotte_detruite(&grille)) {
        printf("\n");
        grille_afficher_adversaire(&grille);
        lire_coordonnee("Votre tir (ex : B3) : ",
                        grille.nb_lignes, grille.nb_colonnes, &ligne, &colonne);

        if (case_deja_jouee(&grille, ligne, colonne)) {
            printf("Vous avez deja tire sur cette case, choisissez-en une autre.\n");
        } else {
            resultat = tirer(&grille, ligne, colonne);
            nb_tirs++;

            if (resultat == RESULTAT_MANQUE) {
                printf("%c%d : Manque.\n", 'A' + ligne, colonne + 1);
            } else if (resultat == RESULTAT_TOUCHE) {
                printf("%c%d : Touche !\n", 'A' + ligne, colonne + 1);
            } else {
                printf("%c%d : Touche, coule ! (%s)\n", 'A' + ligne, colonne + 1,
                       grille.flotte[grille.id_navire[ligne][colonne]].nom);
                afficher_etat_flotte(&grille);
            }
        }
    }

    printf("\nToute la flotte est detruite en %d tirs.\n", nb_tirs);
    grille_afficher_proprietaire(&grille);
    return 0;
}
