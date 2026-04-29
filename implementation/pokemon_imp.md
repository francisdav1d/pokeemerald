# Pokemon Emerald Terminal Implementation Plan

## Goal
Build a terminal Pokemon game inspired by Pokemon Emerald that feels close to the GBA version while staying native to an `80x24` color terminal.

## Product Direction
- Preserve the Emerald feel: overworld movement, dialogue, menus, party, and turn-based battles.
- Use terminal strengths: crisp text UI, color blocks, fast redraws, and simple tile maps.
- Ship in playable slices instead of trying to build the whole game at once.

## Constraints
- Platform: Windows terminal first.
- Resolution target: `80x24`.
- Rendering model: character-cell buffer with ANSI colors.
- Frame target: about `30 FPS`.
- Input model: non-blocking polling mapped to GBA-style actions.

## Current Repo State
- `engine/core/game.*` already has a main loop and screen stack.
- `engine/core/screen.h` already defines the screen interface.
- `engine/core/input.*` and `engine/render/renderer.*` already exist.
- `main.cpp` is still a prototype and should transition to the `Game` class flow.

## Architecture

### Engine Layer
- Console setup and teardown.
- Back-buffered renderer.
- Input polling and action mapping.
- Screen stack and frame loop.

### Game Layer
- Title screen.
- Overworld map and player movement.
- Dialogue and menus.
- Pokemon, party, items, and battle flow.

### Data Layer
- Species data.
- Move data.
- Tile and collision maps.
- NPC dialogue and scripted events.

## Build Order

### Phase 1: Vertical Slice Foundation
- Replace the prototype startup with `Game` bootstrapping.
- Add `TitleScreen`.
- Add `OverworldScreen` with a tiny test map.
- Add player movement and wall collision.
- Add a basic dialogue box.

### Phase 2: Core RPG Data
- Add Pokemon species and move definitions.
- Add a runtime `Pokemon` model.
- Add player party and bag state.
- Add encounter hooks from overworld tiles.

### Phase 3: Battle Slice
- Add `BattleScreen`.
- Add move selection UI.
- Add turn order, damage, HP, win/loss flow.
- Return cleanly back to overworld after battle.

### Phase 4: Expansion
- Add NPC trainers and simple scripting.
- Add healing, shops, and inventory usage.
- Add more maps and transition points.
- Add save/load.

## Visual Direction
- Use green, cyan, white, black, and accent colors to echo GBA readability.
- Build bordered windows, message boxes, and status panels instead of raw text dumps.
- Keep movement tile-based and readable rather than overly animated.

## Folder Direction
- `engine/` stays generic and Pokemon-agnostic.
- `game/screens/` for title, overworld, battle, and menu screens.
- `game/world/` for maps, tiles, and movement.
- `game/data/` for species, moves, items, and map definitions.

## First Files To Add
- `game/screens/title_screen.h`
- `game/screens/title_screen.cpp`
- `game/world/map.h`
- `game/world/map.cpp`
- `game/world/overworld_screen.h`
- `game/world/overworld_screen.cpp`

## Next Implementation Step
Start with the first playable loop:
1. Make `main.cpp` construct `Game` and push `TitleScreen`.
2. Let `TitleScreen` render a styled title panel and wait for `Confirm`.
3. Transition into `OverworldScreen`.
4. Render a small test map and let the player move one tile at a time.

## Acceptance Criteria For The Next Step
- The game launches through the real engine, not the prototype printout.
- The title screen draws with colors and a boxed UI.
- Pressing confirm enters the overworld.
- The player can move on a small map and collide with walls.
