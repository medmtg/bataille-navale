# Bataille Navale Stratégique (Langage C)

Projet de Programmation C (Semestre 1, ENSI) implémentant un jeu complet de Bataille Navale en console, en C99 standard.

## 1. Fonctionnalités

### Modules obligatoires
- **Gestion de grille et de flotte** : trois formats prédéfinis — **Rapide** (6x6, 4 navires), **Moyen** (8x8, 5 navires) et **Classique** (10x10, 5 navires : Porte-avions 5, Croiseur 4, Contre-torpilleur 3, Sous-marin 3, Torpilleur 2) — ainsi qu'un format **Personnalisé** (grilles carrées ou rectangulaires de 5x5 à 12x12, jusqu'à 8 navires de taille 2 à 5, avec plafonnement automatique à 40 % d'occupation pour garantir des configurations toujours jouables).
- **Placement des navires** : placement manuel (avec vérification des limites et des chevauchements) ou automatique (avec mécanisme de reprise à zéro en cas de blocage).
- **Gestion des tirs** : coordonnées saisies au format `B3` (lettre de ligne suivie du numéro de colonne), contrôle strict de toutes les saisies via `fgets` et vidage du tampon, blocage des tirs en double, détection des états *Manqué*, *Touché* et *Coulé*.
- **Modes de jeu** : **Joueur vs IA** et **Joueur vs Joueur** (avec masquage de l'écran entre les tours).
- **Suivi en temps réel** : consultation à tout moment de sa grille, de l'état détaillé de sa flotte, de l'état des navires adverses coulés et de l'historique complet des tirs.
- **Sauvegarde et reprise multi-emplacements** : gestion de 3 emplacements indépendants (`data/sauvegarde_1.dat` à `data/sauvegarde_3.dat`) avec aperçu de chaque emplacement, confirmation avant écrasement et suppression automatique uniquement de l'emplacement repris lorsqu'une partie se termine normalement.

### Modules complémentaires
- **IA tactique à deux niveaux** :
  - *Facile* : sélection uniforme aléatoire parmi les cases non encore jouées.
  - *Difficile* : stratégie **Chasse / Cible** pilotée par une file FIFO, sans jamais accéder aux positions cachées des navires adverses.
- **Classement persistant par ABR** : calcul d'un score en fin de partie, enregistrement dans `data/scores.txt`, affichage du classement décroissant et consultation du meilleur score.

## 2. Architecture du projet

```text
bataille-navale/
├── include/
│   ├── constantes.h     # Bornes, chemins de fichiers, modes et énumérations
│   ├── utils.h          # Saisies sécurisées (fgets, validation, vidage tampon)
│   ├── grille.h         # Navire, ConfigGrille, Grille : placement, tirs, affichage
│   ├── historique.h     # Liste chaînée (HistoriqueCoup)
│   ├── file_cibles.h    # File FIFO (FileCibles)
│   ├── ia.h             # IA Facile et Difficile
│   ├── jeu.h            # Joueur, Partie : boucle de jeu et tours
│   ├── sauvegarde.h     # Persistance binaire (3 emplacements data/sauvegarde_1..3.dat)
│   └── scores.h         # Arbre Binaire de Recherche (NoeudScore) et scores.txt
├── src/
│   ├── main.c           # Menu principal et cycle de vie du classement
│   ├── utils.c
│   ├── grille.c
│   ├── historique.c
│   ├── file_cibles.c
│   ├── ia.c
│   ├── jeu.c
│   ├── sauvegarde.c
│   └── scores.c
├── data/
│   ├── sauvegarde_1.dat # Exemple de partie en cours (emplacement 1 : Solo vs IA Difficile, 6x6)
│   └── scores.txt       # Exemple de scores pré-remplis pour tester le classement
├── Makefile
└── README.md
```

Toutes les bibliothèques utilisées appartiennent strictement au standard C99 : `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>` et `<time.h>`.

## 3. Structures de données avancées

1. **Liste chaînée (`HistoriqueCoup` dans `include/historique.h`)**
   - **Rôle** : enregistrer dynamiquement chaque tir de la partie (numéro de tour, joueur, ligne, colonne, résultat) sans allouer un tableau de taille fixe inutilement grand.
   - **Opérations** : ajout en fin de liste pour conserver l'ordre chronologique ($O(n)$ avec $n \le 288$), parcours d'affichage, calcul de taille et libération complète.
   - **Séparation données / chaînage** : les données d'un tir sont isolées dans `Coup` (sans pointeur), tandis que le maillon `HistoriqueCoup` porte le pointeur `suivant`.

2. **File FIFO (`FileCibles` dans `include/file_cibles.h`)**
   - **Rôle** : piloter le mode *Cible* de l'IA Difficile. Lorsqu'un tir touche un navire, les cases voisines orthogonales valides et non jouées (Nord, Sud, Ouest, Est) sont ajoutées en fin de file (`file_enfiler`) puis traitées dans l'ordre d'arrivée (`file_defiler`). Dès que le navire est coulé, la file est vidée (`file_vider`) pour revenir en mode *Chasse*.
   - **Implémentation** : liste chaînée munie de deux pointeurs (`tete` et `queue`) garantissant un enfilage et un défilage en $O(1)$.

3. **Arbre Binaire de Recherche — ABR (`NoeudScore` dans `include/scores.h`)**
   - **Rôle** : maintenir en mémoire les scores chargés depuis `data/scores.txt` (clés strictement inférieures dans `fils_gauche`, supérieures ou égales dans `fils_droit`).
   - **Opérations** : insertion récursive (`abr_inserer`), recherche du meilleur score en descendant à l'extrême droite (`abr_maximum`), affichage du classement décroissant par parcours infixe inversé (`fils_droit` $\rightarrow$ racine $\rightarrow$ `fils_gauche`) et libération mémoire par parcours postfixe (`abr_liberer`).

## 4. Persistance et formule de score

### Règle de sérialisation (aucun pointeur sur disque)
Les structures contenant des pointeurs (`Partie`, `HistoriqueCoup`, `CelluleFile`, `FileCibles`, `NoeudScore`) ne sont **jamais** écrites directement sur disque. Seules les structures purement composées de valeurs (`Navire`, `Grille`, `Joueur`, `Coup`, `Score`) sont sérialisées ; les structures dynamiques sont intégralement reconstruites avec `malloc` lors du chargement.

### Format binaire : 3 emplacements (`data/sauvegarde_1.dat` à `data/sauvegarde_3.dat`)
Le jeu gère 3 emplacements de sauvegarde indépendants. Lors d'une sauvegarde ou d'une reprise, un résumé de chaque emplacement est affiché (`Vide`, `Corrompue` ou `pseudo1 vs pseudo2 - LxC - tir #N`), avec demande de confirmation avant d'écraser un emplacement déjà occupé. Lorsqu'une partie se termine normalement, **seul l'emplacement depuis lequel elle a été reprise** est supprimé ; terminer une nouvelle partie ne supprime aucune sauvegarde existante.

Chaque fichier d'emplacement est écrit dans cet ordre précis :
1. Signature magique `"BNAV"` (`char[4]`) et numéro de version (`int`, valeur `1`).
2. Métadonnées scalaires : `mode`, `difficulte`, `joueur_courant`, `tour`.
3. Tableau `joueurs[2]` (`Joueur` et sa `Grille` à tableaux bornés, sans aucun pointeur).
4. Nombre de coups `nb_coups` (`int`), suivi de `nb_coups` structures `Coup` obtenues par parcours de la liste chaînée.
5. Nombre de cibles `nb_cibles` (`int`), suivi de `nb_cibles` paires d'entiers `(ligne, colonne)` obtenues par parcours de la file FIFO.

Au chargement, la signature, la version, tous les retours de `fread` ainsi que toutes les bornes (dimensions de grille, indices, taille d'historique et de file) sont contrôlés. En cas de fichier absent ou corrompu, les allocations partielles sont libérées proprement et le programme retourne au menu sans planter.

### Format texte : `data/scores.txt`
Une partie terminée par ligne, quatre champs séparés par des espaces :

```text
pseudo score nb_tours precision
```

Les pseudos sont limités aux lettres, chiffres et `_`, ce qui garantit un découpage fiable par `fscanf`. En mode *Joueur vs IA*, seul le joueur humain est enregistré ; en mode *Joueur vs Joueur*, les deux joueurs humains sont enregistrés. Un fichier `data/scores.txt` absent est considéré comme un classement vide sans erreur.

### Formule de score

$$\text{score} = \max\Big(0,\; (\text{victoire} ? 1000 : 200) + 10 \times \text{précision} - 5 \times \text{nb\_tours}\Big)$$

où `précision` est le pourcentage entier de tirs réussis (`nb_touches * 100 / nb_tirs`) et `nb_tours` le nombre de tirs effectués par le joueur.

### Données d'exemple incluses
Le dossier `data/` contient déjà :
- `data/scores.txt` : 6 scores réalistes non triés pour tester immédiatement les options *Classement* et *Meilleur score*.
- `data/sauvegarde_1.dat` : une partie en cours (*Mohamed* contre *IA_Difficile* sur grille Rapide 6x6, 8 tirs dans l'historique et 4 cibles actives dans la file FIFO) placée dans l'emplacement 1 (les emplacements 2 et 3 étant vides) pour tester immédiatement l'option *Reprendre une partie sauvegardée*.

## 5. Compilation et exécution

L'exécutable doit être lancé **depuis la racine du projet** afin que les chemins relatifs `data/sauvegarde_1..3.dat` et `data/scores.txt` soient trouvés.

### Sous Windows (MinGW / MSYS2)
```powershell
mingw32-make
.\bataille_navale.exe
```
Pour nettoyer les fichiers objets et l'exécutable :
```powershell
mingw32-make clean
```

### Sous Linux / macOS
```bash
make
./bataille_navale
```

### Compilation directe avec `gcc` (sans Make)
```bash
gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o bataille_navale
```

## 6. Choix techniques et limites connues
- **Affichage console sans accents** : les messages de l'interface console sont volontairement écrits sans caractères accentués afin d'éviter les problèmes d'encodage UTF-8 dans l'invite de commandes Windows par défaut.
- **Portabilité du fichier binaire** : les fichiers `data/sauvegarde_1.dat` à `data/sauvegarde_3.dat` sérialisent directement la structure `Joueur` via `fwrite` ; une sauvegarde est donc prévue pour être relue par le même compilateur et la même architecture (endianness et alignement identiques).
