#include "lap_time_class.h"
namespace nr2003::menus {
// Main 00413130, 334 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_write_html_heading_00413130(std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t , ...) {
    __asm {
        sub esp, 0200h
        mov al, byte ptr [lap_class_data_0076ace8]
        push ebx
        push ebp
        push esi
        push edi
        mov byte ptr [esp + 010h], al
        mov ecx, 07fh
        xor eax, eax
        lea edi, [esp + 011h]
        rep stosd
        stosw
        stosb
        mov eax, dword ptr [esp + 0218h]
        test eax, eax
        jne lap_label_00413163
        mov eax, offset lap_class_data_00721894
    lap_label_00413163:
        mov ecx, dword ptr [esp + 021ch]
        push eax
        push ecx
        lea edx, [esp + 018h]
        push offset lap_class_data_0072189c
        push edx
        call lap_class_provider_006c4f81
        lea edi, [esp + 020h]
        or ecx, -01h
        xor eax, eax
        mov ebp, dword ptr [esp + 0224h]
        repne scasb
        not ecx
        dec ecx
        lea eax, [esp + 020h]
        push ecx
        push eax
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 01ch
        test eax, eax
        jne lap_label_004131b0
    lap_label_004131a3:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 0200h
        _emit 0xc3
    lap_label_004131b0:
        mov esi, dword ptr [esp + 0220h]
        mov al, 01h
        test esi, esi
        je lap_label_00413239
        lea ebx, [esp + 0220h]
    lap_label_004131c4:
        test al, al
        jne lap_label_004131f8
        lea ecx, [esp + 010h]
        push offset lap_class_data_007218b8
        push ecx
        call lap_class_provider_006c4f81
        lea edi, [esp + 018h]
        or ecx, -01h
        xor eax, eax
        lea edx, [esp + 018h]
        repne scasb
        not ecx
        dec ecx
        push ecx
        push edx
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 014h
        test eax, eax
        je lap_label_004131a3
    lap_label_004131f8:
        push esi
        lea eax, [esp + 014h]
        push offset lap_class_data_007218c0
        push eax
        call lap_class_provider_006c4f81
        lea edi, [esp + 01ch]
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        lea ecx, [esp + 020h]
        push ecx
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 018h
        test eax, eax
        je lap_label_004131a3
        mov esi, dword ptr [ebx + 04h]
        add ebx, 04h
        xor al, al
        test esi, esi
        jne lap_label_004131c4
    lap_label_00413239:
        mov edx, dword ptr [esp + 021ch]
        lea eax, [esp + 010h]
        push edx
        push offset lap_class_data_007218c8
        push eax
        call lap_class_provider_006c4f81
        lea edi, [esp + 01ch]
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        lea ecx, [esp + 020h]
        push ecx
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 018h
        neg eax
        pop edi
        pop esi
        sbb eax, eax
        pop ebp
        neg eax
        pop ebx
        add esp, 0200h
        _emit 0xc3
    }
}
// Main 00413280, 79 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_write_html_heading_terminator_00413280(std::uint32_t ) {
    __asm {
        sub esp, 08h
        mov eax, dword ptr [lap_class_data_007218d4]
        mov cx, word ptr [lap_class_data_007218d8]
        mov dl, byte ptr [lap_class_data_007218da]
        push edi
        mov dword ptr [esp + 04h], eax
        mov word ptr [esp + 08h], cx
        lea edi, [esp + 04h]
        or ecx, -01h
        xor eax, eax
        mov byte ptr [esp + 0ah], dl
        repne scasb
        not ecx
        dec ecx
        lea eax, [esp + 04h]
        push ecx
        mov ecx, dword ptr [esp + 014h]
        push eax
        push ecx
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 0ch
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        add esp, 08h
        _emit 0xc3
    }
}
// Main 00413360, 88 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_write_html_document_terminator_00413360(std::uint32_t ) {
    __asm {
        sub esp, 0ch
        mov eax, dword ptr [lap_class_data_007218e4]
        mov ecx, dword ptr [lap_class_data_007218e8]
        mov dx, word ptr [lap_class_data_007218ec]
        // Keep the native zero-displacement encoding.
        _emit 0x89
        _emit 0x44
        _emit 0x24
        _emit 0x00
        mov al, byte ptr [lap_class_data_007218ee]
        push edi
        mov dword ptr [esp + 08h], ecx
        mov byte ptr [esp + 0eh], al
        lea edi, [esp + 04h]
        or ecx, -01h
        xor eax, eax
        mov word ptr [esp + 0ch], dx
        repne scasb
        mov edx, dword ptr [esp + 014h]
        not ecx
        dec ecx
        push ecx
        lea ecx, [esp + 08h]
        push ecx
        push edx
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 0ch
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        add esp, 0ch
        _emit 0xc3
    }
}
// Main 00413500, 77 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_write_html_row_opener_00413500(std::uint32_t , std::uint32_t ) {
    __asm {
        mov eax, dword ptr [esp + 08h]
        sub esp, 040h
        test eax, eax
        jne lap_label_00413510
        mov eax, offset lap_class_data_0072194c
    lap_label_00413510:
        push edi
        push eax
        lea eax, [esp + 08h]
        push offset lap_class_data_00721954
        push eax
        call lap_class_provider_006c4f81
        lea edi, [esp + 010h]
        or ecx, -01h
        xor eax, eax
        mov edx, dword ptr [esp + 054h]
        repne scasb
        not ecx
        dec ecx
        push ecx
        lea ecx, [esp + 014h]
        push ecx
        push edx
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 018h
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        add esp, 040h
        _emit 0xc3
    }
}
// Main 00413550, 67 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_write_html_row_terminator_00413550(std::uint32_t ) {
    __asm {
        sub esp, 08h
        mov eax, dword ptr [lap_class_data_00721970]
        mov ecx, dword ptr [lap_class_data_00721974]
        push edi
        mov dword ptr [esp + 04h], eax
        mov dword ptr [esp + 08h], ecx
        lea edi, [esp + 04h]
        or ecx, -01h
        xor eax, eax
        repne scasb
        mov eax, dword ptr [esp + 010h]
        lea edx, [esp + 04h]
        not ecx
        dec ecx
        push ecx
        push edx
        push eax
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 0ch
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        add esp, 08h
        _emit 0xc3
    }
}
// Main 004136F0, 318 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_write_html_cell_004136f0(std::uint32_t , std::uint32_t , std::uint32_t , ...) {
    __asm {
        sub esp, 0200h
        mov al, byte ptr [lap_class_data_0076acee]
        push ebx
        push ebp
        push esi
        push edi
        mov byte ptr [esp + 010h], al
        mov ecx, 07fh
        xor eax, eax
        lea edi, [esp + 011h]
        rep stosd
        stosw
        stosb
        mov eax, dword ptr [esp + 0218h]
        test eax, eax
        jne lap_label_00413723
        mov eax, offset lap_class_data_007219d8
    lap_label_00413723:
        push eax
        lea ecx, [esp + 014h]
        push offset lap_class_data_007219e0
        push ecx
        call lap_class_provider_006c4f81
        lea edi, [esp + 01ch]
        or ecx, -01h
        xor eax, eax
        mov ebp, dword ptr [esp + 0220h]
        repne scasb
        not ecx
        dec ecx
        lea edx, [esp + 01ch]
        push ecx
        push edx
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 018h
        test eax, eax
        jne lap_label_00413768
    lap_label_0041375b:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 0200h
        _emit 0xc3
    lap_label_00413768:
        mov esi, dword ptr [esp + 021ch]
        mov al, 01h
        test esi, esi
        je lap_label_004137f1
        lea ebx, [esp + 021ch]
    lap_label_0041377c:
        test al, al
        jne lap_label_004137b0
        lea eax, [esp + 010h]
        push offset lap_class_data_00721a00
        push eax
        call lap_class_provider_006c4f81
        lea edi, [esp + 018h]
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        lea ecx, [esp + 01ch]
        push ecx
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 014h
        test eax, eax
        je lap_label_0041375b
    lap_label_004137b0:
        push esi
        lea edx, [esp + 014h]
        push offset lap_class_data_00721a08
        push edx
        call lap_class_provider_006c4f81
        lea edi, [esp + 01ch]
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        lea eax, [esp + 01ch]
        push ecx
        push eax
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 018h
        test eax, eax
        je lap_label_0041375b
        mov esi, dword ptr [ebx + 04h]
        add ebx, 04h
        xor al, al
        test esi, esi
        jne lap_label_0041377c
    lap_label_004137f1:
        lea ecx, [esp + 010h]
        push offset lap_class_data_00721a10
        push ecx
        call lap_class_provider_006c4f81
        lea edi, [esp + 018h]
        or ecx, -01h
        xor eax, eax
        lea edx, [esp + 018h]
        repne scasb
        not ecx
        dec ecx
        push ecx
        push edx
        push ebp
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 014h
        neg eax
        pop edi
        pop esi
        sbb eax, eax
        pop ebp
        neg eax
        pop ebx
        add esp, 0200h
        _emit 0xc3
    }
}
// Main 00412EA0, 65 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0(std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        mov eax, dword ptr [lap_class_data_0076acdc]
        push esi
        mov esi, dword ptr [esp + 010h]
        push edi
        mov edi, dword ptr [esp + 010h]
        push eax
        push esi
        push edi
        call lap_class_provider_005f75c0
        mov ecx, dword ptr [lap_class_data_0076ace0]
        mov dword ptr [lap_class_data_0076acdc], eax
        push ecx
        push esi
        push edi
        call lap_class_provider_005f75c0
        mov edx, dword ptr [esp + 024h]
        push esi
        push edi
        push edx
        mov dword ptr [lap_class_data_0076ace0], eax
        call lap_class_provider_005cfd2c
        add esp, 024h
        pop edi
        pop esi
        _emit 0xc3
    }
}
// Main 004132D0, 141 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_write_html_table_opener_004132d0(std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        sub esp, 0200h
        mov al, byte ptr [lap_class_data_0076ace9]
        push edi
        mov byte ptr [esp + 04h], al
        mov ecx, 07fh
        xor eax, eax
        lea edi, [esp + 05h]
        rep stosd
        stosw
        stosb
        mov eax, dword ptr [esp + 0214h]
        test eax, eax
        mov ecx, eax
        jne lap_label_00413302
        mov ecx, offset lap_class_data_0076acea
    lap_label_00413302:
        mov eax, dword ptr [esp + 020ch]
        test eax, eax
        jne lap_label_00413312
        mov eax, offset lap_class_data_007218dc
    lap_label_00413312:
        push ecx
        mov ecx, dword ptr [esp + 0214h]
        push eax
        push ecx
        lea edx, [esp + 010h]
        push offset lap_class_data_006eca68
        push edx
        call lap_class_provider_006c4f81
        lea edi, [esp + 018h]
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        lea eax, [esp + 018h]
        push ecx
        mov ecx, dword ptr [esp + 0220h]
        push eax
        push ecx
        call lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0
        add esp, 020h
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        add esp, 0200h
        _emit 0xc3
    }
}
}
