# dblast Rename (Executable + Branding) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Rename the built native executable from `bomberman` to `dblast` and update visible branding (README + window title) without renaming C++ identifiers/namespaces/files.

**Architecture:** Pure build-target + string updates. Keep code identifiers (`nsBomberman`, `class Bomberman`, `bomberman.{h,cpp}`) unchanged to minimize churn. Verify via clean configure/build and `ctest`.

**Tech Stack:** CMake (CTest), C++17, OpenGL/GLUT, DevIL

---

## File/Change Map

Modify:
- `CMakeLists.txt`: rename CMake project to `dblast`
- `apps/native/CMakeLists.txt`: rename native executable target `bomberman` -> `dblast` and update target references
- `apps/native/src/main.cpp`: window title string `"Bomberman"` -> `"dblast"`
- `README.md`: repo title and run instruction

Explicitly NOT changing:
- C++ identifiers and filenames: `nsBomberman`, `class Bomberman`, `apps/native/src/bomberman.{h,cpp}`
- CMake cache variable `BOMBERMAN_ASSETS_DIR`
- Internal library target name `bomberman_runtime_paths`

---

### Task 1: Baseline Build/Test (No Changes)

- [ ] **Step 1: Configure**

Run: `cmake -S . -B build-dblast`

Expected: Configure succeeds.

- [ ] **Step 2: Build**

Run: `cmake --build build-dblast`

Expected: Build succeeds.

- [ ] **Step 3: Test**

Run: `ctest --test-dir build-dblast`

Expected: `runtime_paths_smoke` passes.

---

### Task 2: Rename the Executable Target to `dblast`

**Files:**
- Modify: `CMakeLists.txt`
- Modify: `apps/native/CMakeLists.txt`

- [ ] **Step 1: Rename CMake project**

In `CMakeLists.txt`, change:

```cmake
project(bomberman LANGUAGES CXX)
```

to:

```cmake
project(dblast LANGUAGES CXX)
```

- [ ] **Step 2: Rename the native executable target**

In `apps/native/CMakeLists.txt`:

1. Change:

```cmake
add_executable(bomberman)
```

to:

```cmake
add_executable(dblast)
```

2. Update all target references from `bomberman` to `dblast` for:
- `set_target_properties(...)`
- `target_sources(...)`
- `target_include_directories(...)`
- `target_compile_definitions(...)`
- `target_link_libraries(...)`
- `add_custom_command(TARGET ...)`
- `$<TARGET_FILE_DIR:...>`

Leave `bomberman_runtime_paths` and `BOMBERMAN_ASSETS_DIR` unchanged.

- [ ] **Step 3: Re-configure/build/test**

Run: `cmake -S . -B build-dblast`

Run: `cmake --build build-dblast`

Run: `ctest --test-dir build-dblast`

Expected: Build succeeds; tests pass; produced binary is now `dblast`.

---

### Task 3: Update Branding (Window Title + README)

**Files:**
- Modify: `apps/native/src/main.cpp`
- Modify: `README.md`

- [ ] **Step 1: Window title**

In `apps/native/src/main.cpp`, change:

```cpp
Window::main = glutCreateWindow("Bomberman");
```

to:

```cpp
Window::main = glutCreateWindow("dblast");
```

- [ ] **Step 2: README branding**

In `README.md`:
- Change title to `# dblast (Native C++ | Web Port Planned)`
- Change run instruction to: `Run the produced \`dblast\` executable.`

- [ ] **Step 3: Build/test**

Run: `cmake --build build-dblast`

Run: `ctest --test-dir build-dblast`

Expected: Still green.

---

### Task 4: Final Verification Sweep

- [ ] **Step 1: Sanity search (tracked files)**

Run:

```bash
rg -n "\\bBomberman\\b|\\bbomberman\\b" README.md apps/native/src/main.cpp CMakeLists.txt apps/native/CMakeLists.txt
```

Expected: No unintended leftover mentions in these files.
