#include "launcher/flag/helpFlag.hpp"
#include "launcher/launcher.hpp"
#include "launcher/report.hpp"

namespace by {

    BY(DEF_ME(helpFlag))

    me::helpFlag(launcher& l): super(l) {}

    const nchar* me::getName() const { return "-h, --help"; }

    const nchar* me::getDescription() const { return "this help, then the help of the toolchain in use."; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^-h$", "^--help$"};
        return inner;
    }

    me::res me::_onTake(const flagArgs& tray) const {
        report::info("usage: byeol <command>\n\ncommands:");
        for(const flag* f: _getLauncher().getFlags())
            report::info("  %-24s%s", f->getName(), f->getDescription());

        // help shouldn't download anything, so it doesn't install the latest like exec() does.
        const std::string& name = _getLauncher().getToolchain();
        WHEN(name.empty())
            .ret((report::info("\nno toolchain is in use; `byeol use <version>` adds its help here."), _exit(0)));
        report::info("\n%s:", name.c_str());
        return _exit(_getLauncher().runToolchain(tray));
    }
}
