/* Regle d'or de la persistance : aucun pointeur n'est jamais ecrit sur disque.
   - Types sans pointeur (ecrits directement) : Navire, Grille, Joueur, Coup.
   - Types avec pointeurs (jamais ecrits en bloc) : Partie, HistoriqueCoup,
     CelluleFile, FileCibles. On parcourt ces structures pour n'ecrire que leurs
     donnees, puis on les reconstruit avec malloc au chargement. */

#include <stdio.h>
#include <string.h>
#include "sauvegarde.h"

#define VERSION_SAUVEGARDE 1

/* Verifie que les bornes et statistiques d'un joueur lu sur disque sont coherentes. */
static int joueur_est_valide(const Joueur *j)
{
    int i, l, c;

    if (j->est_ia != 0 && j->est_ia != 1) {
        return 0;
    }
    if (j->nb_tirs < 0 || j->nb_touches < 0 || j->nb_touches > j->nb_tirs) {
        return 0;
    }
    if (j->grille.nb_lignes < TAILLE_GRILLE_MIN
            || j->grille.nb_lignes > TAILLE_GRILLE_MAX) {
        return 0;
    }
    if (j->grille.nb_colonnes < TAILLE_GRILLE_MIN
            || j->grille.nb_colonnes > TAILLE_GRILLE_MAX) {
        return 0;
    }
    if (j->grille.nb_navires < 1 || j->grille.nb_navires > NB_NAVIRES_MAX) {
        return 0;
    }

    for (i = 0; i < j->grille.nb_navires; i++) {
        if (j->grille.flotte[i].taille < TAILLE_NAVIRE_MIN
                || j->grille.flotte[i].taille > TAILLE_NAVIRE_MAX) {
            return 0;
        }
        if (j->grille.flotte[i].touches < 0
                || j->grille.flotte[i].touches > j->grille.flotte[i].taille) {
            return 0;
        }
    }

    for (l = 0; l < j->grille.nb_lignes; l++) {
        for (c = 0; c < j->grille.nb_colonnes; c++) {
            int id = j->grille.id_navire[l][c];
            if (id < -1 || id >= j->grille.nb_navires) {
                return 0;
            }
        }
    }

    return 1;
}

/* Verifie qu'un coup lu sur disque contient des valeurs coherentes avec la partie. */
static int coup_est_valide(const Coup *coup, int nb_lignes, int nb_colonnes)
{
    if (coup->tour < 1 || coup->tour > MAX_COUPS) {
        return 0;
    }
    if (coup->joueur != 0 && coup->joueur != 1) {
        return 0;
    }
    if (coup->ligne < 0 || coup->ligne >= nb_lignes
            || coup->colonne < 0 || coup->colonne >= nb_colonnes) {
        return 0;
    }
    if (coup->resultat != RESULTAT_MANQUE
            && coup->resultat != RESULTAT_TOUCHE
            && coup->resultat != RESULTAT_COULE) {
        return 0;
    }
    return 1;
}

void sauvegarde_chemin_emplacement(int emplacement, char *chemin, int taille)
{
    snprintf(chemin, (size_t) taille, MODELE_FICHIER_SAUVEGARDE, emplacement);
}

int sauvegarde_existe(const char *chemin)
{
    FILE *f = fopen(chemin, "rb");

    if (f == NULL) {
        return 0;
    }
    fclose(f);
    return 1;
}

int sauvegarder_partie(const Partie *p, const char *chemin)
{
    const char signature[4] = {'B', 'N', 'A', 'V'};
    int version = VERSION_SAUVEGARDE;
    int nb_coups, nb_cibles;
    const HistoriqueCoup *noeud;
    const CelluleFile *cellule;
    FILE *f;

    f = fopen(chemin, "wb");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir '%s' en ecriture.\n", chemin);
        return 0;
    }

    nb_coups = historique_taille(p->historique);
    nb_cibles = p->file_ia.taille;

    /* En-tete et metadonnees scalaires */
    if (fwrite(signature, sizeof(char), 4, f) != 4
            || fwrite(&version, sizeof(int), 1, f) != 1
            || fwrite(&p->mode, sizeof(int), 1, f) != 1
            || fwrite(&p->difficulte, sizeof(int), 1, f) != 1
            || fwrite(&p->joueur_courant, sizeof(int), 1, f) != 1
            || fwrite(&p->tour, sizeof(int), 1, f) != 1
            || fwrite(p->joueurs, sizeof(Joueur), 2, f) != 2
            || fwrite(&nb_coups, sizeof(int), 1, f) != 1) {
        fclose(f);
        printf("Erreur d'ecriture lors de la sauvegarde.\n");
        return 0;
    }

    /* Liste chainee de l'historique : on ecrit uniquement la donnee Coup */
    for (noeud = p->historique; noeud != NULL; noeud = noeud->suivant) {
        if (fwrite(&noeud->coup, sizeof(Coup), 1, f) != 1) {
            fclose(f);
            printf("Erreur d'ecriture de l'historique.\n");
            return 0;
        }
    }

    /* File FIFO de l'IA : on ecrit le nombre de cibles puis chaque paire (ligne, colonne) */
    if (fwrite(&nb_cibles, sizeof(int), 1, f) != 1) {
        fclose(f);
        printf("Erreur d'ecriture de la file de l'IA.\n");
        return 0;
    }
    for (cellule = p->file_ia.tete; cellule != NULL; cellule = cellule->suivant) {
        if (fwrite(&cellule->ligne, sizeof(int), 1, f) != 1
                || fwrite(&cellule->colonne, sizeof(int), 1, f) != 1) {
            fclose(f);
            printf("Erreur d'ecriture des cibles de l'IA.\n");
            return 0;
        }
    }

    if (fclose(f) != 0) {
        printf("Erreur lors de la fermeture du fichier de sauvegarde.\n");
        return 0;
    }
    return 1;
}

/* Charge une partie en verifiant l'integrite complete du fichier.
   Si silencieux vaut 1, n'affiche aucun message d'erreur (utile pour le resume). */
static int charger_partie_interne(Partie *p, const char *chemin, int silencieux)
{
    char signature[4];
    int version, nb_coups, nb_cibles;
    int i, l, c, nb_lignes, nb_colonnes;
    Coup coup;
    FILE *f;

    partie_initialiser(p);

    f = fopen(chemin, "rb");
    if (f == NULL) {
        if (!silencieux) {
            printf("Aucune partie sauvegardee trouvee.\n");
        }
        return 0;
    }

    if (fread(signature, sizeof(char), 4, f) != 4
            || memcmp(signature, "BNAV", 4) != 0
            || fread(&version, sizeof(int), 1, f) != 1
            || version != VERSION_SAUVEGARDE
            || fread(&p->mode, sizeof(int), 1, f) != 1
            || fread(&p->difficulte, sizeof(int), 1, f) != 1
            || fread(&p->joueur_courant, sizeof(int), 1, f) != 1
            || fread(&p->tour, sizeof(int), 1, f) != 1
            || fread(p->joueurs, sizeof(Joueur), 2, f) != 2
            || fread(&nb_coups, sizeof(int), 1, f) != 1) {
        fclose(f);
        if (!silencieux) {
            printf("Sauvegarde corrompue ou incompatible.\n");
        }
        return 0;
    }

    /* Securise la fin de chaine des pseudos et noms de navires lus en binaire */
    for (i = 0; i < 2; i++) {
        int n;
        p->joueurs[i].pseudo[TAILLE_PSEUDO - 1] = '\0';
        for (n = 0; n < NB_NAVIRES_MAX; n++) {
            p->joueurs[i].grille.flotte[n].nom[TAILLE_NOM - 1] = '\0';
        }
    }

    /* Validation des metadonnees et des deux joueurs */
    if ((p->mode != MODE_JOUEUR_VS_IA && p->mode != MODE_JOUEUR_VS_JOUEUR)
            || (p->difficulte != IA_FACILE && p->difficulte != IA_DIFFICILE)
            || (p->joueur_courant != 0 && p->joueur_courant != 1)
            || p->tour < 1 || p->tour > MAX_COUPS + 1
            || !joueur_est_valide(&p->joueurs[0])
            || !joueur_est_valide(&p->joueurs[1])
            || p->joueurs[0].grille.nb_lignes != p->joueurs[1].grille.nb_lignes
            || p->joueurs[0].grille.nb_colonnes != p->joueurs[1].grille.nb_colonnes
            || p->joueurs[0].grille.nb_navires != p->joueurs[1].grille.nb_navires
            || flotte_detruite(&p->joueurs[0].grille)
            || flotte_detruite(&p->joueurs[1].grille)
            || nb_coups < 0 || nb_coups > MAX_COUPS) {
        fclose(f);
        if (!silencieux) {
            printf("Sauvegarde corrompue ou incompatible.\n");
        }
        return 0;
    }

    nb_lignes = p->joueurs[0].grille.nb_lignes;
    nb_colonnes = p->joueurs[0].grille.nb_colonnes;

    /* Reconstruction de la liste chainee de l'historique */
    for (i = 0; i < nb_coups; i++) {
        if (fread(&coup, sizeof(Coup), 1, f) != 1
                || !coup_est_valide(&coup, nb_lignes, nb_colonnes)) {
            partie_liberer(p);
            fclose(f);
            if (!silencieux) {
                printf("Sauvegarde corrompue (historique invalide).\n");
            }
            return 0;
        }
        p->historique = historique_ajouter_fin(p->historique, coup);
        if (historique_taille(p->historique) != i + 1) {
            partie_liberer(p);
            fclose(f);
            return 0;
        }
    }

    /* Reconstruction de la file FIFO de l'IA */
    if (fread(&nb_cibles, sizeof(int), 1, f) != 1
            || nb_cibles < 0 || nb_cibles > nb_lignes * nb_colonnes) {
        partie_liberer(p);
        fclose(f);
        if (!silencieux) {
            printf("Sauvegarde corrompue (file de cibles invalide).\n");
        }
        return 0;
    }

    for (i = 0; i < nb_cibles; i++) {
        if (fread(&l, sizeof(int), 1, f) != 1
                || fread(&c, sizeof(int), 1, f) != 1
                || l < 0 || l >= nb_lignes
                || c < 0 || c >= nb_colonnes
                || !file_enfiler(&p->file_ia, l, c)) {
            partie_liberer(p);
            fclose(f);
            if (!silencieux) {
                printf("Sauvegarde corrompue (cible invalide).\n");
            }
            return 0;
        }
    }

    fclose(f);
    return 1;
}

int charger_partie(Partie *p, const char *chemin)
{
    return charger_partie_interne(p, chemin, 0);
}

void sauvegarde_afficher_emplacements(void)
{
    int slot;
    char chemin[TAILLE_CHEMIN];
    Partie tmp;

    for (slot = 1; slot <= NB_EMPLACEMENTS_SAUVEGARDE; slot++) {
        sauvegarde_chemin_emplacement(slot, chemin, TAILLE_CHEMIN);
        if (!sauvegarde_existe(chemin)) {
            printf("  Emplacement %d : Vide\n", slot);
        } else if (charger_partie_interne(&tmp, chemin, 1)) {
            printf("  Emplacement %d : %s vs %s - %dx%d - tir #%d\n",
                   slot,
                   tmp.joueurs[0].pseudo,
                   tmp.joueurs[1].pseudo,
                   tmp.joueurs[0].grille.nb_lignes,
                   tmp.joueurs[0].grille.nb_colonnes,
                   tmp.tour);
            partie_liberer(&tmp);
        } else {
            printf("  Emplacement %d : Corrompue\n", slot);
        }
    }
}

void supprimer_sauvegarde(const char *chemin)
{
    remove(chemin);
}
