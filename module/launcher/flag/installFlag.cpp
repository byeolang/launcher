#include "launcher/flag/installFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(installFlag))

    me::installFlag(launcher& l): _launcher(l) {}

    const nchar* me::getName() const { return "install <version>"; }

    const nchar* me::getDescription() const { return "gets a toolchain: 0.2.13, or 0.2.13-stable."; }

    ncnt me::getArgCount() const { return 1; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^install$"};
        return inner;
    }

    cmdResult me::run(const flagArgs& tray, stacker&) { return cmdResult::exit(_launcher.install(tray[1])); }
}
