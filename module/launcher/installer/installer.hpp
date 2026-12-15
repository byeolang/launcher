/** @file */
#pragma once

#include "launcher/catalog/release.hpp"

namespace by {

    class downloadable;

    /**
     * @ingroup launcher
     * @brief puts one release into the toolchains folder
     * @details works in a `.tmp-*` folder beside the installed ones and moves the result in
     *          only after every check passed, so a failed or cut install leaves no toolchain
     *          folder behind. the `.tmp-*` folder is removed either way.
     */
    class _nout installer {
        BY(ME(installer))

    public:
        installer(downloadable& from);

    public:
        /** @return false, reported, when the release can't be installed. true when it already was. */
        nbool install(const release& r, const std::string& toolchainsDir);

    private:
        nbool _installIn(const release& r, const std::string& tmp, const std::string& target);

    private:
        downloadable& _from;
    };
}
