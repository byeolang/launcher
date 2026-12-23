#include "launcher/flag/commandFlag.hpp"
#include "launcher/launcher.hpp"
#include "launcher/report.hpp"

namespace by {

    BY(DEF_ME(commandFlag))

    me::commandFlag(launcher& l): _launcher(l) {}

    me::res me::take(flagArgs& a, stacker& s) {
        WHEN(!canTake(a[0])) .ret(NOT_MATCH);
        WHEN(a.size() != 1 + getArgCount()) .ret((report::fail("usage: byeol %s", getName()), _exit(2)));
        return super::take(a, s);
    }

    launcher& me::_getLauncher() const { return _launcher; }

    me::res me::_exit(nint code) const {
        _launcher.setExitCode(code);
        return EXIT_PROGRAM;
    }
}
