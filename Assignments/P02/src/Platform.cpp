// Platform.cpp

#include "Platform.h"

#include <cstdlib>     // std::system

// TODO: build the right command for the operating system, using
    //   #if defined(_WIN32) / #elif defined(__APPLE__) / #else / #endif
    // then run it with std::system(cmd.c_str()). See the README.
bool openInDefaultViewer(const std::string& path) {
#if defined(_WIN32)
    std::string cmd = "start \"\" \"" + path + "\"";
#elif defined(__APPLE__)
    std::string cmd = "open \"" + path + "\"";
#else
    std::string cmd = "xdg-open \"" + path + "\" >/dev/null 2>&1";
#endif
    return std::system(cmd.c_str()) == 0;
}
