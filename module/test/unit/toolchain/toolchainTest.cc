#include "fixture/toolchainFixture.hpp"
#include "launcher/toolchain/toolchain.hpp"

using namespace by;

namespace {
    struct toolchainTest: public toolchainFixture {
        fs::path make(const std::string& manifest, const std::vector<std::string>& programs = {"byeol", "fmt"}) {
            fs::path dir = home / "toolchains" / "t";
            fs::create_directories(dir);
            std::ofstream(dir / "toolchain.stela") << manifest;
            for(const std::string& p: programs) {
                std::ofstream(dir / p) << scriptOf(p);
                fs::permissions(dir / p, fs::perms::owner_all);
            }
            return dir;
        }
    };
}

TEST_F(toolchainTest, readsTheManifest) {
    toolchain chain;
    ASSERT_TRUE(chain.load(make(manifestOf("0.2.13", "x64", "linux")).string()));
    EXPECT_EQ(chain.getVer(), "0.2.13");
    EXPECT_EQ(chain.getArch(), "x64");
    EXPECT_EQ(chain.getOs(), "linux");
    EXPECT_TRUE(chain.has("byeol"));
    EXPECT_TRUE(chain.has("fmt"));
    EXPECT_FALSE(chain.has("header"));
}

TEST_F(toolchainTest, passesArgsAndTheExitCode) {
    toolchain chain;
    ASSERT_TRUE(chain.load(make(manifestOf("0.2.13", "x64", "linux")).string()));
    EXPECT_EQ(chain.run("fmt", {"a b", "c"}), 7);
    EXPECT_EQ(read(home / "ran-fmt.txt"), "a b c\n");
}

TEST_F(toolchainTest, needsTheCore) {
    toolchain chain;
    EXPECT_FALSE(chain.load(make("def header\n    schemaVer := 1\n    ver := 0.2.13\n").string()));
}

TEST_F(toolchainTest, refusesACommandNameForAProgram) {
    toolchain chain;
    EXPECT_FALSE(
        chain.load(make(manifestOf("0.2.13", "x64", "linux") + "\ndef list\n    path := \"./fmt\"\n").string()));
}

TEST_F(toolchainTest, refusesAProgramOutsideTheFolder) {
    toolchain chain;
    EXPECT_FALSE(
        chain.load(make(manifestOf("0.2.13", "x64", "linux") + "\ndef evil\n    path := \"../../evil\"\n").string()));
    EXPECT_FALSE(
        chain.load(make(manifestOf("0.2.13", "x64", "linux") + "\ndef evil\n    path := \"/bin/sh\"\n").string()));
}

TEST_F(toolchainTest, refusesAMissingProgram) {
    toolchain chain;
    EXPECT_FALSE(chain.load(make(manifestOf("0.2.13", "x64", "linux"), {"byeol"}).string()));
}

TEST_F(toolchainTest, refusesANewerSchema) {
    toolchain chain;
    EXPECT_FALSE(chain.load(
        make("def header\n    schemaVer := 2\n    ver := 0.2.13\n\ndef byeol\n    path := \"./byeol\"\n").string()));
}

TEST_F(toolchainTest, failsWithoutAManifest) {
    toolchain chain;
    fs::create_directories(home / "empty");
    EXPECT_FALSE(chain.load((home / "empty").string()));
}
