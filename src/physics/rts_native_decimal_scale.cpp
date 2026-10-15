#include "rts_native_float_binary.h"

namespace nr::physics {

namespace {
volatile std::uint16_t& word(RtsExtended12* p, unsigned offset) {
    return *reinterpret_cast<volatile std::uint16_t*>(p->bytes + offset);
}
std::uint16_t word(const RtsExtended12* p, unsigned offset) {
    return *reinterpret_cast<const volatile std::uint16_t*>(p->bytes + offset);
}
volatile std::uint32_t& dword(RtsExtended12* p, unsigned offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(p->bytes + offset);
}
std::uint32_t dword(const RtsExtended12* p, unsigned offset) {
    return *reinterpret_cast<const volatile std::uint32_t*>(p->bytes + offset);
}
}

// rts.dll 0x10023a6c, 544 bytes. The product retains only the five upper convolution diagonals.
void __cdecl rts_multiply12_10023a6c(RtsExtended12* left, const RtsExtended12* right) {
    const auto right_sign_exponent = word(right, 10);
    RtsWord96 product{};
    const auto left_sign_exponent = word(left, 10);
    const auto left_exponent = left_sign_exponent & 0x7fff;
    const auto right_exponent = right_sign_exponent & 0x7fff;
    const auto sign = (right_sign_exponent ^ left_sign_exponent) & 0x8000;
    std::uint32_t exponent = left_exponent + right_exponent;
    auto infinity = [&] {
        dword(left, 4) &= 0;
        dword(left, 0) &= 0;
        dword(left, 8) = 0x7fff8000u + (sign != 0 ? 0x80000000u : 0);
    };
    auto zero = [&] {
        dword(left, 8) = 0;
        dword(left, 4) = 0;
        dword(left, 0) = 0;
    };
    if (left_exponent >= 0x7fff || right_exponent >= 0x7fff || exponent > 0xbffd) {
        infinity();
        return;
    }
    if (exponent <= 0x3fbf) {
        zero();
        return;
    }
    if (left_exponent == 0) {
        ++exponent;
        if ((dword(left, 8) & 0x7fffffff) == 0 && dword(left, 4) == 0 && dword(left, 0) == 0) {
            word(left, 10) = 0;
            return;
        }
    }
    if (right_exponent == 0) {
        ++exponent;
        if ((dword(right, 8) & 0x7fffffff) == 0 && dword(right, 4) == 0 && dword(right, 0) == 0) {
            zero();
            return;
        }
    }
    auto* result = reinterpret_cast<RtsExtended12*>(&product);
    for (unsigned diagonal = 0; diagonal < 5; ++diagonal) {
        for (unsigned i = 0; i < 5 - diagonal; ++i) {
            const auto a = word(left, (diagonal + i) * 2);
            const auto b = word(right, (4 - i) * 2);
            const auto offset = diagonal * 2;
            if (rts_addcarry_100220a2(dword(result, offset), std::uint32_t(a) * b,
                    reinterpret_cast<std::uint32_t*>(result->bytes + offset)) != 0) {
                ++word(result, offset + 4);
            }
        }
    }
    exponent += 0xc002;
    if (static_cast<std::int16_t>(exponent) > 0) {
        do {
            if ((result->bytes[11] & 0x80) != 0) break;
            rts_shl12_10022121(&product);
            exponent += 0xffff;
        } while (static_cast<std::int16_t>(exponent) > 0);
    }
    if (static_cast<std::int16_t>(exponent) <= 0) {
        exponent += 0xffff;
        if (static_cast<std::int16_t>(exponent) < 0) {
            const auto shifts = -std::int32_t(static_cast<std::int16_t>(exponent));
            exponent += shifts;
            bool sticky = false;
            for (int i = 0; i < shifts; ++i) {
                if ((result->bytes[0] & 1) != 0) sticky = true;
                rts_shr12_1002214f(&product);
            }
            if (sticky) result->bytes[0] |= 1;
        }
    }
    if (word(result, 0) > 0x8000 || (dword(result, 0) & 0x1ffff) == 0x18000) {
        if (dword(result, 2) == 0xffffffff) {
            dword(result, 2) &= 0;
            if (dword(result, 6) == 0xffffffff) {
                dword(result, 6) &= 0;
                if (word(result, 10) == 0xffff) {
                    ++exponent;
                    word(result, 10) = 0x8000;
                } else ++word(result, 10);
            } else ++dword(result, 6);
        } else ++dword(result, 2);
    }
    if (static_cast<std::uint16_t>(exponent) >= 0x7fff) {
        infinity();
        return;
    }
    word(left, 0) = word(result, 2);
    dword(left, 2) = dword(result, 4);
    dword(left, 6) = dword(result, 8);
    word(left, 10) = static_cast<std::uint16_t>(exponent | sign);
}

// rts.dll 0x10023c8c, 124 bytes. Native callers constrain the table index to the 4096 group.
void __cdecl rts_scale10_10023c8c(RtsExtended12* value, std::int32_t exponent, std::int32_t keep_extra) {
    const RtsWord96* table = rts_pow10_positive_1002fa30;
    if (exponent == 0) return;
    if (exponent < 0) {
        exponent = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(exponent));
        table = rts_pow10_negative_1002fb90;
    }
    if (keep_extra == 0) word(value, 0) = 0;
    std::uint32_t group = 0;
    while (exponent != 0) {
        const auto digit = static_cast<std::uint32_t>(exponent) & 7;
        exponent >>= 3;
        if (digit != 0) {
            const auto* factor = reinterpret_cast<const RtsExtended12*>(
                reinterpret_cast<std::uintptr_t>(table) + group * 84 + digit * 12 - 12);
            RtsExtended12 adjusted;
            if (word(factor, 0) >= 0x8000) {
                dword(&adjusted, 0) = dword(factor, 0);
                dword(&adjusted, 4) = dword(factor, 4);
                dword(&adjusted, 8) = dword(factor, 8);
                --dword(&adjusted, 2);
                factor = &adjusted;
            }
            rts_multiply12_10023a6c(value, factor);
        }
        ++group;
    }
}

}
