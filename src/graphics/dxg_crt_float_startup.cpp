#include "../physics/rts_native_float_binary.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <windows.h>

namespace nr::graphics {

void __cdecl fail_dxg_crt_10086cca(std::int32_t);
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
BOOL __cdecl dxg_crt_string_type_10091829(DWORD, const char*, int, WORD*, UINT, LCID, int);
int __cdecl dxg_crt_map_string_10090778(LCID, DWORD, const char*, int, char*, int, UINT, int);
extern volatile LCID dxg_crt_ctype_locale_100c7f14;
std::int32_t __cdecl dxg_crt_probe_fdiv_100882fe();

volatile std::int32_t dxg_crt_fdiv_bug_100c7d0c;
volatile LONG dxg_crt_locale_gate_100e18c4;
volatile LONG dxg_crt_locale_users_100e18c8;
volatile std::int32_t dxg_crt_character_width_100b207c = 1;
volatile char dxg_crt_decimal_point_100b2080 = '.';

namespace {
using nr::physics::RtsExtended12;
using nr::physics::RtsFloatDescriptor;
using nr::physics::RtsStrflt;
using nr::physics::RtsWord96;
using nr::physics::rts_float_add;
using nr::physics::rts_float_offset;
using FloatHook = void (__cdecl*)();

// 100B1E78 includes the EOF entry before the pointer's byte-zero entry.
constexpr auto make_c_classes() {
    std::array<std::uint16_t, 257> classes{};
    for (int c = 0; c <= 127; ++c) {
        auto& flags = classes[c + 1];
        if (c < 32 || c == 127) flags |= C1_CNTRL;
        if (c == ' ' || (c >= '\t' && c <= '\r')) flags |= C1_SPACE;
        if (c == ' ') flags |= C1_BLANK;
        if (c >= '0' && c <= '9') flags |= C1_DIGIT | C1_XDIGIT;
        if (c >= 'A' && c <= 'Z') flags |= C1_UPPER;
        if (c >= 'a' && c <= 'z') flags |= C1_LOWER;
        if ((c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) flags |= C1_XDIGIT;
        if (c > ' ' && c < 127 && flags == 0) flags = C1_PUNCT;
    }
    return classes;
}
constexpr auto c_classes = make_c_classes();
constexpr RtsFloatDescriptor double_format{{1024, -1023, 53, 11, 64, 1023}}; // 100B4C50
constexpr RtsFloatDescriptor single_format{{128, -127, 24, 8, 32, 127}};      // 100B4C68
const double float_zero = 0.0;     // 1009FD10
}

const volatile std::uint16_t* volatile dxg_crt_character_classes_100b1e70 = c_classes.data() + 1;

namespace {
std::uintptr_t character_class_address(std::int32_t character) {
    const auto table = reinterpret_cast<std::uintptr_t>(dxg_crt_character_classes_100b1e70);
    return table + static_cast<std::uint32_t>(character) * 2;
}

std::uint16_t character_class(std::int32_t character) {
    return *reinterpret_cast<const volatile std::uint16_t*>(character_class_address(character));
}

} // namespace

// 10089E4B. Classify one byte, EOF, or a packed two-byte value.
std::int32_t __cdecl dxg_crt_classify_character_10089e4b(std::int32_t character, std::int32_t mask) {
    if (static_cast<std::uint32_t>(character) + 1 <= 256)
        return character_class(character) & mask;
    const auto high = static_cast<std::uint8_t>(static_cast<std::uint32_t>(character) >> 8);
    const auto low = static_cast<char>(character);
    const bool lead = (character_class(high) & 0x8000) != 0;
    const char input[]{lead ? static_cast<char>(high) : low, lead ? low : '\0', '\0'};
    WORD type;
    return dxg_crt_string_type_10091829(CT_CTYPE1, input, lead ? 2 : 1, &type, 0, 0, 1)
        ? type & mask : 0;
}

namespace {

bool has_character_class(std::int32_t character, WORD mask) {
    if (dxg_crt_character_width_100b207c > 1)
        return dxg_crt_classify_character_10089e4b(character, mask) != 0;
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(character_class_address(character));
    return (flags & mask) != 0;
}

std::int32_t lower_ascii(std::int32_t character) {
    return character >= 'A' && character <= 'Z' ? character + ('a' - 'A') : character;
}

// 10087D1F. Source uses high-byte-first DBCS, mapped result uses low-byte-first.
std::int32_t lower_unlocked(std::int32_t character) {
    if (dxg_crt_ctype_locale_100c7f14 == 0) return lower_ascii(character);
    if (character < 256 && !has_character_class(character, C1_UPPER)) return character;
    const auto high = static_cast<std::uint8_t>(static_cast<std::uint32_t>(character) >> 8);
    const auto low = static_cast<char>(character);
    const bool lead = (character_class(high) & 0x8000) != 0;
    const char input[]{lead ? static_cast<char>(high) : low, lead ? low : '\0', '\0'};
    unsigned char mapped[3];
    const auto count = dxg_crt_map_string_10090778(dxg_crt_ctype_locale_100c7f14, LCMAP_LOWERCASE,
        input, lead ? 2 : 1, reinterpret_cast<char*>(mapped), 3, 0, 0);
    if (count == 0) return character;
    if (count == 1) return mapped[0];
    return mapped[0] | (mapped[1] << 8);
}

} // namespace

// 10087CB0. A locale writer makes the reader use CRT lock 0x13 instead.
std::int32_t __cdecl dxg_crt_lower_10087cb0(std::int32_t character) {
    if (dxg_crt_ctype_locale_100c7f14 == 0) return lower_ascii(character);
    InterlockedIncrement(&dxg_crt_locale_users_100e18c8);
    const bool locked = dxg_crt_locale_gate_100e18c4 != 0;
    if (locked) {
        InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
        dxg_crt_lock_1008b1f1(0x13);
    }
    const auto lowered = lower_unlocked(character);
    if (locked) dxg_crt_unlock_1008b252(0x13);
    else InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
    return lowered;
}

namespace {

// 10088766. Shift the terminator as well as the current digit sequence.
void insert_space(char* text, std::int32_t count) {
    if (count != 0) std::memmove(rts_float_offset(text, count), text, std::strlen(text) + 1);
}

// 100884C4.
void write_exponential(char* text, std::int32_t precision, std::int32_t capitals,
                       const RtsStrflt& value, bool general) {
    const bool negative = value.sign == '-';
    auto* cursor = text + negative;
    if (general) insert_space(cursor, precision > 0);
    if (negative) *text = '-';
    if (precision > 0) {
        *cursor = cursor[1];
        *++cursor = dxg_crt_decimal_point_100b2080;
    }
    auto* tail = rts_float_offset(cursor, rts_float_add(precision, !general));
    std::memcpy(tail, "e+000", 6); // 1009FE20
    if (capitals != 0) *tail = 'E';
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

// 100885DB.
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
    *cursor++ = dxg_crt_decimal_point_100b2080;
    if (point < 0) {
        if (general || precision >= -point) precision = -point;
        insert_space(cursor, precision);
        std::memset(cursor, '0', static_cast<std::uint32_t>(precision));
    }
}

// 10091F7A, specialized to the four zero flags of 10090F98 and 10090FC5.
// Neither caller observes the parser status or the end pointer.
void scan_float(const char* text, RtsWord96& result) {
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    auto character = *cursor++;
    while (character == ' ' || character == '\t' || character == '\n' || character == '\r')
        character = *cursor++;
    const auto nonzero_digit = [](std::uint8_t c) { return c >= '1' && c <= '9'; };
    const auto is_digit = [](std::uint8_t c) { return has_character_class(c, C1_DIGIT); };
    const auto is_point = [](std::uint8_t c) { return c == static_cast<std::uint8_t>(dxg_crt_decimal_point_100b2080); };
    std::uint32_t sign = 0;
    if (!nonzero_digit(character) && !is_point(character) && (character == '-' || character == '+')) {
        if (character == '-') sign = 0x80000000u;
        character = *cursor++;
    }

    std::int8_t digits[25];
    std::uint32_t count = 0;
    std::int32_t scale = 0;
    std::int32_t power = 0;
    bool integer = nonzero_digit(character);
    bool fraction = false;
    bool valid = false;
    if (!integer) {
        if (is_point(character)) {
            character = *cursor++;
            fraction = is_digit(character);
        } else if (character == '0') {
            valid = true;
            for (;;) {
                character = *cursor++;
                if ((integer = nonzero_digit(character))) break;
                if (is_point(character)) {
                    fraction = true;
                    character = *cursor++;
                    break;
                }
                if (character != '0') break;
            }
        }
    }
    if (integer) {
        valid = true;
        while (is_digit(character)) {
            if (count < sizeof digits) digits[count++] = static_cast<std::int8_t>(character - '0');
            else scale = rts_float_add(scale, 1);
            character = *cursor++;
        }
        if (is_point(character)) {
            fraction = true;
            character = *cursor++;
        }
    }
    if (fraction) {
        valid = true;
        if (count == 0) {
            while (character == '0') {
                scale = rts_float_add(scale, -1);
                character = *cursor++;
            }
        }
        while (is_digit(character)) {
            if (count < sizeof digits) {
                digits[count++] = static_cast<std::int8_t>(character - '0');
                scale = rts_float_add(scale, -1);
            }
            character = *cursor++;
        }
    }
    if (valid && (character == 'e' || character == 'E' || character == 'd' || character == 'D')) {
        character = *cursor++;
        const bool negative = character == '-';
        if (negative || character == '+') character = *cursor++;
        while (character == '0') character = *cursor++;
        if (nonzero_digit(character)) {
            while (is_digit(character)) {
                power = static_cast<std::int32_t>(static_cast<std::uint32_t>(power) * 10
                    + static_cast<std::int8_t>(character) - '0');
                if (power > 5200) {
                    power = 5201;
                    break;
                }
                character = *cursor++;
            }
            while (is_digit(character)) character = *cursor++;
        }
        if (negative) power = static_cast<std::int32_t>(0u - power);
    }
    if (count > 24) {
        if (digits[23] >= 5) ++digits[23]; // Native rounds from digit 24, not discarded digit 25.
        --count;
        scale = rts_float_add(scale, 1);
    }
    while (count != 0 && digits[count - 1] == 0) {
        --count;
        scale = rts_float_add(scale, 1);
    }
    power = rts_float_add(power, scale);
    if (count == 0 || power < -5200) result = {{0, 0, 0}};
    else if (power > 5200) result = {{0, 0, 0x7fff8000}};
    else {
        nr::physics::rts_digits12_1002217c(digits, count, &result);
        nr::physics::rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&result), power, 0);
    }
    result.words[2] |= sign;
}

// 100914B5. The six cells start on a common fatal path, not on nulls.
void __cdecl float_not_loaded() { fail_dxg_crt_10086cca(2); }
}

// 10088715. All branches return the supplied buffer; capitals is a separate argument.
char* __cdecl dxg_crt_format_float_10088715(const double* input, char* text, std::int32_t format,
                                            std::int32_t precision, std::int32_t capitals) {
    char digits[24];
    RtsStrflt value;
    double home;
    __asm {
        mov eax, input
        fld qword ptr [eax]
        fstp qword ptr [home]
    }
    nr::physics::rts_fltout_1001f287(home, &value, digits);
    auto* rounded = text + (value.sign == '-');
    if (format == 'e' || format == 'E') {
        nr::physics::rts_fptostr_1001f210(rounded + (precision > 0), rts_float_add(precision, 1), &value);
        write_exponential(text, precision, capitals, value, false);
    } else if (format == 'f') {
        nr::physics::rts_fptostr_1001f210(rounded, rts_float_add(value.decimal_point, precision), &value);
        write_fixed(text, precision, value, false);
    } else {
        const auto before = value.decimal_point - 1;
        nr::physics::rts_fptostr_1001f210(rounded, precision, &value);
        const auto after = value.decimal_point - 1;
        if (after < -4 || after >= precision) {
            write_exponential(text, precision, capitals, value, true);
        } else {
            if (before < after) rounded[std::strlen(rounded) - 1] = '\0';
            write_fixed(text, precision, value, true);
        }
    }
    return text;
}

// 100883BF. The exponent, if present, moves with the terminator.
char* __cdecl dxg_crt_crop_zeros_100883bf(char* text) {
    const auto decimal = dxg_crt_decimal_point_100b2080;
    while (*text != '\0' && *text != decimal) ++text;
    if (*text++ == '\0') return text;
    auto* tail = text;
    while (*tail != '\0' && *tail != 'e' && *tail != 'E') ++tail;
    auto* end = tail;
    while (end[-1] == '0') --end;
    if (end[-1] == decimal) --end;
    while ((*end = *tail++) != '\0') ++end;
    return end;
}

// 10088425. Binary64 writes low then high; binary32 writes only the low word.
void* __cdecl dxg_crt_assign_float_10088425(std::int32_t is_double, void* destination, const char* text) {
    RtsWord96 value;
    scan_float(text, value);
    std::uint32_t packed[2];
    nr::physics::rts_ld12cvt_1001ef76(reinterpret_cast<const RtsExtended12*>(&value), packed,
                                      is_double ? &double_format : &single_format);
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    output[0] = packed[0];
    if (is_double) output[1] = packed[1];
    return destination;
}

// 10088365. Read the byte after each shifted byte, including the terminator.
void __cdecl dxg_crt_force_decimal_10088365(char* text) {
    auto* cursor = static_cast<volatile char*>(text);
    if (dxg_crt_lower_10087cb0(static_cast<std::int8_t>(*cursor)) != 'e') {
        do { ++cursor; } while (has_character_class(static_cast<std::int8_t>(*cursor), C1_DIGIT));
    }
    const auto decimal = dxg_crt_decimal_point_100b2080;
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

// 1008840D. Ordered comparison: x87 C0 rejects negatives and unordered values.
std::int32_t __cdecl dxg_crt_float_nonnegative_1008840d(const double* value) {
    std::uint16_t status;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fcomp qword ptr [float_zero]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x0100u) == 0;
}

FloatHook volatile dxg_crt_float_format_100b1db4 = float_not_loaded;
FloatHook volatile dxg_crt_float_crop_100b1db8 = float_not_loaded;
FloatHook volatile dxg_crt_float_assign_100b1dbc = float_not_loaded;
FloatHook volatile dxg_crt_float_decimal_100b1dc0 = float_not_loaded;
FloatHook volatile dxg_crt_float_sign_100b1dc4 = float_not_loaded;
FloatHook volatile dxg_crt_float_format_100b1dc8 = float_not_loaded;

void __cdecl dxg_crt_install_float_hooks_10085be4() {
    dxg_crt_float_crop_100b1db8 = reinterpret_cast<FloatHook>(dxg_crt_crop_zeros_100883bf);
    dxg_crt_float_format_100b1db4 = reinterpret_cast<FloatHook>(dxg_crt_format_float_10088715);
    dxg_crt_float_assign_100b1dbc = reinterpret_cast<FloatHook>(dxg_crt_assign_float_10088425);
    dxg_crt_float_decimal_100b1dc0 = reinterpret_cast<FloatHook>(dxg_crt_force_decimal_10088365);
    dxg_crt_float_sign_100b1dc4 = reinterpret_cast<FloatHook>(dxg_crt_float_nonnegative_1008840d);
    dxg_crt_float_format_100b1dc8 = reinterpret_cast<FloatHook>(dxg_crt_format_float_10088715);
}

// 100861DD. Only EOF and unsigned-byte indexes belong to the single-byte table.
std::int32_t __cdecl dxg_crt_isalnum_100861dd(std::int32_t character) {
    constexpr auto mask = C1_ALPHA | C1_DIGIT | C1_UPPER | C1_LOWER;
    if (dxg_crt_character_width_100b207c > 1)
        return dxg_crt_classify_character_10089e4b(character, mask);
    return character >= -1 && character < 256 ? dxg_crt_character_classes_100b1e70[character] & mask : 0;
}

// 10087BE0 / 10087D1F. Fold only bytes that differ.
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char* first, const char* second) {
    const auto ascii_lower = [](std::uint8_t byte) {
        return static_cast<std::uint8_t>(byte >= 'A' && byte <= 'Z' ? byte + ('a' - 'A') : byte);
    };
    const auto locale_lower = [&](std::uint8_t byte) {
        if (!dxg_crt_ctype_locale_100c7f14) return ascii_lower(byte);
        const auto upper = dxg_crt_character_width_100b207c > 1 ?
            dxg_crt_classify_character_10089e4b(byte, C1_UPPER) :
            dxg_crt_character_classes_100b1e70[byte] & C1_UPPER;
        if (!upper) return byte;
        const char input = static_cast<char>(byte);
        char output[3];
        const auto count = dxg_crt_map_string_10090778(dxg_crt_ctype_locale_100c7f14,
            LCMAP_LOWERCASE, &input, 1, output, sizeof(output), 0, 1);
        return count > 0 ? static_cast<std::uint8_t>(output[count == 1 ? 0 : 1]) : byte;
    };
    const auto compare = [&](bool use_locale) {
        for (;;) {
            auto left = static_cast<std::uint8_t>(*first++);
            auto right = static_cast<std::uint8_t>(*second++);
            if (left != right) {
                left = use_locale ? locale_lower(left) : ascii_lower(left);
                right = use_locale ? locale_lower(right) : ascii_lower(right);
                if (left != right) return left < right ? -1 : 1;
            }
            if (!right) return 0;
        }
    };
    if (!dxg_crt_ctype_locale_100c7f14) return compare(false);
    InterlockedIncrement(&dxg_crt_locale_users_100e18c8);
    const bool locked = dxg_crt_locale_gate_100e18c4 > 0;
    if (locked) {
        InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
        dxg_crt_lock_1008b1f1(0x13);
    }
    const auto result = compare(true);
    if (locked) dxg_crt_unlock_1008b252(0x13);
    else InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
    return result;
}

std::int32_t __cdecl dxg_crt_detect_fdiv_1008833c() {
    if (const auto module = GetModuleHandleA("KERNEL32")) {
        using QueryFeature = BOOL (WINAPI*)(DWORD);
        const auto query = reinterpret_cast<QueryFeature>(GetProcAddress(module, "IsProcessorFeaturePresent"));
        if (query) return query(0);
    }
    return dxg_crt_probe_fdiv_100882fe();
}

// 100882EC -> 10087F44. The fixed control mask preserves exception masks,
// rounding and infinity control, and replaces just the precision with 53 bits.
void __cdecl dxg_crt_initialize_precision_100882ec() {
    std::uint16_t control;
    __asm fstcw word ptr [control]
    control = static_cast<std::uint16_t>((control & 0x1c3fu) | 0x0200u);
    __asm fldcw word ptr [control]
}

void __cdecl dxg_crt_initialize_float_10085bcc() {
    dxg_crt_install_float_hooks_10085be4();
    dxg_crt_fdiv_bug_100c7d0c = dxg_crt_detect_fdiv_1008833c();
    dxg_crt_initialize_precision_100882ec();
    __asm fnclex
}

} // namespace nr::graphics
