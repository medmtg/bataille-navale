#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "jeu.h"
#include "ia.h"
#include "sauvegarde.h"
#include "utils.h"

/* Compare deux chaines sans tenir compte de la casse (standard C99).
   Retourne 1 si elles sont identiques, 0 sinon. */
static int chaines_egales_sans_casse(const char *a, const char *b)
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char) a[i]) != tolower((unsigned char) b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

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

/* Demande le placement (manuel ou automatique) de la flotte d'un joueur humain.
   En mode deux joueurs (effacer = 1), efface l'ecran et attend Entree entre les placements. */
static void placer_flotte_humain(Joueur *j, int effacer)
{
    int choix;

    if (effacer) {
        effacer_ecran();
    } else {
        printf("\n");
    }
    printf("=== Placement de la flotte de %s ===\n\n", j->pseudo);
    choix = lire_entier("Placement : 1 = manuel, 2 = automatique : ", 1, 2);
    if (choix == 1) {
        placement_manuel(&j->grille);
    } else {
        placement_automatique(&j->grille);
        printf("\nFlotte placee :\n");
        grille_afficher_proprietaire(&j->grille);
    }
    if (effacer) {
        attendre_entree();
    }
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
    p->mode = MODE_JOUEUR_VS_IA;
    p->difficulte = IA_FACILE;
    p->joueur_courant = 0;
    p->tour = 1;
    p->slot_sauvegarde = 0;
    p->historique = NULL;
    file_initialiser(&p->file_ia);
}

void partie_nouvelle(Partie *p)
{
    ConfigGrille config;
    int i;

    partie_initialiser(p);

    printf("\n=== NOUVELLE PARTIE ===\n\n");
    printf("Mode de jeu :\n");
    printf("  1. Joueur vs IA\n");
    printf("  2. Joueur vs Joueur\n");
    p->mode = lire_entier("Votre choix : ", MODE_JOUEUR_VS_IA, MODE_JOUEUR_VS_JOUEUR);

    if (p->mode == MODE_JOUEUR_VS_IA) {
        printf("\nNiveau de l'IA :\n");
        printf("  1. Facile (tirs aleatoires)\n");
        printf("  2. Difficile (chasse et cible)\n");
        p->difficulte = lire_entier("Votre choix : ", IA_FACILE, IA_DIFFICILE);
    }

    printf("\n");
    grille_choisir_config(&config);
    printf("\n");

    if (p->mode == MODE_JOUEUR_VS_IA) {
        int pseudo_valide = 0;

        while (!pseudo_valide) {
            lire_pseudo("Votre pseudo : ", p->joueurs[0].pseudo, TAILLE_PSEUDO);
            if (chaines_egales_sans_casse(p->joueurs[0].pseudo, "IA_Facile")
                    || chaines_egales_sans_casse(p->joueurs[0].pseudo, "IA_Difficile")) {
                printf("Ce pseudo est reserve a l'IA, choisissez-en un autre.\n");
            } else {
                pseudo_valide = 1;
            }
        }
        p->joueurs[0].est_ia = 0;

        strcpy(p->joueurs[1].pseudo,
               (p->difficulte == IA_DIFFICILE) ? "IA_Difficile" : "IA_Facile");
        p->joueurs[1].est_ia = 1;

        grille_initialiser(&p->joueurs[0].grille, &config);
        grille_initialiser(&p->joueurs[1].grille, &config);

        placer_flotte_humain(&p->joueurs[0], 0);
        placement_automatique(&p->joueurs[1].grille);
        printf("\nL'IA (%s) a place sa flotte.\n", p->joueurs[1].pseudo);
    } else {
        int pseudo_valide = 0;

        lire_pseudo("Pseudo du joueur 1 : ", p->joueurs[0].pseudo, TAILLE_PSEUDO);
        while (!pseudo_valide) {
            lire_pseudo("Pseudo du joueur 2 : ", p->joueurs[1].pseudo, TAILLE_PSEUDO);
            if (chaines_egales_sans_casse(p->joueurs[0].pseudo, p->joueurs[1].pseudo)) {
                printf("Les deux joueurs doivent avoir des pseudos differents.\n");
            } else {
                pseudo_valide = 1;
            }
        }

        for (i = 0; i < 2; i++) {
            p->joueurs[i].est_ia = 0;
            grille_initialiser(&p->joueurs[i].grille, &config);
            placer_flotte_humain(&p->joueurs[i], 1);
        }
        effacer_ecran();
    }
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
        printf("  4. Sauvegarder et quitter\n");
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
            int emplacement;
            char chemin[TAILLE_CHEMIN];

            printf("\nEmplacements de sauvegarde :\n");
            sauvegarde_afficher_emplacements();
            emplacement = lire_entier("Choisissez un emplacement (1 a 3, 0 pour annuler) : ",
                                      0, NB_EMPLACEMENTS_SAUVEGARDE);
            if (emplacement != 0) {
                sauvegarde_chemin_emplacement(emplacement, chemin, TAILLE_CHEMIN);
                if (!sauvegarde_existe(chemin)
                        || lire_oui_non("Cet emplacement est occupe. Ecraser la sauvegarde (o/n) ? ")) {
                    if (sauvegarder_partie(p, chemin)) {
                        printf("Partie sauvegardee dans l'emplacement %d (%s).\n",
                               emplacement, chemin);
                        return 0;
                    }
                    if (lire_oui_non("Quitter quand meme sans sauvegarder (o/n) ? ")) {
                        return 0;
                    }
                }
            }
        }
    }
}

void tour_ia(Partie *p)
{
    Joueur *ia = &p->joueurs[p->joueur_courant];
    Joueur *adversaire = &p->joueurs[1 - p->joueur_courant];
    int ligne, colonne;
    int num_tir = p->tour;
    ResultatTir resultat;

    ia_choisir_tir(&adversaire->grille, &p->file_ia, p->difficulte, &ligne, &colonne);
    resultat = effectuer_tir(p, ligne, colonne);
    if (p->difficulte == IA_DIFFICILE) {
        ia_apres_tir(&adversaire->grille, &p->file_ia, ligne, colonne, resultat);
    }

    printf("\n--- Tour de %s (tir #%d) ---\n", ia->pseudo, num_tir);
    if (resultat == RESULTAT_MANQUE) {
        printf("%s tire en %c%d : Manque.\n", ia->pseudo, 'A' + ligne, colonne + 1);
    } else if (resultat == RESULTAT_TOUCHE) {
        printf("%s tire en %c%d : Touche !\n", ia->pseudo, 'A' + ligne, colonne + 1);
    } else {
        printf("%s tire en %c%d : Touche, coule ! (%s)\n", ia->pseudo,
               'A' + ligne, colonne + 1,
               adversaire->grille.flotte[adversaire->grille.id_navire[ligne][colonne]].nom);
    }
}

int partie_jouer(Partie *p)
{
    int courant, adversaire;

    while (!flotte_detruite(&p->joueurs[0].grille)
            && !flotte_detruite(&p->joueurs[1].grille)) {
        courant = p->joueur_courant;
        adversaire = 1 - courant;

        if (p->joueurs[courant].est_ia) {
            tour_ia(p);
        } else {
            if (p->mode == MODE_JOUEUR_VS_JOUEUR) {
                effacer_ecran();
                printf("Tour de %s (%s ne doit pas regarder l'ecran).\n",
                       p->joueurs[courant].pseudo, p->joueurs[adversaire].pseudo);
                attendre_entree();
            }

            if (!tour_humain(p)) {
                return 0;
            }
        }

        if (flotte_detruite(&p->joueurs[adversaire].grille)) {
            afficher_bilan_partie(p, courant);
            if (p->slot_sauvegarde >= 1
                    && p->slot_sauvegarde <= NB_EMPLACEMENTS_SAUVEGARDE) {
                char chemin[TAILLE_CHEMIN];
                sauvegarde_chemin_emplacement(p->slot_sauvegarde, chemin, TAILLE_CHEMIN);
                supprimer_sauvegarde(chemin);
            }
            attendre_entree();
            return 1;
        }

        if (p->mode == MODE_JOUEUR_VS_JOUEUR) {
            attendre_entree();
        }
        p->joueur_courant = adversaire;
    }

    return 1;
}

NoeudScore *partie_enregistrer_scores(const Partie *p, NoeudScore *classement)
{
    int gagnant = flotte_detruite(&p->joueurs[1].grille) ? 0 : 1;
    int i, victoire, precision;
    const Joueur *j;
    Score s;

    printf("\n");
    for (i = 0; i < 2; i++) {
        j = &p->joueurs[i];
        if (!j->est_ia) {
            victoire = (i == gagnant);
            precision = (j->nb_tirs > 0) ? (j->nb_touches * 100) / j->nb_tirs : 0;

            strcpy(s.pseudo, j->pseudo);
            s.nb_tours = j->nb_tirs;
            s.precision = precision;
            s.score = calculer_score(victoire, s.nb_tours, s.precision);

            printf("Score enregistre pour %s : %d points (%s, %d tir(s), precision %d %%)\n",
                   s.pseudo, s.score, victoire ? "victoire" : "defaite",
                   s.nb_tours, s.precision);

            scores_ajouter_fichier(FICHIER_SCORES, s);
            classement = abr_inserer(classement, s);
        }
    }
    return classement;
}

void partie_liberer(Partie *p)
{
    historique_liberer(p->historique);
    p->historique = NULL;
    file_vider(&p->file_ia);
}
