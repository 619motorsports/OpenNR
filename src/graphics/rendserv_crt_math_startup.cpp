#include "../physics/rts_native_float_binary.h"

#include <cstdint>
#include <cstring>
#include <windows.h>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr::graphics {

extern "C" void __cdecl rendserv_crt_fatal_10029ee0(std::int32_t);

namespace {

using nr::physics::RtsExtended12;
using nr::physics::RtsFloatDescriptor;
using nr::physics::RtsStrflt;
using nr::physics::RtsWord96;
using nr::physics::rts_float_add;
using nr::physics::rts_float_offset;
using Hook = void (__cdecl*)();

constexpr char decimal_point = '.'; // 1003F040 has no observed writer.
constexpr RtsFloatDescriptor double_format{{1024, -1023, 53, 11, 64, 1023}};
constexpr RtsFloatDescriptor single_format{{128, -127, 24, 8, 32, 127}};

// 1002F275. All six cells point here before the installer runs.
void __cdecl float_not_loaded() { rendserv_crt_fatal_10029ee0(2); }

bool digit(char c) { return c >= '0' && c <= '9'; }

void insert_space(char* text, std::int32_t count) {
    if (count != 0)
        std::memmove(rts_float_offset(text, count), text, std::strlen(text) + 1);
}

void write_exponential(char* text, std::int32_t precision, bool capitals,
                       const RtsStrflt& value, bool general) {
    const bool negative = value.sign == '-';
    auto* cursor = text + negative;
    if (general) insert_space(cursor, precision > 0);
    if (negative) *text = '-';
    if (precision > 0) {
        *cursor = cursor[1];
        *++cursor = decimal_point;
    }
    auto* tail = rts_float_offset(cursor, rts_float_add(precision, !general));
    std::memcpy(tail, "e+000", 6); // 10035728
    if (capitals) *tail = 'E';
    if (*value.digits == '0') return;
    auto exponent = value.decimal_point - 1;
    if (exponent < 0) {
        tail[1] = '-';
        exponent = -exponent;
    }
    tail[2] += static_cast<char>(exponent / 100);
    tail[3] += static_cast<char>(exponent / 10 % 10);
    tail[4] += static_cast<char>(exponent % 10);
}

void write_fixed(char* text, std::int32_t precision, const RtsStrflt& value, bool general) {
    const auto point = value.decimal_point;
    auto* cursor = text + (value.sign == '-');
    if (general && point - 1 == precision) {
        auto* end = rts_float_offset(cursor, point - 1);
        end[0] = '0';
        end[1] = '\0';
    }
    if (value.sign == '-') *text = '-';
    if (point <= 0) {
        insert_space(cursor, 1);
        *cursor++ = '0';
    } else {
        cursor += point;
    }
    if (precision <= 0) return;
    insert_space(cursor, 1);
    *cursor++ = decimal_point;
    if (point < 0) {
        if (general || precision >= -point) precision = -point;
        insert_space(cursor, precision);
        std::memset(cursor, '0', static_cast<std::uint32_t>(precision));
    }
}

// 1002A33C and its e/f/g branches. The shared digit routines do not read locale.
void __cdecl convert_float(const double* input, char* text, std::int32_t format,
                           std::int32_t precision, std::int32_t capitals) {
    char digits[24];
    RtsStrflt value;
    double home;
    // Keep the native binary64 store and its x87 exception behavior.
    __asm__ volatile("fldl %1; fstpl %0" : "=m"(home) : "m"(*input) : "st");
    nr::physics::rts_fltout_1001f287(home, &value, digits);
    auto* rounded = text + (value.sign == '-');
    if (format == 'e' || format == 'E') {
        nr::physics::rts_fptostr_1001f210(rounded + (precision > 0), rts_float_add(precision, 1), &value);
        write_exponential(text, precision, capitals != 0, value, false);
    } else if (format == 'f') {
        nr::physics::rts_fptostr_1001f210(rounded, rts_float_add(value.decimal_point, precision), &value);
        write_fixed(text, precision, value, false);
    } else {
        const auto before = value.decimal_point;
        nr::physics::rts_fptostr_1001f210(rounded, precision, &value);
        const auto exponent = value.decimal_point - 1;
        if (exponent < -4 || exponent >= precision) {
            write_exponential(text, precision, capitals != 0, value, true);
        } else {
            if (before < value.decimal_point) rounded[std::strlen(rounded) - 1] = '\0';
            write_fixed(text, precision, value, true);
        }
    }
}

// 10029FE6. The exponent, if present, moves with its terminator.
void __cdecl crop_zeros(char* text) {
    while (*text != '\0' && *text != decimal_point) ++text;
    if (*text == '\0') return;
    auto* tail = ++text;
    while (*tail != '\0' && *tail != 'e' && *tail != 'E') ++tail;
    auto* end = tail;
    while (end[-1] == '0') --end;
    if (end[-1] == decimal_point) --end;
    std::memmove(end, tail, std::strlen(tail) + 1);
}

// 1002EC07 and 1002EC34 both pass four zero flags to 10032299.
// Keep the renderer's C locale separate from the mutable RTS locale.
void scan_decimal(const char* text, RtsWord96& value) {
    while (*text == ' ' || *text == '\t' || *text == '\n' || *text == '\r') ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;

    std::int8_t digits[25];
    std::uint32_t count = 0;
    std::uint32_t scale = 0;
    while (*text == '0') ++text;
    while (digit(*text)) {
        if (count < sizeof digits) digits[count++] = static_cast<std::int8_t>(*text - '0');
        else ++scale;
        ++text;
    }
    if (*text == decimal_point) {
        ++text;
        if (count == 0) {
            while (*text == '0') { --scale; ++text; }
        }
        while (digit(*text)) {
            if (count < sizeof digits) {
                digits[count++] = static_cast<std::int8_t>(*text - '0');
                --scale;
            }
            ++text;
        }
    }
    auto exponent = std::uint32_t{0};
    if (count != 0 && (*text == 'e' || *text == 'E' || *text == 'd' || *text == 'D')) {
        ++text;
        const bool inverse_power = *text == '-';
        if (inverse_power || *text == '+') ++text;
        while (digit(*text)) {
            exponent = exponent * 10 + static_cast<std::uint32_t>(*text++ - '0');
            if (exponent > 5200) { exponent = 5201; break; }
        }
        if (inverse_power) exponent = 0u - exponent;
    }
    if (count > 24) {
        // The native parser rounds from digit 24 itself, not the discarded digit 25.
        if (digits[23] >= 5) ++digits[23];
        --count;
        ++scale;
    }
    while (count != 0 && digits[count - 1] == 0) { --count; ++scale; }
    const auto power = static_cast<std::int32_t>(exponent + scale);
    if (count == 0 || power < -5200) value = {{0, 0, 0}};
    else if (power > 5200) value = {{0, 0, 0x7fff8000}};
    else {
        nr::physics::rts_digits12_1002217c(digits, count, &value);
        nr::physics::rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&value), power, 0);
    }
    if (negative) value.words[2] |= 0x80000000;
}

// 1002A04C. The width selector controls both conversion and number of stores.
void __cdecl assign_float(std::int32_t is_double, void* destination, const char* text) {
    RtsWord96 value;
    scan_decimal(text, value);
    std::uint32_t result[2];
    RtsExtended12 packed;
    std::memcpy(packed.bytes, value.words, sizeof packed.bytes);
    nr::physics::rts_ld12cvt_1001ef76(&packed, result,
                                      is_double ? &double_format : &single_format);
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    output[0] = result[0];
    if (is_double) output[1] = result[1];
}

// 10029F8C. The formatter emits only ASCII signs, digits and exponent letters here.
void __cdecl force_decimal(char* text) {
    if (*text != 'e' && *text != 'E') {
        do { ++text; } while (digit(*text));
    }
    auto previous = *text;
    *text++ = decimal_point;
    do {
        const auto next = *text;
        *text++ = previous;
        previous = next;
    } while (text[-1] != '\0');
}

// 1002A034. x87's C0 bit rejects less-than and unordered, but not signed zero.
std::int32_t __cdecl is_nonnegative(const double* value) {
    constexpr double zero = 0.0;
    std::uint16_t status;
    __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax"
                     : "=a"(status) : "m"(*value), "m"(zero) : "st");
    return (status & 0x0100u) == 0;
}

} // namespace

extern "C" {
Hook volatile rendserv_crt_float_convert_1003ed6c = float_not_loaded;
Hook volatile rendserv_crt_float_crop_1003ed70 = float_not_loaded;
Hook volatile rendserv_crt_float_assign_1003ed74 = float_not_loaded;
Hook volatile rendserv_crt_float_force_decimal_1003ed78 = float_not_loaded;
Hook volatile rendserv_crt_float_nonnegative_1003ed7c = float_not_loaded;
Hook volatile rendserv_crt_float_convert_1003ed80 = float_not_loaded;
volatile std::int32_t rendserv_crt_fdiv_bug_10042de8;
}

extern "C" void __cdecl rendserv_crt_install_math_hooks_10029128() {
    rendserv_crt_float_crop_1003ed70 = reinterpret_cast<Hook>(crop_zeros);
    rendserv_crt_float_convert_1003ed6c = reinterpret_cast<Hook>(convert_float);
    rendserv_crt_float_assign_1003ed74 = reinterpret_cast<Hook>(assign_float);
    rendserv_crt_float_force_decimal_1003ed78 = reinterpret_cast<Hook>(force_decimal);
    rendserv_crt_float_nonnegative_1003ed7c = reinterpret_cast<Hook>(is_nonnegative);
    rendserv_crt_float_convert_1003ed80 = reinterpret_cast<Hook>(convert_float);
}

// 10029F25. Keep the product in x87 until the final binary64 store.
extern "C" std::int32_t __cdecl rendserv_crt_probe_fdiv_10029f25() {
    const volatile double denominator = 3145727.0;
    const volatile double numerator = 4195835.0;
    const long double quotient = static_cast<long double>(numerator) / denominator;
    const long double product = quotient * denominator;
    const volatile double remainder = static_cast<double>(static_cast<long double>(numerator) - product);
    return remainder > 1.0;
}

extern "C" std::int32_t __cdecl rendserv_crt_detect_fdiv_10029f63() {
    if (const auto module = GetModuleHandleA("KERNEL32")) {
        using QueryFeature = BOOL (WINAPI*)(DWORD);
        const auto query = reinterpret_cast<QueryFeature>(GetProcAddress(module, "IsProcessorFeaturePresent"));
        if (query) return query(0);
    }
    return rendserv_crt_probe_fdiv_10029f25();
}

extern "C" void __cdecl rendserv_crt_initialize_math_10029110() {
    rendserv_crt_install_math_hooks_10029128();
    rendserv_crt_fdiv_bug_10042de8 = rendserv_crt_detect_fdiv_10029f63();
    // 10029F13 -> 1002E60A. The RTS copy has the same x87 control-word translations.
    nr::physics::rts_controlfp(0x10000, 0x30000);
    __asm__ volatile("fnclex" : : : "memory");
}

} // namespace nr::graphics
