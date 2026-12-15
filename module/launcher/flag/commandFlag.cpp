#include "launcher/flag/commandFlag.hpp"

namespace by {

    BY(DEF_ME(commandFlag))

    me::commandFlag(const std::string& name, ncnt argCount, const std::string& description, launchRequest& req):
        _name(name), _argCount(argCount), _description(description), _regExpr{"^" + name + "$"}, _req(req) {}

    const nchar* me::getName() const { return _name.c_str(); }

    const nchar* me::getDescription() const { return _description.c_str(); }

    ncnt me::getArgCount() const { return _argCount; }

    const strings& me::_getRegExpr() const { return _regExpr; }

    me::res me::_onTake(const flagArgs& tray) const {
        WHEN(!_req.command.empty()) .ret((_req.error = "give one command at a time.", MATCH));
        _req.command = _name;
        if(_argCount > 0) _req.ver = tray[1];
        return MATCH;
    }
}
