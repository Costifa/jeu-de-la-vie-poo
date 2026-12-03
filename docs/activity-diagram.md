# Activity diagram (console version)

![Activity diagram](uml/activity-console.png)

The swimlanes are the player and the three layers. UML notation: initial node (black disc), actions (rounded rectangles),
decision / merge nodes (diamonds) with guards in brackets, final nodes (circled disc).

The program reads the arguments, then builds the game from the file (Classic rule) or with the menu. A wrong file stops the
program with exit code 1 when it was given on the command line, and asks the path again in menu mode 3. Then the loop shows
the grid, waits, and calls `Simulation::step()`, which saves `iteration_N.txt` in the output folder (`glider_out/`, `random_out/` or `patterns_out/`). The loop stops when
`Simulation` is no longer `Running`: no living cell (`Extinct`), same grid as before (`Stable`) or generation limit (`LimitReached`).
`ConsoleView::printEnd` then prints why it stopped and the maximum number of living cells.
