#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

#define TAILLE_SAISIE 64

void vider_tampon(void)
{
    int c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

int lire_ligne(char *buffer, int taille)
{
    int longueur;

    if (fgets(buffer, taille, stdin) == NULL) {
        printf("\nFin de l'entree standard, arret du programme.\n");
        exit(EXIT_FAILURE);
    }

    longueur = (int) strlen(buffer);
    if (longueur > 0 && buffer[longueur - 1] == '\n') {
        buffer[longueur - 1] = '\0';
        return 1;
    }

    /* Pas de '\n' : soit la ligne est trop longue, soit c'est la derniere
       ligne d'un fichier redirige sans retour a la ligne. */
    if (longueur == taille - 1) {
        vider_tampon();
        buffer[0] = '\0';
        return 0;
    }
    return 1;
}

int lire_entier(const char *message, int min, int max)
{
    char buffer[TAILLE_SAISIE];
    char reste;
    int valeur = 0;
    int valide = 0;

    while (!valide) {
        printf("%s", message);
        lire_ligne(buffer, TAILLE_SAISIE);
        /* " %c" detecte tout caractere parasite apres le nombre */
        if (sscanf(buffer, "%d %c", &valeur, &reste) == 1
                && valeur >= min && valeur <= max) {
            valide = 1;
        } else {
            printf("Saisie invalide : entrez un nombre entre %d et %d.\n", min, max);
        }
    }
    return valeur;
}

void lire_pseudo(const char *message, char *pseudo, int taille)
{
    char buffer[TAILLE_SAISIE];
    int longueur, i;
    int valide = 0;

    while (!valide) {
        printf("%s", message);
        lire_ligne(buffer, TAILLE_SAISIE);
        longueur = (int) strlen(buffer);

        valide = (longueur >= 1 && longueur <= taille - 1);
        for (i = 0; i < longueur && valide; i++) {
            if (!isalnum((unsigned char) buffer[i]) && buffer[i] != '_') {
                valide = 0;
            }
        }

        if (!valide) {
            printf("Pseudo invalide : 1 a %d caracteres (lettres, chiffres ou '_').\n",
                   taille - 1);
        }
    }
    strcpy(pseudo, buffer);
}

void lire_coordonnee(const char *message, int nb_lignes, int nb_colonnes,
                     int *ligne, int *colonne)
{
    char buffer[TAILLE_SAISIE];
    char lettre, reste;
    int numero = 0;
    int valide = 0;

    while (!valide) {
        printf("%s", message);
        lire_ligne(buffer, TAILLE_SAISIE);
        lettre = (char) toupper((unsigned char) buffer[0]);

        if (lettre >= 'A' && lettre < 'A' + nb_lignes
                && isdigit((unsigned char) buffer[1])
                && sscanf(buffer + 1, "%d %c", &numero, &reste) == 1
                && numero >= 1 && numero <= nb_colonnes) {
            valide = 1;
        } else {
            printf("Coordonnee invalide : utilisez une lettre de A a %c suivie "
                   "d'un nombre de 1 a %d (ex : B3).\n",
                   'A' + nb_lignes - 1, nb_colonnes);
        }
    }
    *ligne = lettre - 'A';
    *colonne = numero - 1;
}

int lire_oui_non(const char *message)
{
    char buffer[TAILLE_SAISIE];
    char reponse = 'n';
    int valide = 0;

    while (!valide) {
        printf("%s", message);
        lire_ligne(buffer, TAILLE_SAISIE);
        reponse = (char) tolower((unsigned char) buffer[0]);
        if (strlen(buffer) == 1 && (reponse == 'o' || reponse == 'n')) {
            valide = 1;
        } else {
            printf("Repondez par 'o' (oui) ou 'n' (non).\n");
        }
    }
    return reponse == 'o';
}

void attendre_entree(void)
{
    char buffer[TAILLE_SAISIE];

    printf("Appuyez sur Entree pour continuer...");
    lire_ligne(buffer, TAILLE_SAISIE);
}

void effacer_ecran(void)
{
    int i;

    for (i = 0; i < 40; i++) {
        printf("\n");
    }
}
