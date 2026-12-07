#include <stdlib.h>
#include "ia.h"

/* Selectionne uniformement une case non encore jouee sur la grille adverse. */
static void choisir_case_aleatoire(const Grille *adverse, int *ligne, int *colonne)
{
    int i, j;
    int nb_libres = 0;
    int cible;

    for (i = 0; i < adverse->nb_lignes; i++) {
        for (j = 0; j < adverse->nb_colonnes; j++) {
            if (!case_deja_jouee(adverse, i, j)) {
                nb_libres++;
            }
        }
    }

    if (nb_libres == 0) {
        *ligne = 0;
        *colonne = 0;
        return;
    }

    cible = rand() % nb_libres;
    for (i = 0; i < adverse->nb_lignes; i++) {
        for (j = 0; j < adverse->nb_colonnes; j++) {
            if (!case_deja_jouee(adverse, i, j)) {
                if (cible == 0) {
                    *ligne = i;
                    *colonne = j;
                    return;
                }
                cible--;
            }
        }
    }
}

void ia_choisir_tir(const Grille *adverse, FileCibles *file,
                    int difficulte, int *ligne, int *colonne)
{
    int l, c;

    if (difficulte == IA_DIFFICILE) {
        while (file_defiler(file, &l, &c)) {
            if (coordonnees_valides(adverse, l, c)
                    && !case_deja_jouee(adverse, l, c)) {
                *ligne = l;
                *colonne = c;
                return;
            }
        }
    }

    choisir_case_aleatoire(adverse, ligne, colonne);
}

void ia_apres_tir(const Grille *adverse, FileCibles *file,
                  int ligne, int colonne, ResultatTir resultat)
{
    const int dl[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    int k, nl, nc;

    if (resultat == RESULTAT_COULE) {
        file_vider(file);
    } else if (resultat == RESULTAT_TOUCHE) {
        for (k = 0; k < 4; k++) {
            nl = ligne + dl[k];
            nc = colonne + dc[k];
            if (coordonnees_valides(adverse, nl, nc)
                    && !case_deja_jouee(adverse, nl, nc)
                    && !file_contient(file, nl, nc)) {
                file_enfiler(file, nl, nc);
            }
        }
    }
}
