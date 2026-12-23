/** @file */
#pragma once

#include "launcher/flag/commandFlag.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief `-h` and `--help`: the launcher's commands, then the toolchain's own help
     * @details the same words the core's help takes, so a user asks one `byeol` for both.
     */
    class helpFlag: public commandFlag {
        BY(ME(helpFlag, commandFlag))

    public:
        helpFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray) const override;
    };
}
