/** @file */
#pragma once

#include "launcher/flag/commandFlag.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief hands a line that isn't the launcher's to the toolchain in use
     * @details matches anything, so it has to be the last flag. it takes the whole line: an
     *          option in it belongs to the toolchain, even one the launcher also has.
     */
    class toolchainFlag: public commandFlag {
        BY(ME(toolchainFlag, commandFlag))

    public:
        toolchainFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        res take(flagArgs& a, stacker& s) override;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray) const override;
    };
}
