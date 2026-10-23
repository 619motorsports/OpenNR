#include "rts_archive_manager.h"

namespace nr::physics {
// RTS 10009950, 775 bytes. Retain original public and nested parser packets.
__declspec(naked) std::uint32_t RtsArchiveManagerOpaque::register_file_10009950(void*, std::uint32_t, const char*, const char*) {
    __asm {
        sub esp, 010h
        mov eax, dword ptr [esp + 014h]
        push ebp
        push edi
        mov ebp, ecx
        push eax
        mov dword ptr [esp + 010h], ebp
        call RtsArchiveManagerOpaque::find_file_10009d80
        xor edi, edi
        cmp eax, edi
        je L1000997f
        mov ecx, dword ptr [eax + 04h]
        pop edi
        inc ecx
        pop ebp
        mov dword ptr [eax + 04h], ecx
        mov eax, 01h
        add esp, 010h
        ret 010h
    L1000997f:
        push ebx
        xor ebx, ebx
        push esi
        mov dword ptr [esp + 010h], ebx
        lea eax, [ebp + 040h]
    L1000998a:
        cmp byte ptr [eax], 00h
        je L10009998
        inc ebx
        add eax, 03dh
        cmp ebx, 014h
        jb L1000998a
    L10009998:
        cmp ebx, 014h
        mov dword ptr [esp + 010h], ebx
        jne L100099e1
        mov edi, dword ptr [ebp + 04d0h]
        xor esi, esi
        mov eax, 01h
        lea edx, [ebp + 049h]
    L100099b1:
        mov ecx, dword ptr [edx]
        cmp ecx, edi
        jge L100099bb
        mov esi, eax
        mov edi, ecx
    L100099bb:
        inc eax
        add edx, 03dh
        cmp eax, 014h
        jb L100099b1
        lea eax, [esi + 2*esi]
        lea edx, [esi + ebp]
        lea ecx, [eax + 4*eax]
        mov eax, dword ptr [edx + 4*ecx + 010h]
        mov ecx, ebp
        push eax
        call RtsArchiveManagerOpaque::release_file_10009c60
        mov dword ptr [esp + 010h], esi
        mov ebx, esi
        xor edi, edi
    L100099e1:
        lea eax, [ebx + 2*ebx]
        add ebp, ebx
        mov edx, dword ptr [esp + 028h]
        lea ecx, [eax + 4*eax]
        mov eax, dword ptr [esp + 024h]
        lea esi, [ebp + 4*ecx]
        mov dword ptr [esi + 010h], eax
        mov eax, dword ptr [esp + 02ch]
        cmp eax, edi
        mov byte ptr [esi + 040h], 01h
        mov dword ptr [esi + 04h], edx
        mov dword ptr [esi + 08h], 02h
        mov dword ptr [esi + 018h], edi
        jne L10009a9a
        mov al, byte ptr [rts_archive_unspecified_path_1002b434]
        test al, al
        je L10009a29
    L10009a1e:
        mov al, byte ptr [edi + rts_archive_unspecified_path_1002b434+1]
        inc edi
        test al, al
        jne L10009a1e
    L10009a29:
        mov eax, dword ptr [esi + 020h]
        lea ebp, [esi + 020h]
        test eax, eax
        je L10009a38
        mov eax, dword ptr [eax + 04h]
        jmp L10009a3a
    L10009a38:
        xor eax, eax
    L10009a3a:
        cmp eax, edi
        jle L10009a5b
        mov ecx, dword ptr [ebp]
        push edi
        add ecx, 08h
        push offset rts_archive_unspecified_path_1002b434
        push ecx
        call rts_archive_copy_bytes_1000ad00
        add esp, 0ch
        mov dword ptr [esi + 01ch], edi
        jmp L10009b50
    L10009a5b:
        lea edx, [edi + 010h]
        lea eax, [esp + 028h]
        and edx, -010h
        push edx
        push edi
        push offset rts_archive_unspecified_path_1002b434
        push eax
        call rts_archive_allocate_text_1000ad30
        mov eax, dword ptr [esp + 038h]
        add esp, 010h
        test eax, eax
        je L10009a8c
        lea ecx, [esp + 028h]
        mov dword ptr [esi + 01ch], edi
        push ecx
        mov ecx, ebp
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
    L10009a8c:
        lea ecx, [esp + 028h]
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        jmp L10009b50
    L10009a9a:
        mov cl, byte ptr [eax]
        mov dword ptr [esp + 018h], edi
        test cl, cl
        mov dword ptr [esp + 01ch], edi
        je L10009ab1
    L10009aa8:
        mov cl, byte ptr [edi + eax + 01h]
        inc edi
        test cl, cl
        jne L10009aa8
    L10009ab1:
        lea edx, [edi + 010h]
        and edx, -010h
        push edx
        push edi
        push eax
        lea eax, [esp + 034h]
        push eax
        call rts_archive_allocate_text_1000ad30
        add esp, 010h
        lea ecx, [esp + 01ch]
        push eax
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
        lea ecx, [esp + 028h]
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        mov eax, dword ptr [esp + 01ch]
        test eax, eax
        je L10009ae8
        mov dword ptr [esp + 018h], edi
        jmp L10009aec
    L10009ae8:
        mov edi, dword ptr [esp + 018h]
    L10009aec:
        test edi, edi
        lea ebp, [eax + 08h]
        jle L10009b22
        mov ebx, edi
    L10009af5:
        movsx edi, byte ptr [ebp]
        push edi
        call rts_archive_is_upper_1001699a
        add esp, 04h
        test eax, eax
        je L10009b12
        push edi
        call rts_tolower_10017968
        add esp, 04h
        mov byte ptr [ebp], al
    L10009b12:
        inc ebp
        dec ebx
        jne L10009af5
        mov eax, dword ptr [esp + 01ch]
        mov edi, dword ptr [esp + 018h]
        mov ebx, dword ptr [esp + 010h]
    L10009b22:
        mov dword ptr [esi + 01ch], edi
        lea edi, [esi + 020h]
        test eax, eax
        je L10009b2e
        inc dword ptr [eax]
    L10009b2e:
        mov ecx, dword ptr [edi]
        push ecx
        mov ecx, edi
        call rts_archive_release_buffer_1000acb0
        mov eax, dword ptr [esp + 01ch]
        lea ecx, [esp + 01ch]
        push eax
        mov dword ptr [edi], eax
        mov dword ptr [esp + 01ch], 00h
        call rts_archive_release_buffer_1000acb0
    L10009b50:
        mov eax, dword ptr [esp + 030h]
        test eax, eax
        jne L10009bd4
        push offset rts_archive_unspecified_name_1002b448
        call rts_archive_text_length_1000ace0
        lea ebp, [esi + 028h]
        mov edi, eax
        add esp, 04h
        mov eax, dword ptr [ebp]
        test eax, eax
        je L10009b76
        mov eax, dword ptr [eax + 04h]
        jmp L10009b78
    L10009b76:
        xor eax, eax
    L10009b78:
        cmp eax, edi
        jle L10009b99
        mov edx, dword ptr [ebp]
        push edi
        add edx, 08h
        push offset rts_archive_unspecified_name_1002b448
        push edx
        call rts_archive_copy_bytes_1000ad00
        add esp, 0ch
        mov dword ptr [esi + 024h], edi
        jmp L10009c39
    L10009b99:
        lea eax, [edi + 010h]
        lea ecx, [esp + 028h]
        and al, -010h
        push eax
        push edi
        push offset rts_archive_unspecified_name_1002b448
        push ecx
        call rts_archive_allocate_text_1000ad30
        mov eax, dword ptr [esp + 038h]
        add esp, 010h
        test eax, eax
        je L10009bc9
        lea edx, [esp + 028h]
        mov ecx, ebp
        push edx
        mov dword ptr [esi + 024h], edi
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
    L10009bc9:
        lea ecx, [esp + 028h]
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        jmp L10009c39
    L10009bd4:
        push eax
        lea ecx, [esp + 01ch]
        call RtsArchiveKeyOpaque::construct_text_1000aa00
        mov edi, dword ptr [eax + 04h]
        mov ebp, dword ptr [eax]
        lea ecx, [eax + 04h]
        add edi, 08h
        test ebp, ebp
        mov dword ptr [esp + 02ch], ecx
        jle L10009c24
        mov dword ptr [esp + 028h], ebp
    L10009bf5:
        movsx ebx, byte ptr [edi]
        push ebx
        call rts_archive_is_upper_1001699a
        add esp, 04h
        test eax, eax
        je L10009c10
        push ebx
        call rts_tolower_10017968
        add esp, 04h
        mov byte ptr [edi], al
    L10009c10:
        mov eax, dword ptr [esp + 028h]
        inc edi
        dec eax
        mov dword ptr [esp + 028h], eax
        jne L10009bf5
        mov ecx, dword ptr [esp + 02ch]
        mov ebx, dword ptr [esp + 010h]
    L10009c24:
        push ecx
        lea ecx, [esi + 028h]
        mov dword ptr [esi + 024h], ebp
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
        lea ecx, [esp + 018h]
        call RtsArchiveKeyOpaque::clear_key_1000ab30
    L10009c39:
        mov eax, dword ptr [esp + 024h]
        mov ecx, dword ptr [esp + 014h]
        push ebx
        push eax
        call RtsArchiveManagerOpaque::parse_1000a030
        pop esi
        pop ebx
        pop edi
        mov eax, 01h
        pop ebp
        add esp, 010h
        ret 010h
    }
}
}
