# Clean Git Repo + Future Next.js Port (Design Spec)

Date: 2026-04-13

## Goal

Create a clean git repository for the Bomberman project that:

1. Tracks only source code and canonical game assets.
2. Excludes all build outputs and bundled third-party binaries.
3. Scales into a monorepo that later hosts a Next.js port reusing the same assets.

Non-goals:

1. Shipping Windows/Linux release artifacts from git.
2. Solving licensing/redistribution for third-party DLLs by committing them.

## Decisions

1. Repo root is the existing `Bomberman/` directory.
2. `Documentation.docx` is excluded from git.
3. No binaries in git: exclude `binaires/`, `.exe`, `.dll`, object files, etc.
4. Windows build path is modern: MSVC + vcpkg (documented in README).
5. Canonical assets are shared between native and web via `packages/assets/`.

## Repository Layout

Target directory structure:

```text
Bomberman/
  README.md
  .gitignore
  apps/
    native/
      src/               # .cpp/.h
      project/           # optional legacy project files
      CMakeLists.txt
  packages/
    assets/              # canonical assets (tracked)
      bombes/
      bonus/
      joueurs/
      menu/
      maps/
        textures/
  docs/                  # optional, text docs; docx excluded
```

Notes:

1. The later Next.js port will live at `apps/web/` and will be added when that work starts.
2. The current `sources/` content will be moved into `apps/native/src/` and `packages/assets/`.

## Asset Strategy (Single Source of Truth)

Canonical assets live in `packages/assets/`.

Native app runtime requirements:

1. The native executable expects assets available on disk at runtime.
2. The build will copy assets from `packages/assets/` into the runtime output directory (or a predictable run directory) so the program can load files with stable relative paths.

Web app (Next.js) requirements (later):

1. Web build will sync/copy the same canonical assets into `apps/web/public/` (or another Next-compatible static assets path).

Rationale:

1. Avoid symlinks to keep Windows friendly.
2. Keep a single canonical asset set tracked in git.

## Builds and Dependencies

### Windows (Primary)

MSVC + vcpkg.

1. Dependencies are installed via vcpkg (e.g. freeglut, DevIL).
2. Build outputs (executables, DLLs, intermediate files) are not tracked in git.

### Linux

Use system packages (freeglut/OpenGL/GLU/DevIL as available via distro packages).

Build outputs are not tracked in git.

## Git Hygiene

### What We Track

1. `apps/native/src/**`
2. `packages/assets/**`
3. Build configuration files (e.g. `CMakeLists.txt`)
4. Root docs (`README.md`, optional text docs)

### What We Ignore

At minimum:

1. `binaires/`
2. `.opencode/`
3. Build output directories: `build/`, `out/`, `dist/` (as applicable)
4. Compiled artifacts: `*.o`, `*.obj`, `*.exe`, `*.dll`, `*.so`, `*.a`, `*.lib`
5. IDE/editor files and temp files (including `.~lock.*`)
6. `Documentation.docx`

## Migration Steps (High Level)

1. Initialize git at `Bomberman/`.
2. Create `.gitignore` to enforce hygiene rules above.
3. Move code into `apps/native/src/`.
4. Move assets into `packages/assets/`.
5. Add a `README.md` documenting build/run on Windows (MSVC+vcpkg) and Linux.
6. Add a CMake-based build for native (if not already present).
7. Verify native build still runs and loads assets correctly.

## Success Criteria

1. `git status` stays clean after a build (no untracked build outputs).
2. Native build works on Windows using documented MSVC + vcpkg steps.
3. Asset loading works from the new shared asset layout.
4. Repo is ready to add `apps/web/` later without restructuring again.
