#pragma once

// Cross-platform compatibility macros for MSVC symbol aliases, 32-bit layout
// assertions, and x87 80-bit extended-precision assertions.

// NR_MSVC_ALIAS(sym):
// On Windows i386 builds, binds a C++ declaration to its exact MSVC-mangled
// linker symbol via __asm__(sym). On LP64 and non-Windows targets, expands to
// nothing so standard native mangling is used.
#if defined(_WIN32) && defined(__i386__)
#define NR_MSVC_ALIAS(sym) __asm__(sym)
#else
#define NR_MSVC_ALIAS(sym)
#endif

// NR_ASSERT_LAYOUT_32(expr, msg):
// Enforces original 32-bit binary struct size/offset assertions on ILP32
// targets (sizeof(void*) == 4), and becomes a no-op on LP64 targets where
// native pointers are 8 bytes.
//
// NR_ALIGNAS_32(n):
// Applies alignas(n) on ILP32 targets (sizeof(void*) == 4), and becomes empty
// on LP64 targets where pointer-containing structs have natural alignment 8
// (Clang rejects alignas(4) < alignof(T)).
#if (defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4) || \
    (defined(_WIN32) && !defined(_WIN64))
#define NR_ASSERT_LAYOUT_32(expr, msg) static_assert(expr, msg)
#define NR_ALIGNAS_32(n) alignas(n)
#else
#define NR_ASSERT_LAYOUT_32(expr, msg) static_assert(true, "")
#define NR_ALIGNAS_32(n)
#endif

// NR_ASSERT_X87_80():
// Verifies 80-bit extended x87 long double (64-bit significand, 15-bit
// exponent) on x86/x86_64 targets that provide it. No-op on arm64 (e.g.
// Apple Silicon macOS) where long double is 64-bit IEEE-754 double.
#if (defined(__i386__) || defined(__x86_64__)) && (!defined(_WIN32) || defined(NR2003_EXTENDED_X87))
#define NR_ASSERT_X87_80()                                                     \
    static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384,        \
                  "Expected 80-bit extended x87 long double on x86/x86_64")
#else
#define NR_ASSERT_X87_80() static_assert(true, "")
#endif

// NR_UNIX_DATA_ALIAS(alias_elf, target_elf):
// Emits a same-TU ELF/Mach-O data symbol alias on non-Windows targets.
#if defined(_WIN32)
#define NR_UNIX_DATA_ALIAS(alias_elf, target_elf)
#elif defined(__APPLE__)
#define NR_UNIX_DATA_ALIAS(alias_elf, target_elf)                              \
    __asm__(".globl _" alias_elf "\n_" alias_elf " = _" target_elf "\n")
#else
#define NR_UNIX_DATA_ALIAS(alias_elf, target_elf)                              \
    __asm__(".globl " alias_elf "\n.set " alias_elf ", " target_elf "\n")
#endif
