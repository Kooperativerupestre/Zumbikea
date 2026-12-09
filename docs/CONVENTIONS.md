# Naming Conventions

Use the following naming styles for C++ declarations:

| Declaration | Style | Example |
| --- | --- | --- |
| Classes, structs, unions, and other types | `PascalCase` | `PlayerState` |
| Type aliases and template type parameters | `PascalCase` | `PositionType` |
| Enum types | `PascalCase` | `MovementMode` |
| Enum values | `PascalCase` | `Walking` |
| Namespaces and namespace aliases | `PascalCase` | `GameCore` |
| Concepts | `PascalCase` | `Serializable` |
| Variables, including members and parameters | `snake_case` | `player_position` |
| Functions and methods | `snake_case` | `calculate_distance` |
| Macros | `UPPER_CASE` | `MAX_PLAYERS` |
| Constants | `UPPER_CASE` | `DEFAULT_SPEED` |
| File and directory names | `snake_case` | `player_state.hpp` |
| GoogleTest suite names | `PascalCase` | `PlayerStateTest` |
| GoogleTest test names | `snake_case` | `loads_initial_state` |

Use these conventions consistently in declarations, definitions, and call
sites. Enum values remain `PascalCase`; they are not treated as constants for
naming purposes.
