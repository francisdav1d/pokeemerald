#ifndef PET_CONSOLE_H
#define PET_CONSOLE_H

#include <string>

// Platform layer: Windows terminal setup and teardown.
// This is the ONLY file that should heavily depend on windows.h.

namespace console {
    // Initialize the terminal: enable ANSI/VT, hide cursor, set UTF-8
    void initialize();

    // Restore terminal to original state
    void shutdown();

    // Get terminal dimensions
    int get_width();
    int get_height();
    int get_pixel_width();
    int get_pixel_height();

    // Write a string directly to stdout (fast path)
    void write_output(const char* data, int len);
    void write_output(const std::string& s);

    // Flush stdout
    void flush();
}

#endif // PET_CONSOLE_H
