#ifndef PET_INPUT_H
#define PET_INPUT_H

#include "types.h"

// ===== Game Actions =====
// These are the abstract buttons the game logic uses.
// The input system maps physical keys to these.
enum class Action {
    Up, Down, Left, Right,
    Confirm,   // Z key / Enter (A button on GBA)
    Cancel,    // X key / Backspace (B button on GBA)
    Start,     // Enter
    Select,    // Space
    Quit,      // Q / Escape (debug)
    COUNT
};

class Input {
public:
    // Call once per frame to sample key states
    void poll();

    // Is the action pressed this frame (edge trigger)?
    bool pressed(Action a) const;

    // Is the action currently held?
    bool held(Action a) const;

    // Is the action released this frame?
    bool released(Action a) const;

private:
    static constexpr int ACTION_COUNT = (int)Action::COUNT;
    bool current_[ACTION_COUNT]  = {};
    bool previous_[ACTION_COUNT] = {};
};

#endif // PET_INPUT_H
