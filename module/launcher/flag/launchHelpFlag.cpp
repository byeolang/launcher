#include "launcher/flag/launchHelpFlag.hpp"
#include "launcher/launcher.hpp"
#include "launcher/report.hpp"

namespace by {

    BY(DEF_ME(launchHelpFlag))

    me::launchHelpFlag(launcher& l): _launcher(l) {}

    const nchar* me::getDescription() const { return "this help, then the help of the toolchain in use."; }

    const strings& me::_getRegExpr() const {
        // whole words only: any other line belongs to the toolchain.
        static strings inner{"^-h$", "^--help$"};
        return inner;
    }

    cmdResult me::run(const flagArgs& tray, stacker& s) {
        report::info("%s", super::run(tray, s).getMessage().c_str());

        // help shouldn't download anything, so it doesn't install the latest like exec() does.
        const std::string& name = _launcher.getToolchain();
        WHEN(name.empty())
            .ret((report::info("no toolchain is in use; `byeol use <version>` adds its help here."),
                cmdResult::success()));
        report::info("%s:", name.c_str());
        return cmdResult::exit(_launcher.runToolchain(tray));
    }
}
