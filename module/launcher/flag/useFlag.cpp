#include "launcher/flag/useFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(useFlag))

    me::useFlag(launcher& l): _launcher(l) {}

    const nchar* me::getName() const { return "use <version>"; }

    const nchar* me::getDescription() const { return "makes an installed toolchain the active one."; }

    ncnt me::getArgCount() const { return 1; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^use$"};
        return inner;
    }

    cmdResult me::run(const flagArgs& tray, stacker&) { return cmdResult::exit(_launcher.use(tray[1])); }
}
