/** @file */
#pragma once

#include "launcher/config.hpp"
#include "launcher/toolchain/toolchain.hpp"

namespace by {

    class catalog;
    class downloadable;

    /**
     * @ingroup launcher
     * @brief manages toolchains and runs their programs
     * @details home is the launcher's own folder. it holds config.stela and toolchains/.
     *          it knows nothing of the command line: @ref launchStacker reads that and calls this.
     * @code
     *  curlDownloader net;
     *  launcher l(home, net);
     *  WHEN(!l.load()) .ret(1);
     *  return launchStacker(l).run(args);
     * @endcode
     *
     * the functions that give a nint tell the user what happened, and return the exit code for the
     * process.
     */
    class launcher {
        BY(ME(launcher))

    public:
        static constexpr const nchar* TOOLCHAINS = "toolchains";
        static constexpr const nchar* CONFIG = "config.stela";

    public:
        launcher(const std::string& home, downloadable& from);

    public:
        /** reads config.stela. call it before anything else. @return false when it is broken. */
        nbool load();

        nint list();
        /**
         * @param spec `0.2.13` for a release, `0.2.13-stable` for another channel.
         * @details uses it only when none is in use, so it never changes the active one.
         */
        nint install(const std::string& spec);
        nint use(const std::string& spec);
        /** refuses the toolchain in use, so the launcher always has one to run. */
        nint remove(const std::string& spec);
        /** installs the latest release first when there is none, then does @ref runToolchain. */
        nint exec(const args& a);
        /** runs the program a[0] names, or the core with all of a. */
        nint runToolchain(const args& a);

        /** @return the name of the toolchain in use, empty when none is. */
        const std::string& getToolchain() const;

    private:
        std::string _getToolchainsDir() const;
        std::string _getConfigPath() const;
        std::vector<std::string> _getInstalled() const;
        nbool _fetch(catalog& out);
        nbool _installLatest();

    private:
        std::string _home;
        downloadable& _from;
        config _config;
    };
} // namespace by
