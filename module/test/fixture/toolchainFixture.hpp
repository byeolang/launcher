// fakes for the network and the toolchain zips, so tests run offline.
#pragma once

#include "launcher/catalog/release.hpp"
#include "launcher/installer/downloadable.hpp"
#include "launcher/installer/sha256.hpp"
#include "launcher/platform.hpp"
#include "launcher/report.hpp"

#include <mz.h>
#include <mz_strm.h>
#include <mz_zip.h>
#include <mz_zip_rw.h>

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>

namespace by {

    namespace fs = std::filesystem;

    /** serves in-memory files by url. */
    struct fakeNet: public downloadable {
        nbool getStr(const std::string& url, std::string& out) override {
            auto found = files.find(url);
            WHEN(found == files.end()) .ret(report::fail("can't download %s: offline", url.c_str()));
            out = found->second;
            return true;
        }

        nbool getFile(const std::string& url, const std::string& path) override {
            std::string content;
            WHEN(!getStr(url, content)) .ret(false);
            std::ofstream(path, std::ios::binary) << content;
            return true;
        }

        std::map<std::string, std::string> files;
    };

    struct zipEntry {
        std::string name;
        std::string content;
        nuint32 mode = 0100644;
    };

    inline std::string makeZip(const std::vector<zipEntry>& entries) {
        const fs::path tmp = fs::temp_directory_path() / "launcherTest-zip.zip";
        fs::remove(tmp);
        void* writer = mz_zip_writer_create();
        mz_zip_writer_open_file(writer, tmp.string().c_str(), 0, 0);
        for(const zipEntry& e: entries) {
            mz_zip_file info = {};
            info.filename = e.name.c_str();
            info.version_madeby = (MZ_HOST_SYSTEM_UNIX << 8) | 20;
            info.external_fa = e.mode << 16;
            info.compression_method = MZ_COMPRESS_METHOD_STORE;
            info.flag = MZ_ZIP_FLAG_UTF8;
            info.modified_date = 0;
            mz_zip_writer_add_buffer(writer, const_cast<nchar*>(e.content.data()), (int32_t) e.content.size(), &info);
        }
        mz_zip_writer_close(writer);
        mz_zip_writer_delete(&writer);

        std::ifstream in(tmp, std::ios::binary);
        std::stringstream ss;
        ss << in.rdbuf();
        return ss.str();
    }

    /** a home folder for the launcher with a toolchain list served by fakeNet. */
    struct toolchainFixture: public ::testing::Test {
        static constexpr const nchar* LIST_URL = "fake://toolchains.stela";

        void SetUp() override {
            home = fs::temp_directory_path() /
                ("launcherTest-" + std::string(::testing::UnitTest::GetInstance()->current_test_info()->name()));
            fs::remove_all(home);
            fs::create_directories(home);
            std::ofstream(home / "config.stela") << "listUrl := \"" << LIST_URL << "\"\n";
        }

        void TearDown() override { fs::remove_all(home); }

        static std::string manifestOf(const std::string& ver, const std::string& arch, const std::string& os) {
            return "def header\n    schemaVer := 1\n    ver := " + ver + "\n    arch := \"" + arch +
                "\"\n    os := \"" + os +
                "\"\n\ndef byeol\n    path := \"./byeol\"\n\ndef fmt\n    path := \"./fmt\"\n";
        }

        // each program writes its args into the home folder and exits with 7.
        static std::string scriptOf(const std::string& program) {
            return "#!/bin/sh\necho \"$@\" > \"$(dirname \"$0\")/../../ran-" + program + ".txt\"\nexit 7\n";
        }

        static std::vector<zipEntry> entriesOf(const std::string& name, const std::string& manifest) {
            return {
                {name + "/toolchain.stela", manifest},
                {name + "/byeol", scriptOf("byeol"), 0100755},
                {name + "/fmt", scriptOf("fmt"), 0100755}
            };
        }

        /** adds a release to the list; zip defaults to a healthy toolchain. */
        release& addRelease(const std::string& ver, const std::string& channel = "release",
            const std::vector<zipEntry>* zip = nullptr) {
            release r;
            r.ver = ver;
            r.channel = channel;
            r.arch = platform::getArch();
            r.os = platform::getOs();
            r.name = release::makeName(ver, channel, r.arch, r.os);
            r.url = "fake://" + r.name + ".zip";
            net.files[r.url] = makeZip(zip ? *zip : entriesOf(r.name, manifestOf(ver, r.arch, r.os)));
            r.sha256 = sha256::of(net.files[r.url]);
            releases.push_back(r);
            return releases.back();
        }

        static std::string entryOf(const release& r) {
            return "    def\n        name := \"" + r.name + "\"\n        ver := " + r.ver + "\n        channel := \"" +
                r.channel + "\"\n        arch := \"" + r.arch + "\"\n        os := \"" + r.os +
                "\"\n        url := \"" + r.url + "\"\n        sha256 := \"" + r.sha256 + "\"\n";
        }

        void publish(nint schemaVer = 1) {
            std::string src = "schemaVer := " + std::to_string(schemaVer) + "\ntoolchains := {\n";
            for(const release& r: releases)
                src += entryOf(r);
            net.files[LIST_URL] = src + "}\n";
        }

        std::string read(const fs::path& path) const {
            std::ifstream in(path);
            std::stringstream ss;
            ss << in.rdbuf();
            return ss.str();
        }

        /** @return names in toolchains/, hidden ones included. */
        std::vector<std::string> listToolchains() const {
            std::vector<std::string> out;
            std::error_code ec;
            for(const fs::directory_entry& e: fs::directory_iterator(home / "toolchains", ec))
                out.push_back(e.path().filename().string());
            std::sort(out.begin(), out.end());
            return out;
        }

        fs::path home;
        fakeNet net;
        std::vector<release> releases;
    };
} // namespace by
