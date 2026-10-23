#include "lap_time_menu.h"
#include "menu_column_commands.h"
#include "layout_column_row_selection.h"
#include "layout_column_row_insert.h"
#include "layout_column_cells.h"
#include "layout_controls.h"
#include "layout_text_methods.h"
#include "layout_multiline.h"
#include "window_dialogs.h"
#include "audio_backend_dispatch.h"
#include "../core/crt_formatted_output.h"
#include "../core/crt_heap_startup.h"
#include "../core/application.h"
#include "../core/task_clock_math.h"
#include "../core/game_server_session_advance.h"
#include "../physics/track_initialization.h"
#include <windows.h>
namespace nr2003::menus {
using nr2003::core::ftol_006c5018;
// Preserve native published buffers, public words, and pending call packets.
// Main 0048C850..0048C8FD.
__declspec(naked) std::uint32_t __fastcall initialize_lap_time_menu_0048c850(void*, void*, void*) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esp + 010h]
        push offset lap_time_view_0073c0dc
        lea	eax, [esi + 0dh]
        mov	ecx, edi
        push	eax
        call find_lap_time_columns_005fbd30
        test	al, al
        je	loc_0048c8f6
        lea	ecx, [esi + 011h]
        push offset lap_time_view_0073c0e8
        push	ecx
        mov	ecx, edi
        call find_lap_time_group_005fbce0
        test	al, al
        je	loc_0048c8f6
        lea	ebx, [esi + 019h]
        push offset lap_time_view_0073c0f4
        push	ebx
        mov	ecx, edi
        call find_dialog_button_005fbdd0
        test	al, al
        je	loc_0048c8f6
        lea	edx, [esi + 015h]
        push offset lap_time_view_0073c104
        push	edx
        mov	ecx, edi
        call find_dialog_file_list_005fc260
        test	al, al
        je	loc_0048c8f6
        lea	eax, [esi + 04h]
        push offset lap_time_view_0073c0c8
        push	eax
        mov	ecx, edi
        call find_dialog_title_005fbf80
        test	al, al
        je	loc_0048c8f6
        call lap_time_display_mode_00443140
        mov	ecx, dword ptr [ebx]
        test	eax, eax
        jne	loc_0048c8d3
        push	049b3h
        jmp loc_0048c8d8
    loc_0048c8d3:
        push	049b4h
    loc_0048c8d8:
        call set_lap_time_title_0060bfa0
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 08h]
        mov	eax, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [eax + 010h]
        pop	edi
        pop	esi
        mov	eax, 01h
        pop	ebx
        ret	04h
    loc_0048c8f6:
        pop	edi
        pop	esi
        xor	eax, eax
        pop	ebx
        ret	04h
    }
}
// Main 0048CB90..0048CD3A.
__declspec(naked) std::uint32_t __fastcall update_lap_time_menu_0048cb90(void*, void*, void*) {
    __asm {
        push	ebp
        mov	ebp, esp
        and	esp, -08h
        sub	esp, 03ch
        mov	edx, dword ptr [ecx + 0dh]
        push	ebx
        push	esi
        push	edi
        test	edx, edx
        mov	dword ptr [esp + 0ch], ecx
        je	loc_0048cd32
        mov	ebx, dword ptr [ebp + 08h]
        mov	esi, dword ptr [ebx]
        test	esi, esi
        mov	dword ptr [esp + 014h], esi
        jl	loc_0048cd32
        cmp	esi, 0200h
        jge	loc_0048cd32
        mov	ax, word ptr [lap_time_view_008c5f36]
        mov	ecx, 09h
        mov	word ptr [esp + 020h], ax
        xor	eax, eax
        lea	edi, [esp + 022h]
        rep stosd
        mov	ecx, edx
        stosw
        call column_control_row_count_006090a0
        cmp	esi, eax
        mov	dword ptr [esp + 010h], esi
        jg	loc_0048cbf5
        mov	dword ptr [esp + 010h], eax
    loc_0048cbf5:
        mov	eax, dword ptr [esp + 010h]
        xor	esi, esi
        test	eax, eax
        jle	loc_0048cd32
        add	ebx, 0ch
    loc_0048cc06:
        mov	ecx, dword ptr [esp + 0ch]
        mov	edi, dword ptr [ecx + 0dh]
        mov	ecx, edi
        call column_control_row_count_006090a0
        cmp	esi, eax
        jl	loc_0048cc1f
        mov	ecx, edi
        call append_column_control_row_00608f60
    loc_0048cc1f:
        cmp	esi, dword ptr [esp + 014h]
        jge	loc_0048cd18
        mov	eax, dword ptr [ebx]
        cmp	eax, 0200h
        jae	loc_0048cd18
        mov	edi, dword ptr [esp + 0ch]
        inc	eax
        push	eax
        push	esi
        mov	ecx, edi
        call set_lap_time_number_0048cd80
        mov	edx, dword ptr [ebx + 04h]
        mov	eax, dword ptr [ebx + 08h]
        mov	dword ptr [esp + 018h], edx
        mov	dword ptr [esp + 01ch], eax
        fld	qword ptr [esp + 018h]
        fcomp	qword ptr [lap_time_view_006ea4b8]
        fnstsw	ax
        test	ah, 044h
        jnp	loc_0048ccc1
        fld	qword ptr [esp + 018h]
        fcomp	qword ptr [lap_time_view_006f0ee8]
        fnstsw	ax
        test	ah, 044h
        jnp	loc_0048ccc1
        call lap_time_display_mode_00443140
        test	eax, eax
        jne	loc_0048cc9a
        mov	ecx, dword ptr [esp + 01ch]
        mov	edx, dword ptr [esp + 018h]
        push	03h
        push	ecx
        push	edx
        lea	eax, [esp + 02ch]
        push	014h
        push	eax
        call format_lap_duration_00434cf0
        add	esp, 014h
        jmp loc_0048ccd3
    loc_0048cc9a:
        fld	dword ptr [lap_time_view_00bddf2c]
        fdiv	qword ptr [esp + 018h]
        push	00h
        push	01h
        push	03h
        lea	ecx, [esp + 02ch]
        sub	esp, 08h
        fstp	qword ptr [esp]
        push	014h
        push	ecx
        call format_lap_speed_00435150
        add	esp, 01ch
        jmp loc_0048ccd3
    loc_0048ccc1:
        lea	edx, [esp + 020h]
        push offset lap_time_view_0073c114
        push	edx
        call core::format_wide_006c5990
        add	esp, 08h
    loc_0048ccd3:
        lea	eax, [esp + 020h]
        mov	ecx, edi
        push	eax
        push	esi
        call set_lap_time_text_0048cdc0
        fld	qword ptr [esp + 018h]
        fcomp	qword ptr [lap_time_view_006ea4b8]
        fnstsw	ax
        test	ah, 044h
        jnp	loc_0048cd0e
        mov	ecx, dword ptr [ebp + 08h]
        fld	qword ptr [esp + 018h]
        fcomp	qword ptr [ecx + 04h]
        fnstsw	ax
        and	eax, 04100h
        je	loc_0048cd0e
        push	esi
        mov	ecx, edi
        call enable_menu_column_row_0048ce50
        jmp loc_0048cd22
    loc_0048cd0e:
        push	esi
        mov	ecx, edi
        call disable_menu_column_row_0048ce80
        jmp loc_0048cd22
    loc_0048cd18:
        mov	ecx, dword ptr [esp + 0ch]
        push	esi
        call clear_menu_column_row_0048cde0
    loc_0048cd22:
        mov	eax, dword ptr [esp + 010h]
        inc	esi
        add	ebx, 0ch
        cmp	esi, eax
        jl	loc_0048cc06
    loc_0048cd32:
        pop	edi
        pop	esi
        pop	ebx
        mov	esp, ebp
        pop	ebp
        ret	04h
    }
}
// Main 0048CD80..0048CDBB.
__declspec(naked) std::uint32_t __fastcall set_lap_time_number_0048cd80(void*, void*, std::int32_t, std::uint32_t) {
    __asm {
        sub	esp, 010h
        push	esi
        mov	esi, dword ptr [ecx + 0dh]
        test	esi, esi
        je	loc_0048cdb5
        mov	eax, dword ptr [esp + 01ch]
        lea	ecx, [esp + 04h]
        push	eax
        push offset lap_time_view_0073c11c
        push	ecx
        call core::format_wide_006c5990
        mov	eax, dword ptr [esp + 024h]
        add	esp, 0ch
        lea	edx, [esp + 04h]
        mov	ecx, esi
        push	edx
        push	00h
        push	eax
        call set_column_cell_default_00608e50
    loc_0048cdb5:
        pop	esi
        add	esp, 010h
        ret	08h
    }
}
// Main 0048CDC0..0048CDDA.
__declspec(naked) std::uint32_t __fastcall set_lap_time_text_0048cdc0(void*, void*, std::int32_t, const std::uint16_t*) {
    __asm {
        mov	ecx, dword ptr [ecx + 0dh]
        test	ecx, ecx
        je	loc_0048cdd8
        mov	eax, dword ptr [esp + 08h]
        mov	edx, dword ptr [esp + 04h]
        push	eax
        push	01h
        push	edx
        call set_column_cell_default_00608e50
    loc_0048cdd8:
        ret	08h
    }
}
// Main 004E2FD0..004E3008.
__declspec(naked) std::uint32_t __fastcall reset_lap_time_menu_004e2fd0(void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, ecx
        call clear_menu_column_rows_0048ce20
        mov	esi, dword ptr [edi + 0dh]
        test	esi, esi
        je	loc_004e2fff
        mov	ecx, esi
        call column_control_row_count_006090a0
        test	eax, eax
        jle	loc_004e2fff
    loc_004e2feb:
        push	00h
        mov	ecx, esi
        call remove_column_control_row_00608f80
        mov	ecx, esi
        call column_control_row_count_006090a0
        test	eax, eax
        jg	loc_004e2feb
    loc_004e2fff:
        mov	byte ptr [edi + 02076h], 00h
        pop	edi
        pop	esi
        _emit 0xC3
    }
}
// Main 005FBCE0..005FBD27.
__declspec(naked) std::uint8_t __fastcall find_lap_time_group_005fbce0(void*, void*, void**, const char*) {
    __asm {
        mov	eax, dword ptr [esp + 08h]
        mov	ecx, dword ptr [ecx + 029h]
        push	esi
        push	eax
        push	ecx
        call find_layout_record_0060e070
        add	esp, 08h
        test	eax, eax
        je	loc_005fbd18
        mov	esi, dword ptr [eax + 046dh]
        test	esi, esi
        je	loc_005fbd18
        mov	ecx, esi
        call layout_control_kind_00609e80
        cmp	eax, 016h
        jne	loc_005fbd18
        mov	edx, dword ptr [esp + 08h]
        mov	al, 01h
        mov	dword ptr [edx], esi
        pop	esi
        ret	08h
    loc_005fbd18:
        mov	eax, dword ptr [esp + 08h]
        pop	esi
        mov	dword ptr [eax], 00h
        xor	al, al
        ret	08h
    }
}
// Main 005FBD30..005FBD77.
__declspec(naked) std::uint8_t __fastcall find_lap_time_columns_005fbd30(void*, void*, void**, const char*) {
    __asm {
        mov	eax, dword ptr [esp + 08h]
        mov	ecx, dword ptr [ecx + 029h]
        push	esi
        push	eax
        push	ecx
        call find_layout_record_0060e070
        add	esp, 08h
        test	eax, eax
        je	loc_005fbd68
        mov	esi, dword ptr [eax + 046dh]
        test	esi, esi
        je	loc_005fbd68
        mov	ecx, esi
        call layout_control_kind_00609e80
        cmp	eax, 013h
        jne	loc_005fbd68
        mov	edx, dword ptr [esp + 08h]
        mov	al, 01h
        mov	dword ptr [edx], esi
        pop	esi
        ret	08h
    loc_005fbd68:
        mov	eax, dword ptr [esp + 08h]
        pop	esi
        mov	dword ptr [eax], 00h
        xor	al, al
        ret	08h
    }
}
// Main 0060BFA0..0060BFAA.
__declspec(naked) std::uint32_t __fastcall set_lap_time_title_0060bfa0(void*, void*, std::uint32_t) {
    __asm {
        mov	ecx, dword ptr [ecx + 01fah]
        mov	eax, dword ptr [ecx]
        jmp	dword ptr [eax + 074h]
    }
}
// Main 004E2F40..004E2F67.
__declspec(naked) std::uint32_t __fastcall hide_lap_time_menu_004e2f40(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	ecx, dword ptr [esi + 04h]
        test	ecx, ecx
        je	loc_004e2f4f
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 04ch]
    loc_004e2f4f:
        mov	ecx, dword ptr [esi + 011h]
        test	ecx, ecx
        je	loc_004e2f5b
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 04ch]
    loc_004e2f5b:
        mov	eax, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [eax + 08h]
        mov	byte ptr [esi + 0ch], 00h
        pop	esi
        _emit 0xC3
    }
}
}

