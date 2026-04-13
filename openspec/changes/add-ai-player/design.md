## Context

The native game loop currently centralizes input in a shared key map and executes per-player actions in the sync loop. This architecture is a strong fit for a first AI integration because the engine already accepts directional and bomb intents through the same action path used by humans. The primary gap is observability: bot logic needs stable world facts without coupling to private Bomberman and bomb lifecycle internals.

## Goals / Non-Goals

**Goals:**
- Add one AI-controlled player slot with minimal engine disruption.
- Reuse the existing per-tick action pipeline and movement/bomb methods.
- Define deterministic, safety-first bot behavior for v1.
- Introduce a minimal read-only AI snapshot boundary that can survive refactors.

**Non-Goals:**
- Replacing the full input architecture with a new command system in this change.
- Adding multiple simultaneous bots or advanced team tactics.
- Building high-difficulty strategy or long-horizon planning.
- Reworking map, collision, bomb timing, or rendering subsystems.

## Decisions

### Decision: Use virtual-key production as the control integration path
The AI will write the same five per-player intent bits consumed by the existing action function each sync tick.

- Rationale: lowest-risk integration, no immediate behavioral divergence between human and AI control paths.
- Alternative considered: replace key map with a new command abstraction now. Rejected for v1 because it increases scope and migration risk.

### Decision: Add a read-only world snapshot contract for AI reasoning
AI logic will consume stable tile-level facts (self tile, occupancy, fire, bomb presence, alive players), exposed via read-only helpers.

- Rationale: enables useful decisions without exposing mutable internals.
- Alternative considered: expose Bomberman private state and bomb arrays directly. Rejected because it tightly couples bot logic to implementation details.

### Decision: Run AI decision before per-player action execution each sync
The decision step executes once per frame, then action processing proceeds for all active players.

- Rationale: keeps ordering deterministic and aligned with existing update cadence.
- Alternative considered: independent AI timer. Rejected for v1 due to timing drift complexity.

### Decision: Ship a safety-first policy before tactical optimization
Behavior priority is: escape immediate fire risk, otherwise opportunistic movement, and bomb only with a retreat path.

- Rationale: predictable survivability and fewer frustrating self-eliminations.
- Alternative considered: aggressive bombing by default. Rejected because it causes unstable and low-quality play without robust prediction.

## Risks / Trade-offs

- [Indexing fragility in shared key map] -> Encapsulate AI bit writes through helper mapping functions and cover mapping with focused tests.
- [Limited bomb-fuse observability may reduce future danger prediction quality] -> Keep v1 safety centered on active fire and guaranteed retreat checks; extend snapshot in follow-up if needed.
- [Deterministic priority rules may look repetitive] -> Add controlled tie-break randomness and future difficulty knobs.
- [Order dependence inside sync loop can affect edge cases] -> Document and preserve decision-before-action ordering for AI behavior tests.

## Migration Plan

1. Introduce AI slot configuration with default behavior preserving current human-only matches.
2. Add read-only snapshot helpers and AI decision module without changing rendering or map formats.
3. Wire per-tick AI virtual-key production before action execution.
4. Validate behavior in 2/3/4-player modes and confirm non-AI controls remain unchanged.

Rollback strategy: disable AI slot assignment and skip AI key production, restoring all-human input behavior.

## Open Questions

- Should v1 expose AI slot selection in UI immediately, or use a temporary fixed/default slot configuration?
- Should "danger soon" include predictive bomb timing in v1, or remain current-fire plus retreat-only safety?
- How much randomness should be introduced at v1 to avoid visibly repetitive movement?
