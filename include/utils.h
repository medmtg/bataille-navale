#ifndef UTILS_H
#define UTILS_H

/* Vide le tampon d'entree jusqu'au prochain '\n' (ou EOF). */
void vider_tampon(void);

/* Lit une ligne avec fgets et retire le '\n' final.
   Si la ligne est trop longue, le reste est vide du tampon, le buffer
   est mis a "" et la fonction retourne 0. Retourne 1 sinon.
   En cas de fin de l'entree standard (EOF), le programme s'arrete. */
int lire_ligne(char *buffer, int taille);

/* Redemande jusqu'a obtenir un entier compris entre min et max. */
int lire_entier(const char *message, int min, int max);

/* Lit un pseudo de 1 a (taille - 1) caracteres : lettres, chiffres ou '_'. */
void lire_pseudo(const char *message, char *pseudo, int taille);

/* Lit une coordonnee au format "B3" sur une grille nb_lignes x nb_colonnes
   (lignes A, B, ..., colonnes 1 a nb_colonnes).
   Les indices retournes commencent a 0 : "B3" donne ligne = 1, colonne = 2. */
void lire_coordonnee(const char *message, int nb_lignes, int nb_colonnes,
                     int *ligne, int *colonne);

/* Retourne 1 pour 'o' (oui), 0 pour 'n' (non). */
int lire_oui_non(const char *message);

/* Attend que l'utilisateur appuie sur Entree. */
void attendre_entree(void);

/* "Efface" l'ecran en affichant des lignes vides (methode portable). */
void effacer_ecran(void);

#endif
