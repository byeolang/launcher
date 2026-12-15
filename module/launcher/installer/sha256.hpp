/** @file */
#pragma once

#include "launcher/common.hpp"

#include <string>

namespace by {

    /**
     * @ingroup launcher
     * @brief SHA-256 of a downloaded toolchain zip
     * @details written here rather than taken from a crypto library: curl uses each os's own
     *          TLS, so no such library is linked on every platform.
     * @code
     *  std::string hex = sha256::ofFile(zipPath);
     *  WHEN(hex != expected).ret(report::fail("checksum mismatch"));
     * @endcode
     */
    class _nout sha256 {
        BY(ME(sha256))

    public:
        sha256();

    public:
        void add(const void* data, nuint64 len);
        /** @return the lowercase hex digest. the object can't take more input after this. */
        std::string finish();

        /** @return the lowercase hex digest, or empty when the file can't be read. */
        static std::string ofFile(const std::string& path);
        static std::string of(const std::string& data);

    private:
        void _block(const nuint8* chunk);

    private:
        nuint32 _state[8];
        nuint8 _buf[64];
        nuint64 _bufLen;
        nuint64 _total;
    };
}
