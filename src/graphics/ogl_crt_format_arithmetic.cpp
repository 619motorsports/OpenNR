#include "ogl_crt_format.h"

namespace nr::graphics {

// rend_ogl.dll 1005A3A0, 104 bytes. DIV islands retain native hardware faults and raw-word epochs.
__declspec(noinline) std::uint64_t __stdcall ogl_format_unsigned_divide_1005a3a0(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto divisor_high = packet[3];
    if (!divisor_high) {
        auto divisor = packet[2];
        auto numerator_high = packet[1];
        std::uint32_t quotient_high, remainder;
        __asm {
            mov eax, numerator_high
            xor edx, edx
            div divisor
            mov quotient_high, eax
            mov remainder, edx
        }
        auto numerator_low = packet[0];
        std::uint32_t quotient_low;
        __asm {
            mov eax, numerator_low
            mov edx, remainder
            div divisor
            mov quotient_low, eax
        }
        OglFormatDoubleWord result;
        result.words.low = quotient_low;
        result.words.high = quotient_high;
        return result.value;
    }
    auto divisor_low = packet[2];
    auto shifted_high = packet[1];
    auto shifted_low = packet[0];
    do {
        divisor_low = (divisor_low >> 1) | (divisor_high << 31);
        divisor_high >>= 1;
        shifted_low = (shifted_low >> 1) | (shifted_high << 31);
        shifted_high >>= 1;
    } while (divisor_high);
    std::uint32_t quotient;
    __asm {
        mov eax, shifted_low
        mov edx, shifted_high
        div divisor_low
        mov quotient, eax
    }
    auto factor = packet[3];
    std::uint32_t product_cross, product_low, product_high;
    __asm {
        mov eax, quotient
        mul factor
        mov product_cross, eax
    }
    factor = packet[2];
    __asm {
        mov eax, factor
        mul quotient
        mov product_low, eax
        mov product_high, edx
    }
    auto combined_high = product_high + product_cross;
    bool too_large = combined_high < product_high;
    if (!too_large) {
        const auto numerator_high = packet[1];
        if (combined_high > numerator_high) too_large = true;
        else if (combined_high == numerator_high) too_large = product_low > packet[0];
    }
    if (too_large) --quotient;
    return quotient;
}

// rend_ogl.dll 10061DD0, 117 bytes. Read the low numerator only after the first small-divisor DIV.
__declspec(noinline) std::uint64_t __stdcall ogl_format_unsigned_remainder_10061dd0(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto divisor_high = packet[3];
    if (!divisor_high) {
        auto divisor = packet[2];
        auto numerator_high = packet[1];
        std::uint32_t remainder;
        __asm {
            mov eax, numerator_high
            xor edx, edx
            div divisor
            mov remainder, edx
        }
        auto numerator_low = packet[0];
        __asm {
            mov eax, numerator_low
            mov edx, remainder
            div divisor
            mov remainder, edx
        }
        return remainder;
    }
    auto divisor_low = packet[2];
    auto shifted_high = packet[1];
    auto shifted_low = packet[0];
    do {
        divisor_low = (divisor_low >> 1) | (divisor_high << 31);
        divisor_high >>= 1;
        shifted_low = (shifted_low >> 1) | (shifted_high << 31);
        shifted_high >>= 1;
    } while (divisor_high);
    std::uint32_t quotient;
    __asm {
        mov eax, shifted_low
        mov edx, shifted_high
        div divisor_low
        mov quotient, eax
    }
    auto factor = packet[3];
    std::uint32_t product_cross, product_low, product_high;
    __asm {
        mov eax, quotient
        mul factor
        mov product_cross, eax
    }
    factor = packet[2];
    __asm {
        mov eax, quotient
        mul factor
        mov product_low, eax
        mov product_high, edx
    }
    const auto combined_high = product_high + product_cross;
    bool too_large = combined_high < product_high;
    product_high = combined_high;
    if (!too_large) {
        const auto numerator_high = packet[1];
        if (product_high > numerator_high) too_large = true;
        else if (product_high == numerator_high) too_large = product_low > packet[0];
    }
    if (too_large) {
        const auto subtract_low = packet[2];
        const auto old_low = product_low;
        product_low -= subtract_low;
        product_high = product_high - packet[3] - static_cast<std::uint32_t>(old_low < subtract_low);
    }
    const auto numerator_low = packet[0];
    const auto old_low = product_low;
    product_low -= numerator_low;
    product_high = product_high - packet[1] - static_cast<std::uint32_t>(old_low < numerator_low);
    const auto negative_high = 0u - product_high;
    const auto negative_low = 0u - product_low;
    OglFormatDoubleWord result;
    result.words.low = negative_low;
    result.words.high = negative_high - static_cast<std::uint32_t>(product_low != 0);
    return result.value;
}

}
