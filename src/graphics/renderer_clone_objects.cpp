#include "renderer_clone.h"
#include "runtime/rts.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005d8c00. See docs/graphics.md.
__declspec(naked) void __fastcall initialize_renderer_object_005d8c00(void*) {
    __asm {
        mov eax,ecx
        xor ecx,ecx
        mov dword ptr [eax + 04h],ecx
        mov dword ptr [eax + 08h],ecx
        mov dword ptr [eax],offset renderer_object_table_006f85f4
        ret
    }
}

// NR2003.exe 0x005de1c0. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_renderer_node_base_005de1c0(void*) {
    __asm {
        mov edx,ecx
        call initialize_renderer_object_005d8c00
        mov dword ptr [edx + 0ch],00h
        mov dword ptr [edx],offset renderer_node_base_table_006f8824
        mov eax,edx
        ret
    }
}

// NR2003.exe 0x005de600. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_renderer_node_005de600(void*) {
    __asm {
        push esi
        mov esi,ecx
        call initialize_renderer_node_base_005de1c0
        xor eax,eax
        mov dword ptr [esi],offset renderer_node_table_006f8878
        mov dword ptr [esi + 010h],eax
        mov dword ptr [esi + 014h],eax
        mov eax,esi
        pop esi
        ret
    }
}

// NR2003.exe 0x005de920. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_renderer_clone_005de920(void*) {
    __asm {
        mov edx,ecx
        call initialize_renderer_object_005d8c00
        xor eax,eax
        mov dword ptr [edx],offset renderer_clone_table_006f88b0
        mov dword ptr [edx + 0ch],eax
        mov dword ptr [edx + 010h],eax
        mov eax,edx
        ret
    }
}

// NR2003.exe 0x005d85a0. See docs/graphics.md.
__declspec(naked) void* __cdecl create_renderer_clone_node_005d85a0() {
    __asm {
        push ecx
        lea eax,[esp]
        push 018h
        push eax
        call _memAlloc
        add esp,08h
        test eax,eax
        jz loc_005d85ca
        mov ecx,dword ptr [esp]
        test ecx,ecx
        jz loc_005d85ca
        call initialize_renderer_node_005de600
        test eax,eax
        jz loc_005d85c8
        inc dword ptr [eax + 04h]
    loc_005d85c8:
        pop ecx
        ret
    loc_005d85ca:
        xor eax,eax
        pop ecx
        ret
    }
}

// NR2003.exe 0x005de6b0. See docs/graphics.md.
__declspec(naked) void __fastcall set_renderer_clone_coordinates_005de6b0(void*, void*, const void*, std::uint32_t) {
    __asm {
        push esi
        mov esi,ecx
        mov eax,dword ptr [esi + 014h]
        test eax,eax
        jz loc_005de6ca
        push eax
        call _memFree
        add esp,04h
        mov dword ptr [esi + 014h],00h
    loc_005de6ca:
        mov eax,dword ptr [esp + 0ch]
        test eax,eax
        mov dword ptr [esi + 010h],eax
        jz loc_005de70f
        shl eax,02h
        push edi
        push eax
        lea eax,[esp + 014h]
        push eax
        call _memAlloc
        mov ecx,dword ptr [esi + 010h]
        mov edi,dword ptr [esp + 018h]
        add esp,08h
        neg eax
        sbb eax,eax
        shl ecx,02h
        and eax,edi
        mov edx,ecx
        mov dword ptr [esi + 014h],eax
        mov esi,dword ptr [esp + 0ch]
        mov edi,eax
        shr ecx,02h
        rep movsd
        mov ecx,edx
        and ecx,03h
        rep movsb
        pop edi
    loc_005de70f:
        pop esi
        ret 08h
    }
}

}
