#ifndef IA_H
#define IA_H

#include "constantes.h"
#include "grille.h"
#include "file_cibles.h"

/* Choisit la prochaine case a cibler sans jamais consulter les navires caches.
   En niveau Facile : tir aleatoire sur une case non jouee.
   En niveau Difficile : defile les cibles prioritaires (mode Cible), puis
   revient a un tir aleatoire (mode Chasse) si la file est vide. */
void ia_choisir_tir(const Grille *adverse, FileCibles *file,
                    int difficulte, int *ligne, int *colonne);

/* Met a jour la file de cibles apres un tir de l'IA difficile :
   - TOUCHE : enfile les voisins valides non joues (N, S, O, E) ;
   - COULE  : vide la file pour repasser en mode Chasse. */
void ia_apres_tir(const Grille *adverse, FileCibles *file,
                  int ligne, int colonne, ResultatTir resultat);

#endif
