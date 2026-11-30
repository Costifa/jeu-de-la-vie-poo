# Conway's Game of Life (POO)

An object-oriented C++ implementation of Conway's Game of Life, played in the terminal.

## Rules

- A living cell with 2 or 3 living neighbours stays alive, otherwise it dies.
- A dead cell with exactly 3 living neighbours becomes alive.
- The board wraps around: the left edge touches the right edge, and the top touches the bottom.

## Classes

| Class | Role |
|-------|------|
| `Grid` | Stores the board, counts neighbours, handles wrap-around, compares two boards |
| `Game` | Owns a `Grid`, applies the rules, counts generations |
| `Pattern` | Reusable shapes (glider, blinker, lwss, block) placed on a `Grid` |

## OOP concepts used

- **Encapsulation**: cell data is private and only changed through `setAlive`.
- **Separation of header and source**: `include/` has declarations, `src/` has definitions.
- **const correctness**: read-only methods are marked `const`.
- **Operator overloading**: `Grid::operator==` compares two boards.
- **Static factory methods**: `Pattern::glider()` and similar create ready-made shapes.

## Project structure

```
include/   Grid.h, Game.h, Pattern.h
src/       Grid.cpp, Game.cpp, Pattern.cpp, main.cpp
docs/
```

## Build and run

Needs g++ with C++17.

```
g++ -std=c++17 -Iinclude src/main.cpp src/Grid.cpp src/Game.cpp src/Pattern.cpp -o game.exe
.\game.exe
```

The program stops when the board is empty, stops changing, or reaches 500 generations.

## Status

Working: grid, rules, patterns, animation, stop conditions.