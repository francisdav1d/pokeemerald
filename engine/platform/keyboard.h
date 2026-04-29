#ifndef PET_KEYBOARD_H
#define PET_KEYBOARD_H

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Low-level keyboard polling using GetAsyncKeyState.
// This is the platform-specific raw key layer.

namespace keyboard {

// Returns true if the key identified by virtual key code is currently held
inline bool is_key_down(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

// Virtual key codes for quick reference
constexpr int VK_W     = 'W';
constexpr int VK_A_KEY = 'A';
constexpr int VK_S     = 'S';
constexpr int VK_D     = 'D';
constexpr int VK_Z     = 'Z';
constexpr int VK_X     = 'X';
constexpr int VK_Q     = 'Q';

} // namespace keyboard

#endif // PET_KEYBOARD_H
