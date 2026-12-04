#include "ogl_numeric_backends.h"

namespace nr::graphics {

namespace {
volatile std::uint16_t& word(OglExtended12* p, unsigned offset) {
    return *reinterpret_cast<volatile std::uint16_t*>(p->bytes + offset);
}
std::uint16_t word(const OglExtended12* p, unsigned offset) {
    return *reinterpret_cast<const volatile std::uint16_t*>(p->bytes + offset);
}
volatile std::uint32_t& dword(OglExtended12* p, unsigned offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(p->bytes + offset);
}
std::uint32_t dword(const OglExtended12* p, unsigned offset) {
    return *reinterpret_cast<const volatile std::uint32_t*>(p->bytes + offset);
}
}

// rend_ogl.dll 0x10063d42, 544 bytes. The product retains only the five upper convolution diagonals.
void __cdecl multiply_ogl_extended_10063d42(OglExtended12* left, const OglExtended12* right) {
    const auto right_sign_exponent = word(right, 10);
    OglWord96 product{};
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
    auto* result = reinterpret_cast<OglExtended12*>(&product);
    for (unsigned diagonal = 0; diagonal < 5; ++diagonal) {
        for (unsigned i = 0; i < 5 - diagonal; ++i) {
            const auto a = word(left, (diagonal + i) * 2);
            const auto b = word(right, (4 - i) * 2);
            const auto offset = diagonal * 2;
            if (addcarry_ogl_word_10063483(dword(result, offset), std::uint32_t(a) * b,
                    reinterpret_cast<std::uint32_t*>(result->bytes + offset)) != 0) {
                ++word(result, offset + 4);
            }
        }
    }
    exponent += 0xc002;
    if (static_cast<std::int16_t>(exponent) > 0) {
        do {
            if ((result->bytes[11] & 0x80) != 0) break;
            shiftleft_ogl_words_10063502(&product);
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
                shiftright_ogl_words_10063530(&product);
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

// rend_ogl.dll 0x10063f62, 124 bytes. Native callers constrain the table index to the 4096 group.
void __cdecl scale_ogl_decimal_10063f62(OglExtended12* value, std::int32_t exponent, std::int32_t keep_extra) {
    const OglWord96* table = ogl_pow10_positive_10075340;
    if (exponent == 0) return;
    if (exponent < 0) {
        exponent = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(exponent));
        table = ogl_pow10_negative_100754a0;
    }
    if (keep_extra == 0) word(value, 0) = 0;
    std::uint32_t group = 0;
    while (exponent != 0) {
        const auto digit = static_cast<std::uint32_t>(exponent) & 7;
        exponent >>= 3;
        if (digit != 0) {
            const auto* factor = reinterpret_cast<const OglExtended12*>(
                reinterpret_cast<std::uintptr_t>(table) + group * 84 + digit * 12 - 12);
            OglExtended12 adjusted;
            if (word(factor, 0) >= 0x8000) {
                dword(&adjusted, 0) = dword(factor, 0);
                dword(&adjusted, 4) = dword(factor, 4);
                dword(&adjusted, 8) = dword(factor, 8);
                --dword(&adjusted, 2);
                factor = &adjusted;
            }
            multiply_ogl_extended_10063d42(value, factor);
        }
        ++group;
    }
}

}
