# Conway's Game of Life (POO)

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
| `Game` | Owns a `Grid` and a `Rule`, applies the rule each generation |
| `Pattern` | Ready-made shapes (glider, blinker, lwss, block) placed on a `Grid` |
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

Needs g++ with C++17.

Console version:

```
g++ -std=c++17 -Iinclude src/main.cpp src/Grid.cpp src/Game.cpp src/Pattern.cpp src/Menu.cpp src/Rule.cpp src/BoardFile.cpp -o game.exe
.\game.exe
```

Window version (needs SFML 3, installed in MSYS2 UCRT64 with `pacman -S mingw-w64-ucrt-x86_64-sfml`):

```
g++ -std=c++17 -Iinclude src/main_gui.cpp src/Grid.cpp src/Game.cpp src/Pattern.cpp src/Menu.cpp src/Rule.cpp src/BoardFile.cpp src/Renderer.cpp -o game_gui.exe -lsfml-graphics -lsfml-window -lsfml-system
.\game_gui.exe
```

At start, choose the rule, then the mode: random board, patterns, or load a board from a file.

## Tests

Run from the project folder:

```
g++ -std=c++17 -Iinclude tests/tests.cpp src/Grid.cpp src/Game.cpp src/Pattern.cpp src/Rule.cpp src/BoardFile.cpp -o tests.exe
.\tests.exe
```

## Project structure

```
include/   Grid.h, Game.h, Rule.h, Pattern.h, BoardFile.h, Menu.h, Renderer.h
src/       matching .cpp files, main.cpp (console), main_gui.cpp (window)
tests/     tests.cpp
boards/    example board files
docs/      class-diagram.md
```