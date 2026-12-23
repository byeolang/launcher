/** @file */
#pragma once

#include "launcher/common.hpp"

namespace by {

    class launcher;

    /**
     * @ingroup launcher
     * @brief base of the flags that each run one command of the launcher
     * @details a command owns the whole line, so what it doesn't take is refused before it runs.
     */
    class commandFlag: public flag {
        BY(ME(commandFlag, flag))

    public:
        commandFlag(launcher& l);

    public:
        res take(flagArgs& a, stacker& s) override;

    protected:
        launcher& _getLauncher() const;
        /** ends the launcher with code. */
        res _exit(nint code) const;

    private:
        launcher& _launcher;
    };
}
