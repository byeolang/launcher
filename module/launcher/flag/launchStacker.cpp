#include "launcher/flag/launchStacker.hpp"
#include "launcher/flag/launchHelpFlag.hpp"
#include "launcher/flag/installFlag.hpp"
#include "launcher/flag/listFlag.hpp"
#include "launcher/flag/removeFlag.hpp"
#include "launcher/flag/toolchainFlag.hpp"
#include "launcher/flag/useFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(launchStacker))

    me::launchStacker(launcher& l): super("byeol"), _launcher(l) {}

    void me::_initFlags(flags& tray) const {
        tray.push_back(new listFlag(_launcher));
        tray.push_back(new installFlag(_launcher));
        tray.push_back(new useFlag(_launcher));
        tray.push_back(new removeFlag(_launcher));
        tray.push_back(new launchHelpFlag(_launcher));
        // super is left out: its options belong to the core here.
        // it matches anything, so it stays last.
        tray.push_back(new toolchainFlag(_launcher));
    }

    cmdResult me::_onNoCommand() { return cmdResult::exit(_launcher.exec({})); }
}
