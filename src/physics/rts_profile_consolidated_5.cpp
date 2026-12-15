#include "rts_ptr32_compat.h"
#include "rts_profile_heap_backends.h"
#include <intrin.h>
#include "rts_profile.h"

// === src/physics/rts_profile_collect_old_pages.cpp ===
namespace nr::physics {

#pragma optimize("", off)
// RTS 1001DF5F..1001E020, 194 bytes. Inactive regions retain the same node.
__declspec(noinline) void __cdecl rts_profile_collect_old_pages_1001df5f(std::uint32_t) {
    using Word = std::uint32_t;
    auto* remaining = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word sentinel = nr::physics::rts_ptr_to_u32(rts_profile_old_region_1002cf20);
    Word node = *reinterpret_cast<const volatile Word*>(sentinel + 4u);
    for (;;) {
        if (*reinterpret_cast<const volatile Word*>(node + 0x10u) != 0xFFFFFFFFu) {
            Word released = 0;
            Word page = node + 0x2010u;
            Word offset = 0x3FF000u;
            for (;;) {
                if (*reinterpret_cast<const volatile Word*>(page) == 0xF0u) {
                    const Word memory = *reinterpret_cast<const volatile Word*>(node + 0x10u);
                    const Word status = static_cast<Word>(VirtualFree(
                        reinterpret_cast<void*>(memory + offset), 0x1000u, 0x4000u));
                    if (status != 0) {
                        auto* available = reinterpret_cast<volatile Word*>(page);
                        const Word original = *available;
                        *available = original | 0xFFFFFFFFu;
                        auto* empty_pages = reinterpret_cast<volatile Word*>(&rts_profile_old_empty_pages_10058d4c);
                        const Word count = *empty_pages;
                        *empty_pages = count - 1u;
                        const Word first = *reinterpret_cast<const volatile Word*>(node + 0xCu);
                        if (first == 0 || first > page) {
                            *reinterpret_cast<volatile Word*>(node + 0xCu) = page;
                        }
                        ++released;
                        const Word requested = *remaining;
                        *remaining = requested - 1u;
                        if (requested - 1u == 0) break;
                    }
                }
                offset -= 0x1000u;
                page -= 8u;
                if (static_cast<std::int32_t>(offset) < 0) break;
            }
            const Word current = node;
            node = *reinterpret_cast<const volatile Word*>(current + 4u);
            if (released != 0 &&
                *reinterpret_cast<const volatile Word*>(current + 0x18u) == 0xFFFFFFFFu) {
                Word index = 1;
                Word probe = current + 0x20u;
                while (*reinterpret_cast<const volatile Word*>(probe) == 0xFFFFFFFFu) {
                    ++index;
                    probe += 8u;
                    if (index >= 0x400u) break;
                }
                if (index == 0x400u) {
                    rts_profile_release_old_region_1001df09(reinterpret_cast<void*>(current));
                }
            }
        }
        if (node == *reinterpret_cast<const volatile Word*>(sentinel + 4u)) break;
        if (static_cast<std::int32_t>(*remaining) <= 0) break;
    }
}
#pragma optimize("", on)

}
#pragma optimize("", on)

// === src/physics/rts_profile_initialize.cpp ===
namespace nr2003::core {
using namespace nr::physics;

// RTS 100127B0, 72 bytes. Read public words after unregister; preserve byte1D.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) void __thiscall SeriesProfileValue::initialize_rts_100127b0(
    std::int32_t file_arg, const char* section_arg, const char* key_arg, const char* description_arg,
    std::int32_t first_arg, std::int32_t second_arg) {
#ifndef _WIN32
    rts_unregister_profile_10010a20(this);
    auto* const bytes = reinterpret_cast<std::uint8_t*>(this);
    const auto write_u32 = [bytes](std::size_t off, std::uint32_t val) {
        std::memcpy(bytes + off, &val, sizeof(val));
    };
    write_u32(4u, static_cast<std::uint32_t>(file_arg));
    write_u32(8u, nr::physics::rts_ptr_to_u32(section_arg));
    write_u32(12u, nr::physics::rts_ptr_to_u32(key_arg));
    write_u32(16u, nr::physics::rts_ptr_to_u32(description_arg));
    write_u32(20u, static_cast<std::uint32_t>(first_arg));
    write_u32(24u, static_cast<std::uint32_t>(second_arg));
    bytes[28u] = 0;
    write_u32(30u, 0u);
    rts_register_profile_10010500(this);
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg; (void)first_arg; (void)second_arg;
    using U = std::uint32_t;
    auto* home = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U address = nr::physics::rts_ptr_to_u32(this);
    rts_unregister_profile_10010a20(this);
    const U file = home[0];
    const U section = home[1];
    const U key = home[2];
    *reinterpret_cast<volatile U*>(address + 4u) = file;
    const U description = home[3];
    *reinterpret_cast<volatile U*>(address + 8u) = section;
    const U first = home[4];
    *reinterpret_cast<volatile U*>(address + 12u) = key;
    const U second = home[5];
    *reinterpret_cast<volatile U*>(address + 16u) = description;
    *reinterpret_cast<volatile U*>(address + 20u) = first;
    *reinterpret_cast<volatile U*>(address + 24u) = second;
    *reinterpret_cast<volatile std::uint8_t*>(address + 28u) = 0;
    *reinterpret_cast<volatile U*>(address + 30u) = 0;
    rts_register_profile_10010500(this);
#endif
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)
