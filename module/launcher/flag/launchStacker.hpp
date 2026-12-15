/** @file */
#pragma once

#include "launcher/flag/launchRequest.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief reads a command line meant for the launcher itself
     * @details only used when the first argument is a launcher command: anything else belongs to
     *          the toolchain, its options included, so no launcher option may take it.
     */
    class _nout launchStacker: public stacker {
        BY(ME(launchStacker, stacker))

    public:
        launchStacker(launchRequest& req);

    public:
        /** @return the command flag arg names, nullptr when arg isn't a launcher command. */
        const flag* getCommand(const std::string& arg) const;

    protected:
        void _initFlags(flags& tray) const override;

    private:
        launchRequest& _req;
    };
}
