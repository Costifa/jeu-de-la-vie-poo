# Class diagram

```mermaid
classDiagram
    class Rule {
        <<abstract>>
        +nextState(bool alive, int neighbors) bool
        +name() string
    }
    class ClassicRule
    class HighLifeRule
    Rule <|-- ClassicRule
    Rule <|-- HighLifeRule

    class Grid {
        -int rows_
        -int cols_
        -vector cells_
        +rows() int
        +cols() int
        +isAlive(r, c) bool
        +setAlive(r, c, alive)
        +countNeighbors(r, c) int
        +aliveCount() int
        +randomize(density)
        +clear()
        +print()
        +operator==(other) bool
    }
    class Game {
        -Grid grid_
        -int generation_
        -int maxAlive_
        -unique_ptr~Rule~ rule_
        +grid() Grid
        +rule() Rule
        +step()
        +generation() int
        +maxAlive() int
        -updateMaxAlive()
    }
    class Pattern {
        -vector~string~ rows_
        +placeOn(grid, top, left)
        +glider()$ Pattern
        +blinker()$ Pattern
        +lwss()$ Pattern
        +block()$ Pattern
        +toad()$ Pattern
        +beacon()$ Pattern
        +pulsar()$ Pattern
    }
    class BoardData {
        <<struct>>
        +int rows
        +int cols
        +vector~string~ lines
    }
    class BoardFile {
        +read(path)$ BoardData
        +apply(data, grid)$
    }
    class Menu {
        +chooseRule()$ unique_ptr~Rule~
        +chooseMode()$ int
        +chooseSize(rows, cols)$
        +chooseDelayMs()$ int
        +chooseMaxGenerations()$ int
        -askNumber(question, min, max)$ int
        +setup(game, mode)$
        +createGame()$ Game
    }
    class Renderer {
        -int cellSize_
        -int delayMs_
        -bool paused_
        -RenderWindow window_
        +isOpen() bool
        +pollEvents(grid)
        +draw(grid)
        +setTitle(title)
        +isPaused() bool
        +delayMs() int
        +controlsHelp()$ string
        -handleClick(grid, x, y)
        -handleKey(grid, key)
    }

    Game *-- Grid : owns
    Game *-- Rule : owns (unique_ptr)
    Pattern ..> Grid : places cells on
    BoardFile ..> Grid : fills
    BoardFile ..> BoardData : returns
    Menu ..> Game : creates
    Menu ..> Rule : creates
    Menu ..> BoardFile : uses
    Menu ..> Pattern : uses
    Renderer ..> Grid : draws
```