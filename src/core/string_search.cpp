#include "crt_strings.h"

namespace nr2003::core {

__declspec(naked) const char* __cdecl find_character_006c6190(const char*, std::int32_t) {
    __asm {
        xor eax, eax
        mov al, byte ptr [esp + 8]
        push ebx
        mov ebx, eax
        shl eax, 8
        mov edx, dword ptr [esp + 8]
        test edx, 3
        jz aligned_input
    unaligned_input:
        mov cl, byte ptr [edx]
        inc edx
        cmp cl, bl
        jz unaligned_match
        test cl, cl
        jz no_match
        test edx, 3
        jnz unaligned_input
    aligned_input:
        or ebx, eax
        push edi
        mov eax, ebx
        shl ebx, 10h
        push esi
        or ebx, eax
    next_word:
        mov ecx, dword ptr [edx]
        mov edi, 7EFEFEFFh
        mov eax, ecx
        mov esi, edi
        xor ecx, ebx
        add esi, eax
        add edi, ecx
        xor ecx, -1
        xor eax, -1
        xor ecx, edi
        xor eax, esi
        add edx, 4
        and ecx, 81010100h
        jnz inspect_word
        and eax, 81010100h
        jz next_word
        and eax, 01010100h
        jnz no_word_match
        and esi, 80000000h
        jnz next_word
    no_word_match:
        pop esi
        pop edi
    no_match:
        pop ebx
        xor eax, eax
        ret
    inspect_word:
        mov eax, dword ptr [edx - 4]
        cmp al, bl
        jz first_byte
        test al, al
        jz no_word_match
        cmp ah, bl
        jz second_byte
        test ah, ah
        jz no_word_match
        shr eax, 10h
        cmp al, bl
        jz third_byte
        test al, al
        jz no_word_match
        cmp ah, bl
        jz fourth_byte
        test ah, ah
        jz no_word_match
        jmp next_word
    fourth_byte:
        pop esi
        pop edi
        lea eax, [edx - 1]
        pop ebx
        ret
    third_byte:
        lea eax, [edx - 2]
        pop esi
        pop edi
        pop ebx
        ret
    second_byte:
        lea eax, [edx - 3]
        pop esi
        pop edi
        pop ebx
        ret
    first_byte:
        lea eax, [edx - 4]
        pop esi
        pop edi
        pop ebx
        ret
    unaligned_match:
        lea eax, [edx - 1]
        pop ebx
        ret
    }
}

__declspec(naked) const char* __cdecl find_string_006c5910(const char*, const char*) {
    __asm {
        mov ecx, dword ptr [esp + 8]
        push edi
        push ebx
        push esi
        mov dl, byte ptr [ecx]
        mov edi, dword ptr [esp + 10h]
        test dl, dl
        jz empty_pattern
        mov dh, byte ptr [ecx + 1]
        test dh, dh
        jz single_character
    restart_search:
        mov esi, edi
        mov ecx, dword ptr [esp + 14h]
        mov al, byte ptr [edi]
        inc esi
        cmp al, dl
        jz first_match
        test al, al
        jz not_found
    scan_first:
        mov al, byte ptr [esi]
        inc esi
    compare_first:
        cmp al, dl
        jz first_match
        test al, al
        jnz scan_first
    not_found:
        pop esi
        pop ebx
        pop edi
        xor eax, eax
        ret
    first_match:
        mov al, byte ptr [esi]
        inc esi
        cmp al, dh
        jnz compare_first
        lea edi, [esi - 1]
    compare_pair:
        mov ah, byte ptr [ecx + 2]
        test ah, ah
        jz found_pattern
        mov al, byte ptr [esi]
        add esi, 2
        cmp al, ah
        jnz restart_search
        mov al, byte ptr [ecx + 3]
        test al, al
        jz found_pattern
        mov ah, byte ptr [esi - 1]
        add ecx, 2
        cmp al, ah
        jz compare_pair
        jmp restart_search
    single_character:
        xor eax, eax
        pop esi
        pop ebx
        pop edi
        mov al, dl
        // Original tail entry skips only the six-byte character argument load.
        jmp find_character_006c6190 + 6
    found_pattern:
        lea eax, [edi - 1]
        pop esi
        pop ebx
        pop edi
        ret
    empty_pattern:
        mov eax, edi
        pop esi
        pop ebx
        pop edi
        ret
    }
}

}
