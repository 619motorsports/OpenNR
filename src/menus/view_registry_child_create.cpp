#include "menus/view_registry_geometry.h"
#include "runtime/rts.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

std::int32_t __cdecl mem_allocate_005cfce4(void**, std::uint32_t);
void __cdecl mem_free_005cfccc(void*);

__declspec(naked) ViewRegistry* __cdecl create_child_registry_006108d0(std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        push ecx
        mov eax, dword ptr [view_registry_array_00f728d0]
        test eax, eax
        jne viewgeom_6108de
        xor eax, eax
        pop ecx
        ret
    viewgeom_6108de:
        push ebx
        push ebp
        push esi
        push edi
        lea eax, [esp + 0x10]
        push 0x2428
        push eax
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        je viewgeom_6109ac
        mov ecx, dword ptr [esp + 0x10]
        test ecx, ecx
        je viewgeom_6109ac
        mov edx, dword ptr [esp + 0x24]
        mov eax, dword ptr [esp + 0x20]
        push edx
        mov edx, dword ptr [esp + 0x20]
        push eax
        mov eax, dword ptr [esp + 0x20]
        push edx
        push eax
        call initialize_child_registry_00610c30
        mov ebp, eax
        test ebp, ebp
        je viewgeom_6109a4
        mov esi, dword ptr [view_registry_array_00f728d0]
        mov ebx, dword ptr [esi]
        mov eax, dword ptr [esi + 0x4]
        cmp ebx, eax
        jl viewgeom_610995
        mov ecx, dword ptr [esi + 0x8]
        mov dword ptr [esp + 0x24], 0x0
        lea edi, [ecx + eax]
        lea eax, [esp + 0x24]
        lea edx, [4*edi]
        push edx
        push eax
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        je viewgeom_6109a4
        xor eax, eax
        mov dword ptr [esi + 0x4], edi
        test ebx, ebx
        jle viewgeom_61097e
    viewgeom_610966:
        mov ecx, dword ptr [esp + 0x24]
        lea ecx, [ecx + 4*eax]
        test ecx, ecx
        je viewgeom_610979
        mov edx, dword ptr [esi + 0xc]
        mov edx, dword ptr [edx + 4*eax]
        mov dword ptr [ecx], edx
    viewgeom_610979:
        inc eax
        cmp eax, ebx
        jl viewgeom_610966
    viewgeom_61097e:
        mov eax, dword ptr [esi + 0xc]
        test eax, eax
        je viewgeom_61098e
        push eax
        call mem_free_005cfccc
        add esp, 0x4
    viewgeom_61098e:
        mov eax, dword ptr [esp + 0x24]
        mov dword ptr [esi + 0xc], eax
    viewgeom_610995:
        mov ecx, dword ptr [esi + 0xc]
        lea eax, [ecx + 4*ebx]
        test eax, eax
        je viewgeom_6109a1
        mov dword ptr [eax], ebp
    viewgeom_6109a1:
        inc ebx
        mov dword ptr [esi], ebx
    viewgeom_6109a4:
        pop edi
        mov eax, ebp
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret
    viewgeom_6109ac:
        xor ebp, ebp
        pop edi
        mov eax, ebp
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret
    }
}

}

