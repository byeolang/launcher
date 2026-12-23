#include "launcher/flag/removeFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(removeFlag))

    me::removeFlag(launcher& l): super(l) {}

    const nchar* me::getName() const { return "remove <version>"; }

    const nchar* me::getDescription() const { return "deletes an installed toolchain that isn't in use."; }

    ncnt me::getArgCount() const { return 1; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^remove$"};
        return inner;
    }

    me::res me::_onTake(const flagArgs& tray) const { return _exit(_getLauncher().remove(tray[1])); }
}
