/** @file */
#pragma once

#include "launcher/common.hpp"

#include <map>
#include <string>
#include <vector>

namespace by {

    class stela;
    typedef std::vector<std::string> args;

    /**
     * @ingroup launcher
     * @brief an installed toolchain folder, read from its toolchain.stela
     * @details the manifest names every program of the bundle:
     * @code
     *  def header
     *      schemaVer := 1
     *      ver := 0.2.13
     *      arch := "x64"
     *      os := "linux"
     *  def byeol
     *      path := "./byeol"
     * @endcode
     */
    class _nout toolchain {
        BY(ME(toolchain))

    public:
        static constexpr nint SCHEMA_VER = 1;
        static constexpr const nchar* MANIFEST = "toolchain.stela";
        /** the program every argument goes to when it names no other. */
        static constexpr const nchar* CORE = "byeol";

    public:
        /** @return false, reported, when dir doesn't hold a toolchain this launcher can run. */
        nbool load(const std::string& dir);

        const std::string& getDir() const;
        /** @return `major.minor.patch` */
        const std::string& getVer() const;
        const std::string& getArch() const;
        const std::string& getOs() const;
        nbool has(const std::string& program) const;

        /** @return the program's exit code. */
        nint run(const std::string& program, const args& a) const;

    private:
        nbool _loadPrograms(stela& root);

    private:
        std::string _dir;
        std::string _ver;
        std::string _arch;
        std::string _os;
        std::map<std::string, std::string> _programs;
    };
} // namespace by
