# Dblast, bomberman clone source code (Native C++ | Web Port Planned)

![Gameplay screenshot](./screenshot.png)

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

The repo includes a root `CMakeLists.txt`; the commands below should configure successfully.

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
- The native executable sets its working directory to its own folder on startup.
  This means you can launch it from anywhere and it will still find `maps/` and textures,
  as long as the assets folders are next to the executable.
- Run the produced `dblast` executable.

### Linux (Secondary)

Install deps via your distro (names vary): freeglut, OpenGL/GLU, DevIL/ILUT.

Ubuntu deps:

```
sudo apt-get install freeglut3-dev libdevil-dev libgl1-mesa-dev libglu1-mesa-dev
```

Configure + build:

```bash
cmake -S . -B build
cmake --build build
```
