#include "rts_profile_collection.h"
#include "../platform/ptr32.h"
#include <intrin.h>

namespace nr::physics {
#pragma runtime_checks("", off)

// RTS 1000E270..1000E279. Registration follows the complete pool reset.
__declspec(noinline) void __cdecl rts_initializer_1000e270() {
    rts_collection_pool_initialize_1000e280();
    rts_collection_pool_register_1000e2d0();
}

// RTS 1000E280..1000E2C4. Reload the public stride after each link store.
__declspec(noinline) std::uint8_t* __cdecl rts_collection_pool_initialize_1000e280() {
    using Word = std::uintptr_t;
    const Word pool = reinterpret_cast<Word>(rts_collection_pool_10048b70);
    Word node = pool + 16u;
    Word stride = 250u;
    *reinterpret_cast<volatile std::uint32_t*>(pool + 4u) = nr::platform::ptr_to_u32(reinterpret_cast<void*>(node));
    *reinterpret_cast<volatile std::uint32_t*>(pool + 8u) = 4000u;
    *reinterpret_cast<volatile std::uint32_t*>(pool + 12u) = static_cast<std::uint32_t>(stride);
    do {
        *reinterpret_cast<volatile std::uint32_t*>(node) = nr::platform::ptr_to_u32(reinterpret_cast<void*>(node + stride));
        stride = *reinterpret_cast<const volatile std::uint32_t*>(pool + 12u);
        node += stride;
    } while (node < pool + 4016u);
    node -= stride;
    *reinterpret_cast<volatile std::uint32_t*>(node) = 0;
    const auto first = *reinterpret_cast<const volatile std::uint32_t*>(pool + 4u);
    *reinterpret_cast<volatile std::uint32_t*>(pool) = first;
    return nr::platform::u32_to_ptr<std::uint8_t>(first);
}

// RTS 1000E2D0..1000E2DB.
__declspec(noinline) std::int32_t __cdecl rts_collection_pool_register_1000e2d0() {
    return rts_register_exit_100167b9(rts_collection_pool_exit_1000e2e0);
}

// RTS 1000E2E0.
__declspec(noinline) void __cdecl rts_collection_pool_exit_1000e2e0() {}

// RTS 1000E2F0..1000E304. Capture the next link before publishing the head.
__declspec(noinline) std::uint8_t* __cdecl rts_collection_pool_pop_1000e2f0() {
    using Word = std::uint32_t;
    auto* head = reinterpret_cast<volatile Word*>(rts_collection_pool_10048b70);
    const Word node = *head;
    if (node == 0) return nullptr;
    auto* node_ptr = nr::platform::u32_to_ptr<std::uint8_t>(node);
    const Word next = *reinterpret_cast<const volatile Word*>(node_ptr);
    *head = next;
    return node_ptr;
}

// RTS 1000E310..1000E321. Publish the head before replacing the node link.
__declspec(noinline) std::uint8_t* __cdecl rts_collection_pool_push_1000e310(
    std::uint8_t* node, std::uint32_t) {
    using Word = std::uint32_t;
    const Word selected = nr::platform::ptr_to_u32(node);
    auto* head = reinterpret_cast<volatile Word*>(rts_collection_pool_10048b70);
    const Word previous = *head;
    *head = selected;
    *reinterpret_cast<volatile Word*>(node) = previous;
    return node;
}

// RTS 1000E330..1000E339.
__declspec(noinline) std::uint8_t* __fastcall rts_collection_construct_1000e330(
    std::uint8_t* object, void*) {
    *reinterpret_cast<volatile std::uint32_t*>(object + 64u) = 0;
    return object;
}

// RTS 1000E340..1000E387. Reload the count after clearing each live slot.
__declspec(noinline) void __fastcall rts_collection_destroy_1000e340(
    std::uint8_t* object, void*) {
    using Word = std::uint32_t;
    const auto owner = reinterpret_cast<std::uintptr_t>(object);
    Word index = 0;
    const Word initial = *reinterpret_cast<const volatile Word*>(owner + 64u);
    if (static_cast<std::int32_t>(initial) > 0) {
        do {
            const auto slot = owner + index * 4u;
            const Word node = *reinterpret_cast<const volatile Word*>(slot);
            if (node != 0) {
                auto* node_ptr = nr::platform::u32_to_ptr<std::uint8_t>(node);
                reinterpret_cast<nr2003::core::SeriesProfileValue*>(node_ptr + 204u)
                    ->destroy_rts_10012810();
                rts_collection_pool_push_1000e310(node_ptr, 250u);
            }
            *reinterpret_cast<volatile Word*>(slot) = 0;
            const Word count = *reinterpret_cast<const volatile Word*>(owner + 64u);
            ++index;
            if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(count)) break;
        } while (true);
    }
    *reinterpret_cast<volatile Word*>(owner + 64u) = 0;
}

// RTS 1000E390..1000E47E. Public scans and copies retain their native widths.
__declspec(noinline) std::uint32_t __fastcall rts_collection_insert_1000e390(
    std::uint8_t* object, void*, std::uint8_t* node_arg) {
    using Word = std::uint32_t;
    const auto owner = reinterpret_cast<std::uintptr_t>(object);
    const Word initial = *reinterpret_cast<const volatile Word*>(owner + 64u);
    if (static_cast<std::int32_t>(initial) >= 16) return 0;
#ifdef _WIN32
    (void)node_arg;
    auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word node = home[0];
    *reinterpret_cast<volatile Word*>(owner + initial * 4u) = node;
    const Word index = *reinterpret_cast<const volatile Word*>(owner + 64u);
    const Word name = reinterpret_cast<Word>(rts_collection_names_1004b630) + index * 192u;
    Word source = node + 4u;
    Word destination = name;
#else
    const auto node = reinterpret_cast<std::uintptr_t>(node_arg);
    const Word node_tok = nr::platform::ptr_to_u32(node_arg);
    *reinterpret_cast<volatile Word*>(owner + initial * 4u) = node_tok;
    const Word index = *reinterpret_cast<const volatile Word*>(owner + 64u);
    const auto name = reinterpret_cast<std::uintptr_t>(rts_collection_names_1004b630) + index * 192u;
    auto source = node + 4u;
    auto destination = name;
#endif
    std::uint8_t character;
    do {
        character = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = character;
        ++source;
        ++destination;
    } while (character != 0);
    const auto first_separator = *reinterpret_cast<const volatile std::uint16_t*>(
        rts_collection_separator_1002ba06);
    destination = name;
    Word remaining = 0xffffffffu;
    while (remaining != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(destination);
        ++destination;
        --remaining;
        if (character == 0) break;
    }
    *reinterpret_cast<volatile std::uint16_t*>(destination - 1u) = first_separator;
    source = node + 68u;
    remaining = 0xffffffffu;
    while (remaining != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(source);
        ++source;
        --remaining;
        if (character == 0) break;
    }
    Word length = ~remaining;
    source -= length;
    destination = name;
    remaining = 0xffffffffu;
    while (remaining != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(destination);
        ++destination;
        --remaining;
        if (character == 0) break;
    }
    --destination;
    Word words = length >> 2u;
    while (words != 0) {
        const Word value = *reinterpret_cast<const volatile Word*>(source);
        *reinterpret_cast<volatile Word*>(destination) = value;
        source += 4u;
        destination += 4u;
        --words;
    }
    Word bytes = length & 3u;
    while (bytes != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = character;
        ++source;
        ++destination;
        --bytes;
    }
    destination = name;
    remaining = 0xffffffffu;
    while (remaining != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(destination);
        ++destination;
        --remaining;
        if (character == 0) break;
    }
#ifdef _WIN32
    const Word live_node = home[0];
    const auto second_separator = *reinterpret_cast<const volatile std::uint16_t*>(
        rts_collection_separator_1002ba08);
    *reinterpret_cast<volatile std::uint16_t*>(destination - 1u) = second_separator;
    const Word number = *reinterpret_cast<const volatile Word*>(live_node + 200u);
    char formatted[12];
    nr2003::network::rts_format_buffer_100166e0(
        formatted, rts_collection_number_format_1002ba0c, static_cast<std::int32_t>(number));
    source = reinterpret_cast<Word>(formatted);
#else
    const auto second_separator = *reinterpret_cast<const volatile std::uint16_t*>(
        rts_collection_separator_1002ba08);
    *reinterpret_cast<volatile std::uint16_t*>(destination - 1u) = second_separator;
    const Word number = *reinterpret_cast<const volatile Word*>(node_arg + 200u);
    char formatted[12];
    nr2003::network::rts_format_buffer_100166e0(
        formatted, rts_collection_number_format_1002ba0c, static_cast<std::int32_t>(number));
    source = reinterpret_cast<std::uintptr_t>(formatted);
#endif
    remaining = 0xffffffffu;
    while (remaining != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(source);
        ++source;
        --remaining;
        if (character == 0) break;
    }
    length = ~remaining;
    source -= length;
    destination = name;
    remaining = 0xffffffffu;
    while (remaining != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(destination);
        ++destination;
        --remaining;
        if (character == 0) break;
    }
    --destination;
    words = length >> 2u;
    while (words != 0) {
        const Word value = *reinterpret_cast<const volatile Word*>(source);
        *reinterpret_cast<volatile Word*>(destination) = value;
        source += 4u;
        destination += 4u;
        --words;
    }
    bytes = length & 3u;
    while (bytes != 0) {
        character = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = character;
        ++source;
        ++destination;
        --bytes;
    }
    *reinterpret_cast<volatile Word*>(owner + 64u) = index + 1u;
    return 1;
}

// RTS 1000E480..1000E4D3. Capture the count, but reload a successful slot.
__declspec(noinline) std::uint8_t* __fastcall rts_collection_find_1000e480(
    std::uint8_t* object, void*, const char* volatile first, const char* volatile second) {
    using Word = std::uint32_t;
    const auto owner = reinterpret_cast<std::uintptr_t>(object);
    const Word count = *reinterpret_cast<const volatile Word*>(owner + 64u);
    Word index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            const auto slot = owner + index * 4u;
            const Word node_tok = *reinterpret_cast<const volatile Word*>(slot);
            auto* node = nr::platform::u32_to_ptr<std::uint8_t>(node_tok);
            const char* second_query = second;
            if (rts_compare_profile_names_100180e0(
                    reinterpret_cast<const char*>(node + 68u), second_query) == 0) {
                const char* first_query = first;
                if (rts_compare_profile_names_100180e0(
                        reinterpret_cast<const char*>(node + 4u), first_query) == 0) {
                    const Word selected = *reinterpret_cast<const volatile Word*>(slot);
                    return nr::platform::u32_to_ptr<std::uint8_t>(selected);
                }
            }
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return nullptr;
}

// RTS 1000E4E0..1000E4E9. Clear the collection before exit registration.
__declspec(noinline) void __cdecl rts_initializer_1000e4e0() {
    rts_collection_global_construct_1000e4f0();
    rts_collection_global_register_1000e500();
}

// RTS 1000E4F0..1000E4F9.
__declspec(noinline) void __cdecl rts_collection_global_construct_1000e4f0() {
    rts_collection_construct_1000e330(rts_collection_global_1004b5e8, nullptr);
}

// RTS 1000E500..1000E50B.
__declspec(noinline) std::int32_t __cdecl rts_collection_global_register_1000e500() {
    return rts_register_exit_100167b9(rts_collection_global_destroy_1000e510);
}

// RTS 1000E510..1000E519.
__declspec(noinline) void __cdecl rts_collection_global_destroy_1000e510() {
    rts_collection_destroy_1000e340(rts_collection_global_1004b5e8, nullptr);
}
#pragma runtime_checks("", restore)
}
