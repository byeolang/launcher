#include "launcher/flag/listFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(listFlag))

    me::listFlag(launcher& l): super(l) {}

    const nchar* me::getName() const { return "list"; }

    const nchar* me::getDescription() const { return "installed toolchains and the ones you can get."; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^list$"};
        return inner;
    }

    me::res me::_onTake(const flagArgs&) const { return _exit(_getLauncher().list()); }
}
