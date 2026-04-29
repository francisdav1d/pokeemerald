# Pokemon Emerald Terminal - Refined Implementation Plan (Phase 2 & 3)

This plan builds upon the existing engine (Renderer, Input, Game Loop) to implement the core gameplay loop: Title Screen, Overworld exploration, and Pokemon data structures.

## Proposed Changes

### 1. Game State Management
- Implement the `TitleScreen` and `OverworldScreen` classes inheriting from the `Screen` interface.
- Update `main.cpp` to push the `TitleScreen` as the first state.

### 2. Overworld System
- **Map Structure**: Define a `Map` class in `game/world/map.h` that stores a grid of `TileType`.
- **Player Movement**: Logic for moving one tile at a time, checking for collisions in the `Map`.

### 3. Pokemon Data System
- **Species**: Define `BaseStats` and `SpeciesData` in `game/data/species.h`.
- **Pokemon Instance**: Implement the `Pokemon` class in `game/pokemon.h`.

## File Structure Additions

- `game/screens/title_screen.h/cpp`
- `game/world/map.h/cpp`
- `game/world/overworld_screen.h/cpp`
- `game/data/species.h`
- `game/pokemon.h/cpp`
