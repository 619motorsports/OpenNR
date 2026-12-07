#include "rts_ptr32_compat.h"
#include "../platform/msvc_alias.h"
#include "rts_profile_locale.h"
#include "rts_profile_locale_wrappers.h"
#include "rts_profile_native_error.h"
#include <intrin.h>
#include "rts_loading_head.h"
#include "rts_persistent_fields.h"

namespace nr::physics {


NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 24), "Original native lock span");
NR_ASSERT_LAYOUT_32((sizeof(rts_profile_lock_table_1002cae0) == 192), "Original native lock table span");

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
        *reinterpret_cast<volatile Word*>(output) = nr::physics::rts_ptr_to_u32(destination);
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
    Word cursor = nr::physics::rts_ptr_to_u32(rts_locale_info_numeric_scratch_10058dec);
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

namespace locale_initialization_detail {
using U32 = std::uint32_t;

void* data(U32 native_address) {
    return persistent_detail::add(rts_loading_abort_state_1002fd8c,
        native_address - 0x1002fd8cu);
}
volatile U32& state(U32 native_address) {
    return persistent_detail::word(data(native_address));
}
std::uint16_t short_state(U32 native_address) {
    return *static_cast<const volatile std::uint16_t*>(data(native_address));
}
volatile std::uint8_t& byte(U32 address) {
    return *reinterpret_cast<volatile std::uint8_t*>(address);
}
void release(U32 address) {
    rts_profile_crt_free_1001a9b6(persistent_detail::pointer(address));
}

// RTS 1002064E..10020684 and 10020872..100208A8. Both callers discard EAX.
void normalize_grouping(U32 cursor) {
    auto value = byte(cursor);
    while (value != 0) {
        if (value >= '0' && value <= '9') {
            byte(cursor) = static_cast<std::uint8_t>(value - '0');
        } else if (value == ';') {
            auto source = cursor;
            do {
                const auto next = byte(source + 1u);
                byte(source) = next;
                ++source;
            } while (byte(source) != 0);
            value = byte(cursor);
            continue;
        }
        ++cursor;
        value = byte(cursor);
    }
}

// RTS 1001FF9B..100202E8. Capture both locale WORDs before the argument home.
__declspec(noinline) U32 build_time_text(void*) {
    const U32 language = short_state(0x10058d9a);
    const U32 calendar = short_state(0x10058d9c);
    const auto* homes = static_cast<const volatile U32*>(_AddressOfReturnAddress()) + 1;
    const U32 table = homes[0];
    if (table == 0) return 0xffffffffu;
    U32 result = 0;
    for (U32 index = 0; index != 6; ++index) {
        result |= rts_getlocaleinfo_10023769(1, language, 0x31u + index,
            persistent_detail::pointer(table + 4u + index * 4u));
    }
    result |= rts_getlocaleinfo_10023769(1, language, 0x37, persistent_detail::pointer(table));
    for (U32 index = 0; index != 6; ++index) {
        result |= rts_getlocaleinfo_10023769(1, language, 0x2au + index,
            persistent_detail::pointer(table + 32u + index * 4u));
    }
    result |= rts_getlocaleinfo_10023769(1, language, 0x30, persistent_detail::pointer(table + 28u));
    for (U32 index = 0; index != 12; ++index) {
        result |= rts_getlocaleinfo_10023769(1, language, 0x44u + index,
            persistent_detail::pointer(table + 56u + index * 4u));
    }
    for (U32 index = 0; index != 12; ++index) {
        result |= rts_getlocaleinfo_10023769(1, language, 0x38u + index,
            persistent_detail::pointer(table + 104u + index * 4u));
    }
    result |= rts_getlocaleinfo_10023769(1, language, 0x28, persistent_detail::pointer(table + 152u));
    result |= rts_getlocaleinfo_10023769(1, language, 0x29, persistent_detail::pointer(table + 156u));
    result |= rts_getlocaleinfo_10023769(1, calendar, 0x1f, persistent_detail::pointer(table + 160u));
    result |= rts_getlocaleinfo_10023769(1, calendar, 0x20, persistent_detail::pointer(table + 164u));
    result |= rts_getlocaleinfo_10023769(1, calendar, 0x1003, persistent_detail::pointer(table + 168u));
    return result;
}

// RTS 100202E9..10020478. Read each later pointer only after the preceding free.
void release_time_text(void* table) {
    const U32 base = persistent_detail::address(table);
    if (base == 0) return;
    for (U32 offset = 4; offset != 28; offset += 4) release(persistent_detail::word(table, offset));
    release(persistent_detail::word(table));
    for (U32 offset = 32; offset != 56; offset += 4) release(persistent_detail::word(table, offset));
    release(persistent_detail::word(table, 28));
    for (U32 offset = 56; offset != 172; offset += 4) release(persistent_detail::word(table, offset));
}

// RTS 10020750..10020871. All queries run, including after an earlier failure.
U32 build_monetary(void* table) {
    const U32 base = persistent_detail::address(table);
    const U32 locale = short_state(0x10058d90);
    if (base == 0) return 0xffffffffu;
    U32 result = rts_getlocaleinfo_10023769(1, locale, 0x15, persistent_detail::add(table, 12));
    result |= rts_getlocaleinfo_10023769(1, locale, 0x14, persistent_detail::add(table, 16));
    result |= rts_getlocaleinfo_10023769(1, locale, 0x16, persistent_detail::add(table, 20));
    result |= rts_getlocaleinfo_10023769(1, locale, 0x17, persistent_detail::add(table, 24));
    result |= rts_getlocaleinfo_10023769(1, locale, 0x18, persistent_detail::add(table, 28));
    normalize_grouping(persistent_detail::word(table, 28));
    result |= rts_getlocaleinfo_10023769(1, locale, 0x50, persistent_detail::add(table, 32));
    result |= rts_getlocaleinfo_10023769(1, locale, 0x51, persistent_detail::add(table, 36));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x1a, persistent_detail::add(table, 40));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x19, persistent_detail::add(table, 41));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x54, persistent_detail::add(table, 42));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x55, persistent_detail::add(table, 43));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x56, persistent_detail::add(table, 44));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x57, persistent_detail::add(table, 45));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x52, persistent_detail::add(table, 46));
    result |= rts_getlocaleinfo_10023769(0, locale, 0x53, persistent_detail::add(table, 47));
    return result;
}

// RTS 100208A9..100208F6. The shared empty-text sentinel suppresses every free.
void release_monetary(void* table) {
    if (table == nullptr) return;
    const auto first = persistent_detail::word(table, 12);
    if (first == persistent_detail::address(data(0x10058df4))) return;
    release(first);
    for (U32 offset = 16; offset != 40; offset += 4) release(persistent_detail::word(table, offset));
}

// RTS 100208F7..10020B3B. Entry supplies the two consumed preallocation DWORDs.
__declspec(noinline) static std::int32_t __cdecl initialize_characters(U32 preallocation_narrow, U32 preallocation_wide) {
    if (state(0x10058c24) == 0) {
        const auto old = state(0x10058d74);
        const auto builtin = persistent_detail::address(data(0x1002c63a));
        state(0x1002c630) = builtin;
        state(0x1002c634) = builtin;
        release(old);
        release(state(0x10058d78));
        state(0x10058d74) = 0;
        state(0x10058d78) = 0;
        return 0;
    }

    U32 narrow_table = preallocation_narrow;
    U32 wide_table = preallocation_wide;
    U32 narrow_characters = 0;
    U32 wide_characters = 0;
    bool complete = false;
    if (state(0x10058c34) != 0 ||
        rts_getlocaleinfo_10023769(0, short_state(0x10058d88), 0x1004, data(0x10058c34)) == 0) {
        narrow_table = persistent_detail::address(rts_profile_crt_malloc_100191be(514));
        wide_table = persistent_detail::address(rts_profile_crt_malloc_100191be(514));
        narrow_characters = persistent_detail::address(rts_profile_crt_malloc_100191be(257));
        wide_characters = persistent_detail::address(rts_profile_crt_malloc_100191be(514));
        if (narrow_table != 0 && wide_table != 0 && narrow_characters != 0 && wide_characters != 0) {
            for (U32 index = 0; index != 256; ++index) {
                byte(narrow_characters + index) = static_cast<std::uint8_t>(index);
            }
            CPINFO info;
            if (GetCPInfo(state(0x10058c34), &info) != 0 &&
                persistent_detail::word(&info.MaxCharSize) <= 2u) {
                const auto width = *reinterpret_cast<const volatile std::uint16_t*>(&info.MaxCharSize);
                state(0x1002c83c) = width;
                if (width > 1 && byte(persistent_detail::address(&info.LeadByte[0])) != 0) {
                    U32 end = persistent_detail::address(&info.LeadByte[1]);
                    do {
                        U32 limit = byte(end);
                        if (limit == 0) break;
                        U32 character = byte(end - 1u);
                        while (character <= limit) {
                            byte(narrow_characters + character) = 0;
                            ++character;
                            limit = byte(end);
                        }
                        end += 2u;
                    } while (byte(end - 1u) != 0);
                }
                if (rts_crtGetStringTypeA(1,
                    static_cast<const char*>(persistent_detail::pointer(narrow_characters)), 256,
                    static_cast<std::uint16_t*>(persistent_detail::pointer(narrow_table + 2u)), 0, 0, 0) != 0) {
                    *reinterpret_cast<volatile std::uint16_t*>(narrow_table) = 0;
                    for (U32 index = 0; index != 256; ++index) {
                        *reinterpret_cast<volatile std::uint16_t*>(wide_characters + index * 2u) =
                            static_cast<std::uint16_t>(index);
                    }
                    if (rts_crtGetStringTypeW_100238a7(1,
                        static_cast<const WCHAR*>(persistent_detail::pointer(wide_characters)), 256,
                        static_cast<std::uint16_t*>(persistent_detail::pointer(wide_table + 2u)), 0, 0) != 0) {
                        *reinterpret_cast<volatile std::uint16_t*>(wide_table) = 0;
                        if (static_cast<std::int32_t>(state(0x1002c83c)) > 1 &&
                            byte(persistent_detail::address(&info.LeadByte[0])) != 0) {
                            U32 end = persistent_detail::address(&info.LeadByte[1]);
                            do {
                                U32 limit = byte(end);
                                if (limit == 0) break;
                                U32 character = byte(end - 1u);
                                while (character <= limit) {
                                    *reinterpret_cast<volatile std::uint16_t*>(
                                        narrow_table + character * 2u + 2u) = 0x8000;
                                    ++character;
                                    limit = byte(end);
                                }
                                end += 2u;
                            } while (byte(end - 1u) != 0);
                        }
                        state(0x1002c634) = wide_table + 2u;
                        state(0x1002c630) = narrow_table + 2u;
                        const auto old_narrow = state(0x10058d74);
                        if (old_narrow != 0) release(old_narrow);
                        state(0x10058d74) = narrow_table;
                        const auto old_wide = state(0x10058d78);
                        if (old_wide != 0) release(old_wide);
                        state(0x10058d78) = wide_table;
                        complete = true;
                    }
                }
            }
        }
    }
    if (!complete) {
        release(narrow_table);
        release(wide_table);
    }
    release(narrow_characters);
    release(wide_characters);
    return complete ? 0 : 1;
}
}

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// RTS 1001BC57..1001BC59. 1001BA3C calls this without arguments and tests EAX.
__declspec(noinline) std::int32_t __cdecl rts_initialize_locale_all_1001bc57() { return 0; }

// RTS 10020B3C..10020B3E. The LC_COLLATE slot has the same no-argument contract.
__declspec(noinline) std::int32_t __cdecl rts_initialize_locale_collation_10020b3c() { return 0; }
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// RTS 1001FF0A..1001FF9A. Publish the new view before releasing the old owner.
std::int32_t __cdecl rts_initialize_locale_time_1001ff0a() {
    using namespace locale_initialization_detail;
    if (state(0x10058c30) != 0) {
        void* replacement = rts_calloc(1, 172);
        if (replacement == nullptr) return 1;
        if (build_time_text(replacement) != 0) {
            release_time_text(replacement);
            rts_profile_crt_free_1001a9b6(replacement);
            return 1;
        }
        const auto old = state(0x10058d60);
        state(0x1002f888) = persistent_detail::address(replacement);
        release_time_text(persistent_detail::pointer(old));
        release(state(0x10058d60));
        state(0x10058d60) = persistent_detail::address(replacement);
    } else {
        const auto old = state(0x10058d60);
        state(0x1002f888) = persistent_detail::address(data(0x1002f890));
        release_time_text(persistent_detail::pointer(old));
        release(state(0x10058d60));
        //1001FF8E reads the DWORD before clearing it.
        state(0x10058d60) &= 0u;
    }
    return 0;
}

// RTS 10020685..1002074F. Keep the three numeric pointers across monetary changes.
std::int32_t __cdecl rts_initialize_locale_monetary_10020685() {
    using namespace locale_initialization_detail;
    if (state(0x10058c28) != 0) {
        void* replacement = rts_calloc(1, 48);
        if (replacement == nullptr) return 1;
        if (build_monetary(replacement) != 0) {
            release_monetary(replacement);
            rts_profile_crt_free_1001a9b6(replacement);
            return 1;
        }
        auto current = persistent_detail::pointer(state(0x1002f978));
        persistent_detail::word(replacement) = persistent_detail::word(current);
        current = persistent_detail::pointer(state(0x1002f978));
        persistent_detail::word(replacement, 4) = persistent_detail::word(current, 4);
        current = persistent_detail::pointer(state(0x1002f978));
        persistent_detail::word(replacement, 8) = persistent_detail::word(current, 8);
        const auto old = state(0x10058d70);
        state(0x1002f978) = persistent_detail::address(replacement);
        release_monetary(persistent_detail::pointer(old));
        release(state(0x10058d70));
        state(0x10058d70) = persistent_detail::address(replacement);
    } else {
        void* current = persistent_detail::pointer(state(0x1002f978));
        const auto old = state(0x10058d70);
        state(0x1002f948) = persistent_detail::word(current);
        state(0x1002f94c) = persistent_detail::word(current, 4);
        state(0x1002f950) = persistent_detail::word(current, 8);
        state(0x1002f978) = persistent_detail::address(data(0x1002f948));
        release_monetary(persistent_detail::pointer(old));
        release(state(0x10058d70));
        //10020743 has the same observable read-modify-write.
        state(0x10058d70) &= 0u;
    }
    return 0;
}

// RTS 10020479..1002064D. Keep partial publication on each C-locale allocation failure.
std::int32_t __cdecl rts_initialize_locale_numeric_10020479() {
    using namespace locale_initialization_detail;
    const auto active = state(0x10058c2c);
    const U32 locale = short_state(0x10058d96);
    if (active != 0) {
        U32 result = rts_getlocaleinfo_10023769(1, locale, 0x0e, data(0x10058d64));
        result |= rts_getlocaleinfo_10023769(1, locale, 0x0f, data(0x10058d68));
        result |= rts_getlocaleinfo_10023769(1, locale, 0x10, data(0x10058d6c));
        normalize_grouping(state(0x10058d6c));
        if (result != 0) {
            release(state(0x10058d64));
            release(state(0x10058d68));
            release(state(0x10058d6c));
            state(0x10058d64) = 0;
            state(0x10058d68) = 0;
            state(0x10058d6c) = 0;
            return -1;
        }
        const auto first = persistent_detail::word(persistent_detail::pointer(state(0x1002f978)));
        if (first != persistent_detail::address(data(0x1002f940))) {
            release(first);
            release(persistent_detail::word(persistent_detail::pointer(state(0x1002f978)), 4));
            release(persistent_detail::word(persistent_detail::pointer(state(0x1002f978)), 8));
        }
        auto* current = persistent_detail::pointer(state(0x1002f978));
        const auto decimal = state(0x10058d64);
        persistent_detail::word(current) = decimal;
        current = persistent_detail::pointer(state(0x1002f978));
        const auto separator = state(0x10058d68);
        persistent_detail::word(current, 4) = separator;
        current = persistent_detail::pointer(state(0x1002f978));
        const auto grouping = state(0x10058d6c);
        persistent_detail::word(current, 8) = grouping;
    } else {
        release(state(0x10058d64));
        release(state(0x10058d68));
        release(state(0x10058d6c));
        state(0x10058d64) = 0;
        state(0x10058d68) = 0;
        state(0x10058d6c) = 0;

        auto allocated = persistent_detail::address(rts_profile_crt_malloc_100191be(2));
        auto* current = persistent_detail::pointer(state(0x1002f978));
        persistent_detail::word(current) = allocated;
        auto stored = persistent_detail::word(persistent_detail::pointer(state(0x1002f978)));
        if (stored == 0) return -1;
        rts_strcpy(static_cast<char*>(persistent_detail::pointer(stored)), ".");

        allocated = persistent_detail::address(rts_profile_crt_malloc_100191be(2));
        current = persistent_detail::pointer(state(0x1002f978));
        persistent_detail::word(current, 4) = allocated;
        stored = persistent_detail::word(persistent_detail::pointer(state(0x1002f978)), 4);
        if (stored == 0) return -1;
        byte(stored) = 0;

        allocated = persistent_detail::address(rts_profile_crt_malloc_100191be(2));
        current = persistent_detail::pointer(state(0x1002f978));
        persistent_detail::word(current, 8) = allocated;
        stored = persistent_detail::word(persistent_detail::pointer(state(0x1002f978)), 8);
        if (stored == 0) return -1;
        byte(stored) = 0;
    }
    const auto decimal = persistent_detail::word(persistent_detail::pointer(state(0x1002f978)));
    const auto first_character = byte(decimal);
    state(0x1002c844) = 1;
    byte(persistent_detail::address(data(0x1002c840))) = first_character;
    return 0;
}

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// RTS 100208F7. Both old native DWORDs must survive the generated entry prologue.
// These extra private reads require valid incoming stack memory, not fault equivalence.
__declspec(noinline) std::int32_t __cdecl rts_initialize_locale_characters_100208f7() {
    const auto preallocation_narrow = *reinterpret_cast<const volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress()) - 20u);
    const auto preallocation_wide = *reinterpret_cast<const volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress()) - 16u);
    return locale_initialization_detail::initialize_characters(preallocation_narrow, preallocation_wide);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
