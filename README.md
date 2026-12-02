# Conway's Game of Life (POO)

**Group 2**

An object-oriented C++ implementation of Conway's Game of Life with a console mode and an SFML graphical window.

## Rules

- Classic (B3/S23): a living cell with 2 or 3 living neighbours stays alive; a dead cell with exactly 3 living neighbours becomes alive.
- HighLife (B36/S23): same, but a dead cell with 6 neighbours is also born.
- By default the borders are walls: a cell on the border simply has fewer neighbours (outside the board counts as dead).
- Bonus option: the board can wrap around (torus): left touches right, top touches bottom.

## Classes

| Class | Role |
|-------|------|
| `Rule` | Abstract base class: `nextState(alive, neighbors)` and `name()` |
| `ClassicRule`, `HighLifeRule` | Concrete rule sets that inherit from `Rule` |
| `CellState` | Abstract state of a cell: `isAlive()` and `symbol()` |
| `AliveState`, `DeadState` | Concrete states (one shared object each, `instance()`) |
| `ObstacleState` | Bonus: obstacle cell, alive or dead, that never changes (`ObstacleState::alive()`, `ObstacleState::dead()`) |
| `Cell` | One cell of the board; holds a pointer to its state |
| `Grid` | Stores the board as `Cell` objects, counts neighbours (with or without wrap-around), obstacles, random fill, comparison |
| `Game` | Owns a `Grid` and a `Rule`, applies the rule each generation, and keeps the maximum alive count (`maxAlive()`) |
| `Pattern` | Ready-made shapes (glider, blinker, lwss, block, toad, beacon, pulsar) placed on a `Grid` |
| `BoardFile` | Reads a board from a text file and writes a board to a text file (same format) |
| `Menu` | Asks for the rule, the starting mode, the size and the wrap option, and builds the `Game` (or builds it directly from a file with `createGameFromFile`) |
| `ConsoleView` | Prints the game in the terminal (the only class that prints the grid) |
| `Renderer` | Draws a `Grid` in an SFML window and handles the mouse and keyboard (the only class that knows SFML) |

The UML diagram is in [docs/class-diagram.md](docs/class-diagram.md).

## OOP concepts used

- **Encapsulation**: cell data is private and changed only through `setAlive`; a `Cell` hides its state pointer.
- **Inheritance**: `ClassicRule` and `HighLifeRule` inherit from `Rule`; `AliveState`, `DeadState` and `ObstacleState` inherit from `CellState`.
- **Polymorphism**: `Game` calls `rule_->nextState(...)` through a base pointer, and a `Cell` calls `state_->isAlive()` / `state_->symbol()`; the right class runs at runtime.
- **State pattern**: a `Cell` changes behaviour by pointing to another `CellState`. States have no data, so one object per state is shared by all cells and copying a `Grid` stays simple. The obstacles were added this way: a new subclass `ObstacleState`, without changing `Game` or the rules.
- **Abstract classes and virtual methods**: `Rule` and `CellState` cannot be instantiated.
- **Virtual copy**: `Rule::clone()` gives a new copy of a rule (used by the tests).
- **Composition**: `Game` owns a `Grid` and a `Rule` (`std::unique_ptr`).
- **Operator overloading**: `Grid::operator==`.
- **Static factory methods**: `Pattern::glider()` and similar.
- **Separation of logic and display**: `Grid`, `Game` and `Rule` do not know the console or SFML. Only `ConsoleView` prints, and only `Renderer` uses SFML.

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

The tests cover the grid (with and without wrap-around), the rules, reading and writing board files (and every file error), the patterns, the maximum alive count and the obstacles. `runAndCompare(initial, expected, iterations, rule)` runs the real `Game` and compares the result with the expected grid.

## Project structure

```
include/   CellState.h, Cell.h, Grid.h, Game.h, Rule.h, Pattern.h, BoardFile.h, Menu.h, ConsoleView.h, Renderer.h
src/       matching .cpp files, main.cpp (console), main_gui.cpp (window)
tests/     tests.cpp
boards/    example board files
docs/      class-diagram.md, sequence-diagram.md, activity-diagram.md
Makefile   build commands
```