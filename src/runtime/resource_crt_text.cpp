#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <malloc.h>

extern "C" {
extern int (WINAPI* volatile papyres_lcmap_a_import)(LCID, DWORD, LPCSTR, int, LPSTR, int);
extern int (WINAPI* volatile papyres_lcmap_w_import)(LCID, DWORD, LPCWSTR, int, LPWSTR, int);
extern BOOL (WINAPI* volatile papyres_string_type_a_import)(LCID, DWORD, LPCSTR, int, LPWORD);
extern BOOL (WINAPI* volatile papyres_string_type_w_import)(DWORD, LPCWSTR, int, LPWORD);
extern int (WINAPI* volatile papyres_multibyte_to_wide_import)(UINT, DWORD, LPCCH, int, LPWSTR, int);
extern int (WINAPI* volatile papyres_wide_to_multibyte_import)(UINT, DWORD, LPCWCH, int, LPSTR, int, LPCCH, LPBOOL);
extern LONG (WINAPI* volatile papyres_interlocked_increment_import)(LONG volatile*);
extern LONG (WINAPI* volatile papyres_interlocked_decrement_import)(LONG volatile*);
}
#pragma comment(linker, "/alternatename:_papyres_lcmap_a_import=__imp__LCMapStringA@24")
#pragma comment(linker, "/alternatename:_papyres_lcmap_w_import=__imp__LCMapStringW@24")
#pragma comment(linker, "/alternatename:_papyres_string_type_a_import=__imp__GetStringTypeA@20")
#pragma comment(linker, "/alternatename:_papyres_string_type_w_import=__imp__GetStringTypeW@16")
#pragma comment(linker, "/alternatename:_papyres_multibyte_to_wide_import=__imp__MultiByteToWideChar@24")
#pragma comment(linker, "/alternatename:_papyres_wide_to_multibyte_import=__imp__WideCharToMultiByte@32")
#pragma comment(linker, "/alternatename:_papyres_interlocked_increment_import=__imp__InterlockedIncrement@4")
#pragma comment(linker, "/alternatename:_papyres_interlocked_decrement_import=__imp__InterlockedDecrement@4")

static_assert(sizeof(void*) == 4);
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::runtime::resource {
extern std::uint8_t image_data_10006000[];
std::uint32_t __cdecl classify_character_100046c4(std::int32_t, std::uint32_t);
std::uint32_t __cdecl uppercase_character_10004589(std::uint32_t);
std::int32_t* __cdecl errno_home_10004580();
std::uint32_t __cdecl parse_integer_flags_10002bcc(const char*, char**, std::int32_t, std::uint32_t);
void* __cdecl get_thread_data_1000135c();
void __cdecl acquire_lock_10001f46(std::int32_t);
void __cdecl release_lock_10001fa7(std::int32_t);
void* __cdecl fill_bytes_10003fc0(void*, std::int32_t, std::uint32_t);
std::uint32_t __cdecl uppercase_character_locked_100045f8(std::uint32_t);
std::int32_t __cdecl bounded_string_length_1000440c(const char*, std::int32_t);
std::int32_t __cdecl map_locale_string_100041e8(LCID, std::uint32_t, const char*, std::int32_t, void*, std::int32_t, UINT, std::int32_t);
BOOL __cdecl classify_locale_string_10004437(std::uint32_t, const char*, std::int32_t, WORD*, UINT, LCID, std::int32_t);
namespace {
using U = std::uint32_t;
using I = std::int32_t;
U image(U native) { return reinterpret_cast<U>(image_data_10006000) + native - 0x10006000u; }
volatile U& word(U at) { return *reinterpret_cast<volatile U*>(at); }
volatile std::uint8_t& byte(U at) { return *reinterpret_cast<volatile std::uint8_t*>(at); }
volatile std::uint16_t& half(U at) { return *reinterpret_cast<volatile std::uint16_t*>(at); }
volatile U& global(U native) { return word(image(native)); }
char* pointer(U at) { return reinterpret_cast<char*>(at); }
U table_class(std::uint8_t value, U mask, bool whole_word) {
    const U table = global(0x100084e8);
    return (whole_word ? half(table + static_cast<U>(value) * 2u) : byte(table + static_cast<U>(value) * 2u)) & mask;
}
char* search_character(U cursor, std::uint8_t target) {
    while ((cursor & 3u) != 0) {
        const auto current = byte(cursor);
        ++cursor;
        if (current == target) return pointer(cursor - 1u);
        if (current == 0) return nullptr;
    }
    const U replicated = static_cast<U>(target) * 0x01010101u;
    for (;;) {
        const U current = word(cursor);
        const U matched = current ^ replicated;
        const U zero_sum = current + 0x7efefeffu;
        const U zero_bits = ~current ^ zero_sum;
        cursor += 4u;
        if (((~matched ^ (matched + 0x7efefeffu)) & 0x81010100u) != 0) {
            U candidate = word(cursor - 4u);
            for (U index = 0; index != 4; ++index) {
                const auto current_byte = static_cast<std::uint8_t>(candidate);
                if (current_byte == target) return pointer(cursor - 4u + index);
                if (current_byte == 0) return nullptr;
                candidate >>= 8;
            }
        } else if ((zero_bits & 0x81010100u) != 0 &&
                   ((zero_bits & 0x01010100u) != 0 || (zero_sum & 0x80000000u) == 0)) {
            return nullptr;
        }
    }
}
}

// 10002F30..10002F67. Scan the first input, then compare that exact byte count.
__declspec(noinline) I __cdecl compare_strings_10002f30(const char* left, const char* right, U limit) {
    if (limit == 0) return 0;
    U first = reinterpret_cast<U>(left);
    U second = reinterpret_cast<U>(right);
    U remaining = limit;
    U scan = first;
    do {
        const auto current = byte(scan++);
        --remaining;
        if (current == 0) break;
    } while (remaining != 0);
    U count = limit - remaining;
    do {
        const auto right_byte = byte(second++);
        const auto left_byte = byte(first++);
        --count;
        if (right_byte != left_byte) break;
    } while (count != 0);
    const auto right_byte = byte(second - 1u);
    const auto left_byte = byte(first - 1u);
    return right_byte > left_byte ? -1 : right_byte == left_byte ? 0 : 1;
}

// 10002DF0..10002EAB and shared return at 10002DE0..10002DE4.
__declspec(noinline) char* __cdecl find_character_10002df0(const char* text, I value) {
    return search_character(reinterpret_cast<U>(text), static_cast<std::uint8_t>(value));
}

// 10002EB0..10002F2F. The one-character path shares the native character-search algorithm.
__declspec(noinline) char* __cdecl find_substring_10002eb0(const char* text, const char* search) {
    const U initial = reinterpret_cast<U>(text);
    const U pattern = reinterpret_cast<U>(search);
    const auto first = byte(pattern);
    if (first == 0) return pointer(initial);
    const auto second = byte(pattern + 1u);
    if (second == 0) return search_character(initial, first);
    U candidate = initial;
    for (;;) {
        U input = candidate;
        U needle = pattern;
        auto current = byte(candidate);
        ++input;
        for (;;) {
            if (current == first) {
                current = byte(input++);
                if (current == second) break;
                continue;
            } else if (current == 0) {
                return nullptr;
            }
            current = byte(input++);
        }
        candidate = input - 1u;
        for (;;) {
            const auto next = byte(needle + 2u);
            if (next == 0) return pointer(candidate - 1u);
            const auto input_byte = byte(input);
            input += 2u;
            if (input_byte != next) break;
            const auto following = byte(needle + 3u);
            if (following == 0) return pointer(candidate - 1u);
            const auto following_input = byte(input - 1u);
            needle += 2u;
            if (following != following_input) break;
        }
    }
}

// 10002BB5..10002BCB. The native stack wrapper adds flags 0 and returns EAX.
__declspec(noinline) I __cdecl parse_integer_10002bb5(const char*, char**, I) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const I base = static_cast<I>(homes[2]);
    auto** end = reinterpret_cast<char**>(homes[1]);
    const auto* input = reinterpret_cast<const char*>(homes[0]);
    return static_cast<I>(parse_integer_flags_10002bcc(input, end, base, 0));
}

// 10002BCC..10002DD0. Flags: unsigned=1, negative=2, overflow=4, any digit=8.
__declspec(noinline) U __cdecl parse_integer_flags_10002bcc(const char*, char**, I, U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U initial = homes[0];
    U value = 0;
    auto current = byte(initial);
    U cursor = initial + 1u;
    for (;;) {
        const U classification = static_cast<I>(global(0x100086f4)) <= 1
            ? table_class(current, 8, false)
            : classify_character_100046c4(current, 8);
        if (classification == 0) break;
        current = byte(cursor++);
    }
    if (current == '-') homes[3] |= 2u;
    if (current == '-' || current == '+') current = byte(cursor++);
    const I initial_base = static_cast<I>(homes[2]);
    if (initial_base < 0 || initial_base == 1 || initial_base > 36) {
        const U end = homes[1];
        if (end != 0) word(end) = initial;
        return 0;
    }
    if (initial_base == 0) {
        if (current != '0') homes[2] = 10;
        else {
            const auto prefix = byte(cursor);
            homes[2] = prefix == 'x' || prefix == 'X' ? 16u : 8u;
        }
    }
    if (homes[2] == 16 && current == '0') {
        const auto prefix = byte(cursor);
        if (prefix == 'x' || prefix == 'X') {
            current = byte(cursor + 1u);
            cursor += 2u;
        }
    }
    const U maximum_quotient = 0xffffffffu / homes[2];
    for (;;) {
        U digit;
        const U numeric = static_cast<I>(global(0x100086f4)) <= 1
            ? table_class(current, 4, false)
            : classify_character_100046c4(current, 4);
        if (numeric != 0) digit = static_cast<U>(static_cast<I>(static_cast<std::int8_t>(current)) - '0');
        else {
            const U alpha = static_cast<I>(global(0x100086f4)) <= 1
                ? table_class(current, 0x103, true)
                : classify_character_100046c4(current, 0x103);
            if (alpha == 0) break;
            digit = uppercase_character_10004589(static_cast<U>(static_cast<I>(static_cast<std::int8_t>(current)))) - 0x37u;
        }
        if (digit >= homes[2]) break;
        homes[3] |= 8u;
        if (value < maximum_quotient || (value == maximum_quotient && digit <= 0xffffffffu % homes[2])) {
            value = value * homes[2] + digit;
        } else homes[3] |= 4u;
        current = byte(cursor++);
    }
    --cursor;
    const U flags = homes[3];
    const U end = homes[1];
    if ((flags & 8u) == 0) {
        if (end != 0) cursor = homes[0];
        value = 0;
    } else if ((flags & 4u) != 0 || ((flags & 1u) == 0 &&
               (((flags & 2u) != 0 && value > 0x80000000u) || ((flags & 2u) == 0 && value > 0x7fffffffu)))) {
        auto* error = errno_home_10004580();
        const bool unsigned_result = (homes[3] & 1u) != 0;
        *reinterpret_cast<volatile I*>(error) = 0x22;
        value = unsigned_result ? 0xffffffffu : 0x7fffffffu + static_cast<U>((homes[3] & 2u) != 0);
    }
    if (end != 0) word(end) = cursor;
    if ((homes[3] & 2u) != 0) value = 0u - value;
    return value;
}

// 10004580..10004588. Keep the original CRT's errno home, not the host CRT's.
__declspec(noinline) I* __cdecl errno_home_10004580() {
    return reinterpret_cast<I*>(reinterpret_cast<U>(get_thread_data_1000135c()) + 8u);
}

// 10004589..100045F7. The decrement import is captured after the active-writer read.
__declspec(noinline) U __cdecl uppercase_character_10004589(U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    if (global(0x10008c24) == 0) {
        const U value = homes[0];
        return static_cast<I>(value) >= 'a' && static_cast<I>(value) <= 'z' ? value - 32u : value;
    }
    auto* readers = reinterpret_cast<LONG volatile*>(image(0x10008d94));
    papyres_interlocked_increment_import(readers);
    const bool writer_active = global(0x10008d90) != 0;
    const auto decrement = papyres_interlocked_decrement_import;
    if (writer_active) {
        decrement(readers);
        acquire_lock_10001f46(19);
    }
    homes[0] = uppercase_character_locked_100045f8(homes[0]);
    if (writer_active) release_lock_10001fa7(19);
    else decrement(readers);
    return homes[0];
}

// 100045F8..100046C3. Packed multibyte input remains in the real argument home.
__declspec(noinline) U __cdecl uppercase_character_locked_100045f8(U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    if (global(0x10008c24) == 0) {
        const U value = homes[0];
        return static_cast<I>(value) >= 'a' && static_cast<I>(value) <= 'z' ? value - 32u : value;
    }
    const U original = homes[0];
    if (static_cast<I>(original) < 0x100) {
        const U lower = static_cast<I>(global(0x100086f4)) <= 1
            ? byte(global(0x100084e8) + original * 2u) & 2u
            : classify_character_100046c4(static_cast<I>(original), 2);
        if (lower == 0) return original;
    }
    auto* input = reinterpret_cast<volatile std::uint8_t*>(homes);
    I count;
    if ((byte(global(0x100084e8) + ((original >> 8) & 255u) * 2u + 1u) & 0x80u) != 0) {
        input[2] &= 0u;
        input[0] = static_cast<std::uint8_t>(original >> 8);
        input[1] = static_cast<std::uint8_t>(original);
        count = 2;
    } else {
        input[1] &= 0u;
        input[0] = static_cast<std::uint8_t>(original);
        count = 1;
    }
    U mapped = 0;
    // Pass the real argument-home address. Volatile access remains in the local byte view.
    const auto* packed_input = reinterpret_cast<const char*>(reinterpret_cast<U>(homes));
    const I result = map_locale_string_100041e8(global(0x10008c24), 0x200,
        packed_input, count, &mapped, 3, 0, 1);
    if (result == 0) return original;
    auto* output = reinterpret_cast<volatile std::uint8_t*>(&mapped);
    if (result == 1) return output[0];
    const U high = output[1];
    return (high << 8) | output[0];
}

// 100046C4..10004738. Slow classification writes the argument home's high half.
__declspec(noinline) U __cdecl classify_character_100046c4(I, U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U value = homes[0];
    U classification;
    if (value + 1u <= 0x100u) {
        classification = half(global(0x100084e8) + value * 2u);
    } else {
        volatile std::uint8_t input[4] = {};
        I count;
        if ((byte(global(0x100084e8) + ((value >> 8) & 255u) * 2u + 1u) & 0x80u) != 0) {
            input[2] &= 0u;
            input[0] = static_cast<std::uint8_t>(value >> 8);
            input[1] = static_cast<std::uint8_t>(value);
            count = 2;
        } else {
            input[1] &= 0u;
            input[0] = static_cast<std::uint8_t>(value);
            count = 1;
        }
        auto* output = reinterpret_cast<WORD*>(reinterpret_cast<U>(homes) + 2u);
        if (classify_locale_string_10004437(1, reinterpret_cast<const char*>(reinterpret_cast<U>(input)), count, output, 0, 0, 1) == 0) return 0;
        classification = half(reinterpret_cast<U>(homes) + 2u);
    }
    return classification & homes[1];
}

// 1000440C..10004436. Even a zero limit reads the first byte in the final test.
__declspec(noinline) I __cdecl bounded_string_length_1000440c(const char*, I) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U limit = homes[1];
    U cursor = homes[0];
    U remaining = limit;
    while (remaining != 0) {
        --remaining;
        if (byte(cursor) == 0) break;
        ++cursor;
    }
    _ReadBarrier();
    return byte(cursor) == 0 ? static_cast<I>(cursor - homes[0]) : static_cast<I>(limit);
}

// 100041E8..1000440B. Only stack-buffer allocation is inside each exception scope.
__declspec(noinline) I __cdecl map_locale_string_100041e8(LCID, U, const char*, I, void*, I, UINT, I) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    if (global(0x10008c3c) == 0) {
        if (papyres_lcmap_w_import(0, 0x100, L"", 1, nullptr, 0) != 0) global(0x10008c3c) = 1;
        else {
            if (papyres_lcmap_a_import(0, 0x100, "", 1, nullptr, 0) == 0) return 0;
            global(0x10008c3c) = 2;
        }
    }
    if (static_cast<I>(homes[3]) > 0) homes[3] = static_cast<U>(bounded_string_length_1000440c(reinterpret_cast<const char*>(homes[2]), static_cast<I>(homes[3])));
    const U mode = global(0x10008c3c);
    if (mode == 2) return papyres_lcmap_a_import(homes[0], homes[1], reinterpret_cast<const char*>(homes[2]), static_cast<I>(homes[3]), reinterpret_cast<char*>(homes[4]), static_cast<I>(homes[5]));
    if (mode != 1) return 0;
    if (homes[6] == 0) homes[6] = global(0x10008c34);
    const I units = papyres_multibyte_to_wide_import(homes[6], homes[7] != 0 ? 9u : 1u,
        reinterpret_cast<const char*>(homes[2]), static_cast<I>(homes[3]), nullptr, 0);
    if (units == 0) return 0;
    wchar_t* converted = nullptr;
    __try { converted = static_cast<wchar_t*>(_alloca((static_cast<U>(units) * 2u + 3u) & ~3u)); }
    __except (EXCEPTION_EXECUTE_HANDLER) { converted = nullptr; }
    if (converted == nullptr) return 0;
    if (papyres_multibyte_to_wide_import(homes[6], 1, reinterpret_cast<const char*>(homes[2]), static_cast<I>(homes[3]), converted, units) == 0) return 0;
    const I mapped_units = papyres_lcmap_w_import(homes[0], homes[1], converted, units, nullptr, 0);
    if (mapped_units == 0) return 0;
    if ((homes[1] & 0x400u) != 0) {
        if (homes[5] == 0) return mapped_units;
        if (mapped_units > static_cast<I>(homes[5])) return 0;
        return papyres_lcmap_w_import(homes[0], homes[1], converted, units,
            reinterpret_cast<wchar_t*>(homes[4]), static_cast<I>(homes[5])) != 0 ? mapped_units : 0;
    }
    wchar_t* mapped = nullptr;
    __try { mapped = static_cast<wchar_t*>(_alloca((static_cast<U>(mapped_units) * 2u + 3u) & ~3u)); }
    __except (EXCEPTION_EXECUTE_HANDLER) { mapped = nullptr; }
    if (mapped == nullptr) return 0;
    if (papyres_lcmap_w_import(homes[0], homes[1], converted, units, mapped, mapped_units) == 0) return 0;
    // A zero capacity passes a null destination without changing its caller home.
    return papyres_wide_to_multibyte_import(homes[6], 0x220, mapped, mapped_units,
        homes[5] == 0 ? nullptr : reinterpret_cast<char*>(homes[4]), static_cast<I>(homes[5]), nullptr, nullptr);
}

// 10004437..1000457F. Allocation and zero fill share the native exception scope.
__declspec(noinline) BOOL __cdecl classify_locale_string_10004437(U, const char*, I, WORD*, UINT, LCID, I) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    U mode = global(0x10008c40);
    if (mode == 0) {
        WORD probe[2] = {};
        if (papyres_string_type_w_import(1, L"", 1, probe) != 0) mode = 1;
        else {
            if (papyres_string_type_a_import(0, 1, "", 1, probe) == 0) return 0;
            mode = 2;
        }
        global(0x10008c40) = mode;
    }
    if (mode == 2) {
        const LCID locale = homes[5] == 0 ? global(0x10008c24) : homes[5];
        return papyres_string_type_a_import(locale, homes[0], reinterpret_cast<const char*>(homes[1]),
            static_cast<I>(homes[2]), reinterpret_cast<WORD*>(homes[3]));
    }
    if (mode != 1) return 0;
    if (homes[4] == 0) homes[4] = global(0x10008c34);
    const I units = papyres_multibyte_to_wide_import(homes[4], homes[6] != 0 ? 9u : 1u,
        reinterpret_cast<const char*>(homes[1]), static_cast<I>(homes[2]), nullptr, 0);
    if (units == 0) return 0;
    wchar_t* converted = nullptr;
    const U bytes = static_cast<U>(units) * 2u;
    __try {
        converted = static_cast<wchar_t*>(_alloca((bytes + 3u) & ~3u));
        fill_bytes_10003fc0(converted, 0, bytes);
    } __except (EXCEPTION_EXECUTE_HANDLER) { converted = nullptr; }
    if (converted == nullptr) return 0;
    const I written = papyres_multibyte_to_wide_import(homes[4], 1, reinterpret_cast<const char*>(homes[1]),
        static_cast<I>(homes[2]), converted, units);
    if (written == 0) return 0;
    return papyres_string_type_w_import(homes[0], converted, written, reinterpret_cast<WORD*>(homes[3]));
}
namespace {
bool lead_byte(std::uint8_t value) { return (byte(image(0x10008ee1) + value) & 4u) != 0; }
}

// 100017C5..10001978. Count includes the final null pointer, not just arguments.
__declspec(noinline) void __cdecl parse_arguments_100017c5(std::uint8_t*, std::uint32_t*, std::uint8_t*, std::uint32_t*, std::uint32_t*) {
    auto* homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* bytes = reinterpret_cast<volatile std::uint32_t*>(homes[4]);
    *bytes &= 0;
    auto output = static_cast<std::uintptr_t>(homes[2]);
    auto arguments = static_cast<std::uintptr_t>(homes[1]);
    *reinterpret_cast<volatile std::uint32_t*>(homes[3]) = 1;
    auto input = static_cast<std::uintptr_t>(homes[0]);
    if (arguments != 0) { word(arguments) = output; arguments += 4u; homes[1] = arguments; }
    if (byte(input) == '"') {
        for (;;) {
            const auto value = byte(++input);
            if (value == '"' || value == 0) break;
            if (lead_byte(value)) {
                ++*bytes;
                // Native count-only mode does NOT advance over the trail byte here.
                if (output != 0) { byte(output++) = byte(input++); }
            }
            ++*bytes;
            if (output != 0) byte(output++) = byte(input);
        }
        ++*bytes;
        if (output != 0) byte(output++) &= 0;
        if (byte(input) == '"') ++input;
    } else {
        for (;;) {
            ++*bytes;
            if (output != 0) byte(output++) = byte(input);
            const auto value = byte(input++);
            if (lead_byte(value)) {
                ++*bytes;
                if (output != 0) byte(output++) = byte(input);
                ++input;
            }
            if (value == 0) { --input; break; }
            if (value == ' ' || value == '\t') { if (output != 0) byte(output - 1u) &= 0; break; }
        }
    }
    homes[4] &= 0; // Native reuses the fifth argument home for quote state.
    while (byte(input) != 0) {
        while (byte(input) == ' ' || byte(input) == '\t') ++input;
        if (byte(input) == 0) break;
        if (arguments != 0) { word(arguments) = output; arguments += 4u; homes[1] = arguments; }
        ++*reinterpret_cast<volatile std::uint32_t*>(homes[3]);
        for (;;) {
            homes[0] = 1; // Native reuses the first home for the copy flag.
            std::uint32_t slashes = 0;
            while (byte(input) == '\\') { ++input; ++slashes; }
            if (byte(input) == '"') {
                if ((slashes & 1u) == 0) {
                    if (homes[4] != 0 && byte(input + 1u) == '"') ++input;
                    else homes[0] = 0;
                    arguments = homes[1];
                    homes[4] = homes[4] == 0 ? 1 : 0;
                }
                slashes >>= 1;
            }
            while (slashes != 0) {
                if (output != 0) byte(output++) = '\\';
                ++*bytes;
                --slashes;
            }
            const auto value = byte(input);
            if (value == 0 || (homes[4] == 0 && (value == ' ' || value == '\t'))) break;
            if (homes[0] != 0) {
                if (lead_byte(value)) {
                    if (output != 0) byte(output++) = value;
                    ++input;
                    ++*bytes;
                }
                if (output != 0) byte(output++) = byte(input);
                ++*bytes;
            }
            ++input;
        }
        if (output != 0) byte(output++) &= 0;
        ++*bytes;
    }
    if (arguments != 0) word(arguments) &= 0;
    ++*reinterpret_cast<volatile std::uint32_t*>(homes[3]);
}

// 10002330..1000240F. The source and destination homes stay live through the shared tail.
__declspec(noinline) char* __cdecl concatenate_string_10002330(char*, const char*) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U cursor = homes[0];
    U destination;
    for (;;) {
        if ((cursor & 3u) != 0) {
            const auto value = byte(cursor++);
            if (value == 0) {
                destination = cursor - 1u;
                break;
            }
            continue;
        }
        const U probe = word(cursor);
        cursor += 4u;
        if (((~probe ^ (probe + 0x7efefeffu)) & 0x81010100u) == 0) continue;
        const U value = word(cursor - 4u);
        if ((value & 0xffu) == 0) destination = cursor - 4u;
        else if ((value & 0xff00u) == 0) destination = cursor - 3u;
        else if ((value & 0xff0000u) == 0) destination = cursor - 2u;
        else if ((value & 0xff000000u) == 0) destination = cursor - 1u;
        else continue;
        break;
    }
    U source = homes[1];
    while ((source & 3u) != 0) {
        const auto value = byte(source++);
        byte(destination) = value;
        if (value == 0) return pointer(homes[0]);
        ++destination;
    }
    for (;;) {
        const U probe = word(source);
        const U mask = (~probe ^ (probe + 0x7efefeffu)) & 0x81010100u;
        const U value = word(source);
        source += 4u;
        if (mask != 0) {
            if ((value & 0xffu) == 0) {
                byte(destination) = static_cast<std::uint8_t>(value);
                return pointer(homes[0]);
            }
            if ((value & 0xff00u) == 0) {
                half(destination) = static_cast<std::uint16_t>(value);
                return pointer(homes[0]);
            }
            if ((value & 0xff0000u) == 0) {
                half(destination) = static_cast<std::uint16_t>(value);
                const U result = homes[0];
                byte(destination + 2u) = 0;
                return pointer(result);
            }
            if ((value & 0xff000000u) == 0) {
                word(destination) = value;
                return pointer(homes[0]);
            }
        }
        word(destination) = value;
        destination += 4u;
    }
}

// 10003EA0..10003F9D. Preserve source probe/data rereads and the two padding paths.
__declspec(noinline) char* __cdecl copy_bounded_string_10003ea0(char*, const char*, U) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U remaining = homes[2];
    if (remaining == 0) return pointer(homes[0]);
    U source = homes[1];
    U destination = homes[0];
    bool padding = false;
    while ((source & 3u) != 0) {
        const auto value = byte(source++);
        byte(destination++) = value;
        --remaining;
        if (remaining == 0) return pointer(homes[0]);
        if (value == 0) {
            padding = true;
            break;
        }
    }
    if (padding) {
        while ((destination & 3u) != 0) {
            byte(destination++) = 0;
            --remaining;
            if (remaining == 0) return pointer(homes[0]);
        }
        U words = remaining >> 2;
        while (words != 0) {
            word(destination) = 0;
            destination += 4u;
            --words;
        }
        U tail = remaining & 3u;
        while (tail != 0) {
            byte(destination++) = 0;
            --tail;
        }
        return pointer(homes[0]);
    }
    U words = remaining >> 2;
    U tail = remaining & 3u;
    while (words != 0) {
        const U probe = word(source);
        const U mask = (~probe ^ (probe + 0x7efefeffu)) & 0x81010100u;
        U value = word(source);
        source += 4u;
        bool terminated = false;
        if (mask != 0) {
            if ((value & 0xffu) == 0) {
                value = 0;
                terminated = true;
            } else if ((value & 0xff00u) == 0) {
                value &= 0xffu;
                terminated = true;
            } else if ((value & 0xff0000u) == 0) {
                value &= 0xffffu;
                terminated = true;
            } else if ((value & 0xff000000u) == 0) {
                terminated = true;
            }
        }
        word(destination) = value;
        destination += 4u;
        --words;
        if (terminated) {
            while (words != 0) {
                word(destination) = 0;
                destination += 4u;
                --words;
            }
            while (tail != 0) {
                byte(destination++) = 0;
                --tail;
            }
            return pointer(homes[0]);
        }
    }
    while (tail != 0) {
        const auto value = byte(source++);
        byte(destination++) = value;
        --tail;
        if (value == 0) {
            while (tail != 0) {
                byte(destination++) = 0;
                --tail;
            }
            return pointer(homes[0]);
        }
    }
    return pointer(homes[0]);
}
}
