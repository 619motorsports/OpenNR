#include "rts_stream_formatter.h"
#include "physics/rts_native_scan.h"

namespace nr2003::network {
using namespace nr::physics;

// rts.dll 1001CCC8, 89 bytes. The original character argument slot also holds the final result.
std::int32_t __cdecl rts_formatter_wide_character_1001ccc8(char* output, std::uint32_t character) {
    auto* readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const bool locked = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_locale_writers_10059250) != 0;
    if (locked) {
        InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto value = *reinterpret_cast<volatile std::uint32_t*>(&character);
    auto* target = *reinterpret_cast<char* volatile*>(&output);
    *reinterpret_cast<volatile std::int32_t*>(&character) = rts_formatter_wide_character_locked_1001cd21(target, value);
    if (locked) rts_profile_unlock_1001a84d(19);
    else InterlockedDecrement(readers);
    return *reinterpret_cast<volatile std::int32_t*>(&character);
}

// rts.dll 1001CD21, 105 bytes. The output argument slot becomes the API's default-character result.
std::int32_t __cdecl rts_formatter_wide_character_locked_1001cd21(char* output, std::uint32_t character) {
    auto* target = *reinterpret_cast<char* volatile*>(&output);
    if (target == nullptr) return 0;
    if (*reinterpret_cast<volatile std::uint32_t*>(rts_profile_locale_ids_10058c1c + 2) == 0) {
        const auto value = *reinterpret_cast<volatile std::uint16_t*>(&character);
        if (value <= 0xff) {
            *reinterpret_cast<volatile std::uint8_t*>(target) = static_cast<std::uint8_t>(value);
            return 1;
        }
    } else {
        auto& used_default = *reinterpret_cast<volatile std::uint32_t*>(&output);
        used_default &= 0;
        const auto width = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
        const auto codepage = *reinterpret_cast<volatile std::uint32_t*>(&rts_locale_codepage);
        const auto result = WideCharToMultiByte(codepage, 0x220,
            reinterpret_cast<const wchar_t*>(&character), 1, target, width, nullptr,
            reinterpret_cast<BOOL*>(&output));
        if (result != 0 && used_default == 0) return result;
    }
    *rts_errno() = 42;
    return -1;
}

}
