# Class diagram

This diagram matches the headers in `include/`. `$` marks a static method and `*` an abstract (pure virtual) method.

```mermaid
classDiagram
    direction TB

    class CellState {
        <<abstract>>
        +isAlive()* bool
        +symbol()* char
        +isObstacle() bool
    }
    class AliveState {
        +isAlive() bool
        +symbol() char
        +instance()$ AliveState
    }
    class DeadState {
        +isAlive() bool
        +symbol() char
        +instance()$ DeadState
    }
    class ObstacleState {
        -bool alive_
        -ObstacleState(bool alive)
        +isAlive() bool
        +symbol() char
        +isObstacle() bool
        +alive()$ ObstacleState
        +dead()$ ObstacleState
    }
    CellState <|-- AliveState
    CellState <|-- DeadState
    CellState <|-- ObstacleState

    class Cell {
        -CellState state_
        +Cell()
        +isAlive() bool
        +setAlive(bool alive)
        +symbol() char
        +isObstacle() bool
        +setObstacle(bool alive)
        +removeObstacle()
        +state() CellState
        +setState(CellState state)
        +operator==(Cell other) bool
    }
    Cell --> CellState : state_ (shared)

    class Grid {
        -int rows_
        -int cols_
        -bool wrap_
        -vector~vector~Cell~~ cells_
        +Grid(int rows, int cols, bool wrap)
        +rows() int
        +cols() int
        +wraps() bool
        +setWrap(bool wrap)
        +isAlive(int r, int c) bool
        +setAlive(int r, int c, bool alive)
        +countNeighbors(int r, int c) int
        +isObstacle(int r, int c) bool
        +setObstacle(int r, int c, bool alive)
        +removeObstacle(int r, int c)
        +cell(int r, int c) Cell
        +aliveCount() int
        +randomize(double density)
        +clear()
        +operator==(Grid other) bool
        -toInside(int r, int c) bool
    }
    Grid *-- "rows x cols" Cell : cells_

    class Rule {
        <<abstract>>
        +nextState(bool alive, int neighbors)* bool
        +name()* string
        +clone()* unique_ptr~Rule~
    }
    class ClassicRule {
        +nextState(bool alive, int neighbors) bool
        +name() string
        +clone() unique_ptr~Rule~
    }
    class HighLifeRule {
        +nextState(bool alive, int neighbors) bool
        +name() string
        +clone() unique_ptr~Rule~
    }
    Rule <|-- ClassicRule
    Rule <|-- HighLifeRule

    class Game {
        -Grid grid_
        -int generation_
        -int maxAlive_
        -unique_ptr~Rule~ rule_
        +Game(int rows, int cols, unique_ptr~Rule~ rule)
        +grid() Grid
        +rule() Rule
        +step()
        +generation() int
        +maxAlive() int
        -updateMaxAlive()
    }
    Game *-- "1" Grid : grid_
    Game *-- "1" Rule : rule_

    class Pattern {
        -vector~string~ rows_
        +Pattern(vector~string~ rows)
        +placeOn(Grid grid, int top, int left)
        +glider()$ Pattern
        +blinker()$ Pattern
        +lwss()$ Pattern
        +block()$ Pattern
        +toad()$ Pattern
        +beacon()$ Pattern
        +pulsar()$ Pattern
    }
    Pattern ..> Grid : places cells on

    class BoardData {
        <<struct>>
        +int rows
        +int cols
        +vector~vector~int~~ cells
    }
    class BoardFile {
        +read(string path)$ BoardData
        +apply(BoardData data, Grid grid)$
        +write(Grid grid, string path)$
    }
    BoardFile ..> BoardData : returns
    BoardFile ..> Grid : fills / writes

    class Menu {
        +chooseRule()$ unique_ptr~Rule~
        +chooseMode()$ int
        +chooseSize(int rows, int cols)$
        +chooseDelayMs()$ int
        +chooseMaxGenerations()$ int
        +chooseWrap()$ bool
        +setup(Game game, int mode)$
        +createGame()$ Game
        +createGame(string filePath)$ Game
        +createGameFromFile(string path, bool wrap)$ Game
        -askNumber(string question, int min, int max)$ int
    }
    Menu ..> Game : creates
    Menu ..> Rule : creates
    Menu ..> Pattern : uses
    Menu ..> BoardFile : uses

    class Renderer {
        -int cellSize_
        -int delayMs_
        -bool paused_
        -sf::RenderWindow window_
        +Renderer(int rows, int cols, int cellSize, int delayMs)
        +isOpen() bool
        +pollEvents(Grid grid) bool
        +draw(Grid grid)
        +setTitle(string title)
        +isPaused() bool
        +delayMs() int
        +controlsHelp()$ string
        -handleClick(Grid grid, Button button, int x, int y) bool
        -handleKey(Grid grid, Key key) bool
        -placePattern(Grid grid, int number) bool
    }
    Renderer ..> Grid : draws / edits
    Renderer ..> Pattern : keys 1-5

    class ConsoleView {
        +printHeader(Game game)$
        +printGrid(Grid grid)$
    }
    ConsoleView ..> Game : prints
    ConsoleView ..> Grid : prints
```

**Explanation.** The game logic is `Game`, `Grid`, `Cell` and `Rule`. A `Game` owns one `Grid` and one `Rule`. The rule is held by a `unique_ptr`, so it is deleted with the game. A `Grid` is made of `Cell` objects. Each `Cell` points to a shared `CellState` (`AliveState`, `DeadState`, or one of the two `ObstacleState` objects for the obstacles, which never change). `Rule` and `CellState` are abstract classes, and their subclasses are chosen at runtime (polymorphism). `BoardFile` is the data layer: it reads and writes the board files. `Menu`, `ConsoleView` and `Renderer` are the presentation layer. `ConsoleView` is the only class that prints the grid in the terminal, and `Renderer` is the only class that uses SFML.
