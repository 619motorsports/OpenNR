#include "track_model_spanning.h"
#include "rts_persistent_fields.h"
#include "core/crt_diagnostic_output.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using U = std::uint32_t;
// The allocator publishes the factory output word.
__declspec(naked) void* __cdecl create_spanning_005d8440() {
    __asm {
        push ecx
        lea eax, [esp]
        push 9ch
        push eax
        call _memAlloc
        add esp, 8h
        test eax, eax
        je branch_5d846d
        mov ecx, dword ptr [esp]
        test ecx, ecx
        je branch_5d846d
        call construct_spanning_005dd690
        test eax, eax
        je branch_5d846b
        inc dword ptr [eax + 4h]
    branch_5d846b:
        pop ecx
        ret
    branch_5d846d:
        xor eax, eax
        pop ecx
        ret
    }
}

// Keep six pending allocator homes, the reused context output, and the visitor.
__declspec(naked) void* __fastcall build_spanning_005ddaa0(void*, void*, void*) {
    __asm {
        sub esp, 0ch
        push ebx
        push esi
        mov ebx, ecx
        call create_spanning_005d8440
        mov esi, eax
        test esi, esi
        je branch_5ddbc3
        push ebp
        mov ebp, dword ptr [esp + 1ch]
        push edi
        mov ecx, ebp
        mov eax, dword ptr [ebp]
        call dword ptr [eax + 8h]
        mov dword ptr [esi + 70h], eax
        mov ecx, dword ptr [ebx + 74h]
        mov dword ptr [esi + 74h], ecx
        mov eax, dword ptr [ebx + 78h]
        test eax, eax
        je branch_5ddb24
        mov eax, dword ptr [ebx + 74h]
        lea edx, [esp + 20h]
        shl eax, 2h
        push eax
        push edx
        call _memAlloc
        mov edx, dword ptr [esp + 28h]
        add esp, 8h
        neg eax
        sbb eax, eax
        and eax, edx
        test eax, eax
        mov dword ptr [esi + 78h], eax
        je branch_5ddb24
        mov eax, dword ptr [ebx + 74h]
        xor edi, edi
        test eax, eax
        jbe branch_5ddb24
    branch_5ddb02:
        mov eax, dword ptr [ebx + 78h]
        mov ecx, dword ptr [eax + 4*edi]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 18h]
        mov ecx, dword ptr [esi + 78h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 78h]
        cmp dword ptr [edx + 4*edi], 0h
        je branch_5ddb24
        mov eax, dword ptr [ebx + 74h]
        inc edi
        cmp edi, eax
        jb branch_5ddb02
    branch_5ddb24:
        mov eax, dword ptr [ebx + 74h]
        xor edi, edi
        test eax, eax
        jbe branch_5ddba4
    branch_5ddb2d:
        mov eax, dword ptr [esi + 70h]
        push eax
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 80h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 84h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 88h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 90h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 94h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 98h]
        add esp, 18h
        mov dword ptr [ecx + 4*edi], eax
        mov eax, dword ptr [ebx + 74h]
        inc edi
        cmp edi, eax
        jb branch_5ddb2d
    branch_5ddba4:
        mov edx, dword ptr [ebp]
        lea eax, [esp + 10h]
        push eax
        mov ecx, ebp
        mov dword ptr [esp + 18h], esi
        mov dword ptr [esp + 1ch], ebx
        mov dword ptr [esp + 14h], offset spanning_visitor_table_006f8820
        call dword ptr [edx + 0ch]
        pop edi
        pop ebp
    branch_5ddbc3:
        mov eax, esi
        pop esi
        pop ebx
        add esp, 0ch
        ret 4h
    }
}

// Both diagnostic packets remain pending; each native count occupies one word.
__declspec(naked) void __fastcall describe_spanning_005de0e0(void*, void*, void*) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0ch]
        mov esi, ecx
        push esi
        push edi
        lea ecx, [esp + 14h]
        call nr2003::menus::begin_renderer_description_005d8b90
        mov eax, dword ptr [esi + 70h]
        add edi, 4h
        push eax
        push edi
        push offset spanning_vertex_format_00754b08
        call nr2003::menus::renderer_diagnostic_006c75a5
        mov ecx, dword ptr [esi + 74h]
        push ecx
        push edi
        push offset spanning_frame_format_00754b20
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 18h
        lea ecx, [esp + 0ch]
        call nr2003::menus::end_renderer_description_005d8be0
        pop edi
        pop esi
        ret 4h
    }
}

// Keep callback argument homes and full raw callback results.
__declspec(naked) void* __fastcall query_spanning_005de130(void*, void*, void*) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 8h]
        push esi
        mov esi, ecx
        mov eax, dword ptr [ebx]
        push edi
        push esi
        mov ecx, ebx
        call dword ptr [eax + 8h]
        test eax, eax
        jne branch_5de16a
        mov ecx, dword ptr [esi + 74h]
        xor edi, edi
        test ecx, ecx
        jbe branch_5de16a
    branch_5de14e:
        mov ecx, dword ptr [esi + 78h]
        mov ecx, dword ptr [ecx + 4*edi]
        test ecx, ecx
        je branch_5de162
        mov edx, dword ptr [ecx]
        push ebx
        call dword ptr [edx + 10h]
        test eax, eax
        jne branch_5de16a
    branch_5de162:
        mov ecx, dword ptr [esi + 74h]
        inc edi
        cmp edi, ecx
        jb branch_5de14e
    branch_5de16a:
        pop edi
        pop esi
        pop ebx
        ret 4h
    }
}

// Lookup, copy, release, and publication use their original packets.
__declspec(naked) void* __fastcall clone_spanning_005de170(void*, void*, void*) {
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 0ch]
        mov ebx, ecx
        push ebx
        mov ecx, esi
        mov eax, dword ptr [esi]
        call dword ptr [eax + 0ch]
        test eax, eax
        jne branch_5de1bb
        push edi
        call create_spanning_005d8440
        mov edi, eax
        test edi, edi
        je branch_5de1b8
        push esi
        push edi
        mov ecx, ebx
        call copy_spanning_005ddbe0
        test al, al
        push edi
        jne branch_5de1b0
        call PersistentObject::release
        add esp, 4h
        xor edi, edi
        mov eax, edi
        pop edi
        pop esi
        pop ebx
        ret 4h
    branch_5de1b0:
        mov edx, dword ptr [esi]
        push ebx
        mov ecx, esi
        call dword ptr [edx + 8h]
    branch_5de1b8:
        mov eax, edi
        pop edi
    branch_5de1bb:
        pop esi
        pop ebx
        ret 4h
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
