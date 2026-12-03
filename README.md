# Anti-Virus — Jeu de réflexion & Solveur BFS en C / SDL3

> Projet en **C** inspiré du jeu de casse-tête à déplacements diagonaux **Anti-Virus** sur une grille 7×7, doté d'un **solveur optimal par parcours en largeur (BFS)** avec table de hachage dynamique, d'un **générateur procédural de grilles résolubles** et d'une interface graphique complète sous **SDL3**.

![Cadre](https://img.shields.io/badge/Cadre-Projet%20Académique%20ESIEA-1E3A5F?style=flat-square)
![Langage](https://img.shields.io/badge/Langage-C%20%2F%20CMake-00599C?style=flat-square)
![Graphisme](https://img.shields.io/badge/Graphisme-SDL3%20%7C%20SDL3__image%20%7C%20SDL3__ttf-2E7D32?style=flat-square)
![Licence](https://img.shields.io/badge/Licence-MIT-informational?style=flat-square)

---

## Contexte & Cadre du projet

| Information | Détail |
| :--- | :--- |
| **Type de projet** | Projet académique d'algorithmique avancée et programmation C |
| **Établissement** | **ESIEA** — École d'Ingénieur·e·s d'un numérique utile (Campus de Laval) |
| **Objectif** | Concevoir un jeu de réflexion en C inspiré du casse-tête *Anti-Virus*, intégrant un moteur graphique SDL3, une table de hachage personnalisée, un solveur BFS optimal et la génération de niveaux |
| **Base moteur** | Moteur 2D `engine/` fourni dans le cadre pédagogique ESIEA (Arnaud Bannier & Nicolas Bodin, licence MIT) |

---

## Équipe & Collaborateurs

| Rôle | Nom | Affiliation | Profil |
| :--- | :--- | :--- | :--- |
| **Co-développeur** | Augustin Levrard | ESIEA (Laval) | [@levrard-augustin](https://github.com/levrard-augustin) |
| **Co-développeur** | Imanole Labarrere | ESIEA (Laval) | — |

---

## Fonctionnalités principales

### 1. Moteur de jeu (`application/src/game/core/game_core.c`)
- **Grille 7×7** à déplacements diagonaux (`dx ∈ {-1, +1}`, `dy ∈ {-1, +1}`).
- **Gestion de 10 types de pièces** (`PION`, `VDIAG`, `VVERT`, `PAPG`, `PAPD`, `VERT`, `VERT2`, `DIAG2`, `BLOC`, `SORTIE`) avec rotations à 90°, 180° et 270° autour d'un pivot.
- **Détection de collisions et condition de victoire** : le joueur doit amener le pion principal sur la case de sortie `(0, 0)`.

### 2. Quatre modes de difficulté
- **Starter** : grille d'initiation conçue à la main.
- **Junior** : grille intermédiaire conçue à la main avec pièces complexes (`PAPG`, `PAPD`, `VVERT`).
- **Expert** : grille **générée procéduralement** à partir d'un état résolu puis mélangée par déplacements valides successifs (`generate_solved_board` + `shuffle_board`), garantissant l'existence d'une solution.
- **Master** : mode minimaliste où seul le pion principal est présent pour résoudre le casse-tête.

### 3. Solveur optimal BFS & Table de hachage (`application/src/game/core/hash.c`)
- **Table de hachage sur mesure (`GameHashmap`)** : adressage ouvert avec sondage linéaire, fonction de hachage 64 bits (`hashage2`) et redimensionnement dynamique (`game_hashmap_resize`).
- **Parcours en largeur (`solver`)** : explore l'espace d'états du plateau via une file `BFSQueue` et mémorise le chaînage des états parents (`prevStateid`) pour reconstruire le **chemin optimal le plus court**.
- **Recalcul dynamique & Visualiseur de solution** : si le joueur s'écarte du chemin optimal, le solveur recalcule automatiquement la solution depuis la position courante et permet de parcourir la résolution étape par étape depuis l'interface.

### 4. Interface graphique SDL3 (`application/src/game/ui/`)
- Menu principal, sélecteur de niveaux, page de paramètres, écran de victoire et HUD en jeu (réinitialisation du plateau, affichage de la solution pas à pas, compteur d'étapes).

---

## Architecture du projet

```mermaid
flowchart TD
    Main["main.c<br/>Initialisation SDL3 & Boucle principale"] --> Scene["scene.c<br/>Orchestration de la scène"]
    Scene --> UI["game/ui/*<br/>Pages Title / Level / InGame / Settings / Finish"]
    Scene --> Graphics["game_graphics.c<br/>Rendu grille 7x7 & interactions souris"]
    Graphics --> Core["game/core/game_core.c<br/>Pièces, rotations, collisions, génération"]
    Graphics --> Solver["game/core/hash.c<br/>GameHashmap + Solveur BFS + Shuffle"]
    Scene --> Engine["engine/<br/>Moteur 2D SDL3 (Renderer, Assets, UI, Camera)"]
```

### Arborescence

```text
antivirus-sdl3-game/
├── README.md                        # Présentation du projet
├── LICENSE.md                       # Licence MIT
├── CMakeLists.txt                   # Configuration CMake globale
├── application/                     # Code du jeu Anti-Virus (développé par l'équipe)
│   └── src/
│       ├── main.c                   # Point d'entrée et boucle principale
│       ├── common/                  # Assets et styles UI
│       └── game/
│           ├── core/
│           │   ├── game_core.c/.h   # Modèle du plateau, pièces, rotations, collisions
│           │   └── hash.c/.h        # Table de hachage, solveur BFS, génération de grilles
│           ├── game_graphics.c/.h   # Rendu du plateau et gestion des coups
│           ├── input.c/.h           # Entrées clavier / souris / manette
│           ├── scene.c/.h           # Gestion de la scène principale
│           └── ui/                  # Pages d'interface (Titre, Niveaux, En jeu, Fin, Paramètres)
├── engine/                          # Bibliothèque statique du moteur 2D SDL3
├── assets/ & assets_dev/            # Sprites, atlas et polices
├── docs/                            # Guide d'utilisation du système UI (ui_guide_fr.md)
└── third_party/                     # Dépendances embarquées (SDL3, SDL3_image, SDL3_ttf, cJSON)
```

---

## Compilation & Lancement

### Prérequis
- **Windows (recommandé)** : Visual Studio (MSVC) avec support CMake (les bibliothèques SDL3, SDL3_image, SDL3_ttf et cJSON sont incluses dans `third_party/`).
- **Linux / macOS** : compilateur C (GCC ou Clang), CMake ≥ 3.10 et paquets de développement `SDL3`, `SDL3_image`, `SDL3_ttf`.

### Avec Visual Studio (Windows)
1. Cloner le dépôt.
2. Ouvrir le dossier racine directement dans Visual Studio (détection automatique de `CMakeLists.txt`).
3. Sélectionner la cible `application` puis compiler et lancer.

### En ligne de commande (CMake)
```bash
cmake -B build
cmake --build build --config Release
```

---

## Bibliothèques tierces

- [SDL3](https://github.com/libsdl-org/SDL) · [SDL3_image](https://github.com/libsdl-org/SDL_image) · [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf) · [cJSON](https://github.com/DaveGamble/cJSON)

---

## Contact

- **Augustin Levrard** — Étudiant ingénieur (ESIEA Laval)
- **GitHub :** [@levrard-augustin](https://github.com/levrard-augustin) · **LinkedIn :** [Augustin Levrard](https://www.linkedin.com/in/augustin-levrard-074aa6308) · **Email :** [levrard.augustin1@gmail.com](mailto:levrard.augustin1@gmail.com)
