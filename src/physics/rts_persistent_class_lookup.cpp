#include "rts_persistent_transfer.h"
#include "rts_persistent_fields.h"
#include "rts_profile_native_error.h"
#include "rts_loading_head.h"
#include <intrin.h>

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
// RTS 10002BC0: 33 bytes. Preserve original public words and nested call packets.
__declspec(naked) void* __thiscall RtsPersistentNamePair::copy_10002bc0(const void*) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0ch]
        mov esi, ecx
        push 20h
        push edi
        push esi
        call rts_strncpy
        mov eax, dword ptr [edi + 20h]
        add esp, 0ch
        mov dword ptr [esi + 20h], eax
        mov eax, esi
        pop edi
        pop esi
        ret 4h
    }
}
#pragma optimize("", on)
bool __thiscall RtsPersistentNamePair::less_10002c90(const void* other) {
    return this == other || rts_strncmp(reinterpret_cast<const char*>(this), static_cast<const char*>(other), 32) < 0;
}
// RTS 10001B00: capture the public name only after the loading-head call.
void* __cdecl instantiate_persistent_10001b00(const char*) {
    const auto* homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto registration = word(rts_loading_info_head_10001ac0());
    if (registration == 0)
        return nullptr;
    const auto name = homes[0];
    do {
        auto key = word(pointer(registration), 4);
        auto query = name;
        for (;;) {
            const auto first = *static_cast<volatile const unsigned char*>(pointer(query));
            const auto first_key = *static_cast<volatile const unsigned char*>(pointer(key));
            if (first != first_key)
                break;
            if (first == 0)
                return reinterpret_cast<void* (__cdecl*)()>(word(pointer(registration), 8))();
            const auto second = *static_cast<volatile const unsigned char*>(pointer(query + 1u));
            const auto second_key = *static_cast<volatile const unsigned char*>(pointer(key + 1u));
            if (second != second_key)
                break;
            query += 2u;
            key += 2u;
            if (second == 0)
                return reinterpret_cast<void* (__cdecl*)()>(word(pointer(registration), 8))();
        }
        registration = word(pointer(registration));
    } while (registration != 0);
    return nullptr;
}
// RTS 10002BF0: publish the captured guard before registering the exit.
void* __cdecl persistent_name_pool_10002bf0() {
    auto& state = *reinterpret_cast<volatile std::uint8_t*>(persistent_name_pool_guard_10058ff6);
    const auto guard = state;
    if ((guard & 1u) == 0) {
        state = static_cast<std::uint8_t>(guard | 1u);
        rts_register_exit_100167b9(persistent_name_pool_exit_10002c60);
    }
    return persistent_name_pool_10058fc0;
}
// RTS 10002C20: retain all other guard bits and return the borrowed anchor.
void* __cdecl persistent_id_pool_10002c20() {
    auto& state = *reinterpret_cast<volatile std::uint8_t*>(persistent_id_pool_guard_10058ff5);
    const auto guard = state;
    if ((guard & 1u) == 0) {
        state = static_cast<std::uint8_t>(guard | 1u);
        rts_register_exit_100167b9(persistent_id_pool_exit_10002c50);
    }
    return persistent_id_pool_10058fa0;
}
// Both native registered callbacks are complete single RET bodies.
void __cdecl persistent_id_pool_exit_10002c50() {}
void __cdecl persistent_name_pool_exit_10002c60() {}
}
