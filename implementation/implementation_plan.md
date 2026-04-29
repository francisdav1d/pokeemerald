# Pokemon Emerald Terminal (PET) Implementation Plan

Project PET aims to recreate the feel of Pokemon Emerald in a Windows terminal. It will use an architecture inspired by the "York" project, utilizing ANSI escape codes for colors and a stack-based window system.

## User Review Required

> [!IMPORTANT]
> The game will target a resolution of 80x24 characters by default. Please ensure your terminal window is at least this size.

> [!NOTE]
> We will use 16-color ANSI as the baseline, but can support 256-color if your terminal supports it.

## Milestones (Roadmap)

1. **Phase 1: The Engine Foundation**
   - Implement the Renderer (Buffer + ANSI colors).
   - Setup Input Polling (non-blocking).
   - Create the Window Stack (managing transitions between states).

2. **Phase 2: Overworld & Exploration**
   - Tile-based map loading.
   - Player movement and collision logic.
   - Dialogue box system.

3. **Phase 3: Pokemon & Data**
   - Define Pokemon structs and Pokedex data.
   - Implementation of Party and Bag systems.

4. **Phase 4: Battle System**
   - Turn-based state machine.
   - Damage calculations and move execution.
   - Experience and leveling.

## Proposed Architecture

The project will be organized into a modular structure to keep rendering, logic, and data separate.

### 1. Engine Layer
- **Renderer**: Handles the `pixel` buffer, ANSI color conversion, and "dirty rect" updates (only drawing changed parts).
- **Input**: Non-blocking keyboard polling (WASD, Space, Enter).
- **Window Manager**: A stack of "Screen" states (World, Battle, Menu, Bag).

### 2. Game Layer
- **Tile Engine**: 2D grid-based movement with collision detection.
- **Battle Engine**: State machine for turn-based combat (Selecting moves -> Execution -> Victory/Defeat).
- **Dialogue Engine**: Scrolling text with "A" button progression.

---

## File Structure

### [NEW] [main.cpp](file:///d:/projects/terminal_game/pokemon_emerald/main.cpp)
Entry point. Initializes terminal settings and starts the main loop.

### [NEW] [engine/](file:///d:/projects/terminal_game/pokemon_emerald/engine/)
- `renderer.h/cpp`: The buffer-based drawing system.
- `input.h/cpp`: Keyboard mapping.
- `window.h/cpp`: The state stack manager.

### [NEW] [game/](file:///d:/projects/terminal_game/pokemon_emerald/game/)
- `pokemon.h`: Stats and definitions.
- `battle.h/cpp`: Turn-based logic.
- `world.h/cpp`: Movement and map loading.

---

## Verification Plan

### Automated Tests
- Unit tests for Battle math (damage calculations).
- Collision detection tests.

### Manual Verification
- Visual check of the "Start Screen" rendering.
- Movement fluidity check.
- Color palette validation.
