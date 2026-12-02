# Conway's Game of Life (POO)

**Group 2**

An object-oriented C++ implementation of Conway's Game of Life, played in the terminal.

## Rules

- A living cell with 2 or 3 living neighbours stays alive, otherwise it dies.
- A dead cell with exactly 3 living neighbours becomes alive.
- The board wraps around: the left edge touches the right edge, and the top touches the bottom.

## Classes

| Class | Role |
|-------|------|
| `Grid` | Stores the board, counts neighbours, handles wrap-around, compares two boards, prints in color, fills randomly |
| `Game` | Owns a `Grid`, applies the rules, counts generations |
| `Pattern` | Reusable shapes (glider, blinker, lwss, block) placed on a `Grid` |
| `Menu` | Asks the player to choose random mode or patterns, then sets up the `Game` |

## OOP concepts used

- **Encapsulation**: cell data is private and only changed through `setAlive`.
- **Separation of header and source**: `include/` has declarations, `src/` has definitions.
- **const correctness**: read-only methods are marked `const`.
- **Operator overloading**: `Grid::operator==` compares two boards.
- **Static factory methods**: `Pattern::glider()` and similar create ready-made shapes.

## Project structure

```
include/   Grid.h, Game.h, Pattern.h, Menu.h
src/       Grid.cpp, Game.cpp, Pattern.cpp, Menu.cpp, main.cpp
docs/
.vscode/   tasks.json (Ctrl+Shift+B builds and runs)
```

## Build and run

Needs g++ with C++17 and `make` (on Windows with MSYS2 the command is `mingw32-make`).
The graphical version also needs SFML 3 (`sudo apt-get install libsfml-dev` on Linux).

| Command | What it does |
|---------|--------------|
| `make` | builds the console game `game.exe` |
| `make run` | builds and starts the console game |
| `make gui` | builds the graphical game `game_gui.exe` (SFML) |
| `make test` | builds and runs the unit tests `tests.exe` (no SFML needed) |
| `make clean` | removes the executables |

Choose a rule, then 1 for a random board, 2 for the patterns or 3 to load a board from a file.
The console program stops when the board is empty, stops changing, or reaches the generation limit.

## Tests

```
make test
```

## Status

Working: grid, rules, patterns, random board, menu, colors, animation, stop conditions.