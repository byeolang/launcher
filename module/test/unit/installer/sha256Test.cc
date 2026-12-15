#include "launcher/installer/sha256.hpp"

#include <gtest/gtest.h>

using namespace by;

TEST(sha256Test, matchesKnownDigests) {
    // FIPS 180-2 examples and the padding edges: 55 bytes fit one block, 56 need two.
    EXPECT_EQ(sha256::of(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    EXPECT_EQ(sha256::of("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    EXPECT_EQ(sha256::of("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"),
        "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    EXPECT_EQ(sha256::of(std::string(55, 'a')), "9f4390f8d30c2dd92ec9f095b65e2b9ae9b0a925a5258e241c9f1e910f734318");
    EXPECT_EQ(sha256::of(std::string(56, 'a')), "b35439a4ac6f0948b6d6f9e3c6af0f5f590ce20f1bde7090ef7970686ec6738a");
    EXPECT_EQ(sha256::of(std::string(64, 'a')), "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb");
}

TEST(sha256Test, givesTheSameDigestInPieces) {
    sha256 hash;
    const std::string chunk(1000, 'a');
    for(int n = 0; n < 1000; n++)
        hash.add(chunk.data(), chunk.size());
    EXPECT_EQ(hash.finish(), "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
}

TEST(sha256Test, givesEmptyForAMissingFile) { EXPECT_EQ(sha256::ofFile("/nonexistent/launcher.zip"), ""); }
