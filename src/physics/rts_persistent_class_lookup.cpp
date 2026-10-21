#include "rts_persistent_transfer.h"
#include "rts_persistent_fields.h"
#include "rts_profile_native_error.h"
#include "rts_loading_head.h"

namespace nr::physics {
using namespace persistent_detail;
std::uint32_t* __thiscall RtsPersistentNameTree::end_100024f0(std::uint32_t* output) {
    auto* destination = output;
    word(destination) = address(this) + 4u;
    return destination;
}
std::uint32_t* __thiscall RtsPersistentIdTree::end_10002500(std::uint32_t* output) {
    auto* destination = output;
    word(destination) = address(this) + 4u;
    return destination;
}
std::uint32_t* __thiscall RtsPersistentNameTree::find_10002510(
    std::uint32_t* volatile output, const void* query) {
    auto node = word(this, 12);
    std::uint32_t candidate = 0;
    if (node != 0) {
        do {
            auto* key = add(pointer(node), 16);
            if (key == query || rts_strncmp(static_cast<const char*>(key), static_cast<const char*>(query), 32) < 0)
                node = word(pointer(node), 12);
            else {
                candidate = node;
                node = word(pointer(node), 8);
            }
        } while (node != 0);
        if (candidate != 0 && query != add(pointer(candidate), 16) &&
            rts_strncmp(static_cast<const char*>(query), static_cast<const char*>(add(pointer(candidate), 16)), 32) >= 0) {
            auto* destination = output;
            word(destination) = candidate;
            return destination;
        }
    }
    auto* destination = output;
    word(destination) = address(this) + 4u;
    return destination;
}
std::uint32_t* __thiscall RtsPersistentIdTree::find_100028a0(
    std::uint32_t* volatile output, const void* query) {
    auto node = word(this, 12);
    std::uint32_t candidate = 0;
    if (node != 0) {
        const auto key = static_cast<std::int32_t>(word(query));
        do {
            if (static_cast<std::int32_t>(word(pointer(node), 16)) < key)
                node = word(pointer(node), 12);
            else {
                candidate = node;
                node = word(pointer(node), 8);
            }
        } while (node != 0);
        if (candidate != 0 && key >= static_cast<std::int32_t>(word(pointer(candidate), 16))) {
            auto* destination = output;
            word(destination) = candidate;
            return destination;
        }
    }
    auto* destination = output;
    word(destination) = address(this) + 4u;
    return destination;
}
// Keep the captured source distinct from its writable public argument home.
#pragma optimize("", off)
void* __thiscall RtsPersistentNamePair::copy_10002bc0(const void* source) {
    const auto* original = source;
    rts_strncpy(reinterpret_cast<char*>(this), static_cast<const char*>(original), 32);
    const auto identifier = word(original, 32);
    word(this, 32) = identifier;
    return this;
}
#pragma optimize("", on)
bool __thiscall RtsPersistentNamePair::less_10002c90(const void* other) {
    return this == other || rts_strncmp(reinterpret_cast<const char*>(this), static_cast<const char*>(other), 32) < 0;
}
void* __cdecl instantiate_persistent_10001b00(const char* name) {
    auto node = word(rts_loading_info_head_10001ac0());
    if (node == 0) return nullptr;
    do {
        auto* requested = reinterpret_cast<const volatile std::uint8_t*>(name);
        auto* registered = reinterpret_cast<const volatile std::uint8_t*>(word(pointer(node), 4));
        bool equal;
        for (;;) {
            const auto first = *requested;
            const auto first_registered = *registered;
            if (first != first_registered) { equal = false; break; }
            if (first == 0) { equal = true; break; }
            const auto second = requested[1];
            const auto second_registered = registered[1];
            if (second != second_registered) { equal = false; break; }
            requested += 2;
            registered += 2;
            if (second == 0) { equal = true; break; }
        }
        if (equal) {
            using Factory = void* (__cdecl*)();
            return reinterpret_cast<Factory>(word(pointer(node), 8))();
        }
        node = word(pointer(node));
    } while (node != 0);
    return nullptr;
}
void* __cdecl persistent_name_pool_10002bf0() {
    const auto previous = *reinterpret_cast<volatile std::uint8_t*>(persistent_name_pool_guard_10058ff6);
    if ((previous & 1u) == 0) {
        *reinterpret_cast<volatile std::uint8_t*>(persistent_name_pool_guard_10058ff6) = previous | 1u;
        rts_register_exit_100167b9(persistent_name_pool_exit_10002c60);
    }
    return persistent_name_pool_10058fc0;
}
void* __cdecl persistent_id_pool_10002c20() {
    const auto previous = *reinterpret_cast<volatile std::uint8_t*>(persistent_id_pool_guard_10058ff5);
    if ((previous & 1u) == 0) {
        *reinterpret_cast<volatile std::uint8_t*>(persistent_id_pool_guard_10058ff5) = previous | 1u;
        rts_register_exit_100167b9(persistent_id_pool_exit_10002c50);
    }
    return persistent_id_pool_10058fa0;
}
// Both native registered callbacks are complete single RET bodies.
void __cdecl persistent_id_pool_exit_10002c50() {}
void __cdecl persistent_name_pool_exit_10002c60() {}
}
