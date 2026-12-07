#ifdef _WIN32
#include <cstdint>
#include <immintrin.h>
#include <intrin.h>

namespace {
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;
static_assert(sizeof(void*) == 4);
i64 pair(u32 low, u32 high) {
    return static_cast<i64>((static_cast<u64>(high) << 32) | low);
}
}

// Native __allmul, 10003310..10003343. The ABI rule publishes its canonical name.
extern "C" i64 __stdcall native_allmul_10003310(i64 left, i64 right) {
    const u32 a = static_cast<u32>(left);
    const u32 ah = static_cast<u32>(static_cast<u64>(left) >> 32);
    const u32 b = static_cast<u32>(right);
    const u32 bh = static_cast<u32>(static_cast<u64>(right) >> 32);
    const u64 product = __emulu(a, b);
    if ((ah | bh) == 0) return static_cast<i64>(product);
    return pair(static_cast<u32>(product), static_cast<u32>(product >> 32) + ah * b + a * bh);
}

// Native __alldiv, 10003350..100033F9. Magnitudes and signs wrap as native words.
extern "C" i64 __stdcall native_alldiv_10003350(i64 left, i64 right) {
    u32 a = static_cast<u32>(left);
    u32 ah = static_cast<u32>(static_cast<u64>(left) >> 32);
    u32 b = static_cast<u32>(right);
    u32 bh = static_cast<u32>(static_cast<u64>(right) >> 32);
    unsigned signs = 0;
    if (static_cast<std::int32_t>(ah) < 0) {
        ++signs;
        ah = 0u - ah - (a != 0);
        a = 0u - a;
    }
    if (static_cast<std::int32_t>(bh) < 0) {
        ++signs;
        bh = 0u - bh - (b != 0);
        b = 0u - b;
    }
    u32 quotient, high;
    u32 remainder;
    if (bh == 0) {
        high = ah / b;
        const u32 upper_remainder = ah % b;
        quotient = _udiv64((static_cast<u64>(upper_remainder) << 32) | a, b, &remainder);
    } else {
        u32 divisor_low = b, divisor_high = bh;
        u32 dividend_low = a, dividend_high = ah;
        do {
            divisor_low = (divisor_low >> 1) | (divisor_high << 31);
            divisor_high >>= 1;
            dividend_low = (dividend_low >> 1) | (dividend_high << 31);
            dividend_high >>= 1;
        } while (divisor_high != 0);
        quotient = _udiv64((static_cast<u64>(dividend_high) << 32) | dividend_low, divisor_low, &remainder);
        const u64 product = __emulu(b, quotient);
        const u32 upper = static_cast<u32>(product >> 32);
        const u32 product_high = upper + quotient * bh;
        if (product_high < upper || product_high > ah ||
            (product_high == ah && static_cast<u32>(product) > a)) --quotient;
        high = 0;
    }
    if (signs == 1) {
        high = 0u - high - (quotient != 0);
        quotient = 0u - quotient;
    }
    return pair(quotient, high);
}
#endif
