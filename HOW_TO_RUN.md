# How to Run

## Prerequisites

Install the following tools:

- CMake 3.28 or newer
- Ninja
- Python 3.10 or newer
- Conan 2.34.0
- A C++23 compiler: GCC, Clang, AppleClang, or MSVC

On Linux, install the development packages used by SFML's window backend:

```sh
sudo apt-get update
sudo apt-get install -y build-essential clang cmake git ninja-build pipx python3 \
  libgl1-mesa-dev libudev-dev libx11-dev libxcursor-dev libxi-dev \
  libxinerama-dev libxrandr-dev libxrender-dev libx11-xcb-dev libfontenc-dev \
  libxdmcp-dev libxext-dev libxfixes-dev libice-dev libsm-dev libxau-dev \
  libxaw7-dev libxcomposite-dev \
  libxdamage-dev libxkbfile-dev libxmu-dev libxmuu-dev libxpm-dev \
  libxres-dev libxss-dev libxt-dev libxtst-dev libxv-dev libxxf86vm-dev \
  libxcb-glx0-dev libxcb-render0-dev libxcb-render-util0-dev libxcb-xkb-dev \
  libxcb-icccm4-dev libxcb-image0-dev libxcb-keysyms1-dev \
  libxcb-randr0-dev libxcb-shape0-dev libxcb-sync-dev libxcb-xfixes0-dev \
  libxcb-xinerama0-dev libxcb-dri3-dev libxcb-util-dev uuid-dev libxcb-cursor-dev \
  libxcb-dri2-0-dev libxcb-present-dev libxcb-composite0-dev \
  libxcb-ewmh-dev libxcb-res0-dev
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
  -s:h build_type=Debug -s:h compiler.cppstd=23
```

Use `build/clang-debug`, `build/appleclang-debug`, or `build/msvc-debug` for the
other compiler presets. The Conan profile and environment must use the same
compiler as the selected CMake preset. For example, on Linux with Clang:

```sh
CC=clang CXX=clang++ conan profile detect --force
conan export conan/recipes/sfml
conan install . --output-folder=build/clang-debug --build=missing \
  -s:h build_type=Debug -s:h compiler.cppstd=23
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
  -s:h build_type=Debug -s:h compiler.cppstd=23
cmake --preset gcc-sanitizers
cmake --build --preset gcc-sanitizers --parallel 3
ctest --preset gcc-sanitizers
```

The `gcc-sanitizers` and `clang-sanitizers` presets enable AddressSanitizer and
UndefinedBehaviorSanitizer. The `gcc-tsan` and `clang-tsan` presets enable
ThreadSanitizer; use them when working on concurrent code.

Clang presets using libc++ are also available as `clang-libcxx-debug`,
`clang-libcxx-sanitizers`, and `clang-libcxx-tsan`. Install libc++ and select
it in Conan when installing dependencies:

```sh
CC=clang CXX=clang++ conan profile detect --force
conan install . --output-folder=build/clang-libcxx-debug --build=missing \
  -s:h build_type=Debug -s:h compiler=clang -s:h compiler.libcxx=libc++ \
  -s:h compiler.cppstd=23
```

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
  -s:h build_type=Debug -s:h compiler.cppstd=23
cmake --preset gcc-debug
cmake --build --preset gcc-debug --parallel 3
ctest --preset gcc-debug
```

To run the application in a container, configure the container for the host's
desktop display server. For ordinary development, running the app locally is
the simplest option.

## CI

GitHub Actions runs the GCC, Clang, AppleClang, and MSVC Debug build/test
matrix, formatting and clang-tidy checks, AddressSanitizer/UndefinedBehaviorSanitizer,
ThreadSanitizer, and Clang with libc++ on every push and pull request. Nightly
CI repeats the cross-platform build/test matrix and runs Valgrind at
21:37 America/Sao_Paulo. Dependabot checks Docker and GitHub Actions updates
weekly.
