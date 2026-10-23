#include "layout_file_list_observers.h"
#include "application_profile.h"

namespace nr2003::menus {
// Preserve native allocator output, late public observer words, and partial results.
__declspec(naked) std::uint32_t __fastcall add_file_list_range_observer_00606530(void*, void*, void*) {
    __asm {
        push	ecx
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esi + 01dch]
        mov	eax, dword ptr [esi + 01e0h]
        cmp	edi, eax
        jl loc_006065b8
        mov	ecx, dword ptr [esi + 01e4h]
        mov	dword ptr [esp + 0ch], 00h
        lea	ebx, [ecx + eax]
        lea	eax, [esp + 0ch]
        lea	edx, [4*ebx]
        push	edx
        push	eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_006065f7
        xor	eax, eax
        mov	dword ptr [esi + 01e0h], ebx
        test	edi, edi
        jle loc_0060659b
    loc_00606580:
        mov	ecx, dword ptr [esp + 0ch]
        lea	ecx, [ecx + 4*eax]
        test	ecx, ecx
        je loc_00606596
        mov	edx, dword ptr [esi + 01e8h]
        mov	edx, dword ptr [edx + 4*eax]
        mov	dword ptr [ecx], edx
    loc_00606596:
        inc	eax
        cmp	eax, edi
        jl loc_00606580
    loc_0060659b:
        mov	eax, dword ptr [esi + 01e8h]
        test	eax, eax
        je loc_006065ae
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
    loc_006065ae:
        mov	eax, dword ptr [esp + 0ch]
        mov	dword ptr [esi + 01e8h], eax
    loc_006065b8:
        mov	ecx, dword ptr [esi + 01e8h]
        lea	eax, [ecx + 4*edi]
        test	eax, eax
        je loc_006065cb
        mov	edx, dword ptr [esp + 014h]
        mov	dword ptr [eax], edx
    loc_006065cb:
        lea	eax, [edi + 01h]
        mov	dword ptr [esi + 01dch], eax
        lea	eax, [ecx + 4*eax - 04h]
    loc_006065d8:
        mov	ecx, dword ptr [esi + 01dch]
        mov	edx, dword ptr [esi + 01e8h]
        pop	edi
        pop	esi
        lea	ecx, [edx + 4*ecx]
        xor	edx, edx
        cmp	eax, ecx
        pop	ebx
        setne	dl
        mov	al, dl
        pop	ecx
        ret	04h
    loc_006065f7:
        mov	ecx, dword ptr [esi + 01e8h]
        lea	eax, [ecx + 4*edi]
        jmp loc_006065d8
    }
}
__declspec(naked) std::uint32_t __fastcall add_file_list_selection_observer_00606610(void*, void*, void*) {
    __asm {
        push	ecx
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esi + 01ech]
        mov	eax, dword ptr [esi + 01f0h]
        cmp	edi, eax
        jl loc_00606698
        mov	ecx, dword ptr [esi + 01f4h]
        mov	dword ptr [esp + 0ch], 00h
        lea	ebx, [ecx + eax]
        lea	eax, [esp + 0ch]
        lea	edx, [4*ebx]
        push	edx
        push	eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_006066d7
        xor	eax, eax
        mov	dword ptr [esi + 01f0h], ebx
        test	edi, edi
        jle loc_0060667b
    loc_00606660:
        mov	ecx, dword ptr [esp + 0ch]
        lea	ecx, [ecx + 4*eax]
        test	ecx, ecx
        je loc_00606676
        mov	edx, dword ptr [esi + 01f8h]
        mov	edx, dword ptr [edx + 4*eax]
        mov	dword ptr [ecx], edx
    loc_00606676:
        inc	eax
        cmp	eax, edi
        jl loc_00606660
    loc_0060667b:
        mov	eax, dword ptr [esi + 01f8h]
        test	eax, eax
        je loc_0060668e
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
    loc_0060668e:
        mov	eax, dword ptr [esp + 0ch]
        mov	dword ptr [esi + 01f8h], eax
    loc_00606698:
        mov	ecx, dword ptr [esi + 01f8h]
        lea	eax, [ecx + 4*edi]
        test	eax, eax
        je loc_006066ab
        mov	edx, dword ptr [esp + 014h]
        mov	dword ptr [eax], edx
    loc_006066ab:
        lea	eax, [edi + 01h]
        mov	dword ptr [esi + 01ech], eax
        lea	eax, [ecx + 4*eax - 04h]
    loc_006066b8:
        mov	ecx, dword ptr [esi + 01ech]
        mov	edx, dword ptr [esi + 01f8h]
        pop	edi
        pop	esi
        lea	ecx, [edx + 4*ecx]
        xor	edx, edx
        cmp	eax, ecx
        pop	ebx
        setne	dl
        mov	al, dl
        pop	ecx
        ret	04h
    loc_006066d7:
        mov	ecx, dword ptr [esi + 01f8h]
        lea	eax, [ecx + 4*edi]
        jmp loc_006066b8
    }
}
__declspec(naked) std::uint32_t __fastcall remove_file_list_range_observer_006066f0(void*, void*, void*) {
    __asm {
        mov	edx, dword ptr [ecx + 01dch]
        push	ebx
        xor	eax, eax
        push	esi
        push	edi
        test	edx, edx
        jle loc_00606717
        mov	edi, dword ptr [ecx + 01e8h]
        mov	ebx, dword ptr [esp + 010h]
        mov	esi, edi
    loc_0060670b:
        cmp	ebx, dword ptr [esi]
        je loc_00606762
        inc	eax
        add	esi, 04h
        cmp	eax, edx
        jl loc_0060670b
    loc_00606717:
        mov	eax, dword ptr [ecx + 01e8h]
        lea	esi, [eax + 4*edx]
    loc_00606720:
        mov	edx, dword ptr [ecx + 01dch]
        mov	eax, dword ptr [ecx + 01e8h]
        lea	edx, [eax + 4*edx]
        cmp	esi, edx
        je loc_0060675c
        mov	edi, dword ptr [ecx + 01dch]
        test	edi, edi
        je loc_0060675c
        lea	edx, [eax + 4*edi]
        lea	eax, [esi + 04h]
        cmp	eax, edx
        je loc_00606755
        sub	esi, eax
    loc_00606749:
        mov	ebx, dword ptr [eax]
        mov	dword ptr [esi + eax], ebx
        add	eax, 04h
        cmp	eax, edx
        jne loc_00606749
    loc_00606755:
        dec	edi
        mov	dword ptr [ecx + 01dch], edi
    loc_0060675c:
        pop	edi
        pop	esi
        pop	ebx
        ret	04h
    loc_00606762:
        lea	esi, [edi + 4*eax]
        jmp loc_00606720
    }
}
__declspec(naked) std::uint32_t __fastcall remove_file_list_selection_observer_00606770(void*, void*, void*) {
    __asm {
        mov	edx, dword ptr [ecx + 01ech]
        push	ebx
        xor	eax, eax
        push	esi
        push	edi
        test	edx, edx
        jle loc_00606797
        mov	edi, dword ptr [ecx + 01f8h]
        mov	ebx, dword ptr [esp + 010h]
        mov	esi, edi
    loc_0060678b:
        cmp	ebx, dword ptr [esi]
        je loc_006067e2
        inc	eax
        add	esi, 04h
        cmp	eax, edx
        jl loc_0060678b
    loc_00606797:
        mov	eax, dword ptr [ecx + 01f8h]
        lea	esi, [eax + 4*edx]
    loc_006067a0:
        mov	edx, dword ptr [ecx + 01ech]
        mov	eax, dword ptr [ecx + 01f8h]
        lea	edx, [eax + 4*edx]
        cmp	esi, edx
        je loc_006067dc
        mov	edi, dword ptr [ecx + 01ech]
        test	edi, edi
        je loc_006067dc
        lea	edx, [eax + 4*edi]
        lea	eax, [esi + 04h]
        cmp	eax, edx
        je loc_006067d5
        sub	esi, eax
    loc_006067c9:
        mov	ebx, dword ptr [eax]
        mov	dword ptr [esi + eax], ebx
        add	eax, 04h
        cmp	eax, edx
        jne loc_006067c9
    loc_006067d5:
        dec	edi
        mov	dword ptr [ecx + 01ech], edi
    loc_006067dc:
        pop	edi
        pop	esi
        pop	ebx
        ret	04h
    loc_006067e2:
        lea	esi, [edi + 4*eax]
        jmp loc_006067a0
    }
}
}
