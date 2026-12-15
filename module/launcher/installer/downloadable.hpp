/** @file */
#pragma once

#include "launcher/common.hpp"

#include <string>

namespace by {

    /**
     * @ingroup launcher
     * @brief where the launcher gets the list and the zips from
     * @details an interface so tests can serve files without a network.
     */
    class _nout downloadable {
    public:
        virtual ~downloadable() = default;

    public:
        /** @return false, reported, when the transfer fails. */
        virtual nbool getStr(const std::string& url, std::string& out) = 0;
        /** @return false, reported, when the transfer fails. path doesn't exist then. */
        virtual nbool getFile(const std::string& url, const std::string& path) = 0;
    };
}
