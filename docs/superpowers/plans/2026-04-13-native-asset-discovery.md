# Native Asset Discovery (CWD = Executable Dir) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the native Bomberman executable load assets correctly no matter what directory it is launched from, by setting the process working directory to the executable’s directory and failing fast if that cannot be done.

**Architecture:** Add a small cross-platform runtime-path helper that resolves the executable directory and sets CWD. Ensure it runs before any asset access, including current global initializers that load `maps/map1.txt` during static initialization.

**Tech Stack:** C++17, CMake, Linux `/proc/self/exe`, Windows `GetModuleFileNameA`, `chdir/_chdir`, `std::filesystem`.

---

## File/Folder Map

**Create:**
- `apps/native/src/runtime_paths.h`
- `apps/native/src/runtime_paths.cpp`
- `apps/native/src/runtime_paths_smoke.cpp`

**Modify:**
- `apps/native/CMakeLists.txt`
- `apps/native/src/main.cpp`
- `README.md`

---

### Task 1: Add Runtime Path Helper (Executable Dir + chdir)

**Files:**
- Create: `apps/native/src/runtime_paths.h`
- Create: `apps/native/src/runtime_paths.cpp`

- [ ] **Step 1: Create `runtime_paths.h`**

```cpp
#pragma once

#include <filesystem>

namespace nsRuntimePaths {
std::filesystem::path executableDirOrDie();
void setCwdToExecutableDirOrDie();
}  // namespace nsRuntimePaths
```

- [ ] **Step 2: Create `runtime_paths.cpp`**

```cpp
#include "runtime_paths.h"

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>

#if defined(_WIN32)
  #include <direct.h>
  #include <windows.h>
#else
  #include <limits.h>
  #include <unistd.h>
#endif

namespace nsRuntimePaths {

static void die(const char* context) {
  std::cerr << "fatal: " << context << ": " << std::strerror(errno) << "\n";
  std::exit(1);
}

std::filesystem::path executableDirOrDie() {
#if defined(_WIN32)
  char buf[MAX_PATH];
  DWORD len = GetModuleFileNameA(nullptr, buf, static_cast<DWORD>(sizeof(buf)));
  if (len == 0 || len == sizeof(buf)) {
    std::cerr << "fatal: GetModuleFileNameA failed\n";
    std::exit(1);
  }
  return std::filesystem::path(buf).parent_path();
#else
  char buf[PATH_MAX];
  ssize_t len = ::readlink("/proc/self/exe", buf, sizeof(buf) - 1);
  if (len < 0) {
    die("readlink(/proc/self/exe)");
  }
  buf[len] = '\0';
  return std::filesystem::path(buf).parent_path();
#endif
}

void setCwdToExecutableDirOrDie() {
  const auto dir = executableDirOrDie();

#if defined(_WIN32)
  if (_chdir(dir.string().c_str()) != 0) {
    die("_chdir(executableDir)");
  }
#else
  if (::chdir(dir.c_str()) != 0) {
    die("chdir(executableDir)");
  }
#endif
}

}  // namespace nsRuntimePaths
```

- [ ] **Step 3: Build should still configure**

Run: `cmake -S . -B build`
Expected: configure succeeds (assuming GLUT/DevIL installed).

- [ ] **Step 4: Commit**

```bash
git add apps/native/src/runtime_paths.h apps/native/src/runtime_paths.cpp
git commit -m "feat: add runtime paths helper"
```

---

### Task 2: Ensure CWD Is Set Before Any Asset Access (Static Init)

**Why:** `apps/native/src/main.cpp` currently constructs `nsMap::Map playground("maps/map1.txt");` at global scope. That loads the map before `main()` runs. We must set CWD earlier.

**Files:**
- Modify: `apps/native/src/main.cpp`

- [ ] **Step 1: Add include and an early initializer above the global `playground`**

Insert near the top of `main.cpp` (before `nsMap::Map playground(...)`):

```cpp
#include "runtime_paths.h"

namespace {
struct CwdInitializer {
  CwdInitializer() { nsRuntimePaths::setCwdToExecutableDirOrDie(); }
};

// Must appear before any globals that touch assets.
const CwdInitializer gCwdInitializer;
}  // namespace
```

- [ ] **Step 2: Rebuild**

Run:

```bash
cmake --build build
```

Expected: build succeeds.

- [ ] **Step 3: Commit**

```bash
git add apps/native/src/main.cpp
git commit -m "feat: set CWD to executable dir on startup"
```

---

### Task 3: Add a Smoke Test Executable (CTEST)

**Files:**
- Create: `apps/native/src/runtime_paths_smoke.cpp`
- Modify: `apps/native/CMakeLists.txt`

- [ ] **Step 1: Add smoke test source**

Create `apps/native/src/runtime_paths_smoke.cpp`:

```cpp
#include "runtime_paths.h"

#include <filesystem>
#include <iostream>

int main() {
  const auto expected = nsRuntimePaths::executableDirOrDie();
  nsRuntimePaths::setCwdToExecutableDirOrDie();

  const auto cwd = std::filesystem::current_path();

  std::error_code ec;
  if (std::filesystem::equivalent(cwd, expected, ec)) {
    return 0;
  }

  std::cerr << "expected cwd == " << expected << " but got " << cwd
            << (ec ? (" (equivalent error: " + ec.message() + ")") : "")
            << "\n";
  return 1;
}
```

- [ ] **Step 2: Wire test into CMake**

Modify `apps/native/CMakeLists.txt`:

1. Create a small library for the helper:

```cmake
add_library(bomberman_runtime_paths STATIC
  src/runtime_paths.cpp
)
target_include_directories(bomberman_runtime_paths PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
```

2. Link `bomberman` against it:

```cmake
target_link_libraries(bomberman PRIVATE bomberman_runtime_paths)
```

3. Add the smoke target and CTest:

```cmake
include(CTest)

add_executable(runtime_paths_smoke
  src/runtime_paths_smoke.cpp
)
target_link_libraries(runtime_paths_smoke PRIVATE bomberman_runtime_paths)

add_test(NAME runtime_paths_smoke COMMAND runtime_paths_smoke)
```

- [ ] **Step 3: Run the smoke test**

Run:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build -V -R runtime_paths_smoke
```

Expected: PASS.

- [ ] **Step 4: Commit**

```bash
git add apps/native/CMakeLists.txt apps/native/src/runtime_paths_smoke.cpp
git commit -m "test: add runtime cwd smoke test"
```

---

### Task 4: Document Behavior

**Files:**
- Modify: `README.md`

- [ ] **Step 1: Update README run instructions**

Add a short note under “Run”:

```markdown
The native executable sets its working directory to its own folder on startup.
This means you can launch it from anywhere and it will still find `maps/` and textures,
as long as the assets folders are next to the executable.
```

- [ ] **Step 2: Commit**

```bash
git add README.md
git commit -m "docs: document runtime asset discovery"
```

---

## Plan Self-Review

Spec coverage:

1. Resolve executable dir + `chdir`: Task 1.
2. Run before any asset access (including global init): Task 2.
3. Fail fast on errors: Task 1 uses `std::exit(1)`.
4. Verification: Task 3 smoke test and Task 2 rebuild.

Placeholder scan:

1. No TODO/TBD placeholders.
2. Every step includes concrete code/commands.
