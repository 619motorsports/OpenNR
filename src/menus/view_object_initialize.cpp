#include "menus/view_object_initialize.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void* __fastcall initialize_view_object_006134b0(void*, void*, void*) {
    __asm {
        sub esp,0x14
        xor eax,eax
        push ebx
        push ebp
        push esi
        mov esi,dword ptr [esp + 0x24]
        push edi
        mov edi,ecx
        mov ecx,dword ptr [esi + 0x29]
        mov byte ptr [edi + 0x8],0x0
        mov dword ptr [edi + 0xe],eax
        mov dword ptr [edi + 0x12],eax
        cmp ecx,eax
        mov dword ptr [edi + 0x1b],esi
        mov dword ptr [edi], offset view_object_table_006fa028
        jz construct_006134de
        cmp dword ptr [esi + 0x2d],eax
        jnz construct_0061351a
    construct_006134de:
        call get_view_registry_00610890
        mov ecx,dword ptr [eax + 0x4]
        mov edx,dword ptr [eax]
        mov dword ptr [esp + 0x18],ecx
        mov ecx,dword ptr [eax + 0x8]
        mov eax,dword ptr [eax + 0xc]
        sub ecx,edx
        inc ecx
        mov dword ptr [esp + 0x20],eax
        mov dword ptr [esi + 0x29],ecx
        call get_view_registry_00610890
        mov ecx,dword ptr [eax]
        mov edx,dword ptr [eax + 0x8]
        mov dword ptr [esp + 0x14],ecx
        mov ecx,dword ptr [eax + 0x4]
        mov eax,dword ptr [eax + 0xc]
        mov dword ptr [esp + 0x1c],edx
        sub eax,ecx
        inc eax
        mov dword ptr [esi + 0x2d],eax
    construct_0061351a:
        call get_view_registry_00610890
        mov eax,dword ptr [esi + 0x2d]
        mov ecx,dword ptr [esi + 0x29]
        mov ebp,dword ptr [esi + 0x25]
        mov ebx,dword ptr [esi + 0x21]
        push eax
        push ecx
        push ebp
        push ebx
        call create_child_registry_006108d0
        mov dword ptr [esp + 0x38],eax
        mov dword ptr [edi + 0x17],eax
        lea eax,[esp + 0x20]
        push 0x4f
        push eax
        call mem_allocate_005cfce4
        add esp,0x18
        test eax,eax
        jz construct_00613570
        mov ecx,dword ptr [esp + 0x10]
        test ecx,ecx
        jz construct_00613570
        mov edx,dword ptr [esi + 0x7c]
        mov eax,dword ptr [esp + 0x28]
        push edx
        push eax
        mov eax,dword ptr [esi + 0x2d]
        push eax
        mov eax,dword ptr [esi + 0x29]
        push eax
        push ebp
        push ebx
        call initialize_view_resource_00613840
        jmp construct_00613572
    construct_00613570:
        xor eax,eax
    construct_00613572:
        mov dl,byte ptr [esi + 0x7b]
        mov dword ptr [edi + 0x4],eax
        test dl,dl
        mov edx,dword ptr [esi + 0x7c]
        mov dword ptr [edi + 0xe],ebx
        setnz cl
        mov dword ptr [edi + 0xa],edx
        mov edx,dword ptr [eax]
        mov byte ptr [edi + 0x16],cl
        mov ecx,eax
        mov dword ptr [edi + 0x12],ebp
        call dword ptr [edx + 0x28]
        test al,al
        jz construct_006135b4
        mov eax,dword ptr [esp + 0x28]
        mov cl,byte ptr [eax + 0x241d]
        test cl,cl
        jz construct_006135b4
        mov ecx,edi
        call view_object_noop_006136f0
        mov byte ptr [edi + 0x8],0x1
        mov byte ptr [edi + 0x9],0x0
    construct_006135b4:
        mov eax,edi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,0x14
        ret 0x4
    }
}

}
