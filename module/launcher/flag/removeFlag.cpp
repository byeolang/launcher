#include "launcher/flag/removeFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(removeFlag))

    me::removeFlag(launcher& l): _launcher(l) {}

    const nchar* me::getName() const { return "remove <version>"; }

    const nchar* me::getDescription() const { return "deletes an installed toolchain that isn't in use."; }

    ncnt me::getArgCount() const { return 1; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^remove$"};
        return inner;
    }

    cmdResult me::run(const flagArgs& tray, stacker&) { return cmdResult::exit(_launcher.remove(tray[1])); }
}
