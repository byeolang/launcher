/** @file */
#pragma once

#include "launcher/common.hpp"

namespace by {

    class launcher;

    /**
     * @ingroup launcher
     * @brief the commands `byeol` takes, one flag for each
     */
    class launchStacker: public stacker {
        BY(ME(launchStacker, stacker))

    public:
        launchStacker(launcher& l);

    protected:
        void _initFlags(flags& tray) const override;
        cmdResult _onNoCommand() override;

    private:
        launcher& _launcher;
    };
}
