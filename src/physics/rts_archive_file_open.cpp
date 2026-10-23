#include "rts_archive_file.h"

namespace nr::physics {
using namespace archive_detail;

// RTS 100092A0, 138 bytes. Preserve the original buffers and pending words.
__declspec(naked) std::uint32_t __thiscall RtsArchiveFileOpaque::open_100092a0(std::uint32_t, const char*) {
    __asm {
        sub esp, 0504h
        push ebx
        push edi
        mov edi, ecx
        xor ebx, ebx
        cmp dword ptr [edi + 0124h], 01h
        je L100092c2
        pop edi
        xor eax, eax
        pop ebx
        add esp, 0504h
        ret 08h
    L100092c2:
        push esi
        mov esi, dword ptr [esp + 0514h]
        push esi
        call rts_file_set_drive_10006980
        lea eax, [esp + 0110h]
        push eax
        call rts_file_get_directory_10006140
        add esp, 08h
        cmp eax, 01h
        jne L1000931c
        lea ecx, [esp + 0ch]
        push esi
        push ecx
        call rts_archive_name_10009330
        add esp, 08h
        cmp eax, 01h
        jne L1000931c
        mov edx, dword ptr [esp + 0518h]
        lea eax, [esp + 0ch]
        push edx
        lea ecx, [esp + 0110h]
        push eax
        push ecx
        push esi
        mov ecx, edi
        call RtsArchiveFileOpaque::open_entry_10008df0
        cmp eax, 01h
        jne L1000931c
        mov ebx, eax
    L1000931c:
        pop esi
        mov eax, ebx
        pop edi
        pop ebx
        add esp, 0504h
        ret 08h
    }
}

// rts.dll 10008DF0, 1021 bytes. Retain the original unaligned keys, public homes, and nested call packets.
__declspec(naked) std::uint32_t RtsArchiveFileOpaque::open_entry_10008df0(std::uint32_t, const char*, const char*, const char*) {
    __asm {
        sub esp, 012ch
        push esi
        mov esi, ecx
        cmp dword ptr [esi + 0124h], 01h
        je L10008e0e
        xor eax, eax
        pop esi
        add esp, 012ch
        ret 010h
    L10008e0e:
        mov eax, dword ptr [esp + 0138h]
        mov ecx, dword ptr [esp + 0134h]
        push ebx
        push ebp
        mov ebp, dword ptr [esp + 0144h]
        push edi
        push ebp
        push eax
        push ecx
        mov ecx, offset rts_archive_manager_1003ca10
        mov byte ptr [esi + 0128h], 00h
        call RtsArchiveManagerOpaque::find_name_10009dc0
        mov edi, eax
        test edi, edi
        mov dword ptr [esp + 010h], edi
        je L10008ed9
        mov eax, dword ptr [edi + 0ch]
        mov dword ptr [esi + 0120h], eax
        mov eax, dword ptr [rts_archive_manager_1003ca10]
        inc eax
        mov dword ptr [rts_archive_manager_1003ca10], eax
        mov dword ptr [edi + 08h], eax
        call rts_archive_log_enabled_10007a50
        test al, al
        je L10008e82
        mov edi, dword ptr [edi + 010h]
        test edi, edi
        je L10008e82
        mov ebx, dword ptr [esp + 014ch]
        push ebx
        push edi
        call rts_archive_log_name_100091f0
        add esp, 08h
        jmp L10008e89
    L10008e82:
        mov ebx, dword ptr [esp + 014ch]
    L10008e89:
        call rts_file_log_enabled_10007a70
        test al, al
        je L10008ea0
        push ebx
        push offset rts_archive_cached_log_1002b3ec
        call rts_file_log_10007a80
        add esp, 08h
    L10008ea0:
        mov edx, dword ptr [esp + 0144h]
        mov eax, dword ptr [esp + 0140h]
        mov ecx, dword ptr [esp + 010h]
        push ebp
        push edx
        push eax
        mov eax, dword ptr [ecx + 0ch]
        mov ecx, offset rts_archive_manager_1003ca10
        push eax
        call RtsArchiveManagerOpaque::register_file_10009950
        mov edi, eax
        cmp edi, 01h
        jne L100091d3
        mov byte ptr [esi + 0128h], al
        jmp L1000901a
    L10008ed9:
        lea ebx, [esi + 0120h]
        push ebp
        push ebx
        call rts_file_open_raw_100064c0
        mov edi, eax
        add esp, 08h
        cmp edi, 01h
        jne L100091d3
        mov edx, dword ptr [esp + 0144h]
        mov ebx, dword ptr [ebx]
        mov byte ptr [esi + 0128h], al
        mov eax, dword ptr [esp + 0140h]
        push ebp
        push edx
        push eax
        push ebx
        mov ecx, offset rts_archive_manager_1003ca10
        call RtsArchiveManagerOpaque::register_file_10009950
        mov edi, eax
        cmp edi, 01h
        jne L100091d3
        push ebx
        mov ecx, offset rts_archive_manager_1003ca10
        xor edi, edi
        call RtsArchiveManagerOpaque::find_file_10009d80
        mov ebx, eax
        test ebx, ebx
        mov dword ptr [esp + 010h], ebx
        je L100091d7
        call rts_archive_log_enabled_10007a50
        test al, al
        je L10008fe7
        lea edx, [esp + 03ch]
        mov eax, ebp
        sub edx, ebp
    L10008f53:
        mov cl, byte ptr [eax]
        mov byte ptr [edx + eax], cl
        inc eax
        test cl, cl
        jne L10008f53
        lea edi, [esp + 03ch]
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        lea edi, [ebx + 010h]
        lea eax, [esp + ecx + 03ch]
        lea ecx, [esp + 03ch]
        push ecx
        push edi
        mov byte ptr [eax - 02h], 064h
        mov byte ptr [eax - 01h], 066h
        call rts_archive_create_report_10005c60
        add esp, 08h
        test eax, eax
        je L10008fe1
        mov ebx, dword ptr [edi]
        mov edi, offset rts_archive_report_measure_1002b3f4
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        push offset rts_archive_report_prefix_1002b400
        push ebx
        call rts_archive_file_write_10006a80
        mov edi, ebp
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        push ebp
        push ebx
        call rts_archive_file_write_10006a80
        push 01h
        push offset rts_archive_report_newline_1002b40a
        push ebx
        call rts_archive_file_write_10006a80
        mov edx, dword ptr [esp + 0170h]
        push edx
        push ebx
        call rts_archive_log_name_100091f0
        mov ebx, dword ptr [esp + 03ch]
        add esp, 02ch
        jmp L10008fe7
    L10008fe1:
        mov dword ptr [edi], 00h
    L10008fe7:
        call rts_file_log_enabled_10007a70
        test al, al
        je L10009005
        mov eax, dword ptr [esp + 014ch]
        push eax
        push offset rts_archive_open_log_1002b40c
        call rts_file_log_10007a80
        add esp, 08h
    L10009005:
        mov eax, dword ptr [rts_archive_manager_1003ca10]
        inc eax
        mov dword ptr [ebx + 08h], eax
        mov ebx, dword ptr [esp + 014ch]
        mov dword ptr [rts_archive_manager_1003ca10], eax
    L1000901a:
        mov ecx, dword ptr [esp + 010h]
        xor edi, edi
        xor ebp, ebp
        xor eax, eax
        test ebx, ebx
        mov dword ptr [esi + 0118h], ecx
        mov dword ptr [esp + 014h], ebp
        mov dword ptr [esp + 018h], eax
        je L1000908f
        cmp byte ptr [ebx], 00h
        je L10009044
    L1000903b:
        mov al, byte ptr [ebx + ebp + 01h]
        inc ebp
        test al, al
        jne L1000903b
    L10009044:
        lea edx, [ebp + 010h]
        lea eax, [esp + 022h]
        and edx, -010h
        push edx
        push ebp
        push ebx
        push eax
        call rts_archive_allocate_text_1000ad30
        mov ebx, dword ptr [eax]
        add esp, 010h
        test ebx, ebx
        je L10009062
        inc dword ptr [ebx]
    L10009062:
        mov ecx, dword ptr [esp + 018h]
        push ecx
        lea ecx, [esp + 01ch]
        call rts_archive_release_buffer_1000acb0
        lea ecx, [esp + 022h]
        mov dword ptr [esp + 018h], ebx
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        mov eax, dword ptr [esp + 018h]
        test eax, eax
        je L1000908b
        mov dword ptr [esp + 014h], ebp
        jmp L1000908f
    L1000908b:
        mov ebp, dword ptr [esp + 014h]
    L1000908f:
        test ebp, ebp
        lea ebx, [eax + 08h]
        jle L100090c1
        mov dword ptr [esp + 01ch], ebp
    L1000909a:
        movsx ebp, byte ptr [ebx]
        push ebp
        call rts_archive_is_upper_1001699a
        add esp, 04h
        test eax, eax
        je L100090b5
        push ebp
        call rts_tolower_10017968
        add esp, 04h
        mov byte ptr [ebx], al
    L100090b5:
        mov eax, dword ptr [esp + 01ch]
        inc ebx
        dec eax
        mov dword ptr [esp + 01ch], eax
        jne L1000909a
    L100090c1:
        mov edx, dword ptr [esp + 010h]
        mov eax, dword ptr [edx + 028h]
        lea ebx, [edx + 028h]
        test eax, eax
        je L1000911e
        lea eax, [esp + 014h]
        lea ecx, [esp + 026h]
        push eax
        call RtsArchiveKeyOpaque::copy_key_1000a9e0
        mov ecx, dword ptr [ebx + 0ch]
        add ecx, 018h
        mov edx, dword ptr [ecx]
        mov dword ptr [esp + 02eh], edx
        mov eax, dword ptr [ecx + 04h]
        mov dword ptr [esp + 032h], eax
        mov edx, dword ptr [ecx + 08h]
        mov dword ptr [esp + 036h], edx
        lea edx, [esp + 01ch]
        mov ax, word ptr [ecx + 0ch]
        lea ecx, [esp + 026h]
        push ecx
        push edx
        mov ecx, ebx
        mov word ptr [esp + 042h], ax
        call RtsArchiveKeyOpaque::tree_find_1000a5c0
        mov ebp, dword ptr [eax]
        lea ecx, [esp + 026h]
        call RtsArchiveKeyOpaque::clear_key_1000ab30
        jmp L1000912c
    L1000911e:
        lea eax, [esp + 01ch]
        mov ecx, ebx
        push eax
        call RtsArchiveKeyOpaque::tree_end_1000a5b0
        mov ebp, dword ptr [eax]
    L1000912c:
        mov ecx, dword ptr [esp + 018h]
        xor ebx, ebx
        push ecx
        lea ecx, [esp + 01ch]
        mov dword ptr [esp + 018h], ebx
        call rts_archive_release_buffer_1000acb0
        mov edx, dword ptr [esp + 010h]
        mov dword ptr [esp + 018h], ebx
        lea eax, [edx + 02ch]
        cmp ebp, eax
        je L100091d7
        mov al, byte ptr [ebp + 019h]
        and al, 07h
        jne L10009193
        mov ecx, dword ptr [ebp + 01ah]
        mov eax, dword ptr [ebp + 022h]
        mov dword ptr [esi + 010ch], ecx
        mov ecx, esi
        mov edi, 01h
        mov dword ptr [esi + 0108h], eax
        mov dword ptr [esi + 0110h], ebx
        mov dword ptr [esi + 0114h], ebx
        call RtsArchiveFileOpaque::synchronize_10009810
        mov eax, edi
        pop edi
        pop ebp
        pop ebx
        pop esi
        add esp, 012ch
        ret 010h
    L10009193:
        cmp al, 02h
        jne L100091d7
        mov ecx, dword ptr [ebp + 01eh]
        mov edx, dword ptr [ebp + 022h]
        mov eax, dword ptr [ebp + 01ah]
        mov dword ptr [esi + 0110h], ecx
        mov ecx, esi
        mov edi, 01h
        mov dword ptr [esi + 0108h], edx
        mov dword ptr [esi + 010ch], eax
        mov dword ptr [esi + 0114h], ebx
        call RtsArchiveFileOpaque::synchronize_10009810
        mov eax, edi
        pop edi
        pop ebp
        pop ebx
        pop esi
        add esp, 012ch
        ret 010h
    L100091d3:
        test edi, edi
        jne L100091de
    L100091d7:
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 04h]
    L100091de:
        mov eax, edi
        pop edi
        pop ebp
        pop ebx
        pop esi
        add esp, 012ch
        ret 010h
    }
}

}
