#include "launcher/flag/toolchainFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(toolchainFlag))

    me::toolchainFlag(launcher& l): _launcher(l) {}

    const nchar* me::getName() const { return "[<program>] <args...>"; }

    const nchar* me::getDescription() const { return "anything else runs with the toolchain in use."; }

    me::res me::take(flagArgs& a, stacker& s) {
        flagArgs tray;
        tray.swap(a);
        return _onTake(tray, s);
    }

    const strings& me::_getRegExpr() const {
        static strings inner{".*"};
        return inner;
    }

    cmdResult me::run(const flagArgs& tray, stacker&) { return cmdResult::exit(_launcher.exec(tray)); }
}
