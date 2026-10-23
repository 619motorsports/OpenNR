#include "lap_time_class_crt.h"
namespace nr2003::menus {
// Main 006CE9AB, 46 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_initialize_timezone_006ce9ab() {
    __asm {
        cmp dword ptr [lap_crt_data_00f9f338], 00h
        jne lap_crt_label_006ce9d8
        push 0bh
        call lap_crt_provider_006d0236
        cmp dword ptr [lap_crt_data_00f9f338], 00h
        pop ecx
        jne lap_crt_label_006ce9d0
        call lap_crt_refresh_timezone_006ce9ef
        inc dword ptr [lap_crt_data_00f9f338]
    lap_crt_label_006ce9d0:
        push 0bh
        call lap_crt_provider_006d0297
        pop ecx
    lap_crt_label_006ce9d8:
        _emit 0xc3
    }
}
// Main 006CE9EF, 647 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_refresh_timezone_006ce9ef() {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        push ebx
        push esi
        push edi
        push 0ch
        pop edi
        xor ebx, ebx
        push edi
        mov dword ptr [ebp - 08h], ebx
        call lap_crt_provider_006d0236
        or dword ptr [lap_crt_data_0075d740], -01h
        or dword ptr [lap_crt_data_0075d730], -01h
        mov dword ptr [lap_crt_data_00f9f280], ebx
        mov dword ptr [esp], offset lap_crt_data_006fff70
        call lap_crt_find_environment_value_006d72fa
        mov esi, eax
        pop ecx
        cmp esi, ebx
        jne lap_crt_label_006ceb2d
        push edi
        call lap_crt_provider_006d0297
        mov dword ptr [esp], offset lap_crt_data_00f9f288
        call dword ptr [lap_crt_data_006e9138]
        cmp eax, -01h
        je lap_crt_label_006cec71
        mov eax, dword ptr [lap_crt_data_00f9f288]
        mov ecx, dword ptr [lap_crt_data_00f9f2dc]
        imul eax, eax, 03ch
        cmp word ptr [lap_crt_data_00f9f2ce], bx
        push 01h
        pop edx
        mov dword ptr [lap_crt_data_0075d1ac], eax
        mov dword ptr [lap_crt_data_00f9f280], edx
        je lap_crt_label_006cea7d
        mov esi, ecx
        imul esi, esi, 03ch
        add eax, esi
        mov dword ptr [lap_crt_data_0075d1ac], eax
    lap_crt_label_006cea7d:
        cmp word ptr [lap_crt_data_00f9f322], bx
        je lap_crt_label_006ceaa1
        mov eax, dword ptr [lap_crt_data_00f9f330]
        cmp eax, ebx
        je lap_crt_label_006ceaa1
        sub eax, ecx
        mov dword ptr [lap_crt_data_0075d1b0], edx
        imul eax, eax, 03ch
        mov dword ptr [lap_crt_data_0075d1b4], eax
        jmp lap_crt_label_006ceaad
    lap_crt_label_006ceaa1:
        mov dword ptr [lap_crt_data_0075d1b0], ebx
        mov dword ptr [lap_crt_data_0075d1b4], ebx
    lap_crt_label_006ceaad:
        lea eax, [ebp - 04h]
        mov esi, dword ptr [lap_crt_data_006e91dc]
        push eax
        push ebx
        push 03fh
        mov edi, 0220h
        push dword ptr [lap_crt_data_0075d238]
        push -01h
        push offset lap_crt_data_00f9f28c
        push edi
        push dword ptr [lap_crt_data_00f9f3b8]
        call esi
        test eax, eax
        je lap_crt_label_006ceae9
        cmp dword ptr [ebp - 04h], ebx
        jne lap_crt_label_006ceae9
        mov eax, dword ptr [lap_crt_data_0075d238]
        and byte ptr [eax + 03fh], 00h
        jmp lap_crt_label_006ceaf1
    lap_crt_label_006ceae9:
        mov eax, dword ptr [lap_crt_data_0075d238]
        and byte ptr [eax], 00h
    lap_crt_label_006ceaf1:
        lea eax, [ebp - 04h]
        push eax
        push ebx
        push 03fh
        push dword ptr [lap_crt_data_0075d23c]
        push -01h
        push offset lap_crt_data_00f9f2e0
        push edi
        push dword ptr [lap_crt_data_00f9f3b8]
        call esi
        test eax, eax
        je lap_crt_label_006cec60
        cmp dword ptr [ebp - 04h], ebx
        jne lap_crt_label_006cec60
        mov eax, dword ptr [lap_crt_data_0075d23c]
        and byte ptr [eax + 03fh], 00h
        jmp lap_crt_label_006cec71
    lap_crt_label_006ceb2d:
        cmp byte ptr [esi], 00h
        je lap_crt_label_006cec6a
        mov eax, dword ptr [lap_crt_data_00f9f334]
        cmp eax, ebx
        je lap_crt_label_006ceb50
        push eax
        push esi
        call lap_crt_compare_environment_names_006d3990
        pop ecx
        test eax, eax
        pop ecx
        je lap_crt_label_006cec6a
    lap_crt_label_006ceb50:
        push dword ptr [lap_crt_data_00f9f334]
        call lap_crt_provider_006c6751
        push esi
        call lap_crt_provider_006cbb00
        inc eax
        push eax
        call lap_crt_provider_006c683a
        add esp, 0ch
        cmp eax, ebx
        mov dword ptr [lap_crt_data_00f9f334], eax
        je lap_crt_label_006cec6a
        push esi
        push eax
        call lap_crt_provider_006d3a20
        push edi
        call lap_crt_provider_006d0297
        push 03h
        push esi
        push dword ptr [lap_crt_data_0075d238]
        call lap_crt_provider_006c4b00
        mov eax, dword ptr [lap_crt_data_0075d238]
        add esi, 03h
        add esp, 018h
        and byte ptr [eax + 03h], 00h
        cmp byte ptr [esi], 02dh
        jne lap_crt_label_006cebaf
        mov dword ptr [ebp - 08h], 01h
        inc esi
    lap_crt_label_006cebaf:
        push esi
        call lap_crt_parse_decimal_006c5e5d
        pop ecx
        mov bl, 030h
        mov ecx, eax
        imul ecx, ecx, 0e10h
        mov dword ptr [lap_crt_data_0075d1ac], ecx
    lap_crt_label_006cebc6:
        mov al, byte ptr [esi]
        cmp al, 02bh
        je lap_crt_label_006cebd4
        cmp al, bl
        jl lap_crt_label_006cebd7
        cmp al, 039h
        jg lap_crt_label_006cebd7
    lap_crt_label_006cebd4:
        inc esi
        jmp lap_crt_label_006cebc6
    lap_crt_label_006cebd7:
        cmp byte ptr [esi], 03ah
        jne lap_crt_label_006cec2a
        inc esi
        push esi
        call lap_crt_parse_decimal_006c5e5d
        imul eax, eax, 03ch
        pop ecx
        mov ecx, dword ptr [lap_crt_data_0075d1ac]
        add ecx, eax
        mov dword ptr [lap_crt_data_0075d1ac], ecx
    lap_crt_label_006cebf5:
        mov al, byte ptr [esi]
        cmp al, bl
        jl lap_crt_label_006cec02
        cmp al, 039h
        jg lap_crt_label_006cec02
        inc esi
        jmp lap_crt_label_006cebf5
    lap_crt_label_006cec02:
        cmp byte ptr [esi], 03ah
        jne lap_crt_label_006cec2a
        inc esi
        push esi
        call lap_crt_parse_decimal_006c5e5d
        pop ecx
        mov ecx, dword ptr [lap_crt_data_0075d1ac]
        add ecx, eax
        mov dword ptr [lap_crt_data_0075d1ac], ecx
    lap_crt_label_006cec1d:
        mov al, byte ptr [esi]
        cmp al, bl
        jl lap_crt_label_006cec2a
        cmp al, 039h
        jg lap_crt_label_006cec2a
        inc esi
        jmp lap_crt_label_006cec1d
    lap_crt_label_006cec2a:
        cmp dword ptr [ebp - 08h], 00h
        je lap_crt_label_006cec38
        neg ecx
        mov dword ptr [lap_crt_data_0075d1ac], ecx
    lap_crt_label_006cec38:
        movsx eax, byte ptr [esi]
        test eax, eax
        mov dword ptr [lap_crt_data_0075d1b0], eax
        je lap_crt_label_006cec60
        push 03h
        push esi
        push dword ptr [lap_crt_data_0075d23c]
        call lap_crt_provider_006c4b00
        mov eax, dword ptr [lap_crt_data_0075d23c]
        add esp, 0ch
        and byte ptr [eax + 03h], 00h
        jmp lap_crt_label_006cec71
    lap_crt_label_006cec60:
        mov eax, dword ptr [lap_crt_data_0075d23c]
        and byte ptr [eax], 00h
        jmp lap_crt_label_006cec71
    lap_crt_label_006cec6a:
        push edi
        call lap_crt_provider_006d0297
        pop ecx
    lap_crt_label_006cec71:
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0xc3
    }
}
// Main 006C5E5D, 139 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_parse_decimal_006c5e5d(std::uint32_t) {
    __asm {
        push ebx
        push ebp
        push esi
        push edi
        mov edi, dword ptr [esp + 014h]
    lap_crt_label_006c5e65:
        cmp dword ptr [lap_crt_data_0075d45c], 01h
        jle lap_crt_label_006c5e7d
        movzx eax, byte ptr [edi]
        push 08h
        push eax
        call lap_crt_provider_006cbb7b
        pop ecx
        pop ecx
        jmp lap_crt_label_006c5e8c
    lap_crt_label_006c5e7d:
        movzx eax, byte ptr [edi]
        mov ecx, dword ptr [lap_crt_data_0075d250]
        mov al, byte ptr [ecx + 2*eax]
        and eax, 08h
    lap_crt_label_006c5e8c:
        test eax, eax
        je lap_crt_label_006c5e93
        inc edi
        jmp lap_crt_label_006c5e65
    lap_crt_label_006c5e93:
        movzx esi, byte ptr [edi]
        inc edi
        cmp esi, 02dh
        mov ebp, esi
        je lap_crt_label_006c5ea3
        cmp esi, 02bh
        jne lap_crt_label_006c5ea7
    lap_crt_label_006c5ea3:
        movzx esi, byte ptr [edi]
        inc edi
    lap_crt_label_006c5ea7:
        xor ebx, ebx
    lap_crt_label_006c5ea9:
        cmp dword ptr [lap_crt_data_0075d45c], 01h
        jle lap_crt_label_006c5ebe
        push 04h
        push esi
        call lap_crt_provider_006cbb7b
        pop ecx
        pop ecx
        jmp lap_crt_label_006c5ec9
    lap_crt_label_006c5ebe:
        mov eax, dword ptr [lap_crt_data_0075d250]
        mov al, byte ptr [eax + 2*esi]
        and eax, 04h
    lap_crt_label_006c5ec9:
        test eax, eax
        je lap_crt_label_006c5eda
        lea eax, [ebx + 4*ebx]
        lea ebx, [esi + 2*eax - 030h]
        movzx esi, byte ptr [edi]
        inc edi
        jmp lap_crt_label_006c5ea9
    lap_crt_label_006c5eda:
        cmp ebp, 02dh
        mov eax, ebx
        jne lap_crt_label_006c5ee3
        neg eax
    lap_crt_label_006c5ee3:
        pop edi
        pop esi
        pop ebp
        pop ebx
        _emit 0xc3
    }
}
// Main 006CEC76, 33 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_is_daylight_time_locked_006cec76(std::uint32_t) {
    __asm {
        push esi
        push 0bh
        call lap_crt_provider_006d0236
        push dword ptr [esp + 0ch]
        call lap_crt_is_daylight_time_006cec97
        push 0bh
        mov esi, eax
        call lap_crt_provider_006d0297
        add esp, 0ch
        mov eax, esi
        pop esi
        _emit 0xc3
    }
}
// Main 006CEC97, 428 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_is_daylight_time_006cec97(std::uint32_t) {
    __asm {
        push ebx
        push esi
        push edi
        xor edi, edi
        cmp dword ptr [lap_crt_data_0075d1b0], edi
        jne lap_crt_label_006cecab
    lap_crt_label_006ceca4:
        xor eax, eax
        jmp lap_crt_label_006cedf7
    lap_crt_label_006cecab:
        mov esi, dword ptr [esp + 010h]
        push 01h
        pop ebx
        mov eax, dword ptr [esi + 014h]
        cmp eax, dword ptr [lap_crt_data_0075d730]
        jne lap_crt_label_006cecc9
        cmp eax, dword ptr [lap_crt_data_0075d740]
        je lap_crt_label_006cedcb
    lap_crt_label_006cecc9:
        cmp dword ptr [lap_crt_data_00f9f280], edi
        je lap_crt_label_006ceda1
        movzx ecx, word ptr [lap_crt_data_00f9f32e]
        push ecx
        cmp word ptr [lap_crt_data_00f9f320], di
        movzx ecx, word ptr [lap_crt_data_00f9f32c]
        push ecx
        movzx ecx, word ptr [lap_crt_data_00f9f32a]
        push ecx
        movzx ecx, word ptr [lap_crt_data_00f9f328]
        push ecx
        jne lap_crt_label_006ced1b
        movzx ecx, word ptr [lap_crt_data_00f9f324]
        push edi
        push ecx
        movzx ecx, word ptr [lap_crt_data_00f9f326]
        push ecx
        movzx ecx, word ptr [lap_crt_data_00f9f322]
        push ecx
        push eax
        push ebx
        jmp lap_crt_label_006ced2f
    lap_crt_label_006ced1b:
        movzx ecx, word ptr [lap_crt_data_00f9f326]
        push ecx
        push edi
        movzx ecx, word ptr [lap_crt_data_00f9f322]
        push edi
        push ecx
        push eax
        push edi
    lap_crt_label_006ced2f:
        push ebx
        call lap_crt_set_daylight_transition_006cee43
        movzx eax, word ptr [lap_crt_data_00f9f2da]
        add esp, 02ch
        cmp word ptr [lap_crt_data_00f9f2cc], di
        push eax
        movzx eax, word ptr [lap_crt_data_00f9f2d8]
        push eax
        movzx eax, word ptr [lap_crt_data_00f9f2d6]
        push eax
        movzx eax, word ptr [lap_crt_data_00f9f2d4]
        push eax
        jne lap_crt_label_006ced89
        movzx eax, word ptr [lap_crt_data_00f9f2d0]
        push edi
        push eax
        movzx eax, word ptr [lap_crt_data_00f9f2d2]
        push eax
        movzx eax, word ptr [lap_crt_data_00f9f2ce]
        push eax
        push dword ptr [esi + 014h]
        push ebx
    lap_crt_label_006ced7e:
        push edi
        call lap_crt_set_daylight_transition_006cee43
        add esp, 02ch
        jmp lap_crt_label_006cedcb
    lap_crt_label_006ced89:
        movzx eax, word ptr [lap_crt_data_00f9f2d2]
        push eax
        push edi
        movzx eax, word ptr [lap_crt_data_00f9f2ce]
        push edi
        push eax
        push dword ptr [esi + 014h]
        push edi
        jmp lap_crt_label_006ced7e
    lap_crt_label_006ceda1:
        push edi
        push edi
        push edi
        push 02h
        push edi
        push edi
        push ebx
        push 04h
        push eax
        push ebx
        push ebx
        call lap_crt_set_daylight_transition_006cee43
        push edi
        push edi
        push edi
        push 02h
        push edi
        push edi
        push 05h
        push 0ah
        push dword ptr [esi + 014h]
        push ebx
        push edi
        call lap_crt_set_daylight_transition_006cee43
        add esp, 058h
    lap_crt_label_006cedcb:
        mov edx, dword ptr [lap_crt_data_0075d734]
        mov eax, dword ptr [lap_crt_data_0075d744]
        mov ecx, dword ptr [esi + 01ch]
        cmp edx, eax
        jge lap_crt_label_006cedfb
        cmp ecx, edx
        jl lap_crt_label_006ceca4
        cmp ecx, eax
        jg lap_crt_label_006ceca4
        cmp ecx, edx
        jle lap_crt_label_006cee0f
        cmp ecx, eax
        jge lap_crt_label_006cee0f
    lap_crt_label_006cedf5:
        mov eax, ebx
    lap_crt_label_006cedf7:
        pop edi
        pop esi
        pop ebx
        _emit 0xc3
    lap_crt_label_006cedfb:
        cmp ecx, eax
        jl lap_crt_label_006cedf5
        cmp ecx, edx
        jg lap_crt_label_006cedf5
        cmp ecx, eax
        jle lap_crt_label_006cee0f
        cmp ecx, edx
        jl lap_crt_label_006ceca4
    lap_crt_label_006cee0f:
        mov eax, dword ptr [esi + 08h]
        imul eax, eax, 03ch
        add eax, dword ptr [esi + 04h]
        imul eax, eax, 03ch
        add eax, dword ptr [esi]
        imul eax, eax, 03e8h
        cmp ecx, edx
        jne lap_crt_label_006cee36
        xor ecx, ecx
        cmp eax, dword ptr [lap_crt_data_0075d738]
        setge cl
    lap_crt_label_006cee32:
        mov eax, ecx
        jmp lap_crt_label_006cedf7
    lap_crt_label_006cee36:
        xor ecx, ecx
        cmp eax, dword ptr [lap_crt_data_0075d748]
        setl cl
        jmp lap_crt_label_006cee32
    }
}
// Main 006CEE43, 320 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_set_daylight_transition_006cee43(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        cmp dword ptr [ebp + 0ch], 01h
        push ebx
        mov ebx, dword ptr [ebp + 010h]
        push esi
        jne lap_crt_label_006ceede
        mov eax, dword ptr [ebp + 014h]
        mov dword ptr [ebp + 010h], ebx
        and dword ptr [ebp + 010h], 03h
        mov esi, eax
        jne lap_crt_label_006cee6e
        shl esi, 02h
        mov eax, dword ptr [esi + lap_crt_data_007603d4]
        jmp lap_crt_label_006cee77
    lap_crt_label_006cee6e:
        shl esi, 02h
        mov eax, dword ptr [esi + lap_crt_data_00760408]
    lap_crt_label_006cee77:
        mov edx, ebx
        lea ecx, [eax + 01h]
        imul edx, edx, 016dh
        lea eax, [ebx - 01h]
        push edi
        sar eax, 02h
        mov edi, ecx
        push 07h
        add edi, eax
        lea eax, [edx + edi - 063dbh]
        pop edi
        cdq
        idiv edi
        mov eax, dword ptr [ebp + 018h]
        pop edi
        cmp edx, dword ptr [ebp + 01ch]
        jg lap_crt_label_006ceeb1
        imul eax, eax, 07h
        sub eax, edx
        add eax, dword ptr [ebp + 01ch]
        lea ecx, [ecx + eax - 07h]
        jmp lap_crt_label_006ceebb
    lap_crt_label_006ceeb1:
        imul eax, eax, 07h
        sub eax, edx
        add eax, dword ptr [ebp + 01ch]
        add ecx, eax
    lap_crt_label_006ceebb:
        cmp dword ptr [ebp + 018h], 05h
        jne lap_crt_label_006ceef9
        cmp dword ptr [ebp + 010h], 00h
        jne lap_crt_label_006ceecf
        mov esi, dword ptr [esi + lap_crt_data_007603d8]
        jmp lap_crt_label_006ceed5
    lap_crt_label_006ceecf:
        mov esi, dword ptr [esi + lap_crt_data_0076040c]
    lap_crt_label_006ceed5:
        cmp ecx, esi
        jle lap_crt_label_006ceef9
        sub ecx, 07h
        jmp lap_crt_label_006ceef9
    lap_crt_label_006ceede:
        mov eax, dword ptr [ebp + 014h]
        test bl, 03h
        jne lap_crt_label_006ceeef
        mov ecx, dword ptr [4*eax + lap_crt_data_007603d4]
        jmp lap_crt_label_006ceef6
    lap_crt_label_006ceeef:
        mov ecx, dword ptr [4*eax + lap_crt_data_00760408]
    lap_crt_label_006ceef6:
        add ecx, dword ptr [ebp + 020h]
    lap_crt_label_006ceef9:
        cmp dword ptr [ebp + 08h], 01h
        jne lap_crt_label_006cef2a
        mov eax, dword ptr [ebp + 024h]
        mov dword ptr [lap_crt_data_0075d734], ecx
        imul eax, eax, 03ch
        add eax, dword ptr [ebp + 028h]
        mov dword ptr [lap_crt_data_0075d730], ebx
        imul eax, eax, 03ch
        add eax, dword ptr [ebp + 02ch]
        imul eax, eax, 03e8h
        add eax, dword ptr [ebp + 030h]
        mov dword ptr [lap_crt_data_0075d738], eax
        jmp lap_crt_label_006cef7f
    lap_crt_label_006cef2a:
        mov eax, dword ptr [ebp + 024h]
        mov dword ptr [lap_crt_data_0075d744], ecx
        imul eax, eax, 03ch
        add eax, dword ptr [ebp + 028h]
        imul eax, eax, 03ch
        add eax, dword ptr [lap_crt_data_0075d1b4]
        add eax, dword ptr [ebp + 02ch]
        imul eax, eax, 03e8h
        add eax, dword ptr [ebp + 030h]
        mov dword ptr [lap_crt_data_0075d748], eax
        jns lap_crt_label_006cef62
        add eax, 05265c00h
        dec ecx
        mov dword ptr [lap_crt_data_0075d748], eax
        jmp lap_crt_label_006cef73
    lap_crt_label_006cef62:
        mov edx, 05265c00h
        cmp eax, edx
        jl lap_crt_label_006cef79
        sub eax, edx
        inc ecx
        mov dword ptr [lap_crt_data_0075d748], eax
    lap_crt_label_006cef73:
        mov dword ptr [lap_crt_data_0075d744], ecx
    lap_crt_label_006cef79:
        mov dword ptr [lap_crt_data_0075d740], ebx
    lap_crt_label_006cef7f:
        pop esi
        pop ebx
        pop ebp
        _emit 0xc3
    }
}
// Main 006CAE46, 266 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_utc_calendar_006cae46(std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push ebx
        push esi
        push edi
        mov esi, dword ptr [eax]
        xor ebx, ebx
        call lap_crt_provider_006cfaf9
        test esi, esi
        mov edi, eax
        jge lap_crt_label_006cae63
        xor eax, eax
        jmp lap_crt_label_006caf4c
    lap_crt_label_006cae63:
        cmp dword ptr [edi + 040h], 00h
        jne lap_crt_label_006cae7d
        push 024h
        call lap_crt_provider_006c683a
        pop ecx
        mov dword ptr [edi + 040h], eax
        test eax, eax
        mov ecx, offset lap_crt_data_00f9f250
        je lap_crt_label_006cae80
    lap_crt_label_006cae7d:
        mov ecx, dword ptr [edi + 040h]
    lap_crt_label_006cae80:
        mov eax, esi
        mov edi, 07861f80h
        cdq
        idiv edi
        mov edx, eax
        imul edx, edx, 0f879e080h
        add esi, edx
        lea edx, [4*eax + 046h]
        mov eax, 01e13380h
        cmp esi, eax
        jl lap_crt_label_006caebf
        sub esi, eax
        inc edx
        cmp esi, eax
        jl lap_crt_label_006caebf
        sub esi, eax
        mov eax, 01e28500h
        inc edx
        cmp esi, eax
        jl lap_crt_label_006caebc
        inc edx
        sub esi, eax
        jmp lap_crt_label_006caebf
    lap_crt_label_006caebc:
        push 01h
        pop ebx
    lap_crt_label_006caebf:
        mov eax, esi
        mov dword ptr [ecx + 014h], edx
        cdq
        mov edi, 015180h
        idiv edi
        mov edi, offset lap_crt_data_007603d8
        mov dword ptr [ecx + 01ch], eax
        imul eax, eax, 0fffeae80h
        add esi, eax
        test ebx, ebx
        jne lap_crt_label_006caee5
        mov edi, offset lap_crt_data_0076040c
    lap_crt_label_006caee5:
        mov edx, dword ptr [ecx + 01ch]
        push 01h
        pop eax
        lea ebx, [edi + 04h]
    lap_crt_label_006caeee:
        cmp dword ptr [ebx], edx
        jge lap_crt_label_006caef8
        inc eax
        add ebx, 04h
        jmp lap_crt_label_006caeee
    lap_crt_label_006caef8:
        mov edx, dword ptr [ecx + 01ch]
        dec eax
        mov dword ptr [ecx + 010h], eax
        push 07h
        sub edx, dword ptr [edi + 4*eax]
        mov eax, dword ptr [esp + 014h]
        mov edi, 015180h
        mov dword ptr [ecx + 0ch], edx
        mov eax, dword ptr [eax]
        cdq
        idiv edi
        pop edi
        push 03ch
        add eax, 04h
        cdq
        idiv edi
        mov eax, esi
        mov edi, 0e10h
        mov dword ptr [ecx + 018h], edx
        cdq
        idiv edi
        pop edi
        mov dword ptr [ecx + 08h], eax
        imul eax, eax, 0fffff1f0h
        add esi, eax
        mov eax, esi
        cdq
        idiv edi
        mov dword ptr [ecx + 04h], eax
        imul eax, eax, 03ch
        sub esi, eax
        and dword ptr [ecx + 020h], 00h
        mov dword ptr [ecx], esi
        mov eax, ecx
    lap_crt_label_006caf4c:
        pop edi
        pop esi
        pop ebx
        _emit 0xc3
    }
}
// Main 006CEF83, 194 bytes. Keep native public words and cleanup.
__declspec(naked) std::uint32_t __cdecl lap_crt_calendar_to_epoch_006cef83(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 024h
        push ebx
        mov ebx, dword ptr [ebp + 08h]
        sub ebx, 076ch
        cmp ebx, 046h
        jl lap_crt_label_006cf03f
        cmp ebx, 08ah
        jg lap_crt_label_006cf03f
        push esi
        push edi
        mov edi, dword ptr [ebp + 0ch]
        mov esi, dword ptr [4*edi + lap_crt_data_00760408]
        add esi, dword ptr [ebp + 010h]
        test bl, 03h
        jne lap_crt_label_006cefc2
        cmp edi, 02h
        jle lap_crt_label_006cefc2
        inc esi
    lap_crt_label_006cefc2:
        call lap_crt_initialize_timezone_006ce9ab
        mov eax, ebx
        lea ecx, [ebx - 01h]
        imul eax, eax, 016dh
        sar ecx, 02h
        mov edx, esi
        mov dword ptr [ebp - 08h], esi
        add edx, ecx
        mov dword ptr [ebp - 010h], ebx
        add eax, edx
        mov edx, dword ptr [ebp + 01ch]
        lea ecx, [eax + 2*eax]
        mov eax, dword ptr [ebp + 014h]
        mov dword ptr [ebp - 01ch], eax
        lea ecx, [eax + 8*ecx]
        imul ecx, ecx, 03ch
        add ecx, dword ptr [ebp + 018h]
        imul ecx, ecx, 03ch
        add ecx, dword ptr [lap_crt_data_0075d1ac]
        dec edi
        cmp dword ptr [ebp + 020h], 01h
        mov dword ptr [ebp - 014h], edi
        pop edi
        pop esi
        lea ecx, [ecx + edx + 07c558180h]
        mov dword ptr [ebp + 08h], ecx
        je lap_crt_label_006cf035
        cmp dword ptr [ebp + 020h], -01h
        jne lap_crt_label_006cf03b
        cmp dword ptr [lap_crt_data_0075d1b0], 00h
        je lap_crt_label_006cf03b
        lea eax, [ebp - 024h]
        push eax
        call lap_crt_is_daylight_time_locked_006cec76
        pop ecx
        mov ecx, dword ptr [ebp + 08h]
        test eax, eax
        je lap_crt_label_006cf03b
    lap_crt_label_006cf035:
        add ecx, dword ptr [lap_crt_data_0075d1b4]
    lap_crt_label_006cf03b:
        mov eax, ecx
        jmp lap_crt_label_006cf042
    lap_crt_label_006cf03f:
        or eax, -01h
    lap_crt_label_006cf042:
        pop ebx
        leave
        _emit 0xc3
    }
}
}
