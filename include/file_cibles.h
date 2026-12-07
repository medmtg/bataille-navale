#ifndef FILE_CIBLES_H
#define FILE_CIBLES_H

/* Noeud de la file FIFO des cases a viser par l'IA difficile */
typedef struct CelluleFile {
    int                 ligne;
    int                 colonne;
    struct CelluleFile *suivant;
} CelluleFile;

/* File (FIFO) implementee par liste chainee (contient des pointeurs) */
typedef struct {
    CelluleFile *tete;      /* prochain element a defiler */
    CelluleFile *queue;     /* dernier element enfile */
    int          taille;
} FileCibles;

/* Initialise une file vide. */
void file_initialiser(FileCibles *f);

/* Retourne 1 si la file est vide, 0 sinon. */
int file_est_vide(const FileCibles *f);

/* Ajoute une case en fin de file. Retourne 1 si reussi, 0 si echec de malloc. */
int file_enfiler(FileCibles *f, int ligne, int colonne);

/* Retire la case en tete de file. Retourne 1 si reussi, 0 si la file est vide. */
int file_defiler(FileCibles *f, int *ligne, int *colonne);

/* Retourne 1 si la case (ligne, colonne) est deja presente dans la file, 0 sinon. */
int file_contient(const FileCibles *f, int ligne, int colonne);

/* Libere toutes les cellules de la file et la remet a l'etat vide. */
void file_vider(FileCibles *f);

#endif
