#include "launcher/flag/launchStacker.hpp"
#include "launcher/flag/commandFlag.hpp"
#include "launcher/flag/helpFlag.hpp"

namespace by {

    BY(DEF_ME(launchStacker))

    me::launchStacker(launchRequest& req): _req(req) {}

    const flag* me::getCommand(const std::string& arg) const {
        for(const flag* f: getFlags())
            WHEN(dynamic_cast<const commandFlag*>(f) && f->canTake(arg)) .ret(f);
        return nullptr;
    }

    void me::_initFlags(flags& tray) const {
        tray.push_back(new commandFlag("list", 0, "installed toolchains and the ones you can get.", _req));
        tray.push_back(new commandFlag("install", 1, "gets a toolchain: 0.2.13, or 0.2.13-stable.", _req));
        tray.push_back(new commandFlag("use", 1, "makes an installed toolchain the active one.", _req));
        tray.push_back(new commandFlag("remove", 1, "deletes an installed toolchain that isn't in use.", _req));
        tray.push_back(new helpFlag(_req));
    }
}
