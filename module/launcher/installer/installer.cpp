#include "launcher/installer/installer.hpp"
#include "launcher/installer/downloadable.hpp"
#include "launcher/installer/sha256.hpp"
#include "launcher/installer/zip.hpp"
#include "launcher/report.hpp"
#include "launcher/toolchain/toolchain.hpp"

#include <filesystem>
#include <random>

namespace by {

    BY(DEF_ME(installer))

    namespace fs = std::filesystem;

    namespace {
        std::string _makeTmpName() {
            std::random_device rd;
            std::uniform_int_distribution<nuint32> pick;
            nchar buf[16];
            std::snprintf(buf, sizeof(buf), "%08x", pick(rd));
            return std::string(".tmp-") + buf;
        }

        // a zip made on windows carries no unix mode bits.
        void _makeRunnable(const fs::path& file) {
            std::error_code ec;
            fs::permissions(file, fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec,
                fs::perm_options::add, ec);
        }

        nbool _holdsOnly(const fs::path& dir, const std::string& name) {
            std::error_code ec;
            ncnt count = 0;
            for(const fs::directory_entry& e: fs::directory_iterator(dir, ec)) {
                WHEN(e.path().filename() != name) .ret(false);
                count++;
            }
            return count == 1 && fs::is_directory(dir / name, ec);
        }
    }

    me::installer(downloadable& from): _from(from) {}

    nbool me::install(const release& r, const std::string& toolchainsDir) {
        const fs::path target = fs::path(toolchainsDir) / r.name;
        std::error_code ec;
        WHEN(fs::exists(target, ec)) .ret(true);

        fs::create_directories(toolchainsDir, ec);
        const fs::path tmp = fs::path(toolchainsDir) / _makeTmpName();
        WHEN(!fs::create_directory(tmp, ec)) .ret(report::fail("can't make %s.", tmp.string().c_str()));

        nbool done = _installIn(r, tmp.string(), target.string());
        fs::remove_all(tmp, ec);
        return done;
    }

    nbool me::_installIn(const release& r, const std::string& tmp, const std::string& target) {
        const std::string archive = (fs::path(tmp) / (r.name + ".zip")).string();
        report::info("downloading %s ...", r.name.c_str());
        WHEN(!_from.getFile(r.url, archive)) .ret(false);
        WHEN(sha256::ofFile(archive) != r.sha256)
            .ret(report::fail("%s doesn't match its checksum; not installed.", r.url.c_str()));

        const fs::path unpacked = fs::path(tmp) / "unpacked";
        zip::res extracted = zip().unzip(archive, unpacked.string());
        WHEN(!extracted.has() && extracted.getErr() == MZ_PARAM_ERROR)
            .ret(report::fail("%s holds a symlink or a path outside its folder; not installed.", r.url.c_str()));
        WHEN(!extracted.has()) .ret(report::fail("can't extract %s.", r.url.c_str()));
        WHEN(!_holdsOnly(unpacked, r.name))
            .ret(report::fail("%s should hold just the folder %s.", r.url.c_str(), r.name.c_str()));

        const fs::path folder = unpacked / r.name;
        toolchain chain;
        WHEN(!chain.load(folder.string())) .ret(false);
        WHEN(chain.getVer() != r.ver || chain.getArch() != r.arch || chain.getOs() != r.os)
            .ret(report::fail("%s describes a different toolchain than its name.", toolchain::MANIFEST));
        for(const fs::directory_entry& e: fs::recursive_directory_iterator(folder))
            if(e.is_regular_file()) _makeRunnable(e.path());

        std::error_code ec;
        fs::rename(folder, target, ec);
        WHEN(ec) .ret(report::fail("can't move the toolchain into %s.", target.c_str()));
        report::info("installed %s", r.name.c_str());
        return true;
    }
} // namespace by
