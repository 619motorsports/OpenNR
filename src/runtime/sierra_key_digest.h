#pragma once

#include <cstdint>

namespace sierra_detail {

struct KeyDigest {
    std::uint32_t message[16], chain[4];
    std::uint8_t tail[64];
    std::uint32_t bitCountLow, bitCountHigh;

    // SierraPt 10046E70 / SierraUp 0048A230 leave the scratch bytes alone.
    void reset() {
        chain[0] = 0x67452301u;
        bitCountLow = 0;
        bitCountHigh = 0;
        chain[1] = 0xefcdab89u;
        chain[2] = 0x98badcfeu;
        chain[3] = 0x10325476u;
    }

    // SierraPt 100475F0 / SierraUp 0048A9B0: four MD5 rounds over the stored words.
    void mix() {
        static constexpr std::uint32_t constants[] = {
            0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
            0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
            0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
            0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
            0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
            0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
            0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
            0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
        };
        static constexpr unsigned shifts[4][4]{{7, 12, 17, 22}, {5, 9, 14, 20}, {4, 11, 16, 23}, {6, 10, 15, 21}};
        auto a = chain[0], b = chain[1], c = chain[2], d = chain[3];
        for (unsigned i = 0; i != 64; ++i) {
            const auto round = i / 16;
            std::uint32_t value;
            unsigned word;
            switch (round) {
            case 0: value = d ^ (b & (c ^ d)); word = i; break;
            case 1: value = c ^ (d & (b ^ c)); word = (5 * i + 1) & 15; break;
            case 2: value = b ^ c ^ d; word = (3 * i + 5) & 15; break;
            default: value = c ^ (b | ~d); word = (7 * i) & 15; break;
            }
            const auto sum = a + value + constants[i] + message[word];
            const auto shift = shifts[round][i & 3];
            a = d;
            d = c;
            c = b;
            b += (sum << shift) | (sum >> (32 - shift));
        }
        chain[0] += a;
        chain[1] += b;
        chain[2] += c;
        chain[3] += d;
    }
};
static_assert(sizeof(KeyDigest) == 0x98);

} // namespace sierra_detail
