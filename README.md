# ab_cpp_project

A cross-platform C++ starter template built around CMake and a manifest-style dependency file.

## Layout

- `CMakeLists.txt` configures the build.
- `vcpkg.json` is the dependency manifest.
- `include/ab/` contains public headers.
- `src/` contains the application and backend hooks.

## Build

```bash
cmake -S . -B build
cmake --build build
```

If you want presets:

```bash
cmake --preset default
cmake --build --preset default
```

If you want vcpkg manifest mode to install dependencies automatically:

```bash
cmake --preset vcpkg
cmake --build --preset vcpkg
```

## Run

```bash
./build/bin/ab_cpp_project
```

Or pass a backend explicitly:

```bash
./build/bin/ab_cpp_project --backend=cpu
```

## Backend Hooks

- `cpu` is always available.
- `cuda` and `metal` are optional hooks controlled by CMake options.
- The code is structured so you can add real CUDA or Metal implementations later without rewriting the app.

## Configure Optional Backends

```bash
cmake -S . -B build -DAB_ENABLE_CUDA=ON
cmake -S . -B build -DAB_ENABLE_METAL=ON
```

## Dependencies

- `vcpkg.json` is the standard manifest to restore libraries later.
- `SDL2`, `SDL2_image`, and `SDL2_ttf` are listed as shared dependencies and are used when available.
- `directxmath` is only requested on Windows.
- `x11` is only requested on Linux.
- If you configure with the vcpkg toolchain file, vcpkg manifest mode will automatically run `vcpkg install` for the matching entries in `vcpkg.json`.
- CMake then discovers the installed packages with `find_package(SDL2 CONFIG QUIET)`, `find_package(SDL2_image CONFIG QUIET)`, `find_package(SDL2_ttf CONFIG QUIET)`, and any platform-specific `find_package(...)` calls you add later.

Example:

```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
```
