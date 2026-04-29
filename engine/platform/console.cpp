#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "console.h"
#include <string>
#include <vector>
#include <cstdio>

namespace {

static HANDLE hStdout = INVALID_HANDLE_VALUE;
static HANDLE hStdin = INVALID_HANDLE_VALUE;
static DWORD originalMode = 0;
static DWORD originalInputMode = 0;
static UINT originalCP = 0;
static UINT originalInputCP = 0;
static bool isInitialized = false;
static bool hasOriginalOutputMode = false;
static bool hasOriginalInputMode = false;

void restore_console_state() {
    if (!isInitialized) return;

    // Reset everything: Colors, Cursor, Alt Buffer, Mouse Tracking
    printf("\033[0m\033[?25h\033[?1049l\033[?1000l\033[?1002l\033[?1003l\033[?1015l\033[?1006l\033[2J\033[H");
    fflush(stdout);

    if (hStdin != INVALID_HANDLE_VALUE && hasOriginalInputMode) {
        FlushConsoleInputBuffer(hStdin);
        SetConsoleMode(hStdin, originalInputMode);
    }
    if (hStdout != INVALID_HANDLE_VALUE && hasOriginalOutputMode) {
        SetConsoleMode(hStdout, originalMode);
    }
    if (originalCP != 0) SetConsoleOutputCP(originalCP);
    if (originalInputCP != 0) SetConsoleCP(originalInputCP);

    isInitialized = false;
}

BOOL WINAPI ctrl_handler(DWORD) {
    restore_console_state();
    return FALSE;
}

} // namespace

namespace console {

void initialize() {
    if (isInitialized) return;

    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    hStdin = GetStdHandle(STD_INPUT_HANDLE);

    if (hStdout != INVALID_HANDLE_VALUE) {
        hasOriginalOutputMode = GetConsoleMode(hStdout, &originalMode) != 0;
        if (hasOriginalOutputMode) {
            SetConsoleMode(hStdout, originalMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }

    if (hStdin != INVALID_HANDLE_VALUE) {
        hasOriginalInputMode = GetConsoleMode(hStdin, &originalInputMode) != 0;
        if (hasOriginalInputMode) {
            // Disable ECHO, LINE_INPUT (for raw keys), and QUICK_EDIT (prevents mouse selection freezing the app)
            DWORD newMode = originalInputMode & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_QUICK_EDIT_MODE);
            newMode |= ENABLE_EXTENDED_FLAGS; // Required to change QuickEdit
            SetConsoleMode(hStdin, newMode);
        }
    }

    originalCP = GetConsoleOutputCP();
    originalInputCP = GetConsoleCP();
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    atexit(restore_console_state);
    SetConsoleCtrlHandler(ctrl_handler, TRUE);
    isInitialized = true;

    printf("\033[?25l");
    printf("\033[2J\033[H");
    fflush(stdout);
}

void shutdown() {
    restore_console_state();
}

int get_width() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hStdout, &csbi)) {
        return csbi.srWindow.Right - csbi.srWindow.Left + 1;
    }
    return 80;
}

int get_height() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hStdout, &csbi)) {
        return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
    return 24;
}

int get_pixel_width() {
    HWND hwnd = GetConsoleWindow();
    RECT rect;
    if (GetClientRect(hwnd, &rect)) {
        return rect.right - rect.left;
    }
    return 800;
}

int get_pixel_height() {
    HWND hwnd = GetConsoleWindow();
    RECT rect;
    if (GetClientRect(hwnd, &rect)) {
        return rect.bottom - rect.top;
    }
    return 600;
}

void write_output(const char* data, int len) {
    if (hStdout == INVALID_HANDLE_VALUE || len <= 0) return;

    const int wide_len = MultiByteToWideChar(CP_UTF8, 0, data, len, nullptr, 0);
    if (wide_len <= 0) return;

    std::vector<wchar_t> wide(static_cast<size_t>(wide_len));
    MultiByteToWideChar(CP_UTF8, 0, data, len, wide.data(), wide_len);

    DWORD written = 0;
    WriteConsoleW(hStdout, wide.data(), wide_len, &written, nullptr);
}

void write_output(const std::string& s) {
    write_output(s.data(), (int)s.size());
}

void flush() {
    fflush(stdout);
}

} // namespace console