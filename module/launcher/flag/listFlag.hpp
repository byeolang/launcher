/** @file */
#pragma once

#include "launcher/flag/commandFlag.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief `list`: shows the toolchains
     */
    class listFlag: public commandFlag {
        BY(ME(listFlag, commandFlag))

    public:
        listFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray) const override;
    };
}
