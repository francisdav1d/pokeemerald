#include "input.h"
#include "../platform/keyboard.h"

void Input::poll() {
    // Save previous state
    for (int i = 0; i < ACTION_COUNT; i++) {
        previous_[i] = current_[i];
    }

    // Sample current key states and map to actions
    // Movement: WASD and Arrow keys both work
    current_[(int)Action::Up]      = keyboard::is_key_down(VK_UP)    || keyboard::is_key_down(keyboard::VK_W);
    current_[(int)Action::Down]    = keyboard::is_key_down(VK_DOWN)  || keyboard::is_key_down(keyboard::VK_S);
    current_[(int)Action::Left]    = keyboard::is_key_down(VK_LEFT)  || keyboard::is_key_down(keyboard::VK_A_KEY);
    current_[(int)Action::Right]   = keyboard::is_key_down(VK_RIGHT) || keyboard::is_key_down(keyboard::VK_D);

    // Confirm = Z (A button on GBA)
    current_[(int)Action::Confirm] = keyboard::is_key_down(keyboard::VK_Z) || keyboard::is_key_down(VK_RETURN);

    // Cancel = X (B button on GBA)
    current_[(int)Action::Cancel]  = keyboard::is_key_down(keyboard::VK_X) || keyboard::is_key_down(VK_BACK);

    // Start = Enter
    current_[(int)Action::Start]   = keyboard::is_key_down(VK_RETURN);

    // Select = Space
    current_[(int)Action::Select]  = keyboard::is_key_down(VK_SPACE);

    // Quit = Escape or Q
    current_[(int)Action::Quit]    = keyboard::is_key_down(VK_ESCAPE) || keyboard::is_key_down(keyboard::VK_Q);
}

bool Input::pressed(Action a) const {
    int i = (int)a;
    return current_[i] && !previous_[i];
}

bool Input::held(Action a) const {
    return current_[(int)a];
}

bool Input::released(Action a) const {
    int i = (int)a;
    return !current_[i] && previous_[i];
}
