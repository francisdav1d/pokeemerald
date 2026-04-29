# Pokemon Emerald Terminal - TODO List

## Phase 1: Engine Foundation
- [ ] Implement `engine/renderer.h` (Pixel struct and Buffer).
- [ ] Implement `engine/renderer.cpp` (ANSI conversion and `draw()` function).
- [ ] Implement `engine/input.h/cpp` (Poll for WASD, Arrows, Space, Enter).
- [ ] Implement `engine/window_manager.h/cpp` (Stack of states).

## Phase 2: Overworld
- [ ] Create a "Title Screen" state.
- [ ] Create an "Overworld" state.
- [ ] Implement tile-based movement in the Overworld.
- [ ] Add basic collision detection (Walls/Water).

## Phase 3: Dialogue & Interaction
- [ ] Implement a Dialogue Window.
- [ ] Create "A" button interaction with NPCs/Signs.

## Phase 4: Battle System
- [ ] Create a "Battle" state.
- [ ] Implement Battle UI (Health bars, Move selection).
- [ ] Basic turn-based logic (Attack -> Damage -> Enemy Attack).
