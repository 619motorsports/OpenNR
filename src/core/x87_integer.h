#pragma once

#include <cstdint>

static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr2003::core {

__attribute__((always_inline)) inline std::int64_t binding_truncate_integer(long double value) {
    std::uint16_t previous;
    __asm__ volatile("fstcw %0" : "=m"(previous));
    const auto toward_zero = static_cast<std::uint16_t>(previous | 0x0c00u);
    std::int64_t integer;
    __asm__ volatile("fldcw %2; fistpll %0; fldcw %3"
        : "=m"(integer) : "t"(value), "m"(toward_zero), "m"(previous) : "st", "memory");
    return integer;
}

__attribute__((always_inline)) inline void binding_store_rounded_integer(volatile std::uint32_t& word, long double value) {
    __asm__ volatile("fistpl %0" : "=m"(word) : "t"(value) : "st");
}

}
