#include "lap_time_class.h"
namespace nr2003::menus {
// Main 0048CEB0, 69 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_three_stage_formatted_report_export_0048ceb0(void* , void*, std::uint32_t ) {
    __asm {
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esp + 0ch]
        mov eax, dword ptr [esi + 08h]
        push eax
        push edi
        call lap_class_write_localized_report_heading_0048cf00
        cmp eax, 01h
        je lap_label_0048cece
        pop edi
        xor eax, eax
        pop esi
        ret 04h
    lap_label_0048cece:
        push edi
        mov ecx, esi
        call lap_class_write_snapshot_table_0048d030
        cmp eax, 01h
        je lap_label_0048cee2
        pop edi
        xor eax, eax
        pop esi
        ret 04h
    lap_label_0048cee2:
        push edi
        mov ecx, esi
        call lap_class_write_flagged_session_description_0048d2a0
        dec eax
        pop edi
        neg eax
        sbb eax, eax
        pop esi
        inc eax
        ret 04h
    }
}
// Main 0048CF00, 283 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __stdcall lap_class_write_localized_report_heading_0048cf00(std::uint32_t , std::uint32_t ) {
    __asm {
        sub esp, 0250h
        mov ax, word ptr [lap_class_data_008c5f38]
        push esi
        push edi
        mov word ptr [esp + 058h], ax
        mov ecx, 07fh
        xor eax, eax
        lea edi, [esp + 05ah]
        mov esi, dword ptr [esp + 025ch]
        rep stosd
        mov cl, byte ptr [lap_class_data_008c5f3a]
        push esi
        stosw
        mov byte ptr [esp + 0ch], cl
        mov ecx, 013h
        xor eax, eax
        lea edi, [esp + 0dh]
        rep stosd
        stosw
        stosb
        call lap_class_write_html_heading_terminator_00413280
        add esp, 04h
        test eax, eax
        jne lap_label_0048cf5b
        pop edi
        pop esi
        add esp, 0250h
        ret 08h
    lap_label_0048cf5b:
        mov edx, dword ptr [esp + 0260h]
        xor eax, eax
        lea ecx, [edx - 049a6h]
        cmp ecx, 04h
        ja lap_label_0048cf97
        jmp dword ptr [4*ecx + lap_class_data_0048d01c]
        mov eax, 0528eh
        jmp lap_label_0048cf97
        mov eax, 0528ah
        jmp lap_label_0048cf97
        mov eax, 0528ch
        jmp lap_label_0048cf97
        mov eax, 0528bh
        jmp lap_label_0048cf97
        mov eax, 0528dh
    lap_label_0048cf97:
        lea ecx, [esp + 058h]
        push 0100h
        push ecx
        push eax
        mov ecx, offset lap_class_data_00f72794
        call lap_class_provider_005f9730
        lea edx, [esp + 058h]
        lea eax, [esp + 08h]
        push edx
        push offset lap_class_data_0073c12c
        push eax
        call lap_class_provider_006c4f81
        lea ecx, [esp + 014h]
        lea edx, [esp + 064h]
        push ecx
        push 0100h
        push edx
        push 0526fh
        push offset lap_class_data_00f72794
        call lap_class_provider_005f9900
        lea eax, [esp + 078h]
        push 00h
        push eax
        push 03h
        push 00h
        push esi
        call lap_class_write_html_heading_00413130
        add esp, 034h
        test eax, eax
        jne lap_label_0048d001
        pop edi
        pop esi
        add esp, 0250h
        ret 08h
    lap_label_0048d001:
        push esi
        call lap_class_write_html_heading_terminator_00413280
        add esp, 04h
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        pop esi
        add esp, 0250h
        ret 08h
    }
}
// Main 0048D030, 184 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_write_snapshot_table_0048d030(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, 0180ch
        call lap_class_provider_006c5af0
        push ebx
        push ebp
        mov ebp, dword ptr [esp + 01818h]
        push esi
        push edi
        push 00h
        push 02h
        push 00h
        push ebp
        mov esi, ecx
        call lap_class_write_html_table_opener_004132d0
        add esp, 010h
        test eax, eax
        je lap_label_0048d0d9
        push ebp
        mov ecx, esi
        call lap_class_write_table_header_0048d0f0
        test eax, eax
        je lap_label_0048d0d9
        mov cl, byte ptr [lap_class_data_008c5f30]
        mov eax, dword ptr [esi]
        lea edx, [esp + 010h]
        push ecx
        push edx
        mov ecx, esi
        call dword ptr [eax + 028h]
        mov eax, dword ptr [esp + 010h]
        xor ebx, ebx
        test eax, eax
        jle lap_label_0048d0a0
        lea edi, [esp + 01ch]
    lap_label_0048d087:
        push edi
        push ebp
        mov ecx, esi
        call lap_class_write_one_snapshot_row_0048d1b0
        test eax, eax
        je lap_label_0048d0d9
        mov eax, dword ptr [esp + 010h]
        inc ebx
        add edi, 0ch
        cmp ebx, eax
        jl lap_label_0048d087
    lap_label_0048d0a0:
        push ebp
        call lap_class_write_html_document_terminator_00413360
        add esp, 04h
        test eax, eax
        je lap_label_0048d0d9
        push ebp
        call lap_class_write_html_heading_terminator_00413280
        add esp, 04h
        test eax, eax
        je lap_label_0048d0d9
        push ebp
        call lap_class_write_html_heading_terminator_00413280
        add esp, 04h
        test eax, eax
        je lap_label_0048d0d9
        pop edi
        pop esi
        pop ebp
        mov eax, 01h
        pop ebx
        add esp, 0180ch
        ret 04h
    lap_label_0048d0d9:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 0180ch
        ret 04h
    }
}
// Main 0048D0F0, 178 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __stdcall lap_class_write_table_header_0048d0f0(std::uint32_t ) {
    __asm {
        sub esp, 0200h
        push esi
        mov esi, dword ptr [esp + 0208h]
        push 00h
        push esi
        call lap_class_write_html_row_opener_00413500
        add esp, 08h
        test eax, eax
        jne lap_label_0048d117
        pop esi
        add esp, 0200h
        ret 04h
    lap_label_0048d117:
        lea eax, [esp + 04h]
        push 0100h
        push eax
        push 05295h
        mov ecx, offset lap_class_data_00f72794
        call lap_class_provider_005f9730
        lea ecx, [esp + 04h]
        push 00h
        push ecx
        push 00h
        push esi
        call lap_class_write_html_cell_004136f0
        add esp, 010h
        test eax, eax
        jne lap_label_0048d150
        pop esi
        add esp, 0200h
        ret 04h
    lap_label_0048d150:
        lea edx, [esp + 04h]
        push 0100h
        push edx
        push 05296h
        mov ecx, offset lap_class_data_00f72794
        call lap_class_provider_005f9730
        lea eax, [esp + 04h]
        push 00h
        push eax
        push 00h
        push esi
        call lap_class_write_html_cell_004136f0
        add esp, 010h
        test eax, eax
        jne lap_label_0048d189
        pop esi
        add esp, 0200h
        ret 04h
    lap_label_0048d189:
        push esi
        call lap_class_write_html_row_terminator_00413550
        add esp, 04h
        neg eax
        sbb eax, eax
        pop esi
        neg eax
        add esp, 0200h
        ret 04h
    }
}
// Main 0048D1B0, 225 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __stdcall lap_class_write_one_snapshot_row_0048d1b0(std::uint32_t , std::uint32_t ) {
    __asm {
        sub esp, 028h
        push ebx
        push esi
        mov esi, dword ptr [esp + 038h]
        push edi
        mov edi, dword ptr [esi]
        cmp edi, 0200h
        jae lap_label_0048d283
        mov ebx, dword ptr [esp + 038h]
        push 00h
        push ebx
        call lap_class_write_html_row_opener_00413500
        add esp, 08h
        test eax, eax
        jne lap_label_0048d1e4
        pop edi
        pop esi
        pop ebx
        add esp, 028h
        ret 08h
    lap_label_0048d1e4:
        inc edi
        lea eax, [esp + 0ch]
        push edi
        push offset lap_class_data_0073c130
        push eax
        call lap_class_provider_006c5990
        lea ecx, [esp + 018h]
        push 00h
        push ecx
        push 00h
        push ebx
        call lap_class_write_html_cell_004136f0
        add esp, 01ch
        test eax, eax
        jne lap_label_0048d214
        pop edi
        pop esi
        pop ebx
        add esp, 028h
        ret 08h
    lap_label_0048d214:
        mov eax, dword ptr [esi + 04h]
        test eax, eax
        jne lap_label_0048d224
        cmp dword ptr [esi + 08h], 0bff00000h
        je lap_label_0048d252
    lap_label_0048d224:
        cmp dword ptr [esi + 04h], 0d1eb851fh
        jne lap_label_0048d236
        cmp dword ptr [esi + 08h], 041106249h
        je lap_label_0048d252
    lap_label_0048d236:
        mov edx, dword ptr [esi + 08h]
        mov eax, dword ptr [esi + 04h]
        push edx
        push eax
        lea ecx, [esp + 014h]
        push offset lap_class_data_0073c138
        push ecx
        call lap_class_provider_006c5990
        add esp, 010h
        jmp lap_label_0048d264
    lap_label_0048d252:
        lea edx, [esp + 0ch]
        push offset lap_class_data_0073c140
        push edx
        call lap_class_provider_006c5990
        add esp, 08h
    lap_label_0048d264:
        lea eax, [esp + 0ch]
        push 00h
        push eax
        push 00h
        push ebx
        call lap_class_write_html_cell_004136f0
        add esp, 010h
        test eax, eax
        jne lap_label_0048d283
        pop edi
        pop esi
        pop ebx
        add esp, 028h
        ret 08h
    lap_label_0048d283:
        pop edi
        pop esi
        mov eax, 01h
        pop ebx
        add esp, 028h
        ret 08h
    }
}
// Main 0048D2A0, 554 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_write_flagged_session_description_0048d2a0(void* , void*, std::uint32_t ) {
    __asm {
        sub esp, 0340h
        mov ax, word ptr [lap_class_data_008c5f3c]
        push esi
        push edi
        mov esi, ecx
        mov word ptr [esp + 0148h], ax
        mov ecx, 07fh
        xor eax, eax
        lea edi, [esp + 014ah]
        rep stosd
        mov cl, byte ptr [lap_class_data_008c5f3e]
        mov dl, byte ptr [lap_class_data_008c5f3f]
        stosw
        mov byte ptr [esp + 08h], cl
        mov ecx, 013h
        xor eax, eax
        lea edi, [esp + 09h]
        rep stosd
        stosw
        stosb
        mov ecx, 013h
        xor eax, eax
        lea edi, [esp + 0a9h]
        mov byte ptr [esp + 0a8h], dl
        rep stosd
        stosw
        stosb
        mov al, byte ptr [lap_class_data_008c5f40]
        mov ecx, 013h
        mov byte ptr [esp + 058h], al
        xor eax, eax
        lea edi, [esp + 059h]
        rep stosd
        mov cl, byte ptr [lap_class_data_008c5f41]
        stosw
        stosb
        mov byte ptr [esp + 0f8h], cl
        mov ecx, 013h
        xor eax, eax
        lea edi, [esp + 0f9h]
        rep stosd
        stosw
        stosb
        mov al, byte ptr [esi + 02097h]
        mov edi, dword ptr [esp + 034ch]
        test al, al
        je lap_label_0048d4b0
        mov eax, dword ptr [esi + 02093h]
        cmp eax, 03h
        ja lap_label_0048d389
        jmp dword ptr [4*eax + lap_class_data_0048d4cc]
        lea edx, [esp + 08h]
        push 050h
        push edx
        jmp lap_label_0048d390
        lea ecx, [esp + 08h]
        push 050h
        push ecx
        push 04877h
        jmp lap_label_0048d395
        lea edx, [esp + 08h]
        push 050h
        push edx
        push 04879h
        jmp lap_label_0048d395
    lap_label_0048d389:
        lea eax, [esp + 08h]
        push 050h
        push eax
    lap_label_0048d390:
        push 04876h
    lap_label_0048d395:
        push offset lap_class_data_00f72794
        call lap_class_byte_localized_formatter_005f99e0
        fld dword ptr [esi + 02077h]
        add esp, 010h
        lea ecx, [esp + 0148h]
        push 00h
        sub esp, 08h
        fstp qword ptr [esp]
        push 050h
        push ecx
        call lap_class_localized_duration_unit_formatting_004354d0
        lea edx, [esp + 015ch]
        lea eax, [esp + 0bch]
        push edx
        push offset lap_class_data_0073c148
        push eax
        call lap_class_provider_006c4f81
        fld dword ptr [esi + 0207fh]
        add esp, 020h
        lea ecx, [esp + 0148h]
        push 00h
        sub esp, 08h
        fstp qword ptr [esp]
        push 050h
        push ecx
        call lap_class_localized_normalized_compass_direction_004355b0
        lea edx, [esp + 015ch]
        lea eax, [esp + 06ch]
        push edx
        push offset lap_class_data_0073c14c
        push eax
        call lap_class_provider_006c4f81
        fld dword ptr [esi + 02083h]
        add esp, 020h
        lea ecx, [esp + 0148h]
        push 00h
        push 01h
        push 00h
        sub esp, 08h
        fstp qword ptr [esp]
        push 050h
        push ecx
        call lap_class_provider_00435150
        lea edx, [esp + 0164h]
        lea eax, [esp + 0114h]
        push edx
        push offset lap_class_data_0073c150
        push eax
        call lap_class_provider_006c4f81
        lea ecx, [esp + 0120h]
        lea edx, [esp + 080h]
        push ecx
        lea eax, [esp + 0d4h]
        push edx
        lea ecx, [esp + 038h]
        push eax
        push ecx
        lea edx, [esp + 0180h]
        push 0100h
        push edx
        push 05274h
        push offset lap_class_data_00f72794
        call lap_class_provider_005f9900
        add esp, 048h
        lea eax, [esp + 0148h]
        push 00h
        push eax
        push 03h
        push 00h
        push edi
        call lap_class_write_html_heading_00413130
        add esp, 014h
        test eax, eax
        jne lap_label_0048d4b0
        pop edi
        pop esi
        add esp, 0340h
        ret 04h
    lap_label_0048d4b0:
        push edi
        call lap_class_write_html_heading_terminator_00413280
        add esp, 04h
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        pop esi
        add esp, 0340h
        ret 04h
    }
}
// Main 0048C700, 335 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_write_aggregate_report_and_dispatch_current_child_expor_0048c700(void* , void*, std::uint32_t ) {
    __asm {
        sub esp, 0250h
        mov ax, word ptr [lap_class_data_008c5f32]
        push ebx
        push esi
        push edi
        mov ebx, ecx
        mov word ptr [esp + 05ch], ax
        mov ecx, 07fh
        xor eax, eax
        lea edi, [esp + 05eh]
        lea edx, [esp + 05ch]
        rep stosd
        mov cl, byte ptr [lap_class_data_008c5f34]
        push 0100h
        stosw
        mov byte ptr [esp + 010h], cl
        mov ecx, 013h
        xor eax, eax
        lea edi, [esp + 011h]
        rep stosd
        stosw
        push edx
        push 05294h
        mov ecx, offset lap_class_data_00f72794
        stosb
        call lap_class_provider_005f9730
        mov esi, dword ptr [esp + 0260h]
        lea eax, [esp + 05ch]
        push 00h
        push eax
        push 01h
        push 00h
        push esi
        call lap_class_write_html_heading_00413130
        add esp, 014h
        test eax, eax
        jne lap_label_0048c783
        pop edi
        pop esi
        pop ebx
        add esp, 0250h
        ret 04h
    lap_label_0048c783:
        push offset lap_class_data_00bddd40
        lea ecx, [esp + 060h]
        push 0100h
        push ecx
        push 0526dh
        push offset lap_class_data_00f72794
        call lap_class_provider_005f9900
        lea edx, [esp + 070h]
        push 00h
        push edx
        push 03h
        push 00h
        push esi
        call lap_class_write_html_heading_00413130
        add esp, 028h
        test eax, eax
        jne lap_label_0048c7c5
        pop edi
        pop esi
        pop ebx
        add esp, 0250h
        ret 04h
    lap_label_0048c7c5:
        push 00h
        call worker_clock_006c5825
        push eax
        lea eax, [esp + 064h]
        push 0100h
        push eax
        call lap_class_localized_report_date_formatter_00434ed0
        lea ecx, [esp + 06ch]
        lea edx, [esp + 01ch]
        push ecx
        push offset lap_class_data_0073c0d8
        push edx
        call lap_class_provider_006c4f81
        lea eax, [esp + 028h]
        lea ecx, [esp + 078h]
        push eax
        push 0100h
        push ecx
        push 0526eh
        push offset lap_class_data_00f72794
        call lap_class_provider_005f9900
        lea edx, [esp + 08ch]
        push 00h
        push edx
        push 03h
        push 00h
        push esi
        call lap_class_write_html_heading_00413130
        add esp, 044h
        test eax, eax
        jne lap_label_0048c835
        pop edi
        pop esi
        pop ebx
        add esp, 0250h
        ret 04h
    lap_label_0048c835:
        mov eax, dword ptr [ebx]
        push esi
        mov ecx, ebx
        call dword ptr [eax + 044h]
        neg eax
        sbb eax, eax
        pop edi
        pop esi
        pop ebx
        neg eax
        add esp, 0250h
        ret 04h
    }
}
}
