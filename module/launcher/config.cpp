#include "launcher/config.hpp"
#include "launcher/report.hpp"

#include <stela/ast/defStela.hpp>
#include <stela/ast/strStela.hpp>
#include <stela/parser/stelaParser.hpp>
#include <stela/visitor/writer/stelaWriter.hpp>

#include <filesystem>

namespace by {

    BY(DEF_ME(config))

    namespace {
        constexpr const nchar* KEY_TOOLCHAIN = "toolchain";
        constexpr const nchar* KEY_LIST_URL = "listUrl";
    }

    const std::string me::DEFAULT_LIST_URL = "https://raw.githubusercontent.com/byeolang/index/main/toolchains.stela";

    // parsing nothing gives no root, so a launcher without config.stela builds its own to save.
    me::config(): _root(new defStela("root")) {}

    nbool me::load(const std::string& path) {
        std::error_code ec;
        WHEN(!std::filesystem::exists(path, ec)) .ret(true);

        tstr<stela> root = stelaParser().parseFromFile(path);
        WHEN(!root) .ret(report::fail("can't read %s; fix or delete it.", path.c_str()));
        _root = root;
        _toolchain = _root->sub(KEY_TOOLCHAIN).asStr();
        _listUrl = _root->sub(KEY_LIST_URL).asStr();
        return true;
    }

    nbool me::save(const std::string& path) {
        _root->del(KEY_TOOLCHAIN);
        _root->put(*new strStela(_toolchain, KEY_TOOLCHAIN));
        WHEN(!stelaWriter().writeFile(*_root, path)) .ret(report::fail("can't write %s.", path.c_str()));
        return true;
    }

    const std::string& me::getToolchain() const { return _toolchain; }

    void me::setToolchain(const std::string& name) { _toolchain = name; }

    const std::string& me::getListUrl() const { return _listUrl.empty() ? DEFAULT_LIST_URL : _listUrl; }
} // namespace by
