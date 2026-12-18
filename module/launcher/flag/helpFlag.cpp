#include "launcher/flag/helpFlag.hpp"

namespace by {

    BY(DEF_ME(helpFlag))

    me::helpFlag(launchRequest& req): super(NAME, 0, "this help, then the help of the toolchain in use.", req) {}

    const nchar* me::getName() const { return "-h, --help"; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^-h$", "^--help$"};
        return inner;
    }
}
