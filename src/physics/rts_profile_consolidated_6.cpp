#include "rts_ptr32_compat.h"
#include "rts_profile_heap_backends.h"
#include "rts_profile.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

// === src/physics/rts_profile_release_old_region.cpp ===
namespace nr::physics {

#pragma optimize("", off)
// RTS 1001DF09..1001DF5E, 86 bytes. Reload links after the release callback.
__declspec(noinline) std::uint32_t __cdecl rts_profile_release_old_region_1001df09(void* region) {
    using Word = std::uint32_t;
    const Word node = nr::physics::rts_ptr_to_u32(region);
    const Word memory = *reinterpret_cast<const volatile Word*>(node + 0x10u);
    Word result = static_cast<Word>(VirtualFree(reinterpret_cast<void*>(memory), 0, 0x8000u));
    const Word current = nr::physics::rts_ptr_to_u32(
        *reinterpret_cast<std::uint32_t* volatile*>(&rts_profile_old_current_1002ef40));
    if (current == node) {
        result = *reinterpret_cast<const volatile Word*>(node + 4u);
        *reinterpret_cast<std::uint32_t* volatile*>(&rts_profile_old_current_1002ef40) =
            reinterpret_cast<std::uint32_t*>(result);
    }
    const Word sentinel = nr::physics::rts_ptr_to_u32(rts_profile_old_region_1002cf20);
    if (node != sentinel) {
        const Word previous = *reinterpret_cast<const volatile Word*>(node + 4u);
        const Word next = *reinterpret_cast<const volatile Word*>(node);
        *reinterpret_cast<volatile Word*>(previous) = next;
        const Word current_next = *reinterpret_cast<const volatile Word*>(node);
        const Word current_previous = *reinterpret_cast<const volatile Word*>(node + 4u);
        *reinterpret_cast<volatile Word*>(current_next + 4u) = current_previous;
        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        return static_cast<Word>(HeapFree(heap, 0, reinterpret_cast<void*>(node)));
    }
    auto* memory_field = reinterpret_cast<volatile Word*>(sentinel + 0x10u);
    const Word original = *memory_field;
    *memory_field = original | 0xFFFFFFFFu;
    return result;
}
#pragma optimize("", on)

}
#pragma optimize("", on)

// === src/physics/rts_profile_unregister.cpp ===
namespace nr::physics {
// RTS 10010A20: preserve fresh tree reads and both exit-guard tests.
std::uint8_t __cdecl rts_unregister_profile_10010a20(nr2003::core::SeriesProfileValue* profile_arg) {
#ifndef _WIN32
    if (profile_arg == nullptr)
        return 1;
    const auto initialized = *reinterpret_cast<const volatile std::uint8_t*>(&rts_profiles_initialized_1004ce74);
    if (initialized == 0)
        return 1;
    return 0;
#else
    (void)profile_arg;
    using U = std::uint32_t;
    using persistent_detail::Word;
    auto* const homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U profile = homes[0];
    if (profile == 0)
        return 1;
    const auto initialized = *reinterpret_cast<const volatile std::uint8_t*>(&rts_profiles_initialized_1004ce74);
    if (initialized == 0)
        return 1;
    const U id = reinterpret_cast<Word*>(profile + 4u)->value;
    const U file = nr::physics::rts_ptr_to_u32(rts_find_profile_file_100110f0(static_cast<std::int32_t>(id)));
    if (file == 0)
        return 0;
    const U section = reinterpret_cast<Word*>(profile + 8u)->value;
    const U tree = nr::physics::rts_ptr_to_u32(rts_find_profile_section_10011180(
        reinterpret_cast<void*>(file), reinterpret_cast<const char*>(section)));
    if (tree == 0)
        return 0;
    const U key = reinterpret_cast<Word*>(profile + 12u)->value;
    U node = reinterpret_cast<Word*>(tree + 12u)->value;
    U candidate = 0;
    while (node != 0) {
        const U entry = reinterpret_cast<Word*>(node + 16u)->value;
        const U name = reinterpret_cast<Word*>(entry + 4u)->value;
        const auto order = rts_compare_profile_names_100180e0(
            reinterpret_cast<const char*>(name), reinterpret_cast<const char*>(key));
        if (order < 0) {
            node = reinterpret_cast<Word*>(node + 12u)->value;
        } else {
            candidate = node;
            node = reinterpret_cast<Word*>(node + 8u)->value;
        }
    }
    const U sentinel = tree + 4u;
    if (candidate != 0) {
        const U entry = reinterpret_cast<Word*>(candidate + 16u)->value;
        const U name = reinterpret_cast<Word*>(entry + 4u)->value;
        if (rts_compare_profile_names_100180e0(reinterpret_cast<const char*>(key),
                reinterpret_cast<const char*>(name)) < 0)
            candidate = sentinel;
    } else {
        candidate = sentinel;
    }
    if (candidate == sentinel)
        return 0;
    const U count = reinterpret_cast<Word*>(tree)->value;
    const U payload = reinterpret_cast<Word*>(candidate + 16u)->value;
    if (count != 0) {
        rts_profile_next_node_100024c0(reinterpret_cast<void*>(candidate));
        const U current_count = reinterpret_cast<Word*>(tree)->value;
        reinterpret_cast<Word*>(tree)->value = current_count - 1u;
        reinterpret_cast<RtsProfileOpaque*>(sentinel)->remove_node_10012af0(reinterpret_cast<void*>(candidate));
        reinterpret_cast<Word*>(candidate + 8u)->value = 0;
        reinterpret_cast<Word*>(candidate + 12u)->value = 0;
        reinterpret_cast<Word*>(candidate + 4u)->value = 0;
        auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_guard_10058f36);
        const auto flags = guard;
        if ((flags & 1u) == 0) {
            guard = flags | 1u;
            rts_register_exit_100167b9(rts_profile_teardown_10012750);
            const auto current_flags = guard;
            if ((current_flags & 1u) == 0) {
                guard = current_flags | 1u;
                rts_register_exit_100167b9(rts_profile_teardown_10012750);
            }
        }
        rts_memory_free_1000c5b0(reinterpret_cast<void*>(candidate));
    }
    if (payload != 0)
        rts_memory_free_1000c5b0(reinterpret_cast<void*>(payload));
    return 1;
#endif
}
}
