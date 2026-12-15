/** @file */
#pragma once

#include "launcher/common.hpp"

#include <string>

namespace by {

    /**
     * @ingroup launcher
     * @brief the arch and os words a toolchain name uses for this build
     * @details decided at compile time: a launcher binary is built per platform, so the
     *          toolchain it should fetch is the one built for the same platform.
     */
    class _nout platform {
        BY(ME(platform))

    public:
        /** @return `x64` or `arm64`, empty on any other cpu. */
        static const std::string& getArch();
        /** @return `linux`, `macos` or `win`. */
        static const std::string& getOs();
    };
}
