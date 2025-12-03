#include "platform_console.h"

#if defined(_WIN32)
#include <windows.h>
void configure_console() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
#include <clocale>
void configure_console() { std::setlocale(LC_ALL, ""); }
#endif
