## ADDED Requirements

### Requirement: Configurable AI player slot
The system SHALL support assigning exactly one active player slot as AI-controlled while preserving existing human keyboard controls for all non-AI slots.

#### Scenario: Human-only default remains available
- **WHEN** no AI slot is configured for a match
- **THEN** all active player slots are controlled only by human keyboard input

#### Scenario: Configured slot is AI-controlled
- **WHEN** a match starts with an AI slot configured for an active player index
- **THEN** that slot is controlled by AI-generated virtual input intents instead of direct keyboard events

### Requirement: AI decisions feed existing action pipeline
The system SHALL apply AI control through the same action-processing path used for human players.

#### Scenario: AI intents are produced each sync tick
- **WHEN** the game sync loop runs during active gameplay
- **THEN** the AI controller produces at most one directional intent and one bomb intent for the configured AI slot before player actions are executed

#### Scenario: Non-AI players remain unaffected
- **WHEN** AI control is enabled for one slot
- **THEN** input handling and action behavior for non-AI player slots remain unchanged

### Requirement: Read-only world snapshot for AI decisions
The system SHALL provide AI logic with a read-only, tile-oriented snapshot sufficient for movement and safety decisions.

#### Scenario: Snapshot includes required safety facts
- **WHEN** AI logic evaluates a decision tick
- **THEN** it can read the AI player's tile position, tile hazard state (including active fire), tile occupancy blockers, and alive-player presence information

#### Scenario: Snapshot cannot mutate game state
- **WHEN** AI logic consumes world snapshot data
- **THEN** it cannot directly modify map, bomb, bonus, or player state through that snapshot interface

### Requirement: Safety-first movement behavior
The AI controller SHALL prioritize immediate survival over tactical goals.

#### Scenario: Escape takes priority in danger
- **WHEN** the AI player's current tile is hazardous
- **THEN** the AI selects an escape movement intent toward a reachable safe tile and does not prioritize chasing or bombing

#### Scenario: AI avoids intentional entry into active fire
- **WHEN** evaluating candidate movement intents
- **THEN** the AI does not intentionally choose a move that enters a tile currently marked as active fire

### Requirement: Bomb placement requires retreat viability
The AI controller SHALL place a bomb only when a retreat route is available after placement.

#### Scenario: Bomb is allowed with valid retreat
- **WHEN** a tactical bomb opportunity exists and at least one retreat path to safety is available
- **THEN** the AI may emit a bomb intent and follow with retreat-oriented movement intents

#### Scenario: Bomb is blocked without retreat
- **WHEN** no retreat path to safety is available from the bomb placement context
- **THEN** the AI does not emit a bomb intent for that decision tick
