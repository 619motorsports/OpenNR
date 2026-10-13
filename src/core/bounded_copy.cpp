#include "crt_startup.h"

namespace nr2003::core {

// Preserve the original byte/word loads and all x86 return paths.
__declspec(naked) char* __cdecl copy_n_006c4b00(char*, const char*, std::size_t) {
    __asm {
        mov ecx, dword ptr [esp + 0Ch]
        push edi
        test ecx, ecx
        jz zero_count
        push esi
        push ebx
        mov ebx, ecx
        mov esi, dword ptr [esp + 14h]
        test esi, 3
        mov edi, dword ptr [esp + 10h]
        jnz source_unaligned
        shr ecx, 2
        jnz copy_words
        jmp copy_bytes
    source_unaligned:
        mov al, byte ptr [esi]
        inc esi
        mov byte ptr [edi], al
        inc edi
        dec ecx
        jz return_copy
        test al, al
        jz align_padding
        test esi, 3
        jnz source_unaligned
        mov ebx, ecx
        shr ecx, 2
        jnz copy_words
    byte_remainder:
        and ebx, 3
        jz return_copy
    copy_bytes:
        mov al, byte ptr [esi]
        inc esi
        mov byte ptr [edi], al
        inc edi
        test al, al
        jz decrement_padding
        dec ebx
        jnz copy_bytes
    return_copy:
        mov eax, dword ptr [esp + 10h]
        pop ebx
        pop esi
        pop edi
        ret
    align_padding:
        test edi, 3
        jz padding_count
    padding_byte_alignment:
        mov byte ptr [edi], al
        inc edi
        dec ecx
        jz return_after_padding
        test edi, 3
        jnz padding_byte_alignment
    padding_count:
        mov ebx, ecx
        shr ecx, 2
        jnz clear_padding_words
    padding_bytes:
        mov byte ptr [edi], al
        inc edi
    decrement_padding:
        dec ebx
        jnz padding_bytes
        pop ebx
        pop esi
    zero_count:
        mov eax, dword ptr [esp + 8]
        pop edi
        ret
    store_word:
        mov dword ptr [edi], edx
        add edi, 4
        dec ecx
        jz byte_remainder
    copy_words:
        mov edx, 7EFEFEFFh
        mov eax, dword ptr [esi]
        add edx, eax
        xor eax, -1
        xor eax, edx
        mov edx, dword ptr [esi]
        add esi, 4
        test eax, 81010100h
        jz store_word
        test dl, dl
        jz zero_first_byte
        test dh, dh
        jz zero_second_byte
        test edx, 00FF0000h
        jz zero_third_byte
        test edx, 0FF000000h
        jnz store_word
        mov dword ptr [edi], edx
        jmp advance_padding_word
    zero_third_byte:
        and edx, 0FFFFh
        mov dword ptr [edi], edx
        jmp advance_padding_word
    zero_second_byte:
        and edx, 0FFh
        mov dword ptr [edi], edx
        jmp advance_padding_word
    zero_first_byte:
        xor edx, edx
        mov dword ptr [edi], edx
    advance_padding_word:
        add edi, 4
        xor eax, eax
        dec ecx
        jz padding_remainder
    clear_padding_words:
        xor eax, eax
    store_padding_word:
        mov dword ptr [edi], eax
        add edi, 4
        dec ecx
        jnz store_padding_word
    padding_remainder:
        and ebx, 3
        jnz padding_bytes
    return_after_padding:
        mov eax, dword ptr [esp + 10h]
        pop ebx
        pop esi
        pop edi
        ret
    }
}

}
