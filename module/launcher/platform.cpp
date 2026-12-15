#include "launcher/platform.hpp"

namespace by {

    BY(DEF_ME(platform))

    const std::string& me::getArch() {
#if defined(__x86_64__) || defined(_M_X64)
        static const std::string inner = "x64";
#elif defined(__aarch64__) || defined(_M_ARM64)
        static const std::string inner = "arm64";
#else
        static const std::string inner;
#endif
        return inner;
    }

    const std::string& me::getOs() {
#if defined(_WIN32)
        static const std::string inner = "win";
#elif defined(__APPLE__)
        static const std::string inner = "macos";
#else
        static const std::string inner = "linux";
#endif
        return inner;
    }
}
