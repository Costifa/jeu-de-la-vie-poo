# Rapport technique - Jeu de la vie de Conway (Groupe 2)

## 1. Objectif

Programme C++17 orienté objet qui simule le jeu de la vie de Conway (règle B3/S23) avec deux interfaces :

- **Console** (`game.exe`) : questions dans le terminal, grille affichée avec des 0 et des 1, chaque génération
  enregistrée dans un fichier ;
- **GUI** (`game_gui.exe`, **SFML 3**) : écran des paramètres, puis grille dans une fenêtre, modifiable à la souris et au clavier.

## 2. Architecture en trois couches

![Architecture](uml/architecture.png)

| Couche | Dossier | Classes | Rôle |
|--------|---------|---------|------|
| Présentation | `presentation/` | `CommandLine`, `Menu`, `ConsoleView`, `SettingsScreen`, `Renderer`, `main.cpp`, `main_gui.cpp` | Dialogue avec le joueur (terminal, fenêtres SFML) |
| Métier | `metier/` | `GameSettings`, `GameFactory`, `Simulation`, `Game`, `Grid`, `Cell`, `CellState` (+ 3 états), `Rule`, `ClassicRule`, `Pattern`, `BoardConverter` | Règles du jeu, conditions d'arrêt ; ne connaît ni la console, ni SFML, ni les fichiers texte |
| Données | `donnees/` | `BoardFile`, `BoardData`, `IterationFiles` | Lecture et écriture des fichiers texte (nombres seulement, pas de `Grid`) |

Une couche n'utilise que la couche juste en dessous : présentation → métier → données.
Le nom du dossier de sortie vient de `GameFactory::outputFolder` (métier), pas de la présentation.

## 3. Concepts objet

- **Encapsulation** : attributs privés, modification par des méthodes (`Grid::setAlive`, `Cell::setObstacle`).
- **Héritage et classes abstraites** : `Rule` → `ClassicRule` ; `CellState` → `AliveState`, `DeadState`, `ObstacleState`.
- **Polymorphisme** : `rule_->nextState(...)` et `state_->isAlive()` sont des appels virtuels.
- **Patron Stratégie** (`Rule`) et **patron État** (`CellState`, un objet partagé par état).
- **Composition** : `Simulation` ◆ `Game` ◆ `Grid` ◆ `Cell` ; `Game` ◆ `Rule` (`std::unique_ptr`).
- **Fabrique** : `GameFactory::create(settings)` construit un `Game` prêt à jouer.
- **Exceptions** : fichier faux (`std::runtime_error`), argument ou taille faux (`std::invalid_argument`), entrée fermée (`InputClosed`).
- **Parallélisme (bonus)** : `Game::step()` répartit les lignes entre plusieurs `std::thread` sur les grilles d'au moins 2500 cellules.

## 4. Diagrammes UML

| Diagramme | Fichier | Explications |
|-----------|---------|--------------|
| Classes, couche métier | [class-diagram-metier.png](uml/class-diagram-metier.png) | [class-diagram.md](class-diagram.md) |
| Classes, présentation et données | [class-diagram-presentation-donnees.png](uml/class-diagram-presentation-donnees.png) | [class-diagram.md](class-diagram.md) |
| Séquence 1 : une génération (multithread) | [sequence-1-generation.png](uml/sequence-1-generation.png) | [sequence-diagram.md](sequence-diagram.md) |
| Séquence 2 : démarrage avec un fichier | [sequence-2-start-with-file.png](uml/sequence-2-start-with-file.png) | [sequence-diagram.md](sequence-diagram.md) |
| Séquence 3 : clic dans la fenêtre | [sequence-3-gui-click.png](uml/sequence-3-gui-click.png) | [sequence-diagram.md](sequence-diagram.md) |
| Activité : version console | [activity-console.png](uml/activity-console.png) | [activity-diagram.md](activity-diagram.md) |
| Activité : version GUI | [activity-gui.png](uml/activity-gui.png) | [activity-diagram.md](activity-diagram.md) |

### Vérification UML / code (v8)

Chaque diagramme a été comparé aux en-têtes de `include/` et aux fichiers `src/`. Corrections faites :

| Diagramme | Problème trouvé | Correction |
|-----------|-----------------|------------|
| Activité console | Le choix du dossier de sortie était dans la couche présentation | Action `GameFactory::outputFolder` dans la couche métier |
| Activité console | « Bords reliés ? » semblait posé dans tous les cas après la création du `Game` | Décision : seulement en mode 3 du menu (`chooseWrap` puis `setWrap`) |
| Activité console | Pas de cas « entrée fermée » ni « dossier impossible à créer » ; « option inconnue » trop restrictif | Notes `InputClosed` (code 0) et `runtime_error` (code 1), garde « argument invalide » |
| Activité GUI | N'existait pas | Nouveau diagramme `activity-gui.png` |
| Séquence 1 | Le calcul multithread de `Game::step()` n'était pas montré ; l'appel `grid_.isAlive(r, c)` manquait | `threadCount`, fragment `alt`, création des `std::thread`, fragment `par`, `join()`, cadre `sd computeRows` |
| Séquence 1 | Écriture des itérations résumée en un seul message | `BoardConverter::toData`, `IterationFiles::write` → `BoardFile::write` |
| Séquence 3 | La note ne disait pas que `LimitReached` reste | Note complétée |
| Classes métier | Dépendances manquantes | `Simulation` → `BoardConverter` (`toData`), `GameFactory` → `IterationFiles` (`folderFor`) |
| Classes présentation | `GuiSettings::maxGenerations = 500` | `= 30` (nouvelle valeur par défaut) |

Sans changement après vérification : diagramme d'architecture et séquence 2 (appels, retours et exception conformes au code).

## 5. Nombre maximal de générations

| | Console | GUI |
|---|---------|-----|
| Où | `Menu::chooseMaxGenerations()` | `GuiSettings::maxGenerations` (`SettingsScreen.h`), ligne « Max generations » |
| Valeur par défaut | aucune (question obligatoire) | **30** |
| Bornes | 10 à 5000 (`askNumber`) | 10 à 5000 (`numberRow`, `std::clamp`), pas de ±10 et ±100 |
| Transmission | `Simulation(game, maxGenerations, dossier)` dans `main.cpp` | `Simulation(game, settings.maxGenerations)` dans `main_gui.cpp` |

`Simulation::updateState` passe à `LimitReached` quand `generation ≥ maxGenerations` (après les tests Extinct et Stable).
Le nombre de générations n'a rien à voir avec la vitesse : `delayMs` vaut 300, 100 ou 30 ms (bouton « Fast 30 ms »).
Vérifié en lançant `game_gui.exe` (SFML 3.0.2) sans rien changer : le titre affiche `Gen 30 … [LIMIT REACHED]`.

## 6. Conditions d'arrêt

| État | Condition (`Simulation::updateState`) | Console | GUI |
|------|----------------------------------------|---------|-----|
| `Extinct` | plus aucune cellule vivante | fin du programme | titre `[EMPTY]`, la fenêtre reste ouverte |
| `Stable` | grille identique à la génération précédente | fin du programme | titre `[STABLE]` |
| `LimitReached` | `generation ≥ maxGenerations` | fin du programme | titre `[LIMIT REACHED]` |

En GUI, `gridChanged()` remet `Stable` et `Extinct` à `Running` quand le joueur modifie la grille ; `LimitReached` reste définitif.
Remarque : `Stable` ne détecte qu'une grille fixe ; un oscillateur (clignotant, crapaud…) continue jusqu'à la limite.

## 7. Tests

`make test` compile et lance 45 tests unitaires (sans SFML) : grille avec et sans wrap, règle, fichiers (lecture, écriture,
toutes les erreurs), motifs, maximum de vivantes, obstacles, conditions d'arrêt de `Simulation`, fichiers d'itération,
`GameFactory`, `CommandLine` et calcul parallèle (grille 60 × 80 avec 10 planeurs, comparée au résultat attendu).

Non couverts par les tests unitaires : `Menu`, `ConsoleView`, `SettingsScreen` et `Renderer` (clavier, souris, affichage).
Ils se vérifient en lançant les programmes (voir le README).
