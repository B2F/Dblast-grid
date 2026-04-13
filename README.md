# Bomberman (Native C++ + Web Port)

Monorepo containing:

- `apps/native`: legacy C++ OpenGL/GLUT implementation
- `packages/assets`: canonical game assets shared by all apps

## Repository Layout

```text
apps/native
packages/assets
```

## Build (Native)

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
