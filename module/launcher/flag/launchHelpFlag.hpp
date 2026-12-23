/** @file */
#pragma once

#include "launcher/common.hpp"

namespace by {

    class launcher;

    /**
     * @ingroup launcher
     * @brief `-h` and `--help`: the launcher's commands, then the toolchain's own help
     * @details the same words the core's help takes, so a user asks one `byeol` for both.
     */
    class launchHelpFlag: public helpFlag {
        BY(ME(launchHelpFlag, helpFlag))

    public:
        launchHelpFlag(launcher& l);

    public:
        const nchar* getDescription() const override;
        cmdResult run(const flagArgs& tray, stacker& s) override;

    protected:
        const strings& _getRegExpr() const override;

    private:
        launcher& _launcher;
    };
}
