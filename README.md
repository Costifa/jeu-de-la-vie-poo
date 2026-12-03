# Conway's Game of Life (POO)

**Group 2**

An object-oriented C++ implementation of Conway's Game of Life with a console mode and an SFML graphical window.

## Rules

- Classic (B3/S23): a living cell with 2 or 3 living neighbours stays alive; a dead cell with exactly 3 living neighbours becomes alive.
- HighLife (B36/S23): same, but a dead cell with 6 neighbours is also born.
- By default the borders are walls: a cell on the border simply has fewer neighbours (outside the board counts as dead).
- Bonus option: the board can wrap around (torus): left touches right, top touches bottom.

## Architecture (three layers)

The code is split in three layers, one folder each in `include/` and `src/`.
A layer only uses the layer below it: **presentation -> metier (business) -> donnees (data)**.
The includes show it: `#include "metier/Grid.h"`. No file in `metier/` includes `presentation/`,
and no file in `donnees/` includes `metier/`.

| Layer | Class | Role |
|-------|-------|------|
| presentation | `CommandLine` | Reads `argv`: the board file and `--torus` (unknown option -> exception) |
| presentation | `Menu` | Asks the questions and checks the answers, fills `GameSettings`, asks `GameFactory` to build the game |
| presentation | `ConsoleView` | Prints the game in the terminal (the only class that prints the grid) |
| presentation | `Renderer` | Draws the grid in an SFML window, mouse and keyboard (the only class that knows SFML) |
| presentation | `main.cpp`, `main_gui.cpp` | Only connect the layers: build the game, call `Simulation::step()`, display |
| metier | `Rule`, `ClassicRule`, `HighLifeRule` | Abstract rule and the two rule sets (Strategy) |
| metier | `CellState`, `AliveState`, `DeadState`, `ObstacleState` | State of a cell (State pattern, one shared object per state) |
| metier | `Cell` | One cell of the board; points to its state |
| metier | `Grid` | The cells, neighbours (with or without wrap-around), obstacles, comparison |
| metier | `Game` | Owns a `Grid` and a `Rule`, computes one generation (`step()`), keeps `maxAlive()` |
| metier | `Simulation` | Runs a `Game` until it is empty, stable or at the generation limit; saves each generation when a file was loaded |
| metier | `GameSettings`, `GameFactory` | The player's choices, and the factory that builds a ready-to-play `Game` (random, patterns or file) |
| metier | `BoardConverter` | `Grid` <-> `BoardData` |
| metier | `Pattern` | Ready-made shapes (glider, blinker, lwss, block, toad, beacon, pulsar) |
| donnees | `BoardFile`, `BoardData` | Reads / writes a board text file (numbers only, no `Grid`) |
| donnees | `IterationFiles` | The `<name>_out/` folder and the `iteration_N.txt` files |

The UML diagrams (class, sequence, activity) are in [docs/](docs/).

## OOP concepts used

- **Encapsulation**: cell data is private and changed only through `setAlive`; a `Cell` hides its state pointer.
- **Inheritance**: `ClassicRule` and `HighLifeRule` inherit from `Rule`; `AliveState`, `DeadState` and `ObstacleState` inherit from `CellState`.
- **Polymorphism**: `Game` calls `rule_->nextState(...)` through a base pointer, and a `Cell` calls `state_->isAlive()` / `state_->symbol()`; the right class runs at runtime.
- **State pattern**: a `Cell` changes behaviour by pointing to another `CellState`. States have no data, so one object per state is shared by all cells and copying a `Grid` stays simple. The obstacles were added this way: a new subclass `ObstacleState`, without changing `Game` or the rules.
- **Abstract classes and virtual methods**: `Rule` and `CellState` cannot be instantiated.
- **Virtual copy**: `Rule::clone()` gives a new copy of a rule (used by the tests).
- **Composition**: `Game` owns a `Grid` and a `Rule` (`std::unique_ptr`); `Simulation` owns a `Game` and, when a file was loaded, an `IterationFiles`.
- **Operator overloading**: `Grid::operator==`.
- **Static factory methods**: `Pattern::glider()` and similar, `GameFactory::create(settings)`.
- **Three layers**: `Grid`, `Game`, `Rule` and `Simulation` do not know the console, SFML or the text files. Only `ConsoleView` prints, only `Renderer` uses SFML, and only `BoardFile` / `IterationFiles` touch the files.
- **Exceptions**: wrong file (`std::runtime_error`), wrong argument or size (`std::invalid_argument`), input closed (`InputClosed`), all caught in `main`.

## Input file format

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

The first line is `rows cols`. Then there are `rows` lines with `cols` values separated by spaces: `1` is a living cell and `0` a dead cell. Empty lines are ignored. Examples are in `boards/`.

Bonus: `2` is a dead obstacle and `3` an alive obstacle. Obstacles never change (see `boards/test_obstacles.txt`).

`BoardFile::read` stops with a clear error (`std::runtime_error`) when:

- the file cannot be opened,
- the first line is not two numbers, or the size is wrong (rows 1-100, columns 1-200),
- there are fewer lines than `rows` (missing lines) or more,
- a line does not have exactly `cols` values,
- a value is not `0`, `1`, `2` or `3`.

## Build and run

Needs g++ with C++17 and `make` (on Windows with MSYS2 the command is `mingw32-make`).
The graphical version also needs SFML 3 (on Windows: `pacman -S mingw-w64-ucrt-x86_64-sfml` in the MSYS2 UCRT64 terminal; on Linux: SFML 3 from your distribution if it has version 3, otherwise built from source; `libsfml-dev` on Ubuntu 24.04 is SFML 2.6 and does not work).

| Command | What it does |
|---------|--------------|
| `make` | builds the console game `game.exe` |
| `make run` | builds and starts the console game |
| `make gui` | builds the graphical game `game_gui.exe` (SFML) |
| `make test` | builds and runs the unit tests `tests.exe` (no SFML needed) |
| `make clean` | removes the executables |

### Start with a board file (command line)

```
game.exe boards/glider.txt            (Windows: .\game.exe boards\glider.txt)
game.exe boards/glider.txt --torus    (same, with the edges connected)
make run ARGS="boards/glider.txt"
```

With a file, the program uses the Classic rule and skips the rule, mode and size questions. It still asks for the speed and the maximum number of generations. If the file cannot be read, it prints the error and exits with code 1.
`game_gui.exe` accepts the same arguments.

### Output files (console version)

When a board file is loaded (on the command line or with mode 3), the console version also writes every iteration in a folder named after the file: `boards/glider.txt` gives `glider_out/iteration_0.txt` (initial board), `iteration_1.txt`, `iteration_2.txt`, ... in the same format as the input file. Old `iteration_*.txt` files in that folder are removed at the start. The folder is created in the current directory.

### Start without arguments (menu)

At start, choose a rule, then 1 for a random board, 2 for the patterns or 3 to load a board from a file.
Then answer `y` or `n` to "Wrap around the edges?".
For modes 1 and 2 the program asks for the board size (5-50 rows, 5-80 columns); in mode 3 the size comes from the file.
Then the program asks for the delay between generations (speed) and the maximum number of generations.
The console header and the window title show the current generation, the alive count and the maximum alive count (`Max alive`).
The console program stops when the board is empty, stops changing, or reaches the generation limit.
The window stops computing when the board stops changing (`[STABLE]` in the title) or at the limit; if the player changes the board, it starts again.

## Window controls

In the SFML window (`.\game_gui.exe` after `make gui`):

| Key | What it does |
|-----|--------------|
| Click | toggles a cell (alive or dead) |
| Right click | turns a cell into an obstacle, or back into a normal cell (keeps alive / dead) |
| 1 to 5 | places a pattern under the mouse: 1 glider, 2 blinker, 3 block, 4 LWSS, 5 pulsar |
| Space | pause or resume |
| R | fills the board randomly |
| C | clears the board |
| Up / Down | changes the speed |

Run the console version with `make run`. The window version needs two steps: `make gui` builds it, then `.\game_gui.exe` starts it.

## Tests

```
make test
```

The 44 tests cover the grid (with and without wrap-around), the rules, reading and writing board files (and every file error), the patterns, the maximum alive count, the obstacles, the stop conditions of `Simulation`, the iteration files, `GameFactory` and `CommandLine`. `runAndCompare(initial, expected, iterations, rule)` runs the real `Game` and compares the result with the expected grid.

## Project structure

```
include/presentation/   CommandLine.h, Menu.h, ConsoleView.h, Renderer.h
include/metier/         CellState.h, Cell.h, Grid.h, Rule.h, Game.h, Pattern.h,
                        GameSettings.h, GameFactory.h, BoardConverter.h, Simulation.h
include/donnees/        BoardFile.h, IterationFiles.h
src/<same folders>/     matching .cpp files, src/presentation/main.cpp (console) and main_gui.cpp (window)
tests/                  tests.cpp
boards/                 example board files
docs/                   UML diagrams (PNG) with their explanation
Makefile                build commands
```
