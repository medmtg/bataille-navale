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
        printf("2. Reprendre une partie sauvegardee\n");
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
            int i, au_moins_une = 0, emplacement;
            char chemin[TAILLE_CHEMIN];

            printf("\nEmplacements de sauvegarde :\n");
            sauvegarde_afficher_emplacements();

            for (i = 1; i <= NB_EMPLACEMENTS_SAUVEGARDE; i++) {
                sauvegarde_chemin_emplacement(i, chemin, TAILLE_CHEMIN);
                if (sauvegarde_existe(chemin)) {
                    au_moins_une = 1;
                }
            }

            if (!au_moins_une) {
                printf("Aucune partie sauvegardee disponible.\n");
            } else {
                emplacement = lire_entier("Emplacement a charger (1 a 3, 0 pour annuler) : ",
                                          0, NB_EMPLACEMENTS_SAUVEGARDE);
                if (emplacement != 0) {
                    sauvegarde_chemin_emplacement(emplacement, chemin, TAILLE_CHEMIN);
                    if (charger_partie(&partie, chemin)) {
                        partie.slot_sauvegarde = emplacement;
                        printf("\nPartie chargee depuis l'emplacement %d !\n", emplacement);
                        if (partie_jouer(&partie)) {
                            classement = partie_enregistrer_scores(&partie, classement);
                        }
                        partie_liberer(&partie);
                    }
                }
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
