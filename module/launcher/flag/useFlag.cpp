#include "launcher/flag/useFlag.hpp"
#include "launcher/launcher.hpp"

namespace by {

    BY(DEF_ME(useFlag))

    me::useFlag(launcher& l): super(l) {}

    const nchar* me::getName() const { return "use <version>"; }

    const nchar* me::getDescription() const { return "makes an installed toolchain the active one."; }

    ncnt me::getArgCount() const { return 1; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^use$"};
        return inner;
    }

    me::res me::_onTake(const flagArgs& tray) const { return _exit(_getLauncher().use(tray[1])); }
}
