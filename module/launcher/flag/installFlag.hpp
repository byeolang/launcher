/** @file */
#pragma once

#include "launcher/flag/commandFlag.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief `install <version>`: gets a toolchain
     */
    class installFlag: public commandFlag {
        BY(ME(installFlag, commandFlag))

    public:
        installFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        ncnt getArgCount() const override;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray) const override;
    };
}
