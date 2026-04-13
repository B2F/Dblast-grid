## Context

The native game currently ends rounds only when elimination conditions are met in the main game loop. There is no round duration limit, no timeout winner policy, and no pre-game control for match length. The menu already supports click-based selection for player count in the main game window, and the side menu already renders text for score/lives, which gives natural UI anchors for timer selection and countdown display.

## Goals / Non-Goals

**Goals:**
- Add a round timer with a default of 3 minutes.
- End rounds on timeout using highest remaining lives as the winner policy.
- Keep existing elimination-based win logic and integrate timeout as an additional end condition.
- Add a bottom text overlay selector in the main menu to choose round duration before game start.
- Make timer behavior understandable to players through clear text feedback.

**Non-Goals:**
- Redesigning the entire menu UI system.
- Adding pause, overtime, or sudden-death mechanics.
- Persisting selected timer duration across application restarts.
- Reworking the legacy OpenGL rendering architecture.

## Decisions

1. Round timer is represented as selected duration (seconds) + round start timestamp.
   - Rationale: Existing code already uses wall-clock `time()` for bombs and winner banner delays; this keeps consistency and avoids introducing a new timing framework.
   - Alternative considered: Frame-count based countdown (rejected due to FPS drift and lower accuracy under load).

2. Timeout winner policy is strictly highest remaining lives.
   - Rationale: Matches user intent and aligns with existing game-state metric already tracked for all players.
   - Alternative considered: Score-based timeout winner (rejected because score is currently round output, not in-round performance metric).

3. Timeout ties resolve as draw with no score increment.
   - Rationale: Avoids arbitrary winner selection and preserves fairness when players are equal on lives.
   - Alternative considered: Random tie-break winner (rejected as non-deterministic and potentially frustrating).

4. Time selection is available only from the main menu before active play.
   - Rationale: Keeps state transitions simple and avoids mid-round rules changes.
   - Alternative considered: Allowing in-round changes (rejected due to complexity and player confusion).

5. Menu selector uses discrete preset durations rendered as bottom overlay text.
   - Rationale: Fits current input model (simple click zones) and avoids introducing text input widgets.
   - Alternative considered: Free-form numeric input (rejected due to complexity in GLUT input flow).

6. Supported selector values are `1:00`, `2:00`, `3:00`, `4:00`, `5:00`, and `No Timer`.
   - Rationale: Gives a bounded short-match range while preserving a legacy-style untimed mode.
   - Alternative considered: Unlimited preset list (rejected to keep UI compact and click targets reliable).

7. `No Timer` disables timeout resolution and countdown pressure for the round.
   - Rationale: Keeps untimed gameplay compatible with existing elimination-only flow.
   - Alternative considered: Showing an infinite countdown (rejected as confusing and less explicit).

## Risks / Trade-offs

- [State coupling in legacy loop] Timeout checks and elimination checks could both trigger near the same frame -> Mitigation: Centralize end-of-round resolution order and ensure one transition to winner state per round.
- [Condition-precedence fragility] Existing elimination condition has mixed `||` / `&&` precedence that can hide edge cases -> Mitigation: Explicitly group boolean logic before integrating timeout condition.
- [UI readability] Bottom overlay text can conflict with existing menu artwork -> Mitigation: Keep compact labels, high-contrast text, and stable placement.
- [Clock granularity] `time()` is second-granular, causing visible 1-second step countdown -> Mitigation: Accept as intentional for retro-style HUD and low complexity.

## Migration Plan

1. Add timer state variables with default 180s and initialize them in round start/reset flow.
2. Add timeout resolution path and integrate it with existing winner-state transition.
3. Add main-menu bottom text selector and click handling for duration presets including `No Timer`.
4. Add countdown rendering during active play and timeout result messaging.
5. Validate behavior manually across 2/3/4-player starts, timeout wins, and timeout ties.

Rollback strategy: disable timeout branch and force duration to default while preserving existing elimination flow.

## Open Questions

- Whether timeout winner text should explicitly say "wins on time" vs normal winner banner.
