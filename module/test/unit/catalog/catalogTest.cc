#include "fixture/toolchainFixture.hpp"
#include "launcher/catalog/catalog.hpp"

using namespace by;

namespace {
    struct catalogTest: public toolchainFixture {
        catalog parsed() {
            publish();
            catalog c;
            EXPECT_TRUE(c.parse(net.files[LIST_URL]));
            return c;
        }
    };
}

TEST_F(catalogTest, readsEveryHealthyEntry) {
    addRelease("0.2.13");
    addRelease("0.2.14", "stable");
    catalog c = parsed();
    ASSERT_EQ(c.getAll().size(), 2);
    const release* found = c.find("0.2.14", "stable", platform::getArch(), platform::getOs());
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->url, releases[1].url);
    EXPECT_EQ(found->sha256, releases[1].sha256);
}

TEST_F(catalogTest, picksTheHighestVersionOfAChannel) {
    addRelease("0.2.9");
    addRelease("0.2.13");
    addRelease("0.3.0", "stable");
    addRelease("0.2.10");
    catalog c = parsed();
    const release* latest = c.getLatest("release", platform::getArch(), platform::getOs());
    ASSERT_NE(latest, nullptr);
    EXPECT_EQ(latest->ver, "0.2.13");
}

TEST_F(catalogTest, keepsOnlyTheAskedPlatform) {
    addRelease("0.2.13");
    releases.back().arch = "otherarch";
    releases.back().name = release::makeName("0.2.13", "release", "otherarch", releases.back().os);
    addRelease("0.2.12");
    catalog c = parsed();
    EXPECT_EQ(c.getAll().size(), 2);
    EXPECT_EQ(c.getFor(platform::getArch(), platform::getOs()).size(), 1);
    EXPECT_EQ(c.find("0.2.13", "release", platform::getArch(), platform::getOs()), nullptr);
}

TEST_F(catalogTest, leavesOutAnEntryWhoseNameDisagrees) {
    addRelease("0.2.13").name = "byeol-0.2.12-release-" + platform::getArch() + "-" + platform::getOs();
    addRelease("0.2.12");
    EXPECT_EQ(parsed().getAll().size(), 1);
}

TEST_F(catalogTest, leavesOutAnEntryThatCouldEscapeItsFolder) {
    release& r = addRelease("0.2.13");
    r.channel = "../x";
    r.name = release::makeName(r.ver, r.channel, r.arch, r.os);
    EXPECT_TRUE(parsed().getAll().empty());
}

TEST_F(catalogTest, leavesOutAnEntryWithABrokenChecksum) {
    addRelease("0.2.13").sha256 = "1234";
    EXPECT_TRUE(parsed().getAll().empty());
}

TEST_F(catalogTest, refusesANewerSchema) {
    addRelease("0.2.13");
    publish(2);
    EXPECT_FALSE(catalog().parse(net.files[LIST_URL]));
}

TEST_F(catalogTest, refusesWhatIsntStela) {
    EXPECT_FALSE(catalog().parse("toolchains := {{{"));
    EXPECT_FALSE(catalog().parse("toolchains := {}\n"));
}
