# Conway's Game of Life (POO)

**Group 2**

An object-oriented C++ implementation of Conway's Game of Life with a console mode and an SFML graphical window.

## Rules

- Classic (B3/S23): a living cell with 2 or 3 living neighbours stays alive; a dead cell with exactly 3 living neighbours becomes alive.
- HighLife (B36/S23): same, but a dead cell with 6 neighbours is also born.
- The board wraps around: left touches right, top touches bottom.

## Classes

| Class | Role |
|-------|------|
| `Rule` | Abstract base class: `nextState(alive, neighbors)` and `name()` |
| `ClassicRule`, `HighLifeRule` | Concrete rule sets that inherit from `Rule` |
| `Grid` | Stores the board, counts neighbours, wrap-around, random fill, colored printing, comparison |
| `Game` | Owns a `Grid` and a `Rule`, applies the rule each generation, and keeps the maximum alive count (`maxAlive()`) |
| `Pattern` | Ready-made shapes (glider, blinker, lwss, block, toad, beacon, pulsar) placed on a `Grid` |
| `BoardFile` | Reads a board from a text file |
| `Menu` | Asks for the rule and the starting mode, and builds the `Game` |
| `Renderer` | Draws a `Grid` in an SFML window (the only class that knows SFML) |

The UML diagram is in [docs/class-diagram.md](docs/class-diagram.md).

## OOP concepts used

- **Encapsulation**: cell data is private and changed only through `setAlive`.
- **Inheritance**: `ClassicRule` and `HighLifeRule` inherit from `Rule`.
- **Polymorphism**: `Game` calls `rule_->nextState(...)` through a base pointer; the right rule runs at runtime.
- **Abstract class and virtual methods**: `Rule` cannot be instantiated.
- **Composition**: `Game` owns a `Grid` and a `Rule` (`std::unique_ptr`).
- **Operator overloading**: `Grid::operator==`.
- **Static factory methods**: `Pattern::glider()` and similar.
- **Separation of logic and display**: `Grid`, `Game` and `Rule` do not know the console or SFML.

## Input file format

```
10 10
..........
...#......
....#.....
..###.....
..........
..........
..........
..........
..........
..........
```

The first line is rows and columns. Then `#` is a living cell and `.` a dead cell. Examples are in `boards/`.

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

At start, choose a rule, then 1 for a random board, 2 for the patterns or 3 to load a board from a file.
For modes 1 and 2 the program asks for the board size (5-50 rows, 5-80 columns); in mode 3 the size comes from the file.
Then the program asks for the delay between generations (speed) and the maximum number of generations.
The console header and the window title show the current generation, the alive count and the maximum alive count (`Max alive`).
The console program stops when the board is empty, stops changing, or reaches the generation limit.

## Window controls

In the SFML window (`.\game_gui.exe` after `make gui`):

| Key | What it does |
|-----|--------------|
| Click | toggles a cell (alive or dead) |
| Space | pause or resume |
| R | fills the board randomly |
| C | clears the board |
| Up / Down | changes the speed |

Run the console version with `make run`. The window version needs two steps: `make gui` builds it, then `.\game_gui.exe` starts it.

## Tests

```
make test
```

The tests cover the grid, the rules, board files, the patterns and the maximum alive count.

## Project structure

```
include/   Grid.h, Game.h, Rule.h, Pattern.h, BoardFile.h, Menu.h, Renderer.h
src/       matching .cpp files, main.cpp (console), main_gui.cpp (window)
tests/     tests.cpp
boards/    example board files
docs/      class-diagram.md
Makefile   build commands
```