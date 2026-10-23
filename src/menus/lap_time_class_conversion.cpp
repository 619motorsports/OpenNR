#include "lap_time_class_crt.h"
namespace nr2003::menus {
// Main 006C638E, 93 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_bytes_to_wide_locked_006c638e(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        mov esi, offset lap_crt_data_00faec90
        push edi
        push esi
        call dword ptr [lap_crt_data_006e91f0]
        mov edi, dword ptr [lap_crt_data_006e91f4]
        xor ebx, ebx
        cmp dword ptr [lap_crt_data_00faec8c], ebx
        je lap_crt_label_006c63be
        push esi
        call edi
        push 013h
        call lap_crt_provider_006d0236
        pop ecx
        push 01h
        pop ebx
    lap_crt_label_006c63be:
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 08h]
        call lap_crt_bytes_to_wide_006c63eb
        add esp, 0ch
        mov dword ptr [ebp + 010h], eax
        test ebx, ebx
        je lap_crt_label_006c63e0
        push 013h
        call lap_crt_provider_006d0297
        pop ecx
        jmp lap_crt_label_006c63e3
    lap_crt_label_006c63e0:
        push esi
        call edi
    lap_crt_label_006c63e3:
        mov eax, dword ptr [ebp + 010h]
        pop edi
        pop esi
        pop ebx
        pop ebp
        _emit 0xc3
    }
}
// Main 006C63EB, 256 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_bytes_to_wide_006c63eb(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        mov edx, dword ptr [ebp + 08h]
        push ebx
        push esi
        xor esi, esi
        xor eax, eax
        cmp edx, esi
        push edi
        je lap_crt_label_006c64b9
        mov edi, dword ptr [ebp + 010h]
        cmp edi, esi
        je lap_crt_label_006c64e6
        cmp dword ptr [lap_crt_data_00f9f3a8], esi
        jne lap_crt_label_006c643c
        cmp edi, esi
        jbe lap_crt_label_006c64e6
    lap_crt_label_006c641b:
        mov ecx, dword ptr [ebp + 0ch]
        add ecx, eax
        movzx si, byte ptr [ecx]
        mov word ptr [edx], si
        cmp byte ptr [ecx], 00h
        je lap_crt_label_006c64e6
        inc eax
        inc edx
        inc edx
        cmp eax, edi
        jb lap_crt_label_006c641b
        jmp lap_crt_label_006c64e6
    lap_crt_label_006c643c:
        mov ebx, dword ptr [ebp + 0ch]
        mov esi, dword ptr [lap_crt_data_006e9200]
        push edi
        push edx
        push -01h
        push ebx
        push 09h
        push dword ptr [lap_crt_data_00f9f3b8]
        call esi
        test eax, eax
        jne lap_crt_label_006c64e5
        call dword ptr [lap_crt_data_006e9278]
        cmp eax, 07ah
        je lap_crt_label_006c6477
    lap_crt_label_006c6467:
        call lap_crt_provider_006d0586
        mov dword ptr [eax], 02ah
        or eax, -01h
        jmp lap_crt_label_006c64e6
    lap_crt_label_006c6477:
        lea ecx, [edi - 01h]
        mov eax, ebx
        mov dword ptr [ebp + 0ch], ecx
    lap_crt_label_006c647f:
        mov cl, byte ptr [eax]
        test cl, cl
        je lap_crt_label_006c64a1
        mov edx, dword ptr [lap_crt_data_0075d250]
        movzx ecx, cl
        test byte ptr [edx + 2*ecx + 01h], -080h
        je lap_crt_label_006c6496
        inc eax
    lap_crt_label_006c6496:
        mov ecx, dword ptr [ebp + 0ch]
        inc eax
        dec dword ptr [ebp + 0ch]
        test ecx, ecx
        jne lap_crt_label_006c647f
    lap_crt_label_006c64a1:
        push edi
        sub eax, ebx
        push dword ptr [ebp + 08h]
        push eax
        push ebx
        push 01h
        push dword ptr [lap_crt_data_00f9f3b8]
        call esi
        test eax, eax
        jne lap_crt_label_006c64e6
        jmp lap_crt_label_006c6467
    lap_crt_label_006c64b9:
        cmp dword ptr [lap_crt_data_00f9f3a8], esi
        jne lap_crt_label_006c64cc
        push dword ptr [ebp + 0ch]
        call lap_crt_provider_006cbb00
        pop ecx
        jmp lap_crt_label_006c64e6
    lap_crt_label_006c64cc:
        push esi
        push esi
        push -01h
        push dword ptr [ebp + 0ch]
        push 09h
        push dword ptr [lap_crt_data_00f9f3b8]
        call dword ptr [lap_crt_data_006e9200]
        cmp eax, esi
        je lap_crt_label_006c6467
    lap_crt_label_006c64e5:
        dec eax
    lap_crt_label_006c64e6:
        pop edi
        pop esi
        pop ebx
        pop ebp
        _emit 0xc3
    }
}
// Main 006CF839, 93 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_wide_to_bytes_locked_006cf839(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        mov esi, offset lap_crt_data_00faec90
        push edi
        push esi
        call dword ptr [lap_crt_data_006e91f0]
        mov edi, dword ptr [lap_crt_data_006e91f4]
        xor ebx, ebx
        cmp dword ptr [lap_crt_data_00faec8c], ebx
        je lap_crt_label_006cf869
        push esi
        call edi
        push 013h
        call lap_crt_provider_006d0236
        pop ecx
        push 01h
        pop ebx
    lap_crt_label_006cf869:
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 08h]
        call lap_crt_wide_to_bytes_006cf896
        add esp, 0ch
        mov dword ptr [ebp + 010h], eax
        test ebx, ebx
        je lap_crt_label_006cf88b
        push 013h
        call lap_crt_provider_006d0297
        pop ecx
        jmp lap_crt_label_006cf88e
    lap_crt_label_006cf88b:
        push esi
        call edi
    lap_crt_label_006cf88e:
        mov eax, dword ptr [ebp + 010h]
        pop edi
        pop esi
        pop ebx
        pop ebp
        _emit 0xc3
    }
}
// Main 006CF896, 431 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_wide_to_bytes_006cf896(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0ch
        push ebx
        push esi
        mov esi, dword ptr [ebp + 08h]
        push edi
        xor ebx, ebx
        xor edi, edi
        cmp esi, ebx
        mov dword ptr [ebp - 08h], ebx
        je lap_crt_label_006cf9f6
        mov edx, dword ptr [ebp + 010h]
        cmp edx, ebx
        jne lap_crt_label_006cf8bf
        xor eax, eax
        jmp lap_crt_label_006cfa40
    lap_crt_label_006cf8bf:
        cmp dword ptr [lap_crt_data_00f9f3a8], ebx
        jne lap_crt_label_006cf8f4
        cmp edx, ebx
        jbe lap_crt_label_006cf8ed
        mov ecx, dword ptr [ebp + 0ch]
    lap_crt_label_006cf8ce:
        cmp word ptr [ecx], 0ffh
        ja lap_crt_label_006cfa32
        mov al, byte ptr [ecx]
        mov byte ptr [edi + esi], al
        mov ax, word ptr [ecx]
        inc ecx
        inc ecx
        test ax, ax
        je lap_crt_label_006cf8ed
        inc edi
        cmp edi, edx
        jb lap_crt_label_006cf8ce
    lap_crt_label_006cf8ed:
        mov eax, edi
        jmp lap_crt_label_006cfa40
    lap_crt_label_006cf8f4:
        cmp dword ptr [lap_crt_data_0075d45c], 01h
        jne lap_crt_label_006cf94d
        cmp edx, ebx
        jbe lap_crt_label_006cf911
        push edx
        push dword ptr [ebp + 0ch]
        call lap_crt_bounded_wide_length_006cfa45
        pop ecx
        mov dword ptr [ebp + 010h], eax
        pop ecx
        mov edx, eax
    lap_crt_label_006cf911:
        lea eax, [ebp - 08h]
        push eax
        push ebx
        push edx
        push esi
        push edx
        push dword ptr [ebp + 0ch]
        push 0220h
        push dword ptr [lap_crt_data_00f9f3b8]
        call dword ptr [lap_crt_data_006e91dc]
        cmp eax, ebx
        je lap_crt_label_006cfa32
        cmp dword ptr [ebp - 08h], ebx
        jne lap_crt_label_006cfa32
        cmp byte ptr [eax + esi - 01h], bl
        jne lap_crt_label_006cfa40
        jmp lap_crt_label_006cfa2f
    lap_crt_label_006cf94d:
        lea eax, [ebp - 08h]
        mov edi, dword ptr [lap_crt_data_006e91dc]
        push eax
        push ebx
        push edx
        push esi
        push -01h
        push dword ptr [ebp + 0ch]
        push 0220h
        push dword ptr [lap_crt_data_00f9f3b8]
        call edi
        mov esi, eax
        cmp esi, ebx
        je lap_crt_label_006cf983
        cmp dword ptr [ebp - 08h], ebx
        jne lap_crt_label_006cfa32
        lea eax, [esi - 01h]
        jmp lap_crt_label_006cfa40
    lap_crt_label_006cf983:
        cmp dword ptr [ebp - 08h], ebx
        jne lap_crt_label_006cfa32
        call dword ptr [lap_crt_data_006e9278]
        cmp eax, 07ah
        jne lap_crt_label_006cfa32
    lap_crt_label_006cf99b:
        cmp esi, dword ptr [ebp + 010h]
        jae lap_crt_label_006cf9f2
        lea eax, [ebp - 08h]
        push eax
        push ebx
        push dword ptr [lap_crt_data_0075d45c]
        lea eax, [ebp - 02h]
        push eax
        push 01h
        push dword ptr [ebp + 0ch]
        push ebx
        push dword ptr [lap_crt_data_00f9f3b8]
        call edi
        cmp eax, ebx
        mov dword ptr [ebp - 0ch], eax
        je lap_crt_label_006cfa32
        cmp dword ptr [ebp - 08h], ebx
        jne lap_crt_label_006cfa32
        lea ecx, [eax + esi]
        cmp ecx, dword ptr [ebp + 010h]
        ja lap_crt_label_006cf9f2
        xor edx, edx
        cmp eax, ebx
        jle lap_crt_label_006cf9ec
    lap_crt_label_006cf9d7:
        mov cl, byte ptr [ebp + edx - 02h]
        mov eax, dword ptr [ebp + 08h]
        cmp cl, bl
        mov byte ptr [esi + eax], cl
        je lap_crt_label_006cf9f2
        inc edx
        inc esi
        cmp edx, dword ptr [ebp - 0ch]
        jl lap_crt_label_006cf9d7
    lap_crt_label_006cf9ec:
        add dword ptr [ebp + 0ch], 02h
        jmp lap_crt_label_006cf99b
    lap_crt_label_006cf9f2:
        mov eax, esi
        jmp lap_crt_label_006cfa40
    lap_crt_label_006cf9f6:
        cmp dword ptr [lap_crt_data_00f9f3a8], ebx
        jne lap_crt_label_006cfa09
        push dword ptr [ebp + 0ch]
        call lap_crt_wide_length_006c5c1a
        pop ecx
        jmp lap_crt_label_006cfa40
    lap_crt_label_006cfa09:
        lea eax, [ebp - 08h]
        push eax
        push ebx
        push ebx
        push ebx
        push -01h
        push dword ptr [ebp + 0ch]
        push 0220h
        push dword ptr [lap_crt_data_00f9f3b8]
        call dword ptr [lap_crt_data_006e91dc]
        cmp eax, ebx
        je lap_crt_label_006cfa32
        cmp dword ptr [ebp - 08h], ebx
        jne lap_crt_label_006cfa32
    lap_crt_label_006cfa2f:
        dec eax
        jmp lap_crt_label_006cfa40
    lap_crt_label_006cfa32:
        call lap_crt_provider_006d0586
        mov dword ptr [eax], 02ah
        or eax, -01h
    lap_crt_label_006cfa40:
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0xc3
    }
}
// Main 006C5C1A, 29 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_wide_length_006c5c1a(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 04h]
        cmp word ptr [ecx], 00h
        lea eax, [ecx + 02h]
        je lap_crt_label_006c5c31
    lap_crt_label_006c5c27:
        mov dx, word ptr [eax]
        inc eax
        inc eax
        test dx, dx
        jne lap_crt_label_006c5c27
    lap_crt_label_006c5c31:
        sub eax, ecx
        sar eax, 1
        dec eax
        _emit 0xc3
    }
}
// Main 006CFA45, 47 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_bounded_wide_length_006cfa45(std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        mov ecx, dword ptr [ebp + 0ch]
        mov eax, dword ptr [ebp + 08h]
        xor edx, edx
        cmp ecx, edx
        je lap_crt_label_006cfa6f
    lap_crt_label_006cfa54:
        cmp word ptr [eax], dx
        je lap_crt_label_006cfa5e
        inc eax
        inc eax
        dec ecx
        jne lap_crt_label_006cfa54
    lap_crt_label_006cfa5e:
        cmp ecx, edx
        je lap_crt_label_006cfa6f
        cmp word ptr [eax], dx
        jne lap_crt_label_006cfa6f
        sub eax, dword ptr [ebp + 08h]
        sar eax, 1
        inc eax
        pop ebp
        _emit 0xc3
    lap_crt_label_006cfa6f:
        mov eax, dword ptr [ebp + 0ch]
        pop ebp
        _emit 0xc3
    }
}
}
