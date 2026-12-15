/** @file */
#pragma once

#include "launcher/common.hpp"
#include <indep/helper/platformAPI.hpp>

#include <iostream>

namespace by {

    /**
     * @ingroup launcher
     * @brief what the launcher itself tells its user
     * @details clog adds file and line for developers; a command line user only needs the
     *          message.
     */
    class _nout report {
        BY(ME(report))

    public:
        /** @return false, so a failing path can end with `.ret(report::fail(...))`. */
        template <typename... Ts> static nbool fail(const nchar* fmt, const Ts&... args) {
            std::cerr << "byeol: " << platformAPI::format(fmt, args...) << "\n";
            return false;
        }

        template <typename... Ts> static void info(const nchar* fmt, const Ts&... args) {
            std::cout << platformAPI::format(fmt, args...) << std::endl;
        }
    };
}
