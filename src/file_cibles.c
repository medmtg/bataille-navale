#include <stdio.h>
#include <stdlib.h>
#include "file_cibles.h"

void file_initialiser(FileCibles *f)
{
    f->tete = NULL;
    f->queue = NULL;
    f->taille = 0;
}

int file_est_vide(const FileCibles *f)
{
    return f->tete == NULL;
}

int file_enfiler(FileCibles *f, int ligne, int colonne)
{
    CelluleFile *nouveau;

    nouveau = (CelluleFile *) malloc(sizeof(CelluleFile));
    if (nouveau == NULL) {
        printf("Erreur memoire : impossible d'enfiler une cible pour l'IA.\n");
        return 0;
    }

    nouveau->ligne = ligne;
    nouveau->colonne = colonne;
    nouveau->suivant = NULL;

    if (f->queue == NULL) {
        f->tete = nouveau;
        f->queue = nouveau;
    } else {
        f->queue->suivant = nouveau;
        f->queue = nouveau;
    }
    f->taille++;
    return 1;
}

int file_defiler(FileCibles *f, int *ligne, int *colonne)
{
    CelluleFile *ancien;

    if (f->tete == NULL) {
        return 0;
    }

    ancien = f->tete;
    *ligne = ancien->ligne;
    *colonne = ancien->colonne;

    f->tete = ancien->suivant;
    if (f->tete == NULL) {
        f->queue = NULL;
    }
    f->taille--;

    free(ancien);
    return 1;
}

int file_contient(const FileCibles *f, int ligne, int colonne)
{
    const CelluleFile *courant;

    for (courant = f->tete; courant != NULL; courant = courant->suivant) {
        if (courant->ligne == ligne && courant->colonne == colonne) {
            return 1;
        }
    }
    return 0;
}

void file_vider(FileCibles *f)
{
    CelluleFile *courant = f->tete;
    CelluleFile *suivant;

    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }

    f->tete = NULL;
    f->queue = NULL;
    f->taille = 0;
}
