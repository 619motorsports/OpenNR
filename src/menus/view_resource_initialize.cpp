#include "menus/view_object_initialize.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void* __fastcall initialize_view_resource_00613840(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, void*, void*) {
    __asm {
        mov eax,dword ptr [esp + 0x10]
        mov edx,dword ptr [esp + 0x8]
        push esi
        mov esi,ecx
        mov ecx,dword ptr [esp + 0x10]
        push 0x0
        push 0x0
        push eax
        mov eax,dword ptr [esp + 0x14]
        push ecx
        push edx
        push eax
        mov ecx,esi
        call initialize_view_resource_base_00614fd0
        mov ecx,dword ptr [esp + 0x18]
        mov edx,dword ptr [esp + 0x1c]
        mov dword ptr [esi + 0x47],ecx
        mov dword ptr [esi + 0x4b],edx
        mov dword ptr [esi], offset view_resource_table_006fa058
        mov eax,esi
        pop esi
        ret 0x18
    }
}

__declspec(naked) void* __fastcall initialize_view_resource_base_00614fd0(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        push ebx
        push ebp
        push esi
        push edi
        mov esi,ecx
        xor edx,edx
        xor eax,eax
        xor ecx,ecx
        xor edi,edi
        mov dword ptr [esi + 0x8],edx
        mov dword ptr [esi + 0xc],edi
        mov dword ptr [esi + 0x10],eax
        mov dword ptr [esi + 0x14],ecx
        mov dword ptr [esi + 0x1d],edi
        mov edi,dword ptr [esp + 0x1c]
        mov dword ptr [esi + 0x19],edx
        mov dword ptr [esi + 0x21],eax
        mov dword ptr [esi + 0x25],ecx
        cmp edi,edx
        mov dword ptr [esi], offset view_resource_base_table_006fa4c0
        mov byte ptr [esi + 0x3e],0x1
        mov dword ptr [esi + 0x2e],edx
        mov dword ptr [esi + 0x32],0x3f800000
        jg construct_00615017
        mov edi,0x1
    construct_00615017:
        mov ebx,dword ptr [esp + 0x20]
        cmp ebx,edx
        jg construct_00615024
        mov ebx,0x1
    construct_00615024:
        mov ecx,dword ptr [esp + 0x18]
        mov eax,dword ptr [esp + 0x14]
        mov ebp,dword ptr [esp + 0x24]
        sub ecx,dword ptr [esp + 0x28]
        sub eax,ebp
        mov dword ptr [esi + 0x8],eax
        mov dword ptr [esi + 0xc],ecx
        lea edi,[eax + edi - 0x1]
        mov eax,dword ptr [esp + 0x28]
        lea ebx,[ecx + ebx - 0x1]
        mov dword ptr [esi + 0x10],edi
        mov dword ptr [esi + 0x14],ebx
        mov ecx,esi
        mov byte ptr [esi + 0x18],0x1
        mov dword ptr [esi + 0x36],ebp
        mov dword ptr [esi + 0x3a],eax
        mov dword ptr [esi + 0x3f],edx
        mov dword ptr [esi + 0x43],edx
        mov dword ptr [esi + 0x4],edx
        mov dword ptr [esi + 0x2a],edx
        mov byte ptr [esi + 0x29],dl
        call invalidate_view_resource_006150b0
        mov eax,esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 0x18
    }
}

}
