#include "session_collision_helpers.h"

namespace nr2003::physics {
// Main 00575810, 61 bytes. Keep the child packet and late seventh-word read.
__declspec(naked) void* __fastcall initialize_collision_variant_a_00575810(void*,void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord) {
    __asm {
        mov eax,[esp+18h]
        mov edx,[esp+10h]
        push esi
        mov esi,ecx
        mov ecx,[esp+18h]
        push eax
        mov eax,[esp+14h]
        push ecx
        mov ecx,[esp+14h]
        push 0
        push edx
        mov edx,[esp+18h]
        push eax
        push ecx
        push edx
        mov ecx,esi
        call initialize_collision_normal_00575780
        mov eax,[esp+20h]
        mov dword ptr [esi],OFFSET collision_variant_a_table_006f60b4
        mov [esi+41h],eax
        mov eax,esi
        pop esi
        ret 1ch
    }
}

// Main 00575850, 61 bytes.
__declspec(naked) void* __fastcall initialize_collision_variant_b_00575850(void*,void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord) {
    __asm {
        mov eax,[esp+18h]
        mov edx,[esp+10h]
        push esi
        mov esi,ecx
        mov ecx,[esp+18h]
        push eax
        mov eax,[esp+14h]
        push ecx
        mov ecx,[esp+14h]
        push 0
        push edx
        mov edx,[esp+18h]
        push eax
        push ecx
        push edx
        mov ecx,esi
        call initialize_collision_normal_00575780
        mov eax,[esp+20h]
        mov dword ptr [esi],OFFSET collision_variant_b_table_006f60cc
        mov [esi+41h],eax
        mov eax,esi
        pop esi
        ret 1ch
    }
}
}
