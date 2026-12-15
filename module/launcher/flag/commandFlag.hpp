/** @file */
#pragma once

#include "launcher/flag/launchRequest.hpp"

namespace by {

    /**
     * @ingroup launcher
     * @brief a launcher command such as `install <version>`
     */
    class _nout commandFlag: public flag {
        BY(ME(commandFlag, flag))

    public:
        /** @param argCount how many arguments follow the command name. */
        commandFlag(const std::string& name, ncnt argCount, const std::string& description, launchRequest& req);

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        ncnt getArgCount() const override;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray) const override;

    private:
        std::string _name;
        ncnt _argCount;
        std::string _description;
        strings _regExpr;
        launchRequest& _req;
    };
}
