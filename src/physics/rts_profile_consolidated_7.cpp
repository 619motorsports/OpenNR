#include "rts_ptr32_compat.h"
#include "rts_profile_heap_startup.h"
#include "rts_profile_locale.h"
#include <intrin.h>

// === src/physics/rts_profile_destroy_heap.cpp ===
namespace nr::physics {
#pragma optimize("", off)
// RTS 1001C78F..1001C836, 168 bytes. Retain cached API pointers and live fields.
__declspec(noinline) std::uint32_t __cdecl rts_profile_destroy_heap_1001c78f() {
    using Word = std::uint32_t;
    const Word mode = *reinterpret_cast<const volatile Word*>(&rts_profile_heap_mode_1005924c);
    if (mode == 3) {
        const auto count = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_small_heap_count_1005923c);
        const auto free_entry = &HeapFree;
        if (count > 0) {
            const Word entries = nr::physics::rts_ptr_to_u32(*reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240));
            const auto release = &VirtualFree;
            Word cell = entries + 12u;
            Word index = 0;
            for (;;) {
                const Word first = *reinterpret_cast<const volatile Word*>(cell);
                release(reinterpret_cast<void*>(first), 0x100000u, 0x4000u);
                const Word second = *reinterpret_cast<const volatile Word*>(cell);
                release(reinterpret_cast<void*>(second), 0, 0x8000u);
                const Word metadata = *reinterpret_cast<const volatile Word*>(cell + 4u);
                const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
                free_entry(current, 0, reinterpret_cast<void*>(metadata));
                cell += 20u;
                ++index;
                const auto live_count = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_small_heap_count_1005923c);
                if (static_cast<std::int32_t>(index) >= live_count) break;
            }
        }
        const Word entries = nr::physics::rts_ptr_to_u32(*reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240));
        const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        free_entry(current, 0, reinterpret_cast<void*>(entries));
    } else if (mode == 2) {
        const Word sentinel = nr::physics::rts_ptr_to_u32(rts_profile_old_region_1002cf20);
        Word node = sentinel;
        do {
            const Word region = *reinterpret_cast<const volatile Word*>(node + 16u);
            if (region) VirtualFree(reinterpret_cast<void*>(region), 0, 0x8000u);
            node = *reinterpret_cast<const volatile Word*>(node);
        } while (node != sentinel);
    }
    const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    return static_cast<Word>(HeapDestroy(current));
}
#pragma optimize("", on)
}
#pragma optimize("", on)

// === src/physics/rts_profile_lowercase.cpp ===
namespace nr::physics {
// RTS 100179D7: the original argument slot also holds the mapping input bytes.
std::int32_t __cdecl rts_profile_tolower_100179d7(std::int32_t) {
    using U = std::uint32_t;
    auto* const home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U locale = *reinterpret_cast<const volatile U*>(&rts_profile_locale_ids_10058c1c[2]);
    const U input = home[0];
    const auto signed_input = static_cast<std::int32_t>(input);
    if (locale == 0) {
        if (signed_input >= 'A' && signed_input <= 'Z')
            return signed_input + 32;
        return signed_input;
    }
    if (signed_input < 256) {
        const auto width = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
        if (width > 1) {
            if (rts_isctype(signed_input, 1) == 0)
                return signed_input;
        } else {
            const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
            const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(table + input * 2u);
            if ((flags & 1u) == 0)
                return signed_input;
        }
    }
    const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
    const U high = (input >> 8u) & 0xffu;
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(table + high * 2u + 1u);
    auto* const input_bytes = reinterpret_cast<volatile std::uint8_t*>(home);
    std::int32_t count;
    if ((flags & 0x80u) != 0) {
        input_bytes[2] = input_bytes[2] & 0u;
        input_bytes[0] = static_cast<std::uint8_t>(high);
        input_bytes[1] = static_cast<std::uint8_t>(input);
        count = 2;
    } else {
        input_bytes[1] = input_bytes[1] & 0u;
        input_bytes[0] = static_cast<std::uint8_t>(input);
        count = 1;
    }
    char output[4];
    const U current_locale = *reinterpret_cast<const volatile U*>(&rts_profile_locale_ids_10058c1c[2]);
    const auto mapped = rts_crtLCMapStringA(current_locale, 0x100u,
        reinterpret_cast<const char*>(const_cast<const U*>(home)), count, output, 3, 0, 1);
    if (mapped == 0)
        return signed_input;
    const auto* const output_bytes = reinterpret_cast<const volatile std::uint8_t*>(output);
    if (mapped == 1)
        return output_bytes[0];
    const U output_high = output_bytes[1];
    const U output_low = output_bytes[0];
    return static_cast<std::int32_t>((output_high << 8u) | output_low);
}
}
