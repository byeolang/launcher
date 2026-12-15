/** @file */
#pragma once

#include "launcher/common.hpp"

#include <string>

namespace by {

    class stela;

    /**
     * @ingroup launcher
     * @brief config.stela beside the launcher: the active toolchain and where the list lives
     * @details save() rewrites only `toolchain`, so whatever else a user put in the file stays.
     */
    class _nout config {
        BY(ME(config))

    public:
        static const std::string DEFAULT_LIST_URL;

    public:
        config();

    public:
        /** @return false, reported, only when the file exists but can't be read. a missing file is empty. */
        nbool load(const std::string& path);
        nbool save(const std::string& path);

        /** @return the active toolchain's name, empty when none was chosen. */
        const std::string& getToolchain() const;
        void setToolchain(const std::string& name);
        const std::string& getListUrl() const;

    private:
        tstr<stela> _root;
        std::string _toolchain;
        std::string _listUrl;
    };
}
