## 1. Round Timer State

- [ ] 1.1 Add round-duration and round-start state variables in native game loop with 180-second default.
- [ ] 1.2 Initialize/reset timer state when a new round starts and ensure it does not decrement outside active play.
- [ ] 1.3 Add helper logic to compute remaining seconds and format display text as `MM:SS`.

## 2. Timeout Resolution Logic

- [ ] 2.1 Integrate timeout end condition into round-state transitions in parallel with elimination checks.
- [ ] 2.2 Implement winner selection by strictly highest remaining lives at timeout.
- [ ] 2.3 Implement tie-at-timeout behavior as draw with no score increment.
- [ ] 2.4 Add distinct timeout end-of-round message flow while preserving existing winner-banner timing.

## 3. Main Menu Time Selector Overlay

- [ ] 3.1 Add bottom text overlay rendering in main menu for `1:00` to `5:00` presets plus `No Timer`.
- [ ] 3.2 Add click-hit detection for overlay options and update selected duration immediately.
- [ ] 3.3 Keep selected duration for subsequent rounds in the same application session.

## 4. HUD and Validation

- [ ] 4.1 Render in-game countdown during active play and confirm visibility with lives/score UI.
- [ ] 4.2 Validate behavior for 2, 3, and 4-player rounds across elimination win, timeout win, and timeout draw.
- [ ] 4.3 Verify state transition robustness when elimination and timeout conditions occur near the same frame.
- [ ] 4.4 Validate `No Timer` mode does not trigger timeout end and still ends on elimination.
