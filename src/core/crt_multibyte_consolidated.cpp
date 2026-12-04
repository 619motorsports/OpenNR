#include "crt_scan.h"
#include "crt_wide_output_native.h"
#include "locale_native.h"
#include "network/crt_thread.h"
#include "crt_environment.h"
#include "crt_multibyte.h"

// === src/core/crt_multibyte_character.cpp ===
namespace nr2003::core {

// NR2003.exe 006D6678..006D66D4, recovered mbtowc locale boundary.
std::int32_t __cdecl crt_multibyte_character_006d6678(wchar_t* output, const char* input, std::uint32_t count) {
    InterlockedIncrement(&locale_readers_00faec90);
    const bool locked = locale_writers_00faec8c != 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
    }
    const auto result = crt_multibyte_character_native_006d66d5(output, input, count);
    if (locked) crt_unlock_006d0297(19);
    else InterlockedDecrement(&locale_readers_00faec90);
    return result;
}

// NR2003.exe 006D66D5..006D679D, recovered _mbtowc_lk.
std::int32_t __cdecl crt_multibyte_character_native_006d66d5(wchar_t* output, const char* input, std::uint32_t count) {
    if (input == nullptr || count == 0) return 0;
    const auto character = static_cast<std::uint8_t>(*input);
    if (character == 0) {
        if (output != nullptr) *output = 0;
        return 0;
    }
    if (locale_identifier_00f9f3a8 == 0) {
        if (output != nullptr) *output = character;
        return 1;
    }
    if ((ctype_table_0075d250[character] & 0x8000) != 0) {
        auto width = multibyte_width_0075d45c;
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) goto failed;
            const auto converted = MultiByteToWideChar(locale_codepage_00f9f3b8, 9, input, width, output, output ? 1 : 0);
            width = multibyte_width_0075d45c;
            if (converted != 0) return width;
        }
        if (std::uint32_t(width) <= count && input[1] != 0) return width;
    } else if (MultiByteToWideChar(locale_codepage_00f9f3b8, 9, input, 1, output, output ? 1 : 0) != 0) {
        return 1;
    }
failed:
    *thread_errno_006d0586() = 42;
    return -1;
}

}

// === src/core/crt_multibyte_character_native.cpp ===
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

#pragma optimize("", off)
namespace nr2003::core {

// Main 006D6678..006D66D4 reuses the incoming count word for the saved result.
std::int32_t __cdecl crt_multibyte_character_006d6678(
    std::uint16_t* volatile output, const char* volatile input, volatile std::uint32_t count) {
    ::InterlockedIncrement(&locale_readers_00faec90);
    const auto decrement = &::InterlockedDecrement;
    bool locked = false;
    if (locale_writers_00faec8c != 0) {
        decrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
        locked = true;
    }
    count = static_cast<std::uint32_t>(crt_multibyte_character_native_006d66d5(output, input, count));
    if (locked) crt_unlock_006d0297(19);
    else decrement(&locale_readers_00faec90);
    return static_cast<std::int32_t>(count);
}

// Main 006D66D5..006D679D retains the original failed-conversion lead-byte fallback.
std::int32_t __cdecl crt_multibyte_character_native_006d66d5(
    std::uint16_t* volatile output, const char* input, volatile std::uint32_t count) {
    const auto* bytes = reinterpret_cast<const volatile std::uint8_t*>(input);
    if (bytes == nullptr || count == 0) return 0;
    const auto first = *bytes;
    if (first == 0) {
        auto* destination = output;
        if (destination != nullptr) *static_cast<volatile std::uint16_t*>(destination) = 0;
        return 0;
    }
    if (static_cast<volatile std::uint32_t&>(locale_identifier_00f9f3a8) == 0) {
        auto* destination = output;
        if (destination != nullptr) *static_cast<volatile std::uint16_t*>(destination) = first;
        return 1;
    }
    auto* table = static_cast<std::uint16_t* volatile&>(ctype_table_0075d250);
    const auto classification = *(reinterpret_cast<const volatile std::uint8_t*>(table) + 2u * first + 1u);
    if ((classification & 0x80u) != 0) {
        auto width = static_cast<volatile std::int32_t&>(multibyte_width_0075d45c);
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) {
                *thread_errno_006d0586() = 42;
                return -1;
            }
            const auto capacity = output != nullptr ? 1 : 0;
            auto* destination = output;
            const auto converted = ::MultiByteToWideChar(
                static_cast<volatile std::uint32_t&>(locale_codepage_00f9f3b8), 9, input, width,
                reinterpret_cast<wchar_t*>(destination), capacity);
            width = static_cast<volatile std::int32_t&>(multibyte_width_0075d45c);
            if (converted != 0) return width;
        }
        if (count >= static_cast<std::uint32_t>(width) && bytes[1] != 0) return width;
    } else {
        const auto capacity = output != nullptr ? 1 : 0;
        auto* destination = output;
        if (::MultiByteToWideChar(static_cast<volatile std::uint32_t&>(locale_codepage_00f9f3b8),
                9, input, 1, reinterpret_cast<wchar_t*>(destination), capacity) != 0) return 1;
    }
    *thread_errno_006d0586() = 42;
    return -1;
}

}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/core/crt_multibyte_initialize.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D63B9..006D63D4. Publish readiness even when codepage setup fails.
__declspec(noinline) void __cdecl crt_initialize_multibyte_006d63b9() {
    auto* const ready = static_cast<volatile std::int32_t*>(&crt_multibyte_initialized_00fafca8);
    if (*ready == 0) {
        crt_set_multibyte_codepage_006d5fd1(-3);
        *ready = 1;
    }
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/crt_multibyte_data.cpp ===
namespace nr2003::core {

const std::uint8_t crt_multibyte_flags_007602e0[4] = {
    0x01, 0x02, 0x04, 0x08,
};
const std::uint8_t crt_multibyte_profiles_007602e8[240] = {
    0xa4, 0x03, 0x00, 0x00, 0x60, 0x82, 0x79, 0x82, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xa6, 0xdf, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa1, 0xa5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x81, 0x9f, 0xe0, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7e, 0x80, 0xfc, 0x00, 0x00, 0x00, 0x00,
    0xa8, 0x03, 0x00, 0x00, 0xc1, 0xa3, 0xda, 0xa3, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xb5, 0x03, 0x00, 0x00, 0xc1, 0xa3, 0xda, 0xa3, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xb6, 0x03, 0x00, 0x00, 0xcf, 0xa2, 0xe4, 0xa2, 0x1a, 0x00, 0xe5, 0xa2, 0xe8, 0xa2, 0x5b, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x81, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7e, 0xa1, 0xfe, 0x00, 0x00, 0x00, 0x00,
    0x51, 0x05, 0x00, 0x00, 0x51, 0xda, 0x5e, 0xda, 0x20, 0x00, 0x5f, 0xda, 0x6a, 0xda, 0x32, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9, 0x00, 0x00, 0x31, 0x7e, 0x81, 0xfe, 0x00, 0x00, 0x00, 0x00,
};

}

// === src/core/crt_multibyte_locale.cpp ===
namespace nr2003::core {

std::int32_t __cdecl crt_multibyte_locale_006d61c8(std::int32_t codepage) {
    switch (codepage) {
    case 0x3a4: return 0x411;
    case 0x3a8: return 0x804;
    case 0x3b5: return 0x412;
    case 0x3b6: return 0x404;
    default: return 0;
    }
}

}
