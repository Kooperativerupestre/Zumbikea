# Contributing

All source code, comments, and project documentation must be written in
English.

## Commit messages

Use this format:

```text
verb(theme): message
```

The theme is optional. Use an imperative message and one of these verbs:

- `add`: add something
- `delete`: remove something
- `refactor`: restructure code without changing behavior
- `build`: change the build system or dependencies
- `docs`: change documentation
- `enhance`: improve existing behavior
- `fix`: correct a defect
- `chore`: make a small maintenance change

Examples:

```text
add(input): support gamepad controls
build: pin SFML dependency
docs: explain local build setup
```

## Build and verification requirements

Read [HOW_TO_RUN.md](HOW_TO_RUN.md) for prerequisites and exact setup commands.
After installing dependencies for the selected compiler, use the matching
CMake presets and run commands from the repository root.

Every code change must be verified with:

1. The complete Debug build and test suite.
2. The AddressSanitizer and UndefinedBehaviorSanitizer build and test suite.

If a change affects concurrency, also build and run the complete test suite with
ThreadSanitizer. These requirements apply to local work as well as pull
requests.

The library-only presets are intended for work confined to `zumbikea/`; they
disable the application and tests and do not require Conan packages.

Use clang-format 21.1.8 with `.clang-format` for consistent C++ formatting and
`.clang-tidy` for static analysis.
Follow [docs/CONVENTIONS.md](docs/CONVENTIONS.md) for declaration, file, and
GoogleTest naming.
