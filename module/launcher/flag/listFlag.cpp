#include "launcher/flag/listFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(listFlag))

    me::listFlag(launcher& l): _launcher(l) {}

    const nchar* me::getName() const { return "list"; }

    const nchar* me::getDescription() const { return "installed toolchains and the ones you can get."; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^list$"};
        return inner;
    }

    cmdResult me::run(const flagArgs&, stacker&) { return cmdResult::exit(_launcher.list()); }
}
