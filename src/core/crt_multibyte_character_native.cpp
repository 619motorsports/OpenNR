#include "crt_wide_output_native.h"
#include "locale_native.h"
#include "network/crt_thread.h"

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
