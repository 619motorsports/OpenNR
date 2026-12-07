#pragma once

#include <cmath>
#include <cstring>

// On Windows i386 with NR2003_EXTENDED_X87 (-mlong-double-80), long double is 80-bit x87.
// On Linux x86_64 (SysV ABI), long double is natively 80-bit x87.
// On macOS arm64, long double is 64-bit IEEE-754 double.

namespace nr2003::core {

__attribute__((always_inline)) inline long double binding_atan(long double y, long double x) {
    return static_cast<long double>(std::atan2(static_cast<double>(y), static_cast<double>(x)));
}

__attribute__((always_inline)) inline long double binding_cos(long double value) {
    return static_cast<long double>(std::cos(static_cast<double>(value)));
}

__attribute__((always_inline)) inline long double binding_sin(long double value) {
    return static_cast<long double>(std::sin(static_cast<double>(value)));
}

__attribute__((always_inline)) inline long double binding_tan(long double angle) {
    return static_cast<long double>(std::tan(static_cast<double>(angle)));
}

__attribute__((always_inline)) inline void binding_sincos(float angle, float& cosine, float& sine) {
    const double radians = static_cast<double>(angle);
    cosine = static_cast<float>(std::cos(radians));
    sine = static_cast<float>(std::sin(radians));
}

__attribute__((always_inline)) inline long double binding_load_float(const volatile float& source) {
    return static_cast<long double>(source);
}

struct X87FloatBytes { unsigned char data[4]; };

__attribute__((always_inline)) inline void binding_copy_float(void* output, long double value) {
    const float rounded = static_cast<float>(value);
    std::memcpy(output, &rounded, sizeof(rounded));
}

__attribute__((always_inline)) inline void binding_store_float(void* output, long double value) {
    const float rounded = static_cast<float>(value);
    std::memcpy(output, &rounded, sizeof(rounded));
}

__attribute__((always_inline)) inline long double binding_subtract_float(long double left,
                                                                         const volatile float& right) {
    return left - static_cast<long double>(right);
}

__attribute__((always_inline)) inline long double binding_subtract_from_float(
    long double subtrahend, const volatile float& minuend) {
    return static_cast<long double>(minuend) - subtrahend;
}

__attribute__((always_inline)) inline long double binding_add_float(long double left,
                                                                    const volatile float& right) {
    return left + static_cast<long double>(right);
}

__attribute__((always_inline)) inline long double binding_multiply_float(long double value, const volatile float& factor) {
    return value * static_cast<long double>(factor);
}

__attribute__((always_inline)) inline long double binding_divide_float(long double value, const volatile float& divisor) {
    return value / static_cast<long double>(divisor);
}

enum class X87Order : unsigned short { greater = 0, less = 0x100, equal = 0x4000, unordered = 0x4500 };

__attribute__((always_inline)) inline X87Order binding_compare_float(long double left, const volatile float& right) {
    const long double rhs = static_cast<long double>(right);
    if (std::isnan(left) || std::isnan(rhs)) {
        return X87Order::unordered;
    }
    if (left < rhs) {
        return X87Order::less;
    }
    if (left > rhs) {
        return X87Order::greater;
    }
    return X87Order::equal;
}

struct X87DoubleBytes { unsigned char data[8]; };

__attribute__((always_inline)) inline long double binding_load_double(const volatile void* source) {
    const auto* bytes = static_cast<const volatile unsigned char*>(source);
    unsigned char local[8];
    for (int i = 0; i < 8; ++i) {
        local[i] = bytes[i];
    }
    double value = 0.0;
    std::memcpy(&value, local, sizeof(value));
    return static_cast<long double>(value);
}

__attribute__((always_inline)) inline long double binding_subtract_from_double(
    long double subtrahend, const volatile void* minuend) {
    return binding_load_double(minuend) - subtrahend;
}

__attribute__((always_inline)) inline long double binding_add_double(long double input, const volatile void* addend) {
    return input + binding_load_double(addend);
}

__attribute__((always_inline)) inline void binding_store_double(volatile void* output, long double value) {
    const double narrowed = static_cast<double>(value);
    unsigned char local[8];
    std::memcpy(local, &narrowed, sizeof(narrowed));
    auto* bytes = static_cast<volatile unsigned char*>(output);
    for (int i = 0; i < 8; ++i) {
        bytes[i] = local[i];
    }
}

__attribute__((always_inline)) inline X87Order binding_compare_double(long double left, const volatile void* right) {
    const long double rhs = binding_load_double(right);
    if (std::isnan(left) || std::isnan(rhs)) {
        return X87Order::unordered;
    }
    if (left < rhs) {
        return X87Order::less;
    }
    if (left > rhs) {
        return X87Order::greater;
    }
    return X87Order::equal;
}

__attribute__((always_inline)) inline bool binding_equal_float(const float& left, const float& right) {
    return left == right;
}

__attribute__((always_inline)) inline long double binding_exp(long double value) {
    return static_cast<long double>(std::exp(static_cast<double>(value)));
}

__attribute__((always_inline)) inline long double binding_log(long double value) {
    return static_cast<long double>(std::log(static_cast<double>(value)));
}

__attribute__((always_inline)) inline long double binding_exp2(long double exponent) {
    return static_cast<long double>(std::exp2(static_cast<double>(exponent)));
}

}
