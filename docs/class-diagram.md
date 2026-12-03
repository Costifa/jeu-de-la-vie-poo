# Class diagrams

They match the headers in `include/`. UML notation: `+` public, `-` private, underlined = static,
italic = abstract, `«struct»`, `«enumeration»`, `«utility»` (only static methods) are stereotypes.
Types are written after the name (`name : type`). An attribute drawn as an association is not repeated in the class.

## 1. Business layer (`metier`)

![Class diagram - business layer](uml/class-diagram-metier.png)

## 2. Presentation and data layers

![Class diagram - presentation and data layers](uml/class-diagram-presentation-donnees.png)

**Explanation.**
- Generalisation: `ClassicRule` inherits from the abstract `Rule` (another rule could be added the same way); `AliveState`, `DeadState`
  and `ObstacleState` inherit from the abstract `CellState`; `InputClosed` inherits from `std::runtime_error`.
- Composition (filled diamond): `Simulation` owns one `Game` and 0..1 `IterationFiles`; `Game` owns one `Grid`
  and one `Rule` (`unique_ptr`); a `Grid` is made of `rows x cols` `Cell` objects.
- Association: each `Cell` points to one shared `CellState` (not a composition: states are shared and not deleted with the cell).
- Dependencies (dashed): `GameFactory` creates the `Game` and uses `Pattern`, `BoardConverter` and `BoardFile`;
  `Simulation` uses `BoardConverter` to convert the grid to `BoardData` before writing iterations;
  `Menu` and `SettingsScreen` use `GameFactory`; `ConsoleView` shows a `Simulation`; `Renderer` draws and edits a `Grid`.
- Composition: `SettingsScreen` owns one `GuiSettings` (`s_`), which holds one `GameSettings` (`game`) plus the speed and the generation limit.

The architecture overview is in [uml/architecture.png](uml/architecture.png).
