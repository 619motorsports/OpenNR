#include "lap_time_class_crt.h"
namespace nr2003::menus {
extern "C" alignas(4) const std::uint8_t lap_crt_data_006ffd40[] = {'a', '/', 'p', '\0'};
extern "C" alignas(4) const std::uint8_t lap_crt_data_006ffd44[] = {'a', 'm', '/', 'p', 'm', '\0'};

// Main 006C9D14, 27 bytes. Keep native public words and cleanup.
std::uint32_t __cdecl lap_crt_strftime_006c9d14(std::uint32_t output, std::uint32_t capacity, std::uint32_t format, std::uint32_t time) {
    return lap_crt_strftime_locale_006c9d2f(output, capacity, format, time, 0);
}
// Main 006C9D2F, 250 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_strftime_locale_006c9d2f(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        mov eax, dword ptr [ebp + 0ch]
        push ebx
        push esi
        push edi
        mov edi, offset lap_crt_data_00faec90
        mov dword ptr [ebp - 04h], eax
        push edi
        call dword ptr [lap_crt_data_006e91f0]
        mov ebx, dword ptr [lap_crt_data_006e91f4]
        xor esi, esi
        cmp dword ptr [lap_crt_data_00faec8c], esi
        je lap_crt_label_006c9d6d
        push edi
        call ebx
        push 013h
        call lap_crt_provider_006d0236
        pop ecx
        mov dword ptr [ebp - 08h], 01h
        jmp lap_crt_label_006c9d70
    lap_crt_label_006c9d6d:
        mov dword ptr [ebp - 08h], esi
    lap_crt_label_006c9d70:
        mov eax, dword ptr [ebp + 018h]
        cmp eax, esi
        jne lap_crt_label_006c9d7c
        mov eax, dword ptr [lap_crt_data_0075d0f8]
    lap_crt_label_006c9d7c:
        cmp dword ptr [ebp - 04h], esi
        mov dword ptr [ebp + 018h], eax
        jbe lap_crt_label_006c9dfb
        mov esi, dword ptr [ebp + 010h]
    lap_crt_label_006c9d87:
        mov al, byte ptr [esi]
        test al, al
        je lap_crt_label_006c9dfb
        cmp al, 025h
        je lap_crt_label_006c9dc3
        mov edx, dword ptr [lap_crt_data_0075d250]
        movzx ecx, al
        test byte ptr [edx + 2*ecx + 01h], -080h
        je lap_crt_label_006c9db3
        cmp dword ptr [ebp - 04h], 01h
        jbe lap_crt_label_006c9db3
        mov ecx, dword ptr [ebp + 08h]
        mov byte ptr [ecx], al
        inc dword ptr [ebp + 08h]
        inc esi
        dec dword ptr [ebp - 04h]
    lap_crt_label_006c9db3:
        mov ecx, dword ptr [ebp + 08h]
        mov al, byte ptr [esi]
        mov byte ptr [ecx], al
        inc dword ptr [ebp + 08h]
        inc esi
        dec dword ptr [ebp - 04h]
        jmp lap_crt_label_006c9df5
    lap_crt_label_006c9dc3:
        and dword ptr [lap_crt_data_00faec84], 00h
        inc esi
        cmp byte ptr [esi], 023h
        jne lap_crt_label_006c9ddb
        mov dword ptr [lap_crt_data_00faec84], 01h
        inc esi
    lap_crt_label_006c9ddb:
        push dword ptr [ebp + 018h]
        lea eax, [ebp - 04h]
        push eax
        lea eax, [ebp + 08h]
        push eax
        mov al, byte ptr [esi]
        push dword ptr [ebp + 014h]
        push eax
        call lap_crt_format_time_field_006c9e29
        add esp, 014h
        inc esi
    lap_crt_label_006c9df5:
        cmp dword ptr [ebp - 04h], 00h
        ja lap_crt_label_006c9d87
    lap_crt_label_006c9dfb:
        cmp dword ptr [ebp - 08h], 00h
        je lap_crt_label_006c9e0b
        push 013h
        call lap_crt_provider_006d0297
        pop ecx
        jmp lap_crt_label_006c9e0e
    lap_crt_label_006c9e0b:
        push edi
        call ebx
    lap_crt_label_006c9e0e:
        cmp dword ptr [ebp - 04h], 00h
        pop edi
        pop esi
        pop ebx
        jbe lap_crt_label_006c9e25
        mov eax, dword ptr [ebp + 08h]
        and byte ptr [eax], 00h
        mov eax, dword ptr [ebp + 0ch]
        sub eax, dword ptr [ebp - 04h]
        leave
        _emit 0xc3
    lap_crt_label_006c9e25:
        xor eax, eax
        leave
        _emit 0xc3
    }
}
// Main 006C9E29, 1007 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_format_time_field_006c9e29(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        movsx eax, byte ptr [ebp + 08h]
        push ebx
        push esi
        cmp eax, 05ah
        push edi
        jg lap_crt_label_006ca00b
        je lap_crt_label_006ca147
        cmp eax, 04dh
        jg lap_crt_label_006c9f13
        je lap_crt_label_006c9ef9
        sub eax, 025h
        je lap_crt_label_006c9ee5
        sub eax, 01ch
        je lap_crt_label_006c9ecd
        dec eax
        je lap_crt_label_006c9eb5
        sub eax, 06h
        je lap_crt_label_006c9e98
        dec eax
        jne lap_crt_label_006ca213
        mov eax, dword ptr [lap_crt_data_00faec84]
        push 0ch
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        pop ecx
        mov eax, dword ptr [eax + 08h]
        cdq
        idiv ecx
        test edx, edx
        jne lap_crt_label_006c9e8a
        push ecx
        pop edx
    lap_crt_label_006c9e8a:
        push dword ptr [ebp + 014h]
        push dword ptr [ebp + 010h]
        push 02h
    lap_crt_label_006c9e92:
        push edx
        jmp lap_crt_label_006c9f65
    lap_crt_label_006c9e98:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [lap_crt_data_00faec84]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        push 02h
        push dword ptr [eax + 08h]
        jmp lap_crt_label_006c9f65
    lap_crt_label_006c9eb5:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [ebp + 0ch]
        mov ecx, dword ptr [ebp + 018h]
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [eax + 010h]
        push dword ptr [ecx + 4*eax + 068h]
        jmp lap_crt_label_006ca20b
    lap_crt_label_006c9ecd:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [ebp + 0ch]
        mov ecx, dword ptr [ebp + 018h]
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [eax + 018h]
        push dword ptr [ecx + 4*eax + 01ch]
        jmp lap_crt_label_006ca20b
    lap_crt_label_006c9ee5:
        mov eax, dword ptr [ebp + 010h]
        mov ecx, dword ptr [eax]
        mov byte ptr [ecx], 025h
        inc dword ptr [eax]
        mov eax, dword ptr [ebp + 014h]
        dec dword ptr [eax]
        jmp lap_crt_label_006ca213
    lap_crt_label_006c9ef9:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [lap_crt_data_00faec84]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        push 02h
        push dword ptr [eax + 04h]
        jmp lap_crt_label_006c9f65
    lap_crt_label_006c9f13:
        sub eax, 053h
        je lap_crt_label_006c9fef
        dec eax
        dec eax
        je lap_crt_label_006c9faf
        dec eax
        dec eax
        je lap_crt_label_006c9f91
        dec eax
        je lap_crt_label_006c9f72
        dec eax
        jne lap_crt_label_006ca213
        mov eax, dword ptr [lap_crt_data_00faec84]
        push dword ptr [ebp + 014h]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        mov ecx, dword ptr [eax + 014h]
        push 04h
        mov eax, ecx
        push 064h
        cdq
        pop esi
        idiv esi
        push 064h
        mov esi, eax
        mov eax, ecx
        cdq
        pop ecx
        add esi, 013h
        idiv ecx
        imul esi, esi, 064h
        add esi, edx
        push esi
    lap_crt_label_006c9f65:
        call lap_crt_append_time_number_006ca23f
        add esp, 010h
        jmp lap_crt_label_006ca213
    lap_crt_label_006c9f72:
        mov eax, dword ptr [ebp + 018h]
        and dword ptr [lap_crt_data_00faec84], 00h
        push eax
        push dword ptr [ebp + 014h]
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 0ch]
        push dword ptr [eax + 0a8h]
        jmp lap_crt_label_006ca1af
    lap_crt_label_006c9f91:
        mov eax, dword ptr [lap_crt_data_00faec84]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        mov ecx, dword ptr [eax + 018h]
        test ecx, ecx
        jne lap_crt_label_006c9faa
        push 06h
        pop esi
        jmp lap_crt_label_006c9fbf
    lap_crt_label_006c9faa:
        lea esi, [ecx - 01h]
        jmp lap_crt_label_006c9fbf
    lap_crt_label_006c9faf:
        mov eax, dword ptr [lap_crt_data_00faec84]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        mov esi, dword ptr [eax + 018h]
    lap_crt_label_006c9fbf:
        mov ecx, dword ptr [eax + 01ch]
        cmp ecx, esi
        jge lap_crt_label_006c9fca
        xor edi, edi
        jmp lap_crt_label_006c9fe1
    lap_crt_label_006c9fca:
        mov eax, ecx
        push 07h
        cdq
        pop edi
        idiv edi
        push 07h
        mov edi, eax
        mov eax, ecx
        cdq
        pop ecx
        idiv ecx
        cmp edx, esi
        jl lap_crt_label_006c9fe1
        inc edi
    lap_crt_label_006c9fe1:
        push dword ptr [ebp + 014h]
        push dword ptr [ebp + 010h]
        push 02h
        push edi
        jmp lap_crt_label_006c9f65
    lap_crt_label_006c9fef:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [lap_crt_data_00faec84]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        push 02h
        push dword ptr [eax]
        jmp lap_crt_label_006c9f65
    lap_crt_label_006ca00b:
        cmp eax, 06dh
        jg lap_crt_label_006ca128
        je lap_crt_label_006ca10b
        sub eax, 061h
        je lap_crt_label_006ca0f4
        dec eax
        je lap_crt_label_006ca0dc
        dec eax
        je lap_crt_label_006ca075
        dec eax
        je lap_crt_label_006ca058
        sub eax, 06h
        jne lap_crt_label_006ca213
        mov eax, dword ptr [lap_crt_data_00faec84]
        push dword ptr [ebp + 014h]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [eax + 01ch]
        push 03h
    lap_crt_label_006ca051:
        inc eax
        push eax
        jmp lap_crt_label_006c9f65
    lap_crt_label_006ca058:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [lap_crt_data_00faec84]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        push 02h
        push dword ptr [eax + 0ch]
        jmp lap_crt_label_006c9f65
    lap_crt_label_006ca075:
        cmp dword ptr [lap_crt_data_00faec84], 00h
        je lap_crt_label_006ca09c
        mov ebx, dword ptr [ebp + 018h]
        mov esi, dword ptr [ebp + 014h]
        mov edi, dword ptr [ebp + 010h]
        and dword ptr [lap_crt_data_00faec84], 00h
        push ebx
        push esi
        push edi
        push dword ptr [ebp + 0ch]
        push dword ptr [ebx + 0a4h]
        jmp lap_crt_label_006ca0b1
    lap_crt_label_006ca09c:
        mov ebx, dword ptr [ebp + 018h]
        mov esi, dword ptr [ebp + 014h]
        mov edi, dword ptr [ebp + 010h]
        push ebx
        push esi
        push edi
        push dword ptr [ebp + 0ch]
        push dword ptr [ebx + 0a0h]
    lap_crt_label_006ca0b1:
        call lap_crt_format_time_pattern_006ca2f7
        add esp, 014h
        cmp dword ptr [esi], 00h
        je lap_crt_label_006ca213
        mov eax, dword ptr [edi]
        push ebx
        push esi
        push edi
        push dword ptr [ebp + 0ch]
        mov byte ptr [eax], 020h
        inc dword ptr [edi]
        dec dword ptr [esi]
        push dword ptr [ebx + 0a8h]
        jmp lap_crt_label_006ca1af
    lap_crt_label_006ca0dc:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [ebp + 0ch]
        mov ecx, dword ptr [ebp + 018h]
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [eax + 010h]
        push dword ptr [ecx + 4*eax + 038h]
        jmp lap_crt_label_006ca20b
    lap_crt_label_006ca0f4:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [ebp + 0ch]
        mov ecx, dword ptr [ebp + 018h]
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [eax + 018h]
        push dword ptr [ecx + 4*eax]
        jmp lap_crt_label_006ca20b
    lap_crt_label_006ca10b:
        mov eax, dword ptr [lap_crt_data_00faec84]
        push dword ptr [ebp + 014h]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [eax + 010h]
        push 02h
        jmp lap_crt_label_006ca051
    lap_crt_label_006ca128:
        sub eax, 070h
        je lap_crt_label_006ca1eb
        sub eax, 07h
        je lap_crt_label_006ca1ce
        dec eax
        je lap_crt_label_006ca18c
        dec eax
        je lap_crt_label_006ca169
        dec eax
        jne lap_crt_label_006ca213
    lap_crt_label_006ca147:
        call lap_crt_initialize_timezone_006ce9ab
        mov ecx, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 014h]
        xor eax, eax
        cmp dword ptr [ecx + 020h], eax
        push dword ptr [ebp + 010h]
        setne al
        push dword ptr [4*eax + timezone_names_0075d238]
        jmp lap_crt_label_006ca20b
    lap_crt_label_006ca169:
        mov eax, dword ptr [lap_crt_data_00faec84]
        push dword ptr [ebp + 014h]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [eax + 014h]
        push 02h
        push 064h
        cdq
        pop ecx
        idiv ecx
        jmp lap_crt_label_006c9e92
    lap_crt_label_006ca18c:
        cmp dword ptr [lap_crt_data_00faec84], 00h
        je lap_crt_label_006ca1b9
        mov eax, dword ptr [ebp + 018h]
        and dword ptr [lap_crt_data_00faec84], 00h
        push eax
        push dword ptr [ebp + 014h]
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 0ch]
        push dword ptr [eax + 0a4h]
    lap_crt_label_006ca1af:
        call lap_crt_format_time_pattern_006ca2f7
        add esp, 014h
        jmp lap_crt_label_006ca213
    lap_crt_label_006ca1b9:
        mov eax, dword ptr [ebp + 018h]
        push eax
        push dword ptr [ebp + 014h]
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 0ch]
        push dword ptr [eax + 0a0h]
        jmp lap_crt_label_006ca1af
    lap_crt_label_006ca1ce:
        push dword ptr [ebp + 014h]
        mov eax, dword ptr [lap_crt_data_00faec84]
        mov dword ptr [lap_crt_data_00faec88], eax
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 010h]
        push 01h
        push dword ptr [eax + 018h]
        jmp lap_crt_label_006c9f65
    lap_crt_label_006ca1eb:
        mov eax, dword ptr [ebp + 0ch]
        push dword ptr [ebp + 014h]
        cmp dword ptr [eax + 08h], 0bh
        push dword ptr [ebp + 010h]
        mov eax, dword ptr [ebp + 018h]
        jg lap_crt_label_006ca205
        push dword ptr [eax + 098h]
        jmp lap_crt_label_006ca20b
    lap_crt_label_006ca205:
        push dword ptr [eax + 09ch]
    lap_crt_label_006ca20b:
        call lap_crt_append_time_text_006ca218
        add esp, 0ch
    lap_crt_label_006ca213:
        pop edi
        pop esi
        pop ebx
        pop ebp
        _emit 0xc3
    }
}
// Main 006CA2F7, 719 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_format_time_pattern_006ca2f7(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ebx
        mov ebx, dword ptr [ebp + 08h]
        push esi
        push edi
        cmp byte ptr [ebx], 00h
        je lap_crt_label_006ca3aa
        mov edi, dword ptr [ebp + 014h]
        mov esi, dword ptr [ebp + 010h]
    lap_crt_label_006ca310:
        xor ecx, ecx
        cmp dword ptr [edi], ecx
        je lap_crt_label_006ca3aa
        mov dword ptr [lap_crt_data_00faec88], ecx
        mov al, byte ptr [ebx]
        mov byte ptr [ebp + 0bh], al
        lea eax, [ebx + 01h]
        mov dword ptr [ebp - 04h], eax
        mov dword ptr [ebp + 010h], eax
    lap_crt_label_006ca32e:
        mov eax, dword ptr [ebp + 010h]
        mov dl, byte ptr [ebp + 0bh]
        inc ecx
        inc dword ptr [ebp + 010h]
        mov al, byte ptr [eax]
        cmp al, dl
        je lap_crt_label_006ca32e
        dec dword ptr [ebp + 010h]
        mov dword ptr [ebp + 08h], ecx
        movsx eax, dl
        cmp eax, 064h
        jg lap_crt_label_006ca4bc
        je lap_crt_label_006ca487
        cmp eax, 027h
        je lap_crt_label_006ca431
        cmp eax, 041h
        je lap_crt_label_006ca3fb
        cmp eax, 048h
        je lap_crt_label_006ca3e0
        cmp eax, 04dh
        je lap_crt_label_006ca3af
        cmp eax, 061h
        je lap_crt_label_006ca3fb
    lap_crt_label_006ca37b:
        mov ecx, dword ptr [lap_crt_data_0075d250]
        movzx eax, dl
        test byte ptr [ecx + 2*eax + 01h], -080h
        je lap_crt_label_006ca396
        mov eax, dword ptr [esi]
        mov ebx, dword ptr [ebp - 04h]
        mov byte ptr [eax], dl
        inc dword ptr [esi]
        dec dword ptr [edi]
    lap_crt_label_006ca396:
        mov eax, dword ptr [esi]
        mov cl, byte ptr [ebx]
        mov byte ptr [eax], cl
        inc dword ptr [esi]
        inc ebx
        dec dword ptr [edi]
    lap_crt_label_006ca3a1:
        cmp byte ptr [ebx], 00h
        jne lap_crt_label_006ca310
    lap_crt_label_006ca3aa:
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0xc3
    lap_crt_label_006ca3af:
        dec ecx
        je lap_crt_label_006ca3cd
        dec ecx
        je lap_crt_label_006ca3d7
        dec ecx
        je lap_crt_label_006ca3c4
        dec ecx
        jne lap_crt_label_006ca37b
        mov byte ptr [ebp + 014h], 042h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca3c4:
        mov byte ptr [ebp + 014h], 062h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca3cd:
        mov dword ptr [lap_crt_data_00faec88], 01h
    lap_crt_label_006ca3d7:
        mov byte ptr [ebp + 014h], 06dh
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca3e0:
        dec ecx
        je lap_crt_label_006ca3e8
        dec ecx
        je lap_crt_label_006ca3f2
        jmp lap_crt_label_006ca37b
    lap_crt_label_006ca3e8:
        mov dword ptr [lap_crt_data_00faec88], 01h
    lap_crt_label_006ca3f2:
        mov byte ptr [ebp + 014h], 048h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca3fb:
        push offset lap_crt_data_006ffd44
        push ebx
        call lap_crt_provider_006c6530
        pop ecx
        test eax, eax
        pop ecx
        jne lap_crt_label_006ca411
        add ebx, 05h
        jmp lap_crt_label_006ca425
    lap_crt_label_006ca411:
        push offset lap_crt_data_006ffd40
        push ebx
        call lap_crt_provider_006c6530
        pop ecx
        test eax, eax
        pop ecx
        jne lap_crt_label_006ca428
        add ebx, 03h
    lap_crt_label_006ca425:
        mov dword ptr [ebp + 010h], ebx
    lap_crt_label_006ca428:
        mov byte ptr [ebp + 014h], 070h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca431:
        test cl, 01h
        je lap_crt_label_006ca480
        add ebx, ecx
    lap_crt_label_006ca438:
        mov al, byte ptr [ebx]
        test al, al
        je lap_crt_label_006ca3a1
        cmp dword ptr [edi], 00h
        je lap_crt_label_006ca3a1
        cmp al, 027h
        je lap_crt_label_006ca47a
        mov edx, dword ptr [lap_crt_data_0075d250]
        movzx ecx, al
        test byte ptr [edx + 2*ecx + 01h], -080h
        je lap_crt_label_006ca46d
        cmp dword ptr [edi], 01h
        jbe lap_crt_label_006ca46d
        mov ecx, dword ptr [esi]
        mov byte ptr [ecx], al
        inc dword ptr [esi]
        inc ebx
        dec dword ptr [edi]
    lap_crt_label_006ca46d:
        mov eax, dword ptr [esi]
        mov cl, byte ptr [ebx]
        mov byte ptr [eax], cl
        inc dword ptr [esi]
        inc ebx
        dec dword ptr [edi]
        jmp lap_crt_label_006ca438
    lap_crt_label_006ca47a:
        inc ebx
        jmp lap_crt_label_006ca3a1
    lap_crt_label_006ca480:
        add ebx, ecx
        jmp lap_crt_label_006ca3a1
    lap_crt_label_006ca487:
        dec ecx
        je lap_crt_label_006ca4a9
        dec ecx
        je lap_crt_label_006ca4b3
        dec ecx
        je lap_crt_label_006ca4a0
        dec ecx
        jne lap_crt_label_006ca37b
        mov byte ptr [ebp + 014h], 041h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca4a0:
        mov byte ptr [ebp + 014h], 061h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca4a9:
        mov dword ptr [lap_crt_data_00faec88], 01h
    lap_crt_label_006ca4b3:
        mov byte ptr [ebp + 014h], 064h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca4bc:
        sub eax, 068h
        je lap_crt_label_006ca598
        sub eax, 05h
        je lap_crt_label_006ca57d
        sub eax, 06h
        je lap_crt_label_006ca562
        dec eax
        je lap_crt_label_006ca503
        sub eax, 05h
        jne lap_crt_label_006ca37b
        mov eax, ecx
        dec eax
        dec eax
        je lap_crt_label_006ca4fa
        dec eax
        dec eax
        jne lap_crt_label_006ca37b
        mov byte ptr [ebp + 014h], 059h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca4fa:
        mov byte ptr [ebp + 014h], 079h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca503:
        mov eax, dword ptr [ebp + 0ch]
        cmp dword ptr [eax + 08h], 0bh
        mov eax, dword ptr [ebp + 018h]
        jg lap_crt_label_006ca517
        mov eax, dword ptr [eax + 098h]
        jmp lap_crt_label_006ca51d
    lap_crt_label_006ca517:
        mov eax, dword ptr [eax + 09ch]
    lap_crt_label_006ca51d:
        test ecx, ecx
        jle lap_crt_label_006ca55a
    lap_crt_label_006ca521:
        cmp dword ptr [edi], 00h
        jbe lap_crt_label_006ca55a
        mov cl, byte ptr [eax]
        mov ebx, dword ptr [lap_crt_data_0075d250]
        movzx edx, cl
        test byte ptr [ebx + 2*edx + 01h], -080h
        je lap_crt_label_006ca546
        cmp dword ptr [edi], 01h
        jbe lap_crt_label_006ca546
        mov edx, dword ptr [esi]
        mov byte ptr [edx], cl
        inc dword ptr [esi]
        inc eax
        dec dword ptr [edi]
    lap_crt_label_006ca546:
        mov ecx, dword ptr [esi]
        mov dl, byte ptr [eax]
        mov byte ptr [ecx], dl
        inc dword ptr [esi]
        inc eax
        dec dword ptr [edi]
        dec dword ptr [ebp + 08h]
        cmp dword ptr [ebp + 08h], 00h
        jg lap_crt_label_006ca521
    lap_crt_label_006ca55a:
        mov ebx, dword ptr [ebp + 010h]
        jmp lap_crt_label_006ca3a1
    lap_crt_label_006ca562:
        dec ecx
        je lap_crt_label_006ca56d
        dec ecx
        je lap_crt_label_006ca577
        jmp lap_crt_label_006ca37b
    lap_crt_label_006ca56d:
        mov dword ptr [lap_crt_data_00faec88], 01h
    lap_crt_label_006ca577:
        mov byte ptr [ebp + 014h], 053h
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca57d:
        dec ecx
        je lap_crt_label_006ca588
        dec ecx
        je lap_crt_label_006ca592
        jmp lap_crt_label_006ca37b
    lap_crt_label_006ca588:
        mov dword ptr [lap_crt_data_00faec88], 01h
    lap_crt_label_006ca592:
        mov byte ptr [ebp + 014h], 04dh
        jmp lap_crt_label_006ca5b1
    lap_crt_label_006ca598:
        dec ecx
        je lap_crt_label_006ca5a3
        dec ecx
        je lap_crt_label_006ca5ad
        jmp lap_crt_label_006ca37b
    lap_crt_label_006ca5a3:
        mov dword ptr [lap_crt_data_00faec88], 01h
    lap_crt_label_006ca5ad:
        mov byte ptr [ebp + 014h], 049h
    lap_crt_label_006ca5b1:
        push dword ptr [ebp + 018h]
        push edi
        push esi
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 014h]
        call lap_crt_format_time_field_006c9e29
        add esp, 014h
        jmp lap_crt_label_006ca55a
    }
}
// Main 006CA218, 39 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_append_time_text_006ca218(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 0ch]
        push esi
        push edi
        cmp dword ptr [ecx], 00h
        je lap_crt_label_006ca23c
        mov eax, dword ptr [esp + 010h]
        mov esi, dword ptr [esp + 0ch]
    lap_crt_label_006ca22b:
        mov dl, byte ptr [esi]
        test dl, dl
        je lap_crt_label_006ca23c
        mov edi, dword ptr [eax]
        mov byte ptr [edi], dl
        inc dword ptr [eax]
        inc esi
        dec dword ptr [ecx]
        jne lap_crt_label_006ca22b
    lap_crt_label_006ca23c:
        pop edi
        pop esi
        _emit 0xc3
    }
}
// Main 006CA23F, 111 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_append_time_number_006ca23f(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        xor eax, eax
        push edi
        cmp dword ptr [lap_crt_data_00faec88], eax
        mov dword ptr [ebp - 04h], eax
        je lap_crt_label_006ca264
        push dword ptr [ebp + 014h]
        push dword ptr [ebp + 010h]
        push dword ptr [ebp + 08h]
        call lap_crt_append_time_digits_006ca2ae
        add esp, 0ch
        jmp lap_crt_label_006ca2ab
    lap_crt_label_006ca264:
        mov edi, dword ptr [ebp + 014h]
        mov ecx, dword ptr [ebp + 0ch]
        cmp ecx, dword ptr [edi]
        jae lap_crt_label_006ca2a9
        dec ecx
        push esi
        mov esi, dword ptr [ebp + 010h]
        lea eax, [ecx + 01h]
        test eax, eax
        je lap_crt_label_006ca29f
        push ebx
    lap_crt_label_006ca27b:
        mov eax, dword ptr [ebp + 08h]
        push 0ah
        cdq
        pop ebx
        idiv ebx
        mov eax, dword ptr [esi]
        add dl, 030h
        mov byte ptr [eax + ecx], dl
        mov eax, dword ptr [ebp + 08h]
        cdq
        idiv ebx
        inc dword ptr [ebp - 04h]
        dec ecx
        cmp ecx, -01h
        mov dword ptr [ebp + 08h], eax
        jne lap_crt_label_006ca27b
        pop ebx
    lap_crt_label_006ca29f:
        mov eax, dword ptr [ebp - 04h]
        add dword ptr [esi], eax
        sub dword ptr [edi], eax
        pop esi
        jmp lap_crt_label_006ca2ab
    lap_crt_label_006ca2a9:
        mov dword ptr [edi], eax
    lap_crt_label_006ca2ab:
        pop edi
        leave
        _emit 0xc3
    }
}
// Main 006CA2AE, 73 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_append_time_digits_006ca2ae(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        mov esi, dword ptr [ebp + 010h]
        push edi
        mov edi, dword ptr [ebp + 0ch]
        mov ecx, dword ptr [edi]
    lap_crt_label_006ca2bc:
        cmp dword ptr [esi], 01h
        jbe lap_crt_label_006ca2df
        mov eax, dword ptr [ebp + 08h]
        push 0ah
        cdq
        pop ebx
        idiv ebx
        mov eax, dword ptr [ebp + 08h]
        add dl, 030h
        mov byte ptr [ecx], dl
        inc ecx
        cdq
        idiv ebx
        dec dword ptr [esi]
        test eax, eax
        mov dword ptr [ebp + 08h], eax
        jg lap_crt_label_006ca2bc
    lap_crt_label_006ca2df:
        mov eax, dword ptr [edi]
        mov dword ptr [edi], ecx
        dec ecx
    lap_crt_label_006ca2e4:
        mov bl, byte ptr [eax]
        mov dl, byte ptr [ecx]
        mov byte ptr [ecx], bl
        dec ecx
        mov byte ptr [eax], dl
        inc eax
        cmp eax, ecx
        jb lap_crt_label_006ca2e4
        pop edi
        pop esi
        pop ebx
        pop ebp
        _emit 0xc3
    }
}
}
