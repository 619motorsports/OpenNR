#include "rts_profile_locale.h"
#include "rts_profile_locale_wrappers.h"
#include "rts_profile_native_error.h"
#include <intrin.h>

namespace nr::physics {

std::uint32_t rts_profile_locale_ids_10058c1c[6]{};
std::int32_t rts_profile_locale_writers_10059250{};
std::int32_t rts_profile_locale_readers_10059254{};
CRITICAL_SECTION rts_profile_static_lock_10058ba8{};
CRITICAL_SECTION rts_profile_static_lock_10058bc0{};
CRITICAL_SECTION rts_profile_static_lock_10058bd8{};
CRITICAL_SECTION rts_profile_static_lock_10058bf0{};
CRITICAL_SECTION* rts_profile_lock_table_1002cae0[48] = {
    nullptr, &rts_profile_static_lock_10058ba8, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, &rts_profile_static_lock_10058bd8, nullptr, nullptr,
    nullptr, &rts_profile_static_lock_10058bf0, nullptr, nullptr,
    nullptr, &rts_profile_static_lock_10058bc0
};

static_assert(sizeof(CRITICAL_SECTION) == 24, "Original native lock span");
static_assert(sizeof(rts_profile_lock_table_1002cae0) == 192, "Original native lock table span");

// RTS 10023769..100238A0, including both public mode-home updates.
std::int32_t __cdecl rts_getlocaleinfo_10023769(std::int32_t, std::uint32_t, std::uint32_t, void*) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (homes[0] == 1u) {
        char scratch[128];
        char* source = scratch;
        const Word type = homes[2];
        homes[0] = 0;
        const Word locale = homes[1];
        Word length = static_cast<Word>(rts_crtGetLocaleInfoA_100244ad(locale, type, scratch, 128, 0));
        if (length == 0) {
            if (GetLastError() != 122u) return -1;
            const Word query_type = homes[2];
            const Word query_locale = homes[1];
            length = static_cast<Word>(rts_crtGetLocaleInfoA_100244ad(query_locale, query_type, nullptr, 0, 0));
            if (length == 0) return -1;
            source = static_cast<char*>(rts_profile_crt_malloc_100191be(length));
            if (source == nullptr) return -1;
            homes[0] = 1;
            const Word fill_type = homes[2];
            const Word fill_locale = homes[1];
            length = static_cast<Word>(rts_crtGetLocaleInfoA_100244ad(fill_locale, fill_type,
                source, static_cast<std::int32_t>(length), 0));
            if (length == 0) {
                rts_profile_crt_free_1001a9b6(source);
                return -1;
            }
        }
        char* destination = static_cast<char*>(rts_profile_crt_malloc_100191be(length));
        const Word output = homes[3];
        *reinterpret_cast<volatile Word*>(output) = reinterpret_cast<Word>(destination);
        if (destination == nullptr) {
            if (homes[0] != 0) rts_profile_crt_free_1001a9b6(source);
            return -1;
        }
        rts_strncpy(destination, source, length);
        if (homes[0] != 0) rts_profile_crt_free_1001a9b6(source);
        return 0;
    }
    if (homes[0] != 0) return -1;
    const Word type = homes[2];
    const Word locale = homes[1];
    if (rts_crtGetLocaleInfoW_1002439a(locale, type, rts_locale_info_numeric_scratch_10058dec, 4, 0) == 0) return -1;
    const Word output = homes[3];
    auto* result = reinterpret_cast<volatile std::uint8_t*>(output);
    *result = static_cast<std::uint8_t>(*result & 0u);
    Word cursor = reinterpret_cast<Word>(rts_locale_info_numeric_scratch_10058dec);
    const Word end = cursor + 8u;
    do {
        const auto width = *static_cast<const volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
        const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        Word flags;
        if (width > 1) {
            flags = static_cast<Word>(rts_isctype(character, 4));
        } else {
            const Word table = *reinterpret_cast<const volatile Word*>(&rts_profile_character_pointer_1002c630);
            flags = *reinterpret_cast<const volatile std::uint8_t*>(table + static_cast<Word>(character) * 2u) & 4u;
        }
        if (flags == 0) break;
        const auto previous = *result;
        *result = static_cast<std::uint8_t>(static_cast<Word>(previous) * 10u + character - 0x30u);
        cursor += 2u;
    } while (static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(end));
    return 0;
}

}
