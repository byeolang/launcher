/** @file */
#pragma once

#include "launcher/flag/commandFlag.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief `remove <version>`: deletes a toolchain
     */
    class removeFlag: public commandFlag {
        BY(ME(removeFlag, commandFlag))

    public:
        removeFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        ncnt getArgCount() const override;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray) const override;
    };
}
