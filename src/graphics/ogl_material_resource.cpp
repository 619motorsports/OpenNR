#include "ogl_material_resource.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// rend_ogl.dll 100296E0..10029757. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall begin_ogl_material_list_100296e0(void*, void*) {
    __asm {
        push ecx
        push ebx
        push esi
        push 01h
        mov ebx, ecx
        call glGenLists
        mov esi, eax
        test esi, esi
        je loc_10029752
        lea eax, [esp + 08h]
        push 018h
        push eax
        call ogl_mem_allocate_10057d0e
        add esp, 08h
        test eax, eax
        je loc_10029752
        mov eax, dword ptr [esp + 08h]
        test eax, eax
        je loc_10029752
        mov ecx, dword ptr [ebx + 05ch]
        push 01300h
        mov dword ptr [eax + 04h], 01h
        mov dword ptr [eax + 08h], 00h
        mov edx, dword ptr [ecx + 01ch]
        mov dword ptr [eax + 0ch], 00h
        mov dword ptr [eax + 010h], 00h
        mov dword ptr [eax + 014h], esi
        mov dword ptr [eax], offset ogl_material_reference_table_100667c0
        push esi
        mov dword ptr [ecx + 4*edx + 08h], eax
        call glNewList
        pop esi
        mov eax, 01h
        pop ebx
        pop ecx
        _emit 0C3h
    loc_10029752:
        pop esi
        xor eax, eax
        pop ebx
        pop ecx
        _emit 0C3h
    }
}
// rend_ogl.dll 10029760..1002983A. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall begin_ogl_effect_material_list_10029760(void*, void*) {
    __asm {
        push ecx
        push ebp
        push esi
        push edi
        push 01h
        mov ebp, ecx
        call glGenLists
        mov esi, eax
        xor edi, edi
        cmp esi, edi
        je loc_10029834
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_100297cf
        cmp eax, 05h
        je loc_100297cf
        cmp eax, 06h
        jne loc_10029834
        lea eax, [esp + 0ch]
        push 01ch
        push eax
        call ogl_mem_allocate_10057d0e
        add esp, 08h
        test eax, eax
        je loc_1002980c
        mov eax, dword ptr [esp + 0ch]
        cmp eax, edi
        je loc_1002980c
        mov dword ptr [eax + 04h], 01h
        mov dword ptr [eax + 08h], edi
        mov dword ptr [eax + 0ch], edi
        mov dword ptr [eax + 010h], edi
        mov dword ptr [eax + 014h], esi
        mov dword ptr [eax + 018h], 03f800000h
        mov dword ptr [eax], offset ogl_material_combiner_reference_table_100667e8
        jmp loc_1002980e
    loc_100297cf:
        lea ecx, [esp + 0ch]
        push 01ch
        push ecx
        call ogl_mem_allocate_10057d0e
        add esp, 08h
        test eax, eax
        je loc_1002980c
        mov eax, dword ptr [esp + 0ch]
        cmp eax, edi
        je loc_1002980c
        mov dword ptr [eax + 04h], 01h
        mov dword ptr [eax + 08h], edi
        mov dword ptr [eax + 0ch], edi
        mov dword ptr [eax + 010h], edi
        mov dword ptr [eax + 014h], esi
        mov dword ptr [eax + 018h], 03f800000h
        mov dword ptr [eax], offset ogl_material_nv_reference_table_100667d4
        jmp loc_1002980e
    loc_1002980c:
        xor eax, eax
    loc_1002980e:
        mov ecx, eax
        cmp ecx, edi
        je loc_10029834
        mov eax, dword ptr [ebp + 05ch]
        push 01300h
        push esi
        mov edx, dword ptr [eax + 01ch]
        mov dword ptr [eax + 4*edx + 08h], ecx
        call glNewList
        pop edi
        pop esi
        mov eax, 01h
        pop ebp
        pop ecx
        _emit 0C3h
    loc_10029834:
        pop edi
        pop esi
        xor eax, eax
        pop ebp
        pop ecx
        _emit 0C3h
    }
}
// rend_ogl.dll 1002AC30..1002AC32. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall end_ogl_effect_material_1002ac30(void*, void*, std::uint32_t) {
    __asm {
        ret 04h
    }
}
// rend_ogl.dll 1002AC40..1002AC42. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall end_ogl_material_1002ac40(void*, void*, std::uint32_t) {
    __asm {
        ret 04h
    }
}
// rend_ogl.dll 1002DE60..1002DE98. Keep native published packets and raw returns.
__declspec(naked) void* __fastcall delete_ogl_material_reference_1002de60(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        push 01h
        mov eax, dword ptr [esi + 014h]
        mov dword ptr [esi], offset ogl_material_reference_table_100667c0
        push eax
        call glDeleteLists
        mov ecx, esi
        mov dword ptr [esi + 014h], 00h
        call destroy_ogl_named_base_10005f60
        test byte ptr [esp + 08h], 01h
        je loc_1002de93
        push esi
        call ogl_mem_free_10057d08
        add esp, 04h
    loc_1002de93:
        mov eax, esi
        pop esi
        ret 04h
    }
}
}
