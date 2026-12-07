#include <stdio.h>
#include <string.h>
#include "jeu.h"
#include "utils.h"

/* Affiche l'etat de la flotte adverse sans reveler les navires seulement touches. */
static void afficher_flotte_adverse(const Grille *g)
{
    int i, restants = 0;
    const Navire *n;

    for (i = 0; i < g->nb_navires; i++) {
        if (!navire_est_coule(&g->flotte[i])) {
            restants++;
        }
    }

    printf("Flotte adverse (%d/%d navire(s) encore a flot) :\n", restants, g->nb_navires);
    for (i = 0; i < g->nb_navires; i++) {
        n = &g->flotte[i];
        printf("  %-18s (%d cases) : %s\n",
               n->nom, n->taille, navire_est_coule(n) ? "COULE" : "En mer");
    }
}

/* Demande le placement (manuel ou automatique) de la flotte d'un joueur humain. */
static void placer_flotte_humain(Joueur *j)
{
    int choix;

    effacer_ecran();
    printf("=== Placement de la flotte de %s ===\n\n", j->pseudo);
    choix = lire_entier("Placement : 1 = manuel, 2 = automatique : ", 1, 2);
    if (choix == 1) {
        placement_manuel(&j->grille);
    } else {
        placement_automatique(&j->grille);
        printf("\nFlotte placee :\n");
        grille_afficher_proprietaire(&j->grille);
    }
    attendre_entree();
}

/* Affiche le bilan de fin de partie (vainqueur, statistiques et grilles finales). */
static void afficher_bilan_partie(const Partie *p, int gagnant)
{
    int i, precision;
    const Joueur *j;

    printf("\n=== FIN DE PARTIE ===\n");
    printf("Victoire de %s !\n", p->joueurs[gagnant].pseudo);
    printf("Nombre total de tirs enregistres : %d\n\n", historique_taille(p->historique));

    for (i = 0; i < 2; i++) {
        j = &p->joueurs[i];
        precision = (j->nb_tirs > 0) ? (j->nb_touches * 100) / j->nb_tirs : 0;
        printf("Statistiques de %s : %d tir(s), %d touche(s), precision %d %%\n",
               j->pseudo, j->nb_tirs, j->nb_touches, precision);
    }

    for (i = 0; i < 2; i++) {
        printf("\nGrille finale de %s :\n", p->joueurs[i].pseudo);
        grille_afficher_proprietaire(&p->joueurs[i].grille);
    }
}

void partie_initialiser(Partie *p)
{
    memset(p, 0, sizeof(Partie));
    p->mode = MODE_JOUEUR_VS_JOUEUR;
    p->difficulte = IA_FACILE;
    p->joueur_courant = 0;
    p->tour = 1;
    p->historique = NULL;
}

void partie_nouvelle(Partie *p)
{
    ConfigGrille config;
    int i;

    partie_initialiser(p);

    printf("\n=== NOUVELLE PARTIE (Joueur vs Joueur) ===\n\n");
    grille_choisir_config(&config);
    printf("\n");

    lire_pseudo("Pseudo du joueur 1 : ", p->joueurs[0].pseudo, TAILLE_PSEUDO);
    lire_pseudo("Pseudo du joueur 2 : ", p->joueurs[1].pseudo, TAILLE_PSEUDO);

    for (i = 0; i < 2; i++) {
        p->joueurs[i].est_ia = 0;
        grille_initialiser(&p->joueurs[i].grille, &config);
        placer_flotte_humain(&p->joueurs[i]);
    }
    effacer_ecran();
}

ResultatTir effectuer_tir(Partie *p, int ligne, int colonne)
{
    int courant = p->joueur_courant;
    int adversaire = 1 - courant;
    ResultatTir resultat;
    Coup coup;

    resultat = tirer(&p->joueurs[adversaire].grille, ligne, colonne);
    p->joueurs[courant].nb_tirs++;
    if (resultat != RESULTAT_MANQUE) {
        p->joueurs[courant].nb_touches++;
    }

    coup.tour = p->tour;
    coup.joueur = courant;
    coup.ligne = ligne;
    coup.colonne = colonne;
    coup.resultat = resultat;

    p->historique = historique_ajouter_fin(p->historique, coup);
    p->tour++;
    return resultat;
}

int tour_humain(Partie *p)
{
    Joueur *courant = &p->joueurs[p->joueur_courant];
    Joueur *adversaire = &p->joueurs[1 - p->joueur_courant];
    int choix, ligne, colonne, deja_jouee;
    ResultatTir resultat;

    while (1) {
        printf("\n--- Tour de %s (tir #%d) ---\n", courant->pseudo, p->tour);
        printf("Grille adverse (%s) :\n", adversaire->pseudo);
        grille_afficher_adversaire(&adversaire->grille);

        printf("\nActions :\n");
        printf("  1. Tirer\n");
        printf("  2. Consulter l'historique des tirs\n");
        printf("  3. Voir ma grille et l'etat des flottes\n");
        printf("  4. Quitter la partie\n");
        choix = lire_entier("Votre choix : ", 1, 4);

        if (choix == 1) {
            do {
                lire_coordonnee("Votre tir (ex : B3) : ",
                                adversaire->grille.nb_lignes,
                                adversaire->grille.nb_colonnes,
                                &ligne, &colonne);
                deja_jouee = case_deja_jouee(&adversaire->grille, ligne, colonne);
                if (deja_jouee) {
                    printf("Vous avez deja tire sur cette case, choisissez-en une autre.\n");
                }
            } while (deja_jouee);

            resultat = effectuer_tir(p, ligne, colonne);
            if (resultat == RESULTAT_MANQUE) {
                printf("%c%d : Manque.\n", 'A' + ligne, colonne + 1);
            } else if (resultat == RESULTAT_TOUCHE) {
                printf("%c%d : Touche !\n", 'A' + ligne, colonne + 1);
            } else {
                printf("%c%d : Touche, coule ! (%s)\n", 'A' + ligne, colonne + 1,
                       adversaire->grille.flotte[adversaire->grille.id_navire[ligne][colonne]].nom);
            }
            return 1;
        } else if (choix == 2) {
            historique_afficher(p->historique, p->joueurs[0].pseudo, p->joueurs[1].pseudo);
        } else if (choix == 3) {
            printf("\nVotre grille (%s) :\n", courant->pseudo);
            grille_afficher_proprietaire(&courant->grille);
            printf("\n");
            afficher_etat_flotte(&courant->grille);
            printf("\n");
            afficher_flotte_adverse(&adversaire->grille);
        } else {
            if (lire_oui_non("Quitter la partie en cours (o/n) ? ")) {
                return 0;
            }
        }
    }
}

int partie_jouer(Partie *p)
{
    int courant, adversaire;

    while (!flotte_detruite(&p->joueurs[0].grille)
            && !flotte_detruite(&p->joueurs[1].grille)) {
        courant = p->joueur_courant;
        adversaire = 1 - courant;

        if (p->mode == MODE_JOUEUR_VS_JOUEUR) {
            effacer_ecran();
            printf("Tour de %s (%s ne doit pas regarder l'ecran).\n",
                   p->joueurs[courant].pseudo, p->joueurs[adversaire].pseudo);
            attendre_entree();
        }

        if (!tour_humain(p)) {
            printf("Partie interrompue.\n");
            return 0;
        }

        if (flotte_detruite(&p->joueurs[adversaire].grille)) {
            afficher_bilan_partie(p, courant);
            attendre_entree();
            return 1;
        }

        attendre_entree();
        p->joueur_courant = adversaire;
    }

    return 1;
}

void partie_liberer(Partie *p)
{
    historique_liberer(p->historique);
    p->historique = NULL;
}
