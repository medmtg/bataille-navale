#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "constantes.h"
#include "jeu.h"
#include "sauvegarde.h"
#include "scores.h"
#include "utils.h"

int main(void)
{
    Partie partie;
    NoeudScore *classement;
    int choix = 0;

    srand((unsigned int) time(NULL));
    classement = scores_charger(FICHIER_SCORES);

    while (choix != 5) {
        printf("\n===== BATAILLE NAVALE =====\n");
        printf("1. Nouvelle partie\n");
        printf("2. Reprendre la partie sauvegardee\n");
        printf("3. Classement\n");
        printf("4. Meilleur score\n");
        printf("5. Quitter\n");
        choix = lire_entier("Votre choix : ", 1, 5);

        if (choix == 1) {
            partie_nouvelle(&partie);
            if (partie_jouer(&partie)) {
                classement = partie_enregistrer_scores(&partie, classement);
            }
            partie_liberer(&partie);
        } else if (choix == 2) {
            if (charger_partie(&partie, FICHIER_SAUVEGARDE)) {
                printf("\nPartie chargee avec succes !\n");
                if (partie_jouer(&partie)) {
                    classement = partie_enregistrer_scores(&partie, classement);
                }
                partie_liberer(&partie);
            }
        } else if (choix == 3) {
            scores_afficher_classement(classement);
        } else if (choix == 4) {
            scores_afficher_meilleur(classement);
        }
    }

    abr_liberer(classement);
    printf("Au revoir.\n");
    return 0;
}
