# Activity diagram

From starting the program to the end of the simulation.

```mermaid
flowchart TD
    A([Start]) --> B{Which program?}
    B -->|game.exe| C[Console version]
    B -->|game_gui.exe| D[Window version]
    C --> E{File path in argv?}
    D --> E
    E -->|yes| F["Menu::createGameFromFile(path, --torus)<br/>BoardFile::read"]
    F --> G{File correct?}
    G -->|no| H["Print 'Error: ...'"] --> Z1([Exit with code 1])
    G -->|yes| K[Game with the Classic rule<br/>BoardFile::apply]
    E -->|no| L[Menu: choose the rule]
    L --> M[Menu: choose the mode]
    M -->|3: file| N[Ask for the file path<br/>BoardFile::read]
    N --> O{File correct?}
    O -->|no| P["Print 'Error: ...'"] --> N
    O -->|yes| Q[Wrap around? y/n<br/>BoardFile::apply]
    M -->|1 or 2| R[Choose the size<br/>Wrap around? y/n]
    R --> S[Random board or patterns]
    K --> T[Choose speed and maximum generations]
    Q --> T
    S --> T
    T --> U{Console or window?}

    U -->|console| V{File loaded?}
    V -->|yes| W[Create name_out/<br/>write iteration_0.txt]
    V -->|no| X
    W --> X{generation < max?}
    X -->|no| FIN
    X -->|yes| Y[Print the grid and counters<br/>wait delay]
    Y --> Y2["game.step()<br/>write iteration_N.txt if a file was loaded"]
    Y2 --> Y3{No living cell?}
    Y3 -->|yes| FIN
    Y3 -->|no| Y4{Same grid as before?}
    Y4 -->|yes| FIN
    Y4 -->|no| X
    FIN[Print maximum alive cells] --> Z2([End])

    U -->|window| GA{Window open?}
    GA -->|no| Z3([End])
    GA -->|yes| GB[Handle mouse and keyboard]
    GB --> GC{Not paused, limit not reached,<br/>delay passed?}
    GC -->|yes| GD["game.step()"] --> GE
    GC -->|no| GE[Update title and draw the grid]
    GE --> GA
```

**Explanation.** Both programs build the `Game` in the same way: from a file given on the command line, or with the menu. Then they ask for the speed and the generation limit. The console version stops in three cases: the generation limit is reached, no cell is alive, or the grid did not change (`operator==`). When a board file was loaded, it also writes each generation to `name_out/iteration_N.txt`. The window version keeps running until the window is closed. When the limit is reached it stops computing generations, but the player can still edit the grid.
