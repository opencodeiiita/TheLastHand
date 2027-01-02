# Data Loading and Validation

## Purpose
- Game information is stored in JSON files.
- The module loads information about enemies, towers, cards, waves and levels.
- It detects incorrect data and missing references before gameplay begins.

## Key Files
| File | Responsibility |
|---|---|
| `src/game_data.cpp` | Loading data and checking references between game objects. |
| `src/game_data.hpp` | Defining the GameData structure and lookup functions. |
| `src/main.cpp` | Starting the loading process and displaying validation results. |
| `src/card.cpp` | Loading cards and checking their properties and effects. |

## Key Types and Functions
- GameData — Stores the loaded game information.
- LoadGameData() — Coordinates loading and validation across different modules.
- LoadAllCards() — Reads card definitions from the specified directory.
- ValidateCards() — Checks card definitions against the game's rules.
- FindCard() — Searches for a card by ID and returns nullptr if missing.
- PlayableProblem() — Checks whether the available data allows the game to start.

## How It Fits
follow this execution sequence when explaining the module:
1. The application starts in main.cpp.
2. LoadGameData() reads the data directory.
3. Individual loaders process their respective JSON files.
4. Validation functions check the loaded information and references.
5. Errors are collected and reported.
6. The game starts if sufficient valid data exists, or exits after validation when using --validate.

## Gotchas
1. Invalid tower references
A card targeting a nonexistent tower ID produces a validation error. Wildcard targets such as all and any receive special handling.

2. Invalid buff values
Buff multipliers must be between 0.1 and 5.0, inclusive. Values outside this range fail validation.

3. Validation mode
The --validate command exits with code 0 on success and 1 when validation fails.

## Try It
I reran this command successfully from the repository root.

./build/the_last_hand --validate

Actual terminal output:

OK: 3 levels, 1 runs, 13 enemies, 3 towers, 3 damage types, 12 wave cards, 16 level-end cards, 3 wave sets valid

This confirms that the locally tested base game's data passed validation.
