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
// RTS 10001B00: 94 bytes. Preserve original public words and nested call packets.
__declspec(naked) void* __cdecl instantiate_persistent_10001b00(const char*) {
    __asm {
        push ebx
        push ebp
        push esi
        push edi
        call rts_loading_info_head_10001ac0
        mov edi, dword ptr [eax]
        test edi, edi
        je not_found
        mov ebp, dword ptr [esp + 14h]
    next_registration:
        mov esi, dword ptr [edi + 4h]
        mov ecx, ebp
    compare_pair:
        mov al, byte ptr [ecx]
        mov bl, byte ptr [esi]
        mov dl, al
        cmp al, bl
        jne unequal
        test dl, dl
        je branch_03c
        mov al, byte ptr [ecx + 1h]
        mov bl, byte ptr [esi + 1h]
        mov dl, al
        cmp al, bl
        jne unequal
        add ecx, 2h
        add esi, 2h
        test dl, dl
        jne compare_pair
    branch_03c:
        xor ecx, ecx
        jmp branch_045
    unequal:
        sbb ecx, ecx
        sbb ecx, -1h
    branch_045:
        test ecx, ecx
        je invoke_factory
        mov edi, dword ptr [edi]
        test edi, edi
        jne next_registration
    not_found:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        ret
    invoke_factory:
        call dword ptr [edi + 8h]
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    }
}
// RTS 10002BF0: 41 bytes. Preserve original public homes and pending call words.
__declspec(naked) void* __cdecl persistent_name_pool_10002bf0() {
    __asm {
        mov cl, byte ptr [persistent_name_pool_guard_10058ff6]
        mov al, 1h
        // test al, cl; retain the native register encoding.
        _emit 084h
        _emit 0c8h
        jne branch_2c13
        mov dl, cl
        push offset persistent_name_pool_exit_10002c60
        or dl, al
        mov byte ptr [persistent_name_pool_guard_10058ff6], dl
        call rts_register_exit_100167b9
        add esp, 4h
    branch_2c13:
        mov eax, offset persistent_name_pool_10058fc0
        ret
    }
}
// RTS 10002C20: 41 bytes. Preserve original public homes and pending call words.
__declspec(naked) void* __cdecl persistent_id_pool_10002c20() {
    __asm {
        mov cl, byte ptr [persistent_id_pool_guard_10058ff5]
        mov al, 1h
        // test al, cl; retain the native register encoding.
        _emit 084h
        _emit 0c8h
        jne branch_2c43
        mov dl, cl
        push offset persistent_id_pool_exit_10002c50
        or dl, al
        mov byte ptr [persistent_id_pool_guard_10058ff5], dl
        call rts_register_exit_100167b9
        add esp, 4h
    branch_2c43:
        mov eax, offset persistent_id_pool_10058fa0
        ret
    }
}
// Both native registered callbacks are complete single RET bodies.
void __cdecl persistent_id_pool_exit_10002c50() {}
void __cdecl persistent_name_pool_exit_10002c60() {}
}
