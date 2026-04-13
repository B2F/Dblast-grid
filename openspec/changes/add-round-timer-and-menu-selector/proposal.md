## Why

Rounds currently end only by player elimination, which can make matches run too long and feel uneven. Adding a configurable round timer creates a predictable pace and lets players choose the match duration before starting.

## What Changes

- Add a timed round system with a default duration of 3 minutes.
- End the round when the countdown reaches zero and decide the winner by highest remaining lives.
- Treat ties on remaining lives at timeout as a draw (no score awarded).
- Show the remaining round time during active play.
- Extend the main menu with a bottom text overlay for selecting round duration before match start.
- Provide duration presets from 1:00 to 5:00, plus a "No Timer" option.
- Use the selected duration for all rounds in the current session until changed by the player.

## Capabilities

### New Capabilities
- `round-timer`: Adds timed rounds, timeout resolution, and in-game countdown visibility.
- `main-menu-time-selector`: Adds pre-game time selection through a bottom overlay text selector in the main menu.

### Modified Capabilities
- None.

## Impact

- Affects native game flow and state handling in `apps/native/src/main.cpp`.
- Affects HUD/menu rendering and menu interaction behavior in `apps/native/src/menu.cpp` and related display callbacks.
- Introduces additional game-state variables for selected duration and round start time.
