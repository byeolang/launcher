#include "launcher/launcher.hpp"
#include "launcher/catalog/catalog.hpp"
#include "launcher/flag/helpFlag.hpp"
#include "launcher/flag/launchStacker.hpp"
#include "launcher/installer/downloadable.hpp"
#include "launcher/installer/installer.hpp"
#include "launcher/platform.hpp"
#include "launcher/report.hpp"

#include <stela/ast/verStela.hpp>

#include <algorithm>
#include <filesystem>
#include <map>
#include <regex>

namespace by {

    BY(DEF_ME(launcher))

    namespace fs = std::filesystem;

    namespace {
        constexpr const nchar* DEFAULT_CHANNEL = "release";

        nbool _parseSpec(const std::string& spec, std::string& ver, std::string& channel) {
            static const std::regex FORM("([0-9]+\\.[0-9]+\\.[0-9]+)(-([a-z0-9]+))?");
            std::smatch m;
            WHEN(!std::regex_match(spec, m, FORM))
                .ret(report::fail("`%s` isn't a version like 0.2.13 or 0.2.13-stable.", spec.c_str()));
            ver = m[1];
            channel = m[3].matched ? std::string(m[3]) : DEFAULT_CHANNEL;
            return true;
        }

        std::string _toSpec(const std::string& ver, const std::string& channel) {
            return channel == DEFAULT_CHANNEL ? ver : ver + "-" + channel;
        }

        std::string _toSpec(const release& r) { return _toSpec(r.ver, r.channel); }

        nbool _parseName(const std::string& name, std::string& ver, std::string& channel) {
            static const std::regex FORM("byeol-([0-9]+\\.[0-9]+\\.[0-9]+)-([a-z0-9]+)-.+");
            std::smatch m;
            WHEN(!std::regex_match(name, m, FORM)) .ret(false);
            ver = m[1];
            channel = m[2];
            return true;
        }

        struct listRow {
            std::string name;
            std::string ver;
            std::string channel;
            nbool installed;
        };

        std::string _getNameOf(const std::string& ver, const std::string& channel) {
            return release::makeName(ver, channel, platform::getArch(), platform::getOs());
        }

        nint _usage(const std::string& command) {
            report::fail("usage: byeol %s <version>", command.c_str());
            return 2;
        }

        nint _fail(const nchar* fmt, const std::string& arg) {
            report::fail(fmt, arg.c_str());
            return 2;
        }
    } // namespace

    me::launcher(const std::string& home, downloadable& from): _home(home), _from(from) {}

    nint me::run(const args& a) {
        WHEN(!_config.load(_getConfigPath())) .ret(1);
        launchRequest req;
        launchStacker stack(req);
        // only a launcher command at the front makes the line ours; the rest goes to the toolchain.
        const flag& command = (a.empty() ? nullptr : stack.getCommand(a[0])) OR.ret(exec(a));
        WHEN(a.size() < 1 + command.getArgCount()) .ret(_usage(a[0]));

        flagArgs rest(a);
        stack.take(rest);
        WHEN(!rest.empty()) .ret(_fail("unexpected `%s`.", rest[0]));
        WHEN(!req.error.empty()) .ret(_fail("%s", req.error));
        WHEN(req.command == "list") .ret(list());
        WHEN(req.command == "install") .ret(install(req.ver));
        WHEN(req.command == "remove") .ret(remove(req.ver));
        WHEN(req.command == helpFlag::NAME) .ret(help(stack, a));
        return use(req.ver);
    }

    nint me::list() {
        std::map<std::string, listRow> rows;
        for(const std::string& name: _getInstalled()) {
            std::string ver, channel;
            if(_parseName(name, ver, channel)) rows[name] = {name, ver, channel, true};
        }
        catalog list;
        nbool online = _fetch(list);
        if(online)
            for(const release& r: list.getFor(platform::getArch(), platform::getOs()))
                rows.emplace(r.name, listRow{r.name, r.ver, r.channel, false});

        std::vector<listRow> sorted;
        for(const auto& e: rows)
            sorted.push_back(e.second);
        std::sort(sorted.begin(), sorted.end(), [](const listRow& a, const listRow& b) {
            WHEN(a.ver != b.ver) .ret(verStela(a.ver) > verStela(b.ver));
            return a.channel < b.channel;
        });

        report::info("toolchains for %s-%s:", platform::getArch().c_str(), platform::getOs().c_str());
        if(!online) report::info("  (can't get the list; showing the installed ones)");
        if(sorted.empty()) report::info("  (none)");
        for(const listRow& r: sorted)
            report::info("%s %-16s%s", r.name == _config.getToolchain() ? "*" : " ", _toSpec(r.ver, r.channel).c_str(),
                r.installed ? "installed" : "");
        return 0;
    }

    nint me::install(const std::string& spec) {
        std::string ver, channel;
        WHEN(!_parseSpec(spec, ver, channel)) .ret(2);
        if(fs::exists(fs::path(_getToolchainsDir()) / _getNameOf(ver, channel)))
            report::info("%s is already installed.", spec.c_str());
        else {
            catalog list;
            WHEN(!_fetch(list)) .ret(1);
            const release& found = list.find(ver, channel, platform::getArch(), platform::getOs()) OR_DO {
                report::fail("no toolchain %s for %s-%s.", spec.c_str(), platform::getArch().c_str(),
                    platform::getOs().c_str());
                return 1;
            };
            WHEN(!installer(_from).install(found, _getToolchainsDir())) .ret(1);
        }
        // the first one would otherwise sit unused until `byeol use`, and nothing could run.
        WHEN(_config.getToolchain().empty()) .ret(use(spec));
        return 0;
    }

    nint me::use(const std::string& spec) {
        std::string ver, channel;
        WHEN(!_parseSpec(spec, ver, channel)) .ret(2);
        const std::string name = _getNameOf(ver, channel);
        toolchain chain;
        WHEN(!fs::exists(fs::path(_getToolchainsDir()) / name))
            .ret((report::fail("%s isn't installed; run `byeol install %s` first.", spec.c_str(), spec.c_str()), 1));
        WHEN(!chain.load((fs::path(_getToolchainsDir()) / name).string())) .ret(1);

        _config.setToolchain(name);
        WHEN(!_config.save(_getConfigPath())) .ret(1);
        report::info("using %s", name.c_str());
        return 0;
    }

    nint me::remove(const std::string& spec) {
        std::string ver, channel;
        WHEN(!_parseSpec(spec, ver, channel)) .ret(2);
        const std::string name = _getNameOf(ver, channel);
        const fs::path dir = fs::path(_getToolchainsDir()) / name;
        WHEN(!fs::exists(dir)) .ret((report::fail("%s isn't installed.", spec.c_str()), 1));
        WHEN(name == _config.getToolchain())
            .ret((report::fail("%s is in use; `byeol use` another one first.", spec.c_str()), 1));

        std::error_code ec;
        fs::remove_all(dir, ec);
        WHEN(ec) .ret((report::fail("can't remove %s: %s", name.c_str(), ec.message().c_str()), 1));
        report::info("removed %s", name.c_str());
        return 0;
    }

    nint me::help(const launchStacker& stack, const args& a) {
        report::info("usage: byeol <command>");
        report::info("       byeol [<program>] <args...>    the toolchain in use runs everything else.");
        report::info("\ncommands:");
        for(const flag* f: stack.getFlags()) {
            const std::string name = f->getName() + std::string(f->getArgCount() > 0 ? " <version>" : "");
            report::info("  %-20s%s", name.c_str(), f->getDescription());
        }

        // help shouldn't download anything, so it doesn't install the latest like exec() does.
        const std::string& name = _config.getToolchain();
        WHEN(name.empty())
            .ret((report::info("\nno toolchain is in use; `byeol use <version>` adds its help here."), 0));
        report::info("\n%s:", name.c_str());
        return _run(a);
    }

    nint me::exec(const args& a) {
        WHEN(_getInstalled().empty() && !_installLatest()) .ret(1);
        return _run(a);
    }

    nint me::_run(const args& a) {
        const std::string& name = _config.getToolchain();
        WHEN(name.empty()) .ret((report::fail("no toolchain is in use; run `byeol use <version>`."), 1));
        toolchain chain;
        WHEN(!chain.load((fs::path(_getToolchainsDir()) / name).string()))
            .ret((report::fail("the toolchain in use, %s, can't run; install or use another.", name.c_str()), 1));

        WHEN(!a.empty() && chain.has(a[0])) .ret(chain.run(a[0], args(a.begin() + 1, a.end())));
        return chain.run(toolchain::CORE, a);
    }

    std::string me::_getToolchainsDir() const { return (fs::path(_home) / TOOLCHAINS).string(); }

    std::string me::_getConfigPath() const { return (fs::path(_home) / CONFIG).string(); }

    std::vector<std::string> me::_getInstalled() const {
        std::vector<std::string> out;
        std::error_code ec;
        for(const fs::directory_entry& e: fs::directory_iterator(_getToolchainsDir(), ec)) {
            const std::string name = e.path().filename().string();
            if(e.is_directory() && name[0] != '.') out.push_back(name);
        }
        std::sort(out.begin(), out.end());
        return out;
    }

    nbool me::_fetch(catalog& out) {
        std::string src;
        WHEN(!_from.getStr(_config.getListUrl(), src)) .ret(false);
        return out.parse(src);
    }

    nbool me::_installLatest() {
        report::info("no toolchain is installed yet; getting the latest release.");
        catalog list;
        WHEN(!_fetch(list)) .ret(false);
        const release& latest = list.getLatest(DEFAULT_CHANNEL, platform::getArch(), platform::getOs()) OR_DO {
            return report::fail("no release for %s-%s yet.", platform::getArch().c_str(), platform::getOs().c_str());
        };
        WHEN(!installer(_from).install(latest, _getToolchainsDir())) .ret(false);
        return use(_toSpec(latest)) == 0;
    }
} // namespace by
