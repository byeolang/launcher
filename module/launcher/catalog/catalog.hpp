/** @file */
#pragma once

#include "launcher/catalog/release.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief the toolchains.stela list of every downloadable toolchain
     * @details an entry whose name doesn't match its own fields, or that misses one, is left
     *          out rather than failing the list: one bad entry written by hand shouldn't stop
     *          every install.
     * @code
     *  catalog c;
     *  WHEN(!c.parse(src)).ret(false);
     *  const release& r = c.find("0.2.13", "release", platform::getArch(), platform::getOs()) OR.ret(false);
     * @endcode
     */
    class _nout catalog {
        BY(ME(catalog))

    public:
        /** the newest toolchains.stela format this launcher reads. */
        static constexpr nint SCHEMA_VER = 1;

    public:
        /** @return false, reported, when src isn't a list this launcher can read. */
        nbool parse(const std::string& src);

        const releases& getAll() const;
        releases getFor(const std::string& arch, const std::string& os) const;
        /** @return nullptr when there is no such toolchain for that platform. */
        const release* find(const std::string& ver, const std::string& channel, const std::string& arch,
            const std::string& os) const;
        /** @return the highest version of channel for that platform, nullptr if none. */
        const release* getLatest(const std::string& channel, const std::string& arch, const std::string& os) const;

    private:
        releases _releases;
    };
}
