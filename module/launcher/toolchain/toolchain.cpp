#include "launcher/toolchain/toolchain.hpp"
#include "launcher/report.hpp"

#include <stela/ast/defStela.hpp>
#include <stela/ast/strStela.hpp>
#include <stela/ast/verStela.hpp>
#include <stela/parser/stelaParser.hpp>

#include <filesystem>

namespace by {

    BY(DEF_ME(toolchain))

    namespace fs = std::filesystem;

    namespace {
        constexpr const nchar* HEADER = "header";

        // the launcher's own commands come before any program, so no program can take their names.
        nbool _isReserved(const std::string& name) {
            return name == HEADER || name == "list" || name == "install" || name == "use" || name == "remove";
        }

        // a program has to stay inside its toolchain folder.
        nbool _isInside(const std::string& rel) {
            fs::path p(rel);
            WHEN(rel.empty() || p.is_absolute() || p.has_root_name()) .ret(false);
            for(const fs::path& part: p.lexically_normal())
                WHEN(part == "..") .ret(false);
            return true;
        }

        nint _fail(const nchar* fmt, const std::string& arg) {
            report::fail(fmt, arg.c_str());
            return 1;
        }
    }

    nbool me::load(const std::string& dir) {
        _dir = dir;
        _programs.clear();
        const std::string manifest = (fs::path(dir) / MANIFEST).string();
        std::error_code ec;
        WHEN(!fs::exists(manifest, ec)) .ret(report::fail("%s has no %s.", dir.c_str(), MANIFEST));
        tstr<stela> root = stelaParser().parseFromFile(manifest);
        WHEN(!root) .ret(report::fail("can't read %s.", manifest.c_str()));

        stela& header = root->sub(HEADER);
        WHEN(!header) .ret(report::fail("%s has no header.", manifest.c_str()));
        WHEN(header.sub("schemaVer").asInt() > SCHEMA_VER)
            .ret(report::fail("%s needs a newer launcher.", manifest.c_str()));
        const verStela& ver = header.sub("ver").cast<verStela>() OR_DO {
            return report::fail("%s has no header.ver.", manifest.c_str());
        };
        _ver =
            std::to_string(ver.asMajor()) + "." + std::to_string(ver.asMinor()) + "." + std::to_string(ver.asPatch());
        _arch = header.sub("arch").asStr();
        _os = header.sub("os").asStr();

        WHEN(!_loadPrograms(*root)) .ret(false);
        WHEN(!has(CORE)) .ret(report::fail("%s has no `%s` program.", manifest.c_str(), CORE));
        return true;
    }

    const std::string& me::getDir() const { return _dir; }

    const std::string& me::getVer() const { return _ver; }

    const std::string& me::getArch() const { return _arch; }

    const std::string& me::getOs() const { return _os; }

    nbool me::has(const std::string& program) const { return _programs.count(program) > 0; }

    nint me::run(const std::string& program, const args& a) const {
        auto found = _programs.find(program);
        WHEN(found == _programs.end()) .ret(_fail("no such program: %s", program));

        const std::string path = (fs::path(_dir) / found->second).string();
        process proc;
        WHEN(!proc.create(path, execArgs(a.begin(), a.end()))) .ret(_fail("can't start %s.", path));
        return proc.wait();
    }

    nbool me::_loadPrograms(stela& root) {
        for(auto e = root.begin(); e != root.end(); ++e) {
            stela& def = **e;
            const std::string& name = def.getName();
            if(name == HEADER || !def.cast<defStela>()) continue;

            WHEN(_isReserved(name)) .ret(report::fail("`%s` can't be a program name.", name.c_str()));
            const std::string& rel = def.sub("path").asStr();
            WHEN(!_isInside(rel)) .ret(report::fail("program `%s` points outside its toolchain.", name.c_str()));

            std::error_code ec;
            WHEN(!fs::is_regular_file(fs::path(_dir) / rel, ec))
                .ret(report::fail("program `%s` is missing: %s", name.c_str(), rel.c_str()));
            _programs[name] = rel;
        }
        return true;
    }
} // namespace by
