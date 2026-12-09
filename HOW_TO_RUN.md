# How to Run

## Prerequisites

Install the following tools:

- CMake 3.28 or newer
- Ninja
- Python 3.10 or newer
- Conan 2.34.0
- A C++20 compiler: GCC, Clang, AppleClang, or MSVC

On Linux, install the development packages used by SFML's window backend:

```sh
sudo apt-get update
sudo apt-get install -y build-essential clang cmake git ninja-build pipx python3 \
  libgl1-mesa-dev libudev-dev libx11-dev libxcursor-dev libxi-dev \
  libxinerama-dev libxrandr-dev libxrender-dev
pipx install conan==2.34.0
```

For Windows, initialize an MSVC Developer PowerShell or Developer Command
Prompt before configuring with the `msvc` presets. On macOS, install Xcode
Command Line Tools.

## Install dependencies

The root `conanfile.py` pins GoogleTest 1.18.0 and SFML 3.1.0. The SFML
3.1.0 recipe is maintained in this repository because Conan Center does not
currently provide that release.

Detect a Conan profile matching the compiler you intend to use, then export the
local SFML recipe. Conan builds the pinned SFML package while installing the
project dependencies:

```sh
conan profile detect --force
conan export conan/recipes/sfml
```

Install the project dependencies into the matching preset directory. For
example, for GCC Debug:

```sh
conan install . --output-folder=build/gcc-debug --build=missing \
  -s build_type=Debug
```

Use `build/clang-debug`, `build/appleclang-debug`, or `build/msvc-debug` for the
other compiler presets. The Conan profile and environment must use the same
compiler as the selected CMake preset. For example, on Linux with Clang:

```sh
CC=clang CXX=clang++ conan profile detect --force
conan export conan/recipes/sfml
conan install . --output-folder=build/clang-debug --build=missing \
  -s build_type=Debug
```

## Build and test locally

Configure, build, and test all targets with the matching compiler preset:

```sh
cmake --preset gcc-debug
cmake --build --preset gcc-debug --parallel 3
ctest --preset gcc-debug
```

Replace `gcc-debug` with `clang-debug`, `appleclang-debug`, or `msvc-debug` to
use another compiler. MSVC commands must run in a configured Visual Studio
developer shell.

Run the application from the build directory:

```sh
./build/gcc-debug/app/zumbikea_app
```

The application opens an SFML window and therefore needs a working desktop
display.

### Sanitizers

Install dependencies into the matching sanitizer build directory before
configuring:

```sh
conan install . --output-folder=build/gcc-sanitizers --build=missing \
  -s build_type=Debug
cmake --preset gcc-sanitizers
cmake --build --preset gcc-sanitizers --parallel 3
ctest --preset gcc-sanitizers
```

The `gcc-sanitizers` and `clang-sanitizers` presets enable AddressSanitizer and
UndefinedBehaviorSanitizer. The `gcc-tsan` and `clang-tsan` presets enable
ThreadSanitizer; use them when working on concurrent code.

### Build only the library

The library-only presets configure neither the app nor tests and do not need
Conan dependencies:

```sh
cmake --preset gcc-zumbikea-debug
cmake --build --preset gcc-zumbikea-debug --parallel 3
```

Equivalent presets are available for Clang, AppleClang, and MSVC.

## Run with Docker

Build the development image and open a shell in the project directory:

```sh
docker compose -f docker/compose.yaml build
docker compose -f docker/compose.yaml run --rm dev
```

Inside the container, install dependencies, configure, build, and test:

```sh
conan profile detect --force
conan export conan/recipes/sfml
conan install . --output-folder=build/gcc-debug --build=missing \
  -s build_type=Debug
cmake --preset gcc-debug
cmake --build --preset gcc-debug --parallel 3
ctest --preset gcc-debug
```

To run the application in a container, configure the container for the host's
desktop display server. For ordinary development, running the app locally is
the simplest option.

## CI

GitHub Actions runs on every push and pull request. It builds and tests with
GCC, Clang, AppleClang, and MSVC, runs the address/undefined and thread
sanitizer suites, and schedules additional CI runs in the America/Sao_Paulo
timezone. Valgrind runs separately once nightly at 21:00 America/Sao_Paulo.
