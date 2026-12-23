#include "fixture/toolchainFixture.hpp"
#include "launcher/flag/launchStacker.hpp"
#include "launcher/launcher.hpp"

using namespace by;

namespace {
    struct launcherTest: public toolchainFixture {
        nint run(const args& a) {
            launcher l(home.string(), net);
            WHEN(!l.load()) .ret(1);
            return launchStacker(l).run(a);
        }

        std::string active() { return read(home / "config.stela"); }

        std::string nameOf(const std::string& spec, const std::string& channel = "release") {
            return release::makeName(spec, channel, platform::getArch(), platform::getOs());
        }

        void installAndUse(const std::string& spec) {
            ASSERT_EQ(run({"install", spec}), 0);
            ASSERT_EQ(run({"use", spec}), 0);
        }
    };
}

TEST_F(launcherTest, installDoesntChangeTheActiveOne) {
    addRelease("0.2.12");
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    ASSERT_EQ(run({"install", "0.2.12"}), 0);
    EXPECT_NE(active().find(nameOf("0.2.13")), std::string::npos);
    EXPECT_EQ(listToolchains().size(), 2);
}

TEST_F(launcherTest, installTakesAChannel) {
    addRelease("0.3.0", "stable");
    publish();
    EXPECT_EQ(run({"install", "0.3.0-stable"}), 0);
    EXPECT_EQ(listToolchains(), std::vector<std::string>{nameOf("0.3.0", "stable")});
}

TEST_F(launcherTest, installRefusesWhatTheListLacks) {
    addRelease("0.2.13");
    publish();
    EXPECT_EQ(run({"install", "0.2.14"}), 1);
    EXPECT_EQ(run({"install", "0.2.13-stable"}), 1);
    EXPECT_EQ(run({"install", "latest"}), 2);
    EXPECT_EQ(run({"install"}), 2);
}

TEST_F(launcherTest, useKeepsTheRestOfTheConfig) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    EXPECT_NE(active().find(LIST_URL), std::string::npos);
}

TEST_F(launcherTest, useWritesAConfigWhenThereIsNone) {
    addRelease("0.2.13");
    publish();
    ASSERT_EQ(run({"install", "0.2.13"}), 0);
    fs::remove(home / "config.stela");
    EXPECT_EQ(run({"use", "0.2.13"}), 0);
    EXPECT_NE(active().find("toolchain := \"" + nameOf("0.2.13") + "\""), std::string::npos);
}

TEST_F(launcherTest, useNeedsAnInstalledOne) {
    addRelease("0.2.13");
    publish();
    EXPECT_EQ(run({"use", "0.2.13"}), 1);
    EXPECT_EQ(active().find("toolchain :="), std::string::npos);
}

TEST_F(launcherTest, listShowsInstalledOnesOffline) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    net.files.clear();
    ::testing::internal::CaptureStdout();
    EXPECT_EQ(run({"list"}), 0);
    std::string out = ::testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("* 0.2.13          installed"), std::string::npos);
    EXPECT_NE(out.find("can't get the list"), std::string::npos);
}

TEST_F(launcherTest, listMarksWhatIsInstalled) {
    addRelease("0.2.12");
    addRelease("0.2.13");
    publish();
    ASSERT_EQ(run({"install", "0.2.12"}), 0);
    ::testing::internal::CaptureStdout();
    EXPECT_EQ(run({"list"}), 0);
    std::string out = ::testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("* 0.2.12          installed"), std::string::npos);
    EXPECT_LT(out.find("0.2.13"), out.find("0.2.12          installed"));
    EXPECT_EQ(out.find(nameOf("0.2.12")), std::string::npos);
}

TEST_F(launcherTest, listShowsAnInstalledOneTheListDropped) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    releases.clear();
    addRelease("0.2.14");
    publish();
    ::testing::internal::CaptureStdout();
    EXPECT_EQ(run({"list"}), 0);
    std::string out = ::testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("  0.2.14"), std::string::npos);
    EXPECT_NE(out.find("* 0.2.13          installed"), std::string::npos);
}

TEST_F(launcherTest, removeDeletesOneNotInUse) {
    addRelease("0.2.12");
    addRelease("0.2.13");
    publish();
    ASSERT_EQ(run({"install", "0.2.12"}), 0);
    installAndUse("0.2.13");
    EXPECT_EQ(run({"remove", "0.2.12"}), 0);
    EXPECT_EQ(listToolchains(), std::vector<std::string>{nameOf("0.2.13")});
}

TEST_F(launcherTest, removeRefusesTheOneInUseAndMissingOnes) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    EXPECT_EQ(run({"remove", "0.2.13"}), 1);
    EXPECT_EQ(run({"remove", "0.2.12"}), 1);
    EXPECT_EQ(run({"remove"}), 2);
    EXPECT_EQ(listToolchains(), std::vector<std::string>{nameOf("0.2.13")});
}

TEST_F(launcherTest, refusesWhatACommandDoesntTake) {
    addRelease("0.2.13");
    publish();
    EXPECT_EQ(run({"list", "extra"}), 2);
    EXPECT_EQ(run({"install", "0.2.13", "use", "0.2.13"}), 2);
    EXPECT_EQ(run({"use"}), 2);
    EXPECT_TRUE(listToolchains().empty());
}

TEST_F(launcherTest, refusesAnUnreadableConfig) {
    std::ofstream(home / "config.stela") << "toolchain := {{{\n";
    EXPECT_EQ(run({"list"}), 1);
}

TEST_F(launcherTest, useWorksOffline) {
    addRelease("0.2.12");
    addRelease("0.2.13");
    publish();
    ASSERT_EQ(run({"install", "0.2.12"}), 0);
    ASSERT_EQ(run({"install", "0.2.13"}), 0);
    net.files.clear();
    EXPECT_EQ(run({"use", "0.2.12"}), 0);
    EXPECT_EQ(run({"x.by"}), 7);
}

TEST_F(launcherTest, aProgramNameGoesToThatProgram) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    EXPECT_EQ(run({"fmt", "a", "b"}), 7);
    EXPECT_EQ(read(home / "ran-fmt.txt"), "a b\n");
    EXPECT_EQ(run({"unknown", "a"}), 7);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "unknown a\n");
}

TEST_F(launcherTest, aCommandAfterTheFrontGoesToTheToolchain) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    EXPECT_EQ(run({"run.by", "list"}), 7);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "run.by list\n");
    EXPECT_EQ(run({"--verbose", "install", "0.2.12"}), 7);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "--verbose install 0.2.12\n");
}

TEST_F(launcherTest, installUsesTheFirstOne) {
    addRelease("0.2.13");
    publish();
    ASSERT_EQ(run({"install", "0.2.13"}), 0);
    EXPECT_NE(active().find("toolchain := \"" + nameOf("0.2.13") + "\""), std::string::npos);
    EXPECT_EQ(run({"x.by"}), 7);
}

TEST_F(launcherTest, installUsesAnInstalledOneWhenNoneIsInUse) {
    addRelease("0.2.13");
    publish();
    ASSERT_EQ(run({"install", "0.2.13"}), 0);
    std::ofstream(home / "config.stela") << "listUrl := \"" << LIST_URL << "\"\n";
    net.files.clear();
    EXPECT_EQ(run({"install", "0.2.13"}), 0);
    EXPECT_NE(active().find("toolchain := \"" + nameOf("0.2.13") + "\""), std::string::npos);
}

TEST_F(launcherTest, failsWhenNoneIsInUse) {
    addRelease("0.2.13");
    publish();
    ASSERT_EQ(run({"install", "0.2.13"}), 0);
    std::ofstream(home / "config.stela") << "listUrl := \"" << LIST_URL << "\"\n";
    EXPECT_EQ(run({"x.by"}), 1);
}

TEST_F(launcherTest, failsWhenTheOneInUseIsGone) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    fs::remove_all(home / "toolchains" / nameOf("0.2.13"));
    fs::create_directories(home / "toolchains" / nameOf("0.2.12"));
    EXPECT_EQ(run({"x.by"}), 1);
}

TEST_F(launcherTest, firstRunInstallsTheLatestReleaseAndRunsIt) {
    addRelease("0.2.12");
    addRelease("0.2.13");
    addRelease("0.3.0", "stable");
    publish();
    EXPECT_EQ(run({"hello.by", "--flag"}), 7);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "hello.by --flag\n");
    EXPECT_EQ(listToolchains(), std::vector<std::string>{nameOf("0.2.13")});
    EXPECT_NE(active().find("toolchain := \"" + nameOf("0.2.13") + "\""), std::string::npos);
}

TEST_F(launcherTest, firstRunFailsWithoutTheList) {
    EXPECT_EQ(run({"hello.by"}), 1);
    EXPECT_TRUE(listToolchains().empty());
}

TEST_F(launcherTest, helpListsTheCommandsThenAsksTheCore) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    ::testing::internal::CaptureStdout();
    EXPECT_EQ(run({"--help"}), 7);
    std::string out = ::testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("install <version>"), std::string::npos);
    EXPECT_NE(out.find("-h, --help"), std::string::npos);
    EXPECT_NE(out.find(nameOf("0.2.13") + ":"), std::string::npos);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "--help\n");

    EXPECT_EQ(run({"-h"}), 7);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "-h\n");
}

TEST_F(launcherTest, helpDoesntInstallAnything) {
    addRelease("0.2.13");
    publish();
    ::testing::internal::CaptureStdout();
    EXPECT_EQ(run({"--help"}), 0);
    std::string out = ::testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("no toolchain is in use"), std::string::npos);
    EXPECT_TRUE(listToolchains().empty());
}

TEST_F(launcherTest, helpWinsOverTheCommandsOfTheLauncher) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    const std::vector<args> all = {
        {"--help", "list"},
        {"list", "--help"},
        {"install", "--help"},
        {"remove", "0.2.13", "--help"}
    };
    for(const args& a: all) {
        fs::remove(home / "ran-byeol.txt");
        EXPECT_EQ(run(a), 7);
        EXPECT_EQ(read(home / "ran-byeol.txt"), "--help\n");
    }
    EXPECT_EQ(listToolchains(), std::vector<std::string>{nameOf("0.2.13")});
}

TEST_F(launcherTest, helpAfterAProgramIsForThatProgram) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    EXPECT_EQ(run({"x.by", "--help"}), 7);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "x.by --help\n");
}

TEST_F(launcherTest, wrongArgumentsShowTheUsageOfThatCommand) {
    ::testing::internal::CaptureStderr();
    EXPECT_EQ(run({"install"}), 2);
    std::string err = ::testing::internal::GetCapturedStderr();
    EXPECT_NE(err.find("missing argument: `install <version>`"), std::string::npos);
}

TEST_F(launcherTest, anEmptyLineGoesToTheCore) {
    addRelease("0.2.13");
    publish();
    installAndUse("0.2.13");
    EXPECT_EQ(run({}), 7);
    EXPECT_EQ(read(home / "ran-byeol.txt"), "\n");
}
