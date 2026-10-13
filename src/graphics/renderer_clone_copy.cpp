#include "renderer_clone.h"
#include "runtime/rts.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x006f89b0 contains one visitor method.
static void* renderer_clone_visitor_table_006f89b0[1] = {
    reinterpret_cast<void*>(collect_renderer_clone_coordinates_005e38c0)
};
std::uint8_t renderer_clone_reverse_00f6e3e4 = 0;
std::uint32_t renderer_clone_count_00f6e3e8 = 0;

// NR2003.exe 0x005e38c0. See docs/graphics.md.
__declspec(naked) void __fastcall collect_renderer_clone_coordinates_005e38c0(void*, void*, const void*) {
    __asm {
        sub esp,03ch
        lea eax,[esp + 0ch]
        xor edx,edx
        push ebx
        push esi
        mov esi,ecx
        push edi
        mov ecx,03h
    loc_005e38d3:
        mov dword ptr [eax + -08h],edx
        mov dword ptr [eax + -04h],edx
        mov dword ptr [eax],edx
        add eax,010h
        dec ecx
        jnz loc_005e38d3
        mov al,[renderer_clone_reverse_00f6e3e4]
        mov ecx,dword ptr [esi + 08h]
        mov edi,dword ptr [esp + 04ch]
        lea ebx,[esp + 010h]
        cmp al,dl
        push ebx
        jnz loc_005e391c
        mov eax,dword ptr [edi]
        mov dword ptr [esp + 010h],eax
        mov edx,dword ptr [ecx]
        push eax
        call dword ptr [edx + 01ch]
        mov eax,dword ptr [edi + 04h]
        mov ecx,dword ptr [esi + 08h]
        lea ebx,[esp + 020h]
        mov dword ptr [esp + 01ch],eax
        mov edx,dword ptr [ecx]
        push ebx
        push eax
        call dword ptr [edx + 01ch]
        mov edi,dword ptr [edi + 08h]
        jmp loc_005e3940
    loc_005e391c:
        mov eax,dword ptr [edi + 08h]
        mov dword ptr [esp + 010h],eax
        mov edx,dword ptr [ecx]
        push eax
        call dword ptr [edx + 01ch]
        mov eax,dword ptr [edi + 04h]
        mov ecx,dword ptr [esi + 08h]
        lea ebx,[esp + 020h]
        mov dword ptr [esp + 01ch],eax
        mov edx,dword ptr [ecx]
        push ebx
        push eax
        call dword ptr [edx + 01ch]
        mov edi,dword ptr [edi]
    loc_005e3940:
        mov ecx,dword ptr [esi + 08h]
        lea edx,[esp + 030h]
        mov dword ptr [esp + 02ch],edi
        push edx
        mov eax,dword ptr [ecx]
        push edi
        call dword ptr [eax + 01ch]
        mov ecx,dword ptr [esi + 04h]
        lea edx,[esp + 0ch]
        push edx
        mov eax,dword ptr [ecx]
        call dword ptr [eax + 014h]
        pop edi
        pop esi
        test al,al
        pop ebx
        jz loc_005e3994
        mov eax,[renderer_clone_count_00f6e3e8]
        mov ecx,dword ptr [esp + 030h]
        mov edx,dword ptr [esp + 034h]
        mov dword ptr [eax*04h + renderer_clone_scratch_00f5e908],ecx
        mov ecx,dword ptr [esp + 038h]
        inc eax
        mov dword ptr [eax*04h + renderer_clone_scratch_00f5e908],edx
        inc eax
        mov dword ptr [eax*04h + renderer_clone_scratch_00f5e908],ecx
        inc eax
        mov [renderer_clone_count_00f6e3e8],eax
    loc_005e3994:
        add esp,03ch
        ret 04h
    }
}

// NR2003.exe 0x005e39a0. See docs/graphics.md.
__declspec(naked) void __fastcall copy_renderer_clone_005e39a0(void*, void*, void*, std::uint32_t) {
    __asm {
        sub esp,0ch
        mov eax,dword ptr [esp + 010h]
        push ebx
        push ebp
        push esi
        mov esi,dword ptr [eax + 010h]
        mov edx,dword ptr [eax + 0ch]
        mov ebp,ecx
        mov ecx,dword ptr [esp + 020h]
        xor ebx,ebx
        mov dword ptr [esp + 010h],ecx
        test esi,esi
        mov dword ptr [esp + 014h],edx
        mov dword ptr [esp + 0ch],offset renderer_clone_visitor_table_006f89b0
        jz loc_005e3a17
        push edi
    loc_005e39cd:
        call create_renderer_clone_node_005d85a0
        lea ecx,[esp + 010h]
        mov edi,eax
        mov dword ptr [renderer_clone_count_00f6e3e8],00h
        mov eax,dword ptr [esi]
        push ecx
        mov ecx,esi
        call dword ptr [eax + 018h]
        test ebx,ebx
        jnz loc_005e39f3
        mov dword ptr [ebp + 010h],edi
        jmp loc_005e39f6
    loc_005e39f3:
        mov dword ptr [ebx + 0ch],edi
    loc_005e39f6:
        mov edx,dword ptr [renderer_clone_count_00f6e3e8]
        mov ecx,edi
        push edx
        push offset renderer_clone_scratch_00f5e908
        mov ebx,edi
        call set_renderer_clone_coordinates_005de6b0
        mov esi,dword ptr [esi + 0ch]
        test esi,esi
        jnz loc_005e39cd
        mov eax,dword ptr [esp + 020h]
        pop edi
    loc_005e3a17:
        mov ecx,dword ptr [eax + 0ch]
        mov edx,dword ptr [esp + 020h]
        push edx
        mov eax,dword ptr [ecx]
        call dword ptr [eax + 018h]
        mov dword ptr [ebp + 0ch],eax
        pop esi
        pop ebp
        pop ebx
        add esp,0ch
        ret 08h
    }
}

}
