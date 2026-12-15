#include "launcher/catalog/catalog.hpp"
#include "launcher/report.hpp"

#include <stela/ast/strStela.hpp>
#include <stela/ast/verStela.hpp>
#include <stela/parser/stelaParser.hpp>

#include <regex>

namespace by {

    BY(DEF_ME(catalog))

    namespace {
        // the name becomes a folder, so every part of it has to stay a plain word.
        nbool _isWord(const std::string& it) {
            static const std::regex WORD("[a-z0-9]+");
            return std::regex_match(it, WORD);
        }

        const std::string* _strOf(stela& owner, const nchar* key) {
            const strStela& found = owner.sub(key).cast<strStela>() OR.ret(nullptr);
            return &found.asStr();
        }

        nbool _toRelease(stela& entry, release& out) {
            const verStela& ver = entry.sub("ver").cast<verStela>() OR.ret(false);
            out.ver = std::to_string(ver.asMajor()) + "." + std::to_string(ver.asMinor()) + "." +
                std::to_string(ver.asPatch());

            const std::string* fields[] = {_strOf(entry, "name"), _strOf(entry, "channel"), _strOf(entry, "arch"),
                _strOf(entry, "os"), _strOf(entry, "url"), _strOf(entry, "sha256")};
            for(const std::string* f: fields)
                WHEN_NUL(f).ret(false);
            out.name = *fields[0];
            out.channel = *fields[1];
            out.arch = *fields[2];
            out.os = *fields[3];
            out.url = *fields[4];
            out.sha256 = *fields[5];

            WHEN(!_isWord(out.channel) || !_isWord(out.arch) || !_isWord(out.os)) .ret(false);
            WHEN(out.sha256.size() != 64 || !std::regex_match(out.sha256, std::regex("[0-9a-f]+"))) .ret(false);
            return out.name == release::makeName(out.ver, out.channel, out.arch, out.os);
        }

        nbool _isNewer(const release& a, const release& b) { return verStela(a.ver) > verStela(b.ver); }
    } // namespace

    std::string release::makeName(const std::string& ver, const std::string& channel, const std::string& arch,
        const std::string& os) {
        return "byeol-" + ver + "-" + channel + "-" + arch + "-" + os;
    }

    nbool me::parse(const std::string& src) {
        _releases.clear();
        tstr<stela> root = stelaParser().parse(src);
        WHEN(!root) .ret(report::fail("the toolchain list isn't valid stela."));

        const stela& schema = root->sub("schemaVer");
        WHEN(!schema) .ret(report::fail("the toolchain list has no schemaVer."));
        WHEN(schema.asInt() > SCHEMA_VER)
            .ret(
                report::fail("the toolchain list is schemaVer %d but this launcher reads up to %d; "
                             "update the launcher.",
                    schema.asInt(), SCHEMA_VER));

        stela& list = root->sub("toolchains");
        for(nidx n = 0; n < list.len(); n++) {
            release r;
            if(_toRelease(list.sub(n), r)) _releases.push_back(r);
        }
        return true;
    }

    const releases& me::getAll() const { return _releases; }

    releases me::getFor(const std::string& arch, const std::string& os) const {
        releases out;
        for(const release& r: _releases)
            if(r.arch == arch && r.os == os) out.push_back(r);
        return out;
    }

    const release* me::find(const std::string& ver, const std::string& channel, const std::string& arch,
        const std::string& os) const {
        for(const release& r: _releases)
            WHEN(r.ver == ver && r.channel == channel && r.arch == arch && r.os == os) .ret(&r);
        return nullptr;
    }

    const release* me::getLatest(const std::string& channel, const std::string& arch, const std::string& os) const {
        const release* latest = nullptr;
        for(const release& r: _releases)
            if(r.channel == channel && r.arch == arch && r.os == os && (!latest || _isNewer(r, *latest))) latest = &r;
        return latest;
    }
} // namespace by
