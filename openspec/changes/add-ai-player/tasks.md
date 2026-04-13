## 1. AI Slot and Input Wiring

- [ ] 1.1 Add match-level configuration for one optional AI-controlled player slot with human-only default behavior.
- [ ] 1.2 Add helper mapping for per-player key-bit offsets so AI and keyboard input use the same index contract.
- [ ] 1.3 Integrate an AI decision call in the sync loop before action execution for active players.

## 2. Read-Only AI Snapshot Interface

- [ ] 2.1 Add read-only player position accessors needed for tile-level AI reasoning.
- [ ] 2.2 Add read-only helper APIs for tile facts used by AI (walkability blockers, bomb presence, active fire, alive-player presence).
- [ ] 2.3 Encapsulate snapshot assembly in a dedicated function/module so AI cannot mutate gameplay state directly.

## 3. V1 Bot Decision Policy

- [ ] 3.1 Implement deterministic decision priority: escape danger, else pressure movement, else safe idle/wander fallback.
- [ ] 3.2 Implement movement candidate filtering that rejects intentional moves into currently active fire.
- [ ] 3.3 Implement bomb intent gating that requires at least one retreat path before placing a bomb.

## 4. Validation and Regression Coverage

- [ ] 4.1 Verify AI-controlled slot behavior in 2-player, 3-player, and 4-player matches.
- [ ] 4.2 Verify non-AI keyboard controls and action behavior remain unchanged when AI is enabled.
- [ ] 4.3 Add or update focused tests/checks for key-bit mapping, snapshot read-only behavior, and safety invariants.
