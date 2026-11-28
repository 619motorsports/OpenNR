#include "config_float_startup.h"

#include <windows.h>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::menus::config {

extern std::int32_t volatile character_width_00433a48;
extern const volatile std::uint8_t* volatile character_classes_0043383c;
extern std::uint32_t volatile locale_enabled_00446f04;
extern std::uint32_t volatile crt_locale_gate_004471f8;
extern LONG volatile crt_locale_users_004471fc;
using CrtInterlockedCounter = LONG (WINAPI*)(LONG volatile*);
extern CrtInterlockedCounter interlocked_increment_iat_0042f07c;
extern CrtInterlockedCounter interlocked_decrement_iat_0042f080;

void __cdecl crt_lock_00426128(std::uint32_t);
void __cdecl crt_unlock_00426189(std::uint32_t);
void __cdecl crt_fatal_error_00424f8a(std::uint32_t);
std::uint32_t __cdecl classify_character_004263e3(std::uint32_t, std::uint32_t);
std::int32_t __cdecl map_multibyte_0042cc7d(std::uint32_t, std::uint32_t, const void*, std::int32_t,
                                         void*, std::int32_t, std::uint32_t, std::uint32_t);
void __cdecl format_config_float_00425b32(const void*, char*, std::int32_t, std::int32_t, std::int32_t);
void __cdecl assign_config_float_00425842(std::int32_t, void*, const char*);

std::uint32_t volatile crt_decimal_point_00433a4c = '.';
volatile CrtFloatDispatch crt_float_dispatch_004335f0 = {
    {trap_config_float_0042998b}, {trap_config_float_0042998b}, {trap_config_float_0042998b},
    {trap_config_float_0042998b}, {trap_config_float_0042998b}, {trap_config_float_0042998b},
};

// 0042998B: the Config fatal path may return through its exit cell.
__declspec(noinline) void __cdecl trap_config_float_0042998b() {
    crt_fatal_error_00424f8a(2);
}

namespace {
constexpr double float_zero_0042f918 = 0.0;
constexpr double fdiv_threshold_0042f920 = 1.0;
constexpr double fdiv_numerator_0042f928 = 4195835.0;
constexpr double fdiv_denominator_0042f930 = 3145727.0;
constexpr char fdiv_feature_0042f938[] = "IsProcessorFeaturePresent";
constexpr char fdiv_library_0042f954[] = "KERNEL32";

std::uint16_t compare_x87(long double value, const double& bound) {
    std::uint16_t status;
    __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(bound) : "st");
    return status;
}

char decimal_point() {
    return *reinterpret_cast<const volatile char*>(&crt_decimal_point_00433a4c);
}

std::uint32_t classify_float_character_table(std::uint32_t character, std::uint32_t mask) {
    const auto address = reinterpret_cast<std::uintptr_t>(character_classes_0043383c) + character * 2u;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & mask;
}

std::int32_t lower_ascii(std::int32_t character) {
    return character >= 'A' && character <= 'Z' ? character + 0x20 : character;
}

// 00428F26: signed test before classifying; DBCS input and mapped output pack differently.
std::int32_t lower_character_unlocked_00428f26(std::int32_t character) {
    if (locale_enabled_00446f04 == 0) return lower_ascii(character);
    if (character < 0x100) {
        const auto word = static_cast<std::uint32_t>(character);
        const auto uppercase = character_width_00433a48 > 1 ? classify_character_004263e3(word, 1)
                                                            : classify_float_character_table(word, 1);
        if (uppercase == 0) return character;
    }

    const auto low = static_cast<std::uint8_t>(character);
    const auto high = static_cast<std::uint8_t>(static_cast<std::uint32_t>(character) >> 8);
    const bool lead = (character_classes_0043383c[high * 2u + 1u] & 0x80u) != 0;
    const std::uint8_t input[] = {lead ? high : low, lead ? low : std::uint8_t{0}, 0};
    std::uint8_t output[3];
    const auto written = map_multibyte_0042cc7d(locale_enabled_00446f04, 0x100,
                                              input, lead ? 2 : 1, output, 3, 0, 1);
    if (written == 0) return character;
    if (written == 1) return output[0];
    return (static_cast<std::uint32_t>(output[1]) << 8) | output[0];
}

// 00428EB7: the decrement import is captured after testing the locale gate.
std::int32_t lower_character_00428eb7(std::int32_t character) {
    if (locale_enabled_00446f04 == 0) return lower_ascii(character);
    interlocked_increment_iat_0042f07c(&crt_locale_users_004471fc);
    const bool waiting = crt_locale_gate_004471f8 != 0;
    const auto decrement = interlocked_decrement_iat_0042f080;
    if (waiting) {
        decrement(&crt_locale_users_004471fc);
        crt_lock_00426128(0x13);
    }
    const auto result = lower_character_unlocked_00428f26(character);
    if (waiting) crt_unlock_00426189(0x13);
    else decrement(&crt_locale_users_004471fc);
    return result;
}
}

// 00425782: insert the locale decimal and shift through the first written NUL.
__declspec(noinline) void __cdecl insert_config_decimal_00425782(char* text) {
    auto* cursor = static_cast<volatile char*>(text);
    if (lower_character_00428eb7(static_cast<std::int8_t>(*cursor)) != 'e') {
        for (;;) {
            ++cursor;
            const bool multibyte = character_width_00433a48 > 1;
            const auto word = static_cast<std::uint32_t>(static_cast<std::int8_t>(*cursor));
            const auto digit = multibyte ? classify_character_004263e3(word, 4)
                                         : classify_float_character_table(word, 4);
            if (digit == 0) break;
        }
    }
    const char decimal = decimal_point();
    char previous = *cursor;
    *cursor++ = decimal;
    char written;
    do {
        const char next = *cursor;
        *cursor = previous;
        previous = next;
        written = *cursor++;
    } while (written != '\0');
}

// 004257DC: crop fractional zeros, then move the exponent (or terminator) forward.
__declspec(noinline) void __cdecl trim_config_float_004257dc(char* text) {
    auto* cursor = static_cast<volatile char*>(text);
    const char decimal = decimal_point();
    char current = *cursor;
    while (current != '\0' && current != decimal) current = *++cursor;
    if (*cursor++ == '\0') return;
    current = *cursor;
    while (current != '\0' && current != 'e' && current != 'E') current = *++cursor;
    auto* tail = cursor;
    do { --cursor; } while (*cursor == '0');
    if (*cursor == decimal) --cursor;
    do {
        current = *tail++;
        *++cursor = current;
    } while (current != '\0');
}

// 0042582A: C0 is set for both less-than and unordered, but not for either zero.
__declspec(noinline) std::int32_t __cdecl sign_config_float_0042582a(const void* value) {
    double binary64;
    __builtin_memcpy(&binary64, value, sizeof(binary64));
    return (compare_x87(binary64, float_zero_0042f918) & 0x0100u) == 0;
}

// 004248C4: the first write is to the second cell, not the first.
__declspec(noinline) void __cdecl install_config_float_dispatch_004248c4() {
    crt_float_dispatch_004335f0.trim.publish(trim_config_float_004257dc);
    crt_float_dispatch_004335f0.convert.publish(format_config_float_00425b32);
    crt_float_dispatch_004335f0.assign.publish(assign_config_float_00425842);
    crt_float_dispatch_004335f0.decimal.publish(insert_config_decimal_00425782);
    crt_float_dispatch_004335f0.nonnegative.publish(sign_config_float_0042582a);
    crt_float_dispatch_004335f0.convert_again.publish(format_config_float_00425b32);
}

// 0042571B: the quotient and product stay extended; the remainder is stored as binary64.
__declspec(noinline) std::int32_t __cdecl probe_config_fdiv_0042571b() {
    volatile double denominator = fdiv_denominator_0042f930;
    volatile double numerator = fdiv_numerator_0042f928;
    const long double quotient = static_cast<long double>(numerator) / denominator;
    const long double product = quotient * denominator;
    volatile double difference = static_cast<double>(static_cast<long double>(numerator) - product);
    return (compare_x87(difference, fdiv_threshold_0042f920) & 0x4100u) == 0;
}

// 00425759: preserve the original BOOL value, not just its truth value.
__declspec(noinline) std::int32_t __cdecl detect_config_fdiv_00425759() {
    const auto module = GetModuleHandleA(fdiv_library_0042f954);
    if (module != nullptr) {
        using QueryFeature = BOOL (WINAPI*)(DWORD);
        const auto query = reinterpret_cast<QueryFeature>(GetProcAddress(module, fdiv_feature_0042f938));
        if (query != nullptr) return query(0);
    }
    return probe_config_fdiv_0042571b();
}

// 00425709: 00428D9C and 00428E2E round-trip the mask/rounding/infinity fields.
// The fixed abstract precision value 10000h maps to hardware 0200h.
__declspec(noinline) void __cdecl set_config_float_precision_00425709() {
    std::uint16_t control;
    __asm__ volatile("fstcw %0" : "=m"(control));
    control = (control & 0x1c3fu) | 0x0200u;
    __asm__ volatile("fldcw %0" : : "m"(control) : "memory");
}

// 004248AC: publish, detect/store, set precision, then clear without waiting.
__declspec(noinline) void __cdecl initialize_config_float_004248ac() {
    install_config_float_dispatch_004248c4();
    crt_fdiv_bug_00446cf0 = detect_config_fdiv_00425759();
    set_config_float_precision_00425709();
    __asm__ volatile("fnclex" : : : "memory");
}

// 00433338 and 0043333C both hold 004248C3, a lone RET.
__declspec(noinline) void __cdecl noop_config_float_004248c3() {}
CrtFloatRawTarget volatile crt_optional_initializer_00433334 = initialize_config_float_004248ac;
CrtFloatRawTarget volatile crt_float_noop_00433338 = noop_config_float_004248c3;
CrtFloatRawTarget volatile crt_float_noop_0043333c = noop_config_float_004248c3;

}
