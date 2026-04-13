## ADDED Requirements

### Requirement: Round timer default and lifecycle
The system SHALL initialize each new round with a countdown duration, using 3 minutes (180 seconds) as the default selected value.

#### Scenario: Start round with default duration
- **WHEN** a player starts a game without changing the round duration
- **THEN** the round countdown starts at 03:00

#### Scenario: Start round with selected duration
- **WHEN** a player starts a game after selecting a non-default duration in the main menu
- **THEN** the round countdown starts at the selected duration

### Requirement: Timeout-based round resolution
The system SHALL end the active round when the countdown reaches zero.

#### Scenario: Timeout triggers round end
- **WHEN** the countdown reaches 00:00 during active play
- **THEN** the game transitions from active play to end-of-round state

### Requirement: Timeout winner policy by remaining lives
On timeout, the system MUST declare as winner the alive player with strictly highest remaining lives.

#### Scenario: Unique highest lives at timeout
- **WHEN** one player has more remaining lives than every other alive player at timeout
- **THEN** that player is declared the round winner and receives one score increment

### Requirement: Timeout tie handling
On timeout, the system MUST declare a draw when two or more players are tied for highest remaining lives.

#### Scenario: Tie for highest lives at timeout
- **WHEN** multiple players share the highest remaining lives value at timeout
- **THEN** no player receives a score increment and the round ends as a draw

### Requirement: Countdown visibility during active play
The system SHALL display remaining round time in `MM:SS` format while active play is running.

#### Scenario: Show countdown during gameplay
- **WHEN** the game is in active play state
- **THEN** the HUD shows a visible countdown text that updates each second

#### Scenario: Do not run countdown outside active play
- **WHEN** the game is in menu or end-of-round banner state
- **THEN** the active round countdown does not continue decreasing

### Requirement: Untimed rounds disable timeout mechanics
When `No Timer` is selected, the system MUST disable countdown expiration and timeout-based winner resolution for that round.

#### Scenario: Untimed mode never ends on time
- **WHEN** `No Timer` is selected and a round is active
- **THEN** the round does not transition to end-of-round due to time reaching zero

#### Scenario: Untimed mode keeps elimination win condition
- **WHEN** `No Timer` is selected and elimination conditions are met
- **THEN** the round ends using the existing elimination-based winner flow
