#pragma once

#if !defined(__clang__) || !defined(__i386__) || !defined(NR2003_EXTENDED_X87)
#error These primitives require the strict i386 x87 compiler rule.
#endif

namespace nr2003::core {
// Use the hardware operations with the caller's x87 control word.
__attribute__((always_inline)) inline long double binding_atan(long double y, long double x) {
    long double result;
    __asm__ volatile("fpatan" : "=t"(result) : "0"(x), "u"(y) : "st(1)");
    return result;
}
__attribute__((always_inline)) inline long double binding_cos(long double value) {
    long double result;
    __asm__ volatile("fcos" : "=t"(result) : "0"(value));
    return result;
}
__attribute__((always_inline)) inline long double binding_sin(long double value) {
    long double result;
    __asm__ volatile("fsin" : "=t"(result) : "0"(value));
    return result;
}
__attribute__((always_inline)) inline long double binding_tan(long double angle) {
    __asm__ volatile("fptan; fstp %%st(0)" : "=t"(angle) : "0"(angle));
    return angle;
}
__attribute__((always_inline)) inline void binding_sincos(float angle, float& cosine, float& sine) {
    __asm__ volatile("flds %2; fsincos; fstps %0; fstps %1"
                     : "=m"(cosine), "=m"(sine) : "m"(angle) : "st", "st(1)");
}
__attribute__((always_inline)) inline long double binding_load_float(const volatile float& source) {
    long double value;
    __asm__ volatile("flds %1" : "=t"(value) : "m"(source));
    return value;
}
struct X87FloatBytes { unsigned char data[4]; };

__attribute__((always_inline)) inline void binding_copy_float(void* output, long double value) {
    __asm__ volatile("fsts %0" : "=m"(*static_cast<X87FloatBytes*>(output)) : "t"(value));
}

__attribute__((always_inline)) inline void binding_store_float(void* output, long double value) {
    __asm__ volatile("fstps %0" : "=m"(*static_cast<X87FloatBytes*>(output)) : "t"(value) : "st");
}
__attribute__((always_inline)) inline long double binding_subtract_float(long double left,
                                                                         const volatile float& right) {
    __asm__ volatile("fsubs %1" : "+t"(left) : "m"(right));
    return left;
}
__attribute__((always_inline)) inline long double binding_subtract_from_float(
    long double subtrahend, const volatile float& minuend) {
    __asm__ volatile("fsubrs %1" : "+t"(subtrahend) : "m"(minuend));
    return subtrahend;
}
__attribute__((always_inline)) inline long double binding_add_float(long double left,
                                                                    const volatile float& right) {
    __asm__ volatile("fadds %1" : "+t"(left) : "m"(right));
    return left;
}

__attribute__((always_inline)) inline long double binding_multiply_float(long double value, const volatile float& factor) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}
__attribute__((always_inline)) inline long double binding_divide_float(long double value, const volatile float& divisor) {
    __asm__ volatile("fdivs %1" : "+t"(value) : "m"(divisor));
    return value;
}

enum class X87Order : unsigned short { greater = 0, less = 0x100, equal = 0x4000, unordered = 0x4500 };

// FCOM gives invalid priority over a denormal memory operand.
__attribute__((always_inline)) inline X87Order binding_compare_float(long double left, const volatile float& right) {
    unsigned short status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return static_cast<X87Order>(status & 0x4500u);
}

struct X87DoubleBytes { unsigned char data[8]; };

__attribute__((always_inline)) inline long double binding_load_double(const volatile void* source) {
    long double value;
    __asm__ volatile("fldl %1" : "=t"(value) : "m"(*static_cast<const volatile X87DoubleBytes*>(source)));
    return value;
}

__attribute__((always_inline)) inline long double binding_subtract_from_double(
    long double subtrahend, const volatile void* minuend) {
    __asm__ volatile("fsubrl %1" : "+t"(subtrahend) : "m"(*static_cast<const volatile X87DoubleBytes*>(minuend)));
    return subtrahend;
}

__attribute__((always_inline)) inline long double binding_add_double(long double input, const volatile void* addend) {
    __asm__ volatile("faddl %1" : "+t"(input) : "m"(*static_cast<const volatile X87DoubleBytes*>(addend)));
    return input;
}
__attribute__((always_inline)) inline void binding_store_double(volatile void* output, long double value) {
    __asm__ volatile("fstpl %0" : "=m"(*static_cast<volatile X87DoubleBytes*>(output)) : "t"(value) : "st");
}
__attribute__((always_inline)) inline X87Order binding_compare_double(long double left, const volatile void* right) {
    unsigned short status;
    __asm__ volatile("fcompl %2; fnstsw %%ax"
                     : "=a"(status) : "t"(left), "m"(*static_cast<const volatile X87DoubleBytes*>(right)) : "st");
    return static_cast<X87Order>(status & 0x4500u);
}
__attribute__((always_inline)) inline bool binding_equal_float(const float& left, const float& right) {
    unsigned short status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                     : "=a"(status) : "m"(left), "m"(right) : "st");
    return (status & 0x4400u) == 0x4000u;
}

__attribute__((always_inline)) inline long double binding_exp(long double value) {
    __asm__ volatile(
        "fldl2e; fmulp; fld %%st(0); frndint; fxch %%st(1); "
        "fsub %%st(1), %%st; f2xm1; fld1; faddp; fscale; fstp %%st(1)"
        : "+t"(value) : : "st(1)", "st(2)");
    return value;
}

__attribute__((always_inline)) inline long double binding_log(long double value) {
    long double result;
    __asm__ volatile("fldln2\n\tfxch\n\tfyl2x" : "=t"(result) : "0"(value));
    return result;
}
__attribute__((always_inline)) inline long double binding_exp2(long double exponent) {
    long double whole;
    __asm__ volatile("frndint" : "=t"(whole) : "0"(exponent));
    auto fraction = -(whole - exponent);
    __asm__ volatile("f2xm1" : "+t"(fraction));
    auto significand = fraction + 1.0L;
    __asm__ volatile("fscale; fstp %%st(1)"
                     : "+t"(significand) : "u"(whole) : "st(1)");
    return significand;
}
}
