## ADDED Requirements

### Requirement: Main menu time selector overlay
The system SHALL provide a round-duration selector as text overlay anchored at the bottom of the main menu screen.

#### Scenario: Selector visible in main menu
- **WHEN** the game is in the main menu state
- **THEN** a bottom text overlay displays the current round-duration setting and available preset options

### Requirement: Preset duration options
The system SHALL offer discrete selectable preset durations of `1:00`, `2:00`, `3:00`, `4:00`, and `5:00`, plus a `No Timer` option.

#### Scenario: Preset list includes default value
- **WHEN** the selector is rendered
- **THEN** the list includes 3:00 as one of the selectable options

#### Scenario: Selector includes full bounded range and untimed option
- **WHEN** the selector is rendered
- **THEN** the available options are exactly `1:00`, `2:00`, `3:00`, `4:00`, `5:00`, and `No Timer`

### Requirement: Click selection behavior
The system MUST allow players to change the selected duration by clicking on the corresponding bottom overlay option.

#### Scenario: Update selected duration from click
- **WHEN** a player clicks a valid duration option in the bottom overlay
- **THEN** the selected duration updates immediately and is reflected in the menu text

### Requirement: Selection persistence during session
The system SHALL reuse the currently selected duration for new rounds until the player chooses another option.

#### Scenario: Duration persists across rounds
- **WHEN** a round ends and the next round starts in the same application session
- **THEN** the countdown starts with the most recently selected duration
