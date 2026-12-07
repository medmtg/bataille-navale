#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jeu.h"
#include "utils.h"

int main(void)
{
    Partie partie;
    int choix = 0;

    srand((unsigned int) time(NULL));

    while (choix != 2) {
        printf("\n===== BATAILLE NAVALE =====\n");
        printf("1. Nouvelle partie\n");
        printf("2. Quitter\n");
        choix = lire_entier("Votre choix : ", 1, 2);

        if (choix == 1) {
            partie_nouvelle(&partie);
            partie_jouer(&partie);
            partie_liberer(&partie);
        }
    }

    printf("Au revoir.\n");
    return 0;
}
