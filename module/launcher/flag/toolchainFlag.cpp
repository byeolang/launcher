#include "launcher/flag/toolchainFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(toolchainFlag))

    me::toolchainFlag(launcher& l): super(l) {}

    const nchar* me::getName() const { return "[<program>] <args...>"; }

    const nchar* me::getDescription() const { return "anything else runs with the toolchain in use."; }

    me::res me::take(flagArgs& a, stacker&) {
        flagArgs tray;
        tray.swap(a);
        return _onTake(tray);
    }

    const strings& me::_getRegExpr() const {
        static strings inner{".*"};
        return inner;
    }

    me::res me::_onTake(const flagArgs& tray) const { return _exit(_getLauncher().exec(tray)); }
}
