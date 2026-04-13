## Why

The game currently requires one human keyboard input source per active player, which limits match variety and makes solo testing of multiplayer dynamics difficult. Adding a first AI-controlled player now enables immediate single-player matches while preserving the existing game loop and minimizing engine risk.

## What Changes

- Add support for assigning one active player slot to AI control while keeping existing human keyboard controls unchanged for other slots.
- Introduce a bot decision loop that runs each sync tick and writes virtual directional/bomb intents for the AI slot.
- Define safety-first bot behavior for v1: avoid active fire, prioritize escape when threatened, and only place bombs when a retreat route exists.
- Expose a minimal read-only world snapshot for AI decisions (tile-level position and hazard/occupancy facts) without exposing mutable engine internals.

## Capabilities

### New Capabilities
- `ai-player-control`: Configure one player as AI and drive that player through per-tick virtual input decisions integrated with the existing action pipeline.

### Modified Capabilities
- None.

## Impact

- Affected code: `apps/native/src/main.cpp` input/sync flow, `apps/native/src/bomberman.h` and related read APIs, and supporting gameplay decision module(s).
- Runtime behavior: introduces AI-generated input for one player slot; no change to existing human key bindings for non-AI players.
- Risk profile: low-to-medium, focused on input orchestration and read-only observability boundaries.
