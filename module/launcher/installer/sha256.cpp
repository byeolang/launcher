#include "launcher/installer/sha256.hpp"

#include <algorithm>
#include <fstream>

namespace by {

    BY(DEF_ME(sha256))

    namespace {
        // FIPS 180-4, 4.2.2
        constexpr nuint32 K[64] = {0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1,
            0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe,
            0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa,
            0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
            0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb,
            0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624,
            0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
            0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb,
            0xbef9a3f7, 0xc67178f2};

        nuint32 _rotr(nuint32 x, nint n) { return (x >> n) | (x << (32 - n)); }
    }

    me::sha256(): _state{0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab,
                      0x5be0cd19},
                  _buf{},
                  _bufLen(0),
                  _total(0) {}

    void me::add(const void* data, nuint64 len) {
        const auto* in = static_cast<const nuint8*>(data);
        _total += len;
        while(len > 0) {
            nuint64 take = std::min<nuint64>(64 - _bufLen, len);
            std::copy(in, in + take, _buf + _bufLen);
            _bufLen += take;
            in += take;
            len -= take;
            if(_bufLen < 64) continue;
            _block(_buf);
            _bufLen = 0;
        }
    }

    std::string me::finish() {
        nuint64 bits = _total * 8;
        nuint8 pad[72] = {0x80};
        nuint64 padLen = (_bufLen < 56 ? 56 : 120) - _bufLen;
        for(nint n = 0; n < 8; n++)
            pad[padLen + n] = static_cast<nuint8>(bits >> (56 - 8 * n));
        add(pad, padLen + 8);

        static constexpr const nchar* HEX = "0123456789abcdef";
        std::string out;
        for(nuint32 word: _state)
            for(nint shift = 28; shift >= 0; shift -= 4)
                out += HEX[(word >> shift) & 0xf];
        return out;
    }

    std::string me::ofFile(const std::string& path) {
        std::ifstream in(path, std::ios::binary);
        WHEN(!in).ret(std::string());

        me hash;
        nchar chunk[64 * 1024];
        while(in.read(chunk, sizeof(chunk)) || in.gcount() > 0)
            hash.add(chunk, static_cast<nuint64>(in.gcount()));
        WHEN(in.bad()).ret(std::string());
        return hash.finish();
    }

    std::string me::of(const std::string& data) {
        me hash;
        hash.add(data.data(), data.size());
        return hash.finish();
    }

    void me::_block(const nuint8* chunk) {
        nuint32 w[64];
        for(nint n = 0; n < 16; n++)
            w[n] = (nuint32(chunk[4 * n]) << 24) | (nuint32(chunk[4 * n + 1]) << 16) |
                (nuint32(chunk[4 * n + 2]) << 8) | nuint32(chunk[4 * n + 3]);
        for(nint n = 16; n < 64; n++) {
            nuint32 s0 = _rotr(w[n - 15], 7) ^ _rotr(w[n - 15], 18) ^ (w[n - 15] >> 3);
            nuint32 s1 = _rotr(w[n - 2], 17) ^ _rotr(w[n - 2], 19) ^ (w[n - 2] >> 10);
            w[n] = w[n - 16] + s0 + w[n - 7] + s1;
        }

        nuint32 a = _state[0], b = _state[1], c = _state[2], d = _state[3], e = _state[4], f = _state[5],
                g = _state[6], h = _state[7];
        for(nint n = 0; n < 64; n++) {
            nuint32 t1 = h + (_rotr(e, 6) ^ _rotr(e, 11) ^ _rotr(e, 25)) + ((e & f) ^ (~e & g)) + K[n] + w[n];
            nuint32 t2 = (_rotr(a, 2) ^ _rotr(a, 13) ^ _rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
            h = g;
            g = f;
            f = e;
            e = d + t1;
            d = c;
            c = b;
            b = a;
            a = t1 + t2;
        }
        _state[0] += a;
        _state[1] += b;
        _state[2] += c;
        _state[3] += d;
        _state[4] += e;
        _state[5] += f;
        _state[6] += g;
        _state[7] += h;
    }
}
