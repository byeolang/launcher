/** @file */
#pragma once

#include "launcher/common.hpp"

namespace by {

    class launcher;

    /**
     * @ingroup launcher
     * @brief `use <version>`: picks the toolchain to run
     */
    class useFlag: public command {
        BY(ME(useFlag, command))

    public:
        useFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        ncnt getArgCount() const override;
        cmdResult run(const flagArgs& tray, stacker& s) override;

    protected:
        const strings& _getRegExpr() const override;

    private:
        launcher& _launcher;
    };
}
