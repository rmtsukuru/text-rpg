#include "system.h"

#if defined(_WIN32) || defined(WIN32)
#include <windows.h>
#define CONFIG_WINDOWS 1
#endif

// From https://www.reddit.com/r/cprogramming/comments/oo655w/printing_unicode_characters_in_c/
void configureTextEncoding() {
    #ifdef CONFIG_WINDOWS
    SetConsoleOutputCP(CP_UTF8);
    #endif
    // Otherwise do nothing, UTF-8 should be default on Mac/UNIX.
}

