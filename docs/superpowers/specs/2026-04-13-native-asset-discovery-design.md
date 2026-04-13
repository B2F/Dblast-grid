# Native Runtime Asset Discovery (Design Spec)

Date: 2026-04-13

## Goal

Allow the native Bomberman executable to be launched from **any working directory** while still loading assets correctly.

Assets remain separate files on disk (not embedded).

## Non-Goals

1. Embedding textures/maps into the binary.
2. Implementing a multi-location search strategy or env/flag overrides.

## Current State

The code loads assets using relative paths such as:

- `maps/map1.txt`
- `bombes/bombe.png`
- `joueurs/joueur1.png`

The build copies canonical assets from `packages/assets/` into the executable output directory.

This works only if the process is started with a working directory that matches where those relative paths resolve.

## Decision

On startup, set the process working directory to the directory containing the running executable.

If this fails, the program should **fail fast** with a clear error message (exit non-zero).

Rationale:

1. Preserves existing asset path strings across the codebase.
2. Matches the current build behavior (assets are copied next to the executable).
3. Minimal surface area change.

## Design

### API / Implementation

Add a small platform-specific helper used at the start of `main()`:

1. Resolve executable path.
2. Compute its parent directory.
3. `chdir()` to that directory.

Platform specifics:

- Linux: read `/proc/self/exe` via `readlink()`.
- Windows: use `GetModuleFileNameA()`.

### Control Flow

1. In `main()`, call `setCwdToExecutableDirOrDie()` before any asset access.
2. Continue unchanged; all existing relative asset loads resolve relative to the executable directory.

### Error Handling

If exe path cannot be resolved or `chdir()` fails:

1. Print a message to stderr describing the failure and the path used.
2. Exit with non-zero status.

## Testing / Verification

Manual smoke checks:

1. Build native app.
2. Run it from its output directory (baseline).
3. Run it from a different directory, e.g. repo root, and confirm assets still load.

## Success Criteria

1. Launching the native executable from any working directory loads `maps/` and textures correctly.
2. No changes required to existing asset path strings in game code.
