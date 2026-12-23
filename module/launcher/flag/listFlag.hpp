/** @file */
#pragma once

#include "launcher/common.hpp"

namespace by {

    class launcher;

    /**
     * @ingroup launcher
     * @brief `list`: shows the toolchains
     */
    class listFlag: public command {
        BY(ME(listFlag, command))

    public:
        listFlag(launcher& l);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        cmdResult run(const flagArgs& tray, stacker& s) override;

    protected:
        const strings& _getRegExpr() const override;

    private:
        launcher& _launcher;
    };
}
