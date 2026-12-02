# Sequence diagrams

## 1. One generation: `Game::step()`

```mermaid
sequenceDiagram
    participant M as main
    participant G as Game
    participant GR as grid_ : Grid
    participant N as next : Grid
    participant C as Cell
    participant S as CellState
    participant R as rule_ : Rule

    M->>G: step()
    G->>G: updateMaxAlive()
    G->>N: next = grid_ (copy: size, wrap, obstacles)
    loop for each cell (r, c)
        G->>GR: countNeighbors(r, c)
        loop for the 8 neighbours
            GR->>GR: isAlive(r + dr, c + dc)
            Note over GR: outside the board: dead (no wrap)<br/>or moved inside with modulo (wrap)
            GR->>C: isAlive()
            C->>S: isAlive()
            S-->>C: true (AliveState) / false (DeadState)
            C-->>GR: alive?
        end
        GR-->>G: n
        G->>GR: isAlive(r, c)
        GR-->>G: alive
        G->>R: nextState(alive, n)
        Note over R: virtual call:<br/>ClassicRule or HighLifeRule
        R-->>G: new state
        G->>N: setAlive(r, c, new state)
        N->>C: setAlive(bool)
        Note over C: obstacle: nothing changes<br/>else state_ points to<br/>AliveState or DeadState
    end
    G->>G: grid_ = next, generation_++
    G->>G: updateMaxAlive()
    G-->>M: return
```

**Explanation.** `step()` never changes the grid it is reading. Every new state goes into a copy of the grid, `next`, which then replaces `grid_`. Because `next` is a copy, it keeps the size, the wrap option and the obstacles, and `Cell::setAlive` does nothing on an obstacle. To count neighbours, `Grid` asks each neighbour `Cell`, and the `Cell` asks its `CellState`. The new state comes from `rule_->nextState()`. That call is virtual, so the Classic or the HighLife rule runs depending on the object the `Game` received.

## 2. Start with a board file: `game_gui.exe boards/glider.txt --torus`

```mermaid
sequenceDiagram
    actor P as Player
    participant M as main_gui
    participant ME as Menu
    participant BF as BoardFile
    participant G as Game
    participant GR as Grid
    participant RD as Renderer

    P->>M: game_gui.exe boards/glider.txt --torus
    M->>M: read argv (file path, --torus)
    M->>ME: createGameFromFile(path, true)
    ME->>BF: read(path)
    alt file missing or wrong format
        BF-->>ME: throw runtime_error
        ME-->>M: exception
        M-->>P: "Error: ..." and exit code 1
    else file correct
        BF-->>ME: BoardData {rows, cols, cells}
        ME->>G: Game(rows, cols, ClassicRule)
        G->>GR: Grid(rows, cols)
        ME->>GR: setWrap(true)
        ME->>BF: apply(data, game.grid())
        BF->>GR: setAlive(r, c, value == 1)<br/>or setObstacle(r, c, value == 3)
        ME-->>M: Game
        M->>ME: chooseDelayMs()
        M->>ME: chooseMaxGenerations()
        M->>RD: Renderer(rows, cols, cellSize, delayMs)
        loop while the window is open
            M->>RD: pollEvents(grid)
            RD-->>M: grid changed by the player? (then stable = false)
            opt not paused, not stable, limit not reached, delay passed
                M->>G: step()
                M->>M: stable = (new grid == grid before)
            end
            M->>RD: setTitle(...)
            M->>RD: draw(grid)
        end
    end
```

**Explanation.** With a file on the command line, the menu questions about the rule, the mode and the size are skipped. `Menu::createGameFromFile` reads the file through `BoardFile`, builds a `Game` with the Classic rule and applies the cells. If the file is wrong, `BoardFile::read` throws a `std::runtime_error`, `main_gui` prints the message and returns 1. Otherwise the window loop starts. When a step does not change the grid, the simulation stops (`[STABLE]` in the title) until the player changes the grid. The console version (`game.exe`) follows the same steps, but it prints the grid in the terminal with `ConsoleView` and writes `glider_out/iteration_N.txt` after each generation.
