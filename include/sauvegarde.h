#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "jeu.h"

/* Construit le chemin d'un emplacement (1..NB_EMPLACEMENTS_SAUVEGARDE). */
void sauvegarde_chemin_emplacement(int emplacement, char *chemin, int taille);

/* Affiche l'etat des 3 emplacements (Vide, Corrompue ou resume de la partie). */
void sauvegarde_afficher_emplacements(void);

/* Retourne 1 si le fichier de sauvegarde existe et peut etre ouvert, 0 sinon. */
int sauvegarde_existe(const char *chemin);

/* Sauvegarde la partie en binaire sans ecrire aucun pointeur sur disque.
   Retourne 1 en cas de succes, 0 en cas d'erreur. */
int sauvegarder_partie(const Partie *p, const char *chemin);

/* Charge une partie depuis un fichier binaire et reconstruit les listes en memoire.
   En cas d'erreur ou de fichier corrompu, libere toute allocation partielle
   et retourne 0. Retourne 1 en cas de succes. */
int charger_partie(Partie *p, const char *chemin);

/* Supprime le fichier de sauvegarde lorsqu'une partie se termine normalement. */
void supprimer_sauvegarde(const char *chemin);

#endif
