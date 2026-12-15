/** @file */
#pragma once

#include "launcher/common.hpp"

#include <string>
#include <vector>

namespace by {

    /**
     * @ingroup launcher
     * @brief one downloadable toolchain, as toolchains.stela lists it
     */
    struct _nout release {
        /** @return `byeol-{ver}-{channel}-{arch}-{os}`, the zip, its top folder and the install folder. */
        static std::string makeName(const std::string& ver, const std::string& channel, const std::string& arch,
            const std::string& os);

        std::string name;
        /** `major.minor.patch` */
        std::string ver;
        std::string channel;
        std::string arch;
        std::string os;
        std::string url;
        /** lowercase hex */
        std::string sha256;
    };

    typedef std::vector<release> releases;
}
