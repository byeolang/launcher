#include "fixture/toolchainFixture.hpp"
#include "launcher/installer/installer.hpp"

using namespace by;

namespace {
    struct installerTest: public toolchainFixture {
        nbool install(const release& r) { return installer(net).install(r, (home / "toolchains").string()); }

        // every failure has to leave toolchains/ as it was: no target, no .tmp-*.
        void expectNothingLeft() { EXPECT_TRUE(listToolchains().empty()); }

        release& addZip(const std::vector<zipEntry>& entries) { return addRelease("0.2.13", "release", &entries); }

        std::string nameOf(const std::string& ver) {
            return release::makeName(ver, "release", platform::getArch(), platform::getOs());
        }
    };
}

TEST_F(installerTest, movesAHealthyToolchainIn) {
    ASSERT_TRUE(install(addRelease("0.2.13")));
    const std::string name = releases[0].name;
    EXPECT_EQ(listToolchains(), std::vector<std::string>{name});
    EXPECT_TRUE(fs::exists(home / "toolchains" / name / "toolchain.stela"));
    auto perms = fs::status(home / "toolchains" / name / "byeol").permissions();
    EXPECT_NE(perms & fs::perms::owner_exec, fs::perms::none);
}

TEST_F(installerTest, makesProgramsRunnableWithoutModeBits) {
    const std::string name = nameOf("0.2.13");
    auto entries = entriesOf(name, manifestOf("0.2.13", platform::getArch(), platform::getOs()));
    for(zipEntry& e: entries)
        e.mode = 0100644;
    ASSERT_TRUE(install(addZip(entries)));
    auto perms = fs::status(home / "toolchains" / name / "byeol").permissions();
    EXPECT_NE(perms & fs::perms::owner_exec, fs::perms::none);
}

TEST_F(installerTest, refusesAChecksumMismatch) {
    release& r = addRelease("0.2.13");
    r.sha256 = std::string(64, '0');
    EXPECT_FALSE(install(r));
    expectNothingLeft();
}

TEST_F(installerTest, refusesWhenTheDownloadFails) {
    release& r = addRelease("0.2.13");
    net.files.erase(r.url);
    EXPECT_FALSE(install(r));
    expectNothingLeft();
}

TEST_F(installerTest, refusesAnEntryClimbingOut) {
    const std::string name = nameOf("0.2.13");
    auto entries = entriesOf(name, manifestOf("0.2.13", platform::getArch(), platform::getOs()));
    entries.push_back({name + "/../../escaped", "x"});
    EXPECT_FALSE(install(addZip(entries)));
    expectNothingLeft();
    EXPECT_FALSE(fs::exists(home / "escaped"));
}

TEST_F(installerTest, refusesAnAbsoluteEntry) {
    const std::string name = nameOf("0.2.13");
    auto entries = entriesOf(name, manifestOf("0.2.13", platform::getArch(), platform::getOs()));
    entries.push_back({"/tmp/launcherTest-absolute", "x"});
    EXPECT_FALSE(install(addZip(entries)));
    expectNothingLeft();
}

TEST_F(installerTest, refusesASymlink) {
    const std::string name = nameOf("0.2.13");
    auto entries = entriesOf(name, manifestOf("0.2.13", platform::getArch(), platform::getOs()));
    entries.push_back({name + "/link", "/etc", 0120777});
    EXPECT_FALSE(install(addZip(entries)));
    expectNothingLeft();
}

TEST_F(installerTest, refusesAnotherTopFolder) {
    EXPECT_FALSE(
        install(addZip(entriesOf("byeol-other", manifestOf("0.2.13", platform::getArch(), platform::getOs())))));
    expectNothingLeft();
}

TEST_F(installerTest, refusesAnythingBesideTheTopFolder) {
    const std::string name = nameOf("0.2.13");
    auto entries = entriesOf(name, manifestOf("0.2.13", platform::getArch(), platform::getOs()));
    entries.push_back({"README", "x"});
    EXPECT_FALSE(install(addZip(entries)));
    expectNothingLeft();
}

TEST_F(installerTest, refusesAManifestForAnotherToolchain) {
    const std::string name = nameOf("0.2.13");
    EXPECT_FALSE(install(addZip(entriesOf(name, manifestOf("0.2.12", platform::getArch(), platform::getOs())))));
    expectNothingLeft();
}

TEST_F(installerTest, refusesABrokenZip) {
    release& r = addRelease("0.2.13");
    net.files[r.url] = "not a zip";
    r.sha256 = sha256::of(net.files[r.url]);
    EXPECT_FALSE(install(r));
    expectNothingLeft();
}

TEST_F(installerTest, leavesAnInstalledOneAlone) {
    ASSERT_TRUE(install(addRelease("0.2.13")));
    net.files.clear();
    EXPECT_TRUE(install(releases[0]));
}
