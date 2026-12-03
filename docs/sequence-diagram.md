# Sequence diagrams

## 1. One generation in the console loop (`Simulation::step()`)

![Sequence 1](uml/sequence-1-generation.png)

`Simulation` keeps a copy of the grid (`before`) and calls `Game::step()`. For each cell, `Game` asks `grid_` for the
number of living neighbours (each `Cell` asks its `CellState`, a virtual call), then asks `rule_->nextState()` (virtual call)
and writes the result in a copy `next`, which replaces `grid_` at the end. When the board has 2500 cells or more,
`Game::step()` splits row ranges between worker threads; each reads the current grid and writes only its own rows in
`next`. The threads are joined before `grid_` is replaced. Smaller boards are computed on the calling thread. In the
console version (`files_` exists), the generation is saved with `IterationFiles`. `updateState(before)` sets the state:
`Extinct`, `Stable`, `LimitReached` or `Running`.

## 2. Start with a board file: `game.exe boards/glider.txt --torus`

![Sequence 2](uml/sequence-2-start-with-file.png)

`CommandLine::parse` reads the arguments, `GameFactory::create` reads the file with `BoardFile::read` (data layer) and builds
the grid with `BoardConverter::toGrid`. A wrong file throws a `std::runtime_error` that goes up to `main` (message, exit code 1).
Otherwise `main` asks the speed and the limit, then creates the `Simulation`, which creates `glider_out/` and writes `iteration_0.txt`.

## 3. Player click in the SFML window

![Sequence 3](uml/sequence-3-gui-click.png)

`Renderer::pollEvents` turns the click into a cell position and calls `Grid::setAlive`. When the grid changed,
`main_gui` calls `Simulation::gridChanged()`, so a stable or empty grid can evolve again.
