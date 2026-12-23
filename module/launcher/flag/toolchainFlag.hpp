/** @file */
#pragma once

#include "launcher/common.hpp"

namespace by {

    class launcher;

    /**
     * @ingroup launcher
     * @brief hands a line that isn't the launcher's to the toolchain in use
     * @details matches anything, so it has to be the last flag. it takes the whole line: an
     *          option in it belongs to the toolchain, even one the launcher also has.
     */
    class toolchainFlag: public command {
        BY(ME(toolchainFlag, command))

    public:
        toolchainFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        res take(flagArgs& a, stacker& s) override;
        cmdResult run(const flagArgs& tray, stacker& s) override;

    protected:
        const strings& _getRegExpr() const override;

    private:
        launcher& _launcher;
    };
}
