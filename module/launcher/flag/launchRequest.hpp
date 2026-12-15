/** @file */
#pragma once

#include "launcher/common.hpp"

#include <string>

namespace by {

    /**
     * @ingroup launcher
     * @brief what the flags read from a launcher command line
     * @details flags only record into this; the launcher acts once every argument was read,
     *          so an option after the command still applies to it.
     */
    struct _nout launchRequest {
        std::string command;
        /** the `<version>` of install and use. */
        std::string ver;
        /** set when the arguments don't form one request. */
        std::string error;
    };
}
