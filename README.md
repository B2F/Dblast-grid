# Bomberman (Native C++ | Web Port Planned)

Monorepo containing:

- `apps/native`: legacy C++ OpenGL/GLUT implementation
- `packages/assets`: canonical game assets shared by all apps

The web port (`apps/web`) will be added later; it is not part of this repo yet.

## Repository Layout

```text
apps/native
packages/assets
```

## Build (Native)

Note: CMake project files are introduced in Task 2. The commands below assume a root `CMakeLists.txt` exists; until then, CMake configure will fail.

### Windows (Primary): MSVC + vcpkg

Prereqs:

- Visual Studio (MSVC)
- CMake
- vcpkg

Install deps (example):

```powershell
vcpkg install freeglut devil
```

Configure + build:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="<path-to-vcpkg>/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
```

Run:

- The build copies assets next to the executable.
- Run the produced `bomberman` executable from the build output directory.

### Linux (Secondary)

Install deps via your distro (names vary): freeglut, OpenGL/GLU, DevIL/ILUT.

```bash
cmake -S . -B build
cmake --build build
```
