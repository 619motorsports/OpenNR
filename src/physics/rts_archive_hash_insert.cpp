#include "rts_archive_hash_insert.h"
#include "rts_profile.h"

namespace nr::physics {
// RTS 10002390: 84 bytes. Preserve original public words and nested call packets.
__declspec(naked) std::uint32_t __thiscall RtsArchiveHashView::add_by_pointer_10002390(void*, std::int32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 8h]
        push esi
        mov esi, ebx
        push edi
        lea eax, [esp + 10h]
        sar esi, 4h
        push 0ch
        push eax
        mov edi, ecx
        and esi, 0fffh
        call rts_memory_allocate_1000c530
        add esp, 8h
        test eax, eax
        je branch_04c
        mov eax, dword ptr [esp + 10h]
        test eax, eax
        je branch_04c
        mov edx, dword ptr [edi + 4*esi]
        mov ecx, dword ptr [esp + 14h]
        mov dword ptr [edi + 4*esi], eax
        pop edi
        mov dword ptr [eax], ebx
        mov dword ptr [eax + 4h], ecx
        mov dword ptr [eax + 8h], edx
        pop esi
        mov eax, 1h
        pop ebx
        ret 8h
    branch_04c:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        ret 8h
    }
}

// RTS 100023F0: 81 bytes. Preserve original public words and nested call packets.
__declspec(naked) std::uint32_t __thiscall RtsArchiveHashView::add_by_identifier_100023f0(void*, std::int32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0ch]
        push esi
        push edi
        lea eax, [esp + 14h]
        mov esi, ebx
        push 0ch
        push eax
        mov edi, ecx
        and esi, 0fffh
        call rts_memory_allocate_1000c530
        add esp, 8h
        test eax, eax
        je branch_049
        mov eax, dword ptr [esp + 14h]
        test eax, eax
        je branch_049
        mov edx, dword ptr [edi + 4*esi]
        mov ecx, dword ptr [esp + 10h]
        mov dword ptr [edi + 4*esi], eax
        pop edi
        mov dword ptr [eax], ecx
        mov dword ptr [eax + 4h], ebx
        mov dword ptr [eax + 8h], edx
        pop esi
        mov eax, 1h
        pop ebx
        ret 8h
    branch_049:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        ret 8h
    }
}
}
