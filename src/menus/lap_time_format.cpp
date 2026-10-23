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
// Main 00434CF0..00434EC8.
__declspec(naked) std::uint32_t __cdecl format_lap_duration_00434cf0(std::uint16_t*, std::int32_t, double, std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 08h]
        push	ebp
        cmp	eax, 0ch
        jl	loc_00434eba
        mov	ebp, dword ptr [esp + 08h]
        test	ebp, ebp
        je	loc_00434ec7
        fld	qword ptr [esp + 010h]
        fcom	qword ptr [nr::physics::track_constant_006ea4b0]
        fnstsw	ax
        test	ah, 05h
        jp	loc_00434d26
        mov	word ptr [ebp], 02dh
        add	ebp, 02h
        fchs
    loc_00434d26:
        mov	eax, dword ptr [esp + 018h]
        sub	eax, 00h
        je	loc_00434d4b
        dec	eax
        je	loc_00434d45
        dec	eax
        je	loc_00434d3d
        fadd	qword ptr [lap_time_view_006ee6b0]
        jmp loc_00434d4b
    loc_00434d3d:
        fadd	qword ptr [lap_time_view_006ee6a8]
        jmp loc_00434d4b
    loc_00434d45:
        fadd	qword ptr [lap_time_view_006ee6a0]
    loc_00434d4b:
        fld	qword ptr [core::session_advance_time_scale_006ee698]
        fmul	st, st(1)
        push	ebx
        push	esi
        push	edi
        call ftol_006c5018
        mov	esi, eax
        lea	eax, [esi + 4*esi]
        lea	eax, [eax + 4*eax]
        lea	eax, [eax + 8*eax]
        shl	eax, 04h
        mov	dword ptr [esp + 014h], eax
        fild	dword ptr [esp + 014h]
        fsubp	st(1), st
        fld	qword ptr [lap_time_view_006ee690]
        fmul	st, st(1)
        call ftol_006c5018
        mov	edi, eax
        mov	ecx, edi
        shl	ecx, 04h
        sub	ecx, edi
        shl	ecx, 02h
        mov	dword ptr [esp + 014h], ecx
        fild	dword ptr [esp + 014h]
        fsubp	st(1), st
        fld	st(0)
        call ftol_006c5018
        mov	ebx, eax
        mov	dword ptr [esp + 014h], ebx
        fild	dword ptr [esp + 014h]
        fsubr	st, st(1)
        fmul	qword ptr [audio_volume_scale_006ee688]
        call ftol_006c5018
        cmp	esi, 09h
        mov	dword ptr [esp + 014h], eax
        fstp	st(0)
        jg	loc_00434e2e
        test	esi, esi
        jl	loc_00434e2e
        jle	loc_00434dd8
        push	ebx
        push	edi
        push	esi
        push offset lap_time_view_00725d54
        push	ebp
        call core::format_wide_006c5990
        add	esp, 014h
        jmp loc_00434e3e
    loc_00434dd8:
        cmp	edi, 09h
        jle	loc_00434de6
        push	ebx
        push	edi
        push offset lap_time_view_00725d74
        jmp loc_00434e35
    loc_00434de6:
        test	edi, edi
        jle	loc_00434df3
        push	ebx
        push	edi
        push offset lap_time_view_00725d88
        jmp loc_00434e35
    loc_00434df3:
        cmp	ebx, 09h
        jle	loc_00434e09
        push	ebx
        push offset lap_time_view_00725d9c
        push	ebp
        call core::format_wide_006c5990
        add	esp, 0ch
        jmp loc_00434e3e
    loc_00434e09:
        test	ebx, ebx
        jle	loc_00434e1e
        push	ebx
        push offset lap_time_view_00725da8
        push	ebp
        call core::format_wide_006c5990
        add	esp, 0ch
        jmp loc_00434e3e
    loc_00434e1e:
        push offset lap_time_view_00725db4
        push	ebp
        call core::format_wide_006c5990
        add	esp, 08h
        jmp loc_00434e3e
    loc_00434e2e:
        push	ebx
        push	edi
        push offset lap_time_view_00725db8
    loc_00434e35:
        push	ebp
        call core::format_wide_006c5990
        add	esp, 010h
    loc_00434e3e:
        push	ebp
        call layout_text_length_005fa9d0
        add	esp, 04h
        lea	ecx, [ebp + 2*eax]
        mov	eax, dword ptr [esp + 024h]
        pop	edi
        pop	esi
        sub	eax, 00h
        pop	ebx
        je	loc_00434ec7
        dec	eax
        je	loc_00434e96
        dec	eax
        je	loc_00434e72
        mov	edx, dword ptr [esp + 08h]
        push	edx
        push offset lap_time_view_00725dd0
        push	ecx
        call core::format_wide_006c5990
        add	esp, 0ch
        pop	ebp
        _emit 0xC3
    loc_00434e72:
        mov	eax, 066666667h
        imul	dword ptr [esp + 08h]
        sar	edx, 02h
        mov	eax, edx
        shr	eax, 01fh
        add	edx, eax
        push	edx
        push offset lap_time_view_00725ddc
        push	ecx
        call core::format_wide_006c5990
        add	esp, 0ch
        pop	ebp
        _emit 0xC3
    loc_00434e96:
        mov	eax, 051eb851fh
        imul	dword ptr [esp + 08h]
        sar	edx, 05h
        mov	eax, edx
        shr	eax, 01fh
        add	edx, eax
        push	edx
        push offset lap_time_view_00725de8
        push	ecx
        call core::format_wide_006c5990
        add	esp, 0ch
        pop	ebp
        _emit 0xC3
    loc_00434eba:
        mov	eax, dword ptr [esp + 08h]
        test	eax, eax
        je	loc_00434ec7
        mov	word ptr [eax], 00h
    loc_00434ec7:
        pop	ebp
        _emit 0xC3
    }
}
// Main 00435150..004352B6.
__declspec(naked) std::uint32_t __cdecl format_lap_speed_00435150(std::uint16_t*, std::int32_t, double, std::int32_t, std::int32_t, std::uint8_t) {
    __asm {
        sub	esp, 0ch
        push	esi
        push	edi
        mov	edi, dword ptr [esp + 01ch]
        cmp	edi, 014h
        jl	loc_004352a4
        mov	esi, dword ptr [esp + 018h]
        test	esi, esi
        je	loc_004352b1
        mov	al, byte ptr [lap_time_view_008947c6]
        xor	ecx, ecx
        mov	dword ptr [esp + 09h], ecx
        mov	byte ptr [esp + 08h], al
        mov	dword ptr [esp + 0dh], ecx
        mov	byte ptr [esp + 011h], cl
        call lap_time_units_004430c0
        test	eax, eax
        mov	al, byte ptr [esp + 030h]
        je	loc_0043521d
        test	al, al
        je	loc_004351b5
        mov	edx, dword ptr [esp + 024h]
        mov	eax, dword ptr [esp + 020h]
        mov	ecx, dword ptr [esp + 028h]
        push	edx
        push	eax
        push	ecx
        lea	edx, [esp + 014h]
        push offset lap_time_view_00725e64
        push	edx
        jmp loc_004351d4
    loc_004351b5:
        fld	qword ptr [esp + 020h]
        fmul	qword ptr [lap_time_view_006ee6c0]
        mov	eax, dword ptr [esp + 028h]
        sub	esp, 08h
        lea	ecx, [esp + 010h]
        fstp	qword ptr [esp]
        push	eax
        push offset lap_time_view_00725e6c
        push	ecx
    loc_004351d4:
        call core::format_006c4f81
        mov	eax, dword ptr [esp + 040h]
        add	esp, 014h
        cmp	eax, 01h
        jne	loc_00435204
        lea	edx, [esp + 08h]
        push	edx
        push	edi
        push	esi
        push	0290ch
        push offset layout_text_catalog_00f72794
        call format_lap_localized_005f9900
        add	esp, 014h
        pop	edi
        pop	esi
        add	esp, 0ch
        _emit 0xC3
    loc_00435204:
        lea	eax, [esp + 08h]
        push	eax
        push offset lap_time_view_00725e74
        push	esi
        call core::format_wide_006c5990
        add	esp, 0ch
        pop	edi
        pop	esi
        add	esp, 0ch
        _emit 0xC3
    loc_0043521d:
        test	al, al
        je	loc_0043523c
        mov	ecx, dword ptr [esp + 024h]
        mov	edx, dword ptr [esp + 020h]
        mov	eax, dword ptr [esp + 028h]
        push	ecx
        push	edx
        push	eax
        lea	ecx, [esp + 014h]
        push offset lap_time_view_00725e7c
        push	ecx
        jmp loc_0043525b
    loc_0043523c:
        fld	qword ptr [esp + 020h]
        fmul	qword ptr [lap_time_view_006ed6d8]
        mov	edx, dword ptr [esp + 028h]
        sub	esp, 08h
        lea	eax, [esp + 010h]
        fstp	qword ptr [esp]
        push	edx
        push offset lap_time_view_00725e84
        push	eax
    loc_0043525b:
        call core::format_006c4f81
        mov	eax, dword ptr [esp + 040h]
        add	esp, 014h
        cmp	eax, 01h
        jne	loc_0043528b
        lea	ecx, [esp + 08h]
        push	ecx
        push	edi
        push	esi
        push	0290bh
        push offset layout_text_catalog_00f72794
        call format_lap_localized_005f9900
        add	esp, 014h
        pop	edi
        pop	esi
        add	esp, 0ch
        _emit 0xC3
    loc_0043528b:
        lea	edx, [esp + 08h]
        push	edx
        push offset lap_time_view_00725e8c
        push	esi
        call core::format_wide_006c5990
        add	esp, 0ch
        pop	edi
        pop	esi
        add	esp, 0ch
        _emit 0xC3
    loc_004352a4:
        mov	eax, dword ptr [esp + 018h]
        test	eax, eax
        je	loc_004352b1
        mov	word ptr [eax], 00h
    loc_004352b1:
        pop	edi
        pop	esi
        add	esp, 0ch
        _emit 0xC3
    }
}
// Both getters normalize only invalid state values.
std::uint32_t __cdecl lap_time_display_mode_00443140() {
    const auto value = *reinterpret_cast<volatile std::int32_t*>(&lap_time_display_state_00895c84);
    if (value == 1) return 1;
    if (value != 0) *reinterpret_cast<volatile std::int32_t*>(&lap_time_display_state_00895c84) = 0;
    return 0;
}
std::uint32_t __cdecl lap_time_units_004430c0() {
    const auto value = *reinterpret_cast<volatile std::int32_t*>(&lap_time_units_state_00895c74);
    if (value == 1) return 1;
    if (value != 0) *reinterpret_cast<volatile std::int32_t*>(&lap_time_units_state_00895c74) = 0;
    return 0;
}
}
