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
// Main 005F9900..005F99D4.
__declspec(naked) std::uint32_t __cdecl format_lap_localized_005f9900(void*, std::uint32_t, std::uint16_t*, std::uint32_t, ...) {
    __asm {
        mov	eax, 01108h
        call core::crt_stack_probe_006c5af0
        push	ebx
        mov	ebx, dword ptr [esp + 01118h]
        test	ebx, ebx
        push	esi
        jne	loc_005f9922
        pop	esi
        xor	eax, eax
        pop	ebx
        add	esp, 01108h
        _emit 0xC3
    loc_005f9922:
        mov	esi, dword ptr [esp + 01118h]
        test	esi, esi
        jne	loc_005f993e
        mov	word ptr [ebx], si
        pop	esi
        mov	eax, 01h
        pop	ebx
        add	esp, 01108h
        _emit 0xC3
    loc_005f993e:
        mov	eax, dword ptr [esp + 01120h]
        push	edi
        lea	ecx, [esp + 014h]
        push	eax
        push	ecx
        mov	ecx, dword ptr [esp + 01120h]
        push	esi
        xor	edi, edi
        call load_lap_localized_bytes_005f9820
        test	eax, eax
        je	loc_005f99c9
        mov	ecx, dword ptr [esp + 01124h]
        lea	edx, [esp + 01128h]
        lea	eax, [esp + 010h]
        mov	dword ptr [esp + 010h], edx
        dec	ecx
        push	eax
        lea	edx, [esp + 010h]
        push	ecx
        push	edx
        push	edi
        lea	eax, [esp + 024h]
        push	esi
        push	eax
        push	0500h
        call FormatMessageA
        test	eax, eax
        mov	dword ptr [esp + 010h], edi
        jbe	loc_005f99b7
        mov	edx, dword ptr [esp + 0ch]
        or	ecx, -01h
        mov	edi, edx
        xor	eax, eax
        repne scasb
        not	ecx
        dec	ecx
        push	ecx
        push	edx
        push	ebx
        call widen_lap_bytes_005faa20
        add	esp, 0ch
        mov	edi, 01h
    loc_005f99b7:
        mov	ecx, dword ptr [esp + 0ch]
        push	ecx
        call LocalFree
        test	edi, edi
        jne	loc_005f99c9
        mov	word ptr [ebx], di
    loc_005f99c9:
        mov	eax, edi
        pop	edi
        pop	esi
        pop	ebx
        add	esp, 01108h
        _emit 0xC3
    }
}
// Main 005F9820..005F98F8.
__declspec(naked) std::uint32_t __fastcall load_lap_localized_bytes_005f9820(void*, void*, std::uint32_t, char*, std::int32_t) {
    __asm {
        mov	eax, 01100h
        call core::crt_stack_probe_006c5af0
        push	ebx
        mov	ebx, dword ptr [esp + 0110ch]
        test	ebx, ebx
        jne	loc_005f9842
        xor	eax, eax
        pop	ebx
        add	esp, 01100h
        ret	0ch
    loc_005f9842:
        mov	eax, dword ptr [esp + 01108h]
        test	eax, eax
        jne	loc_005f985e
        mov	byte ptr [ebx], al
        mov	eax, 01h
        pop	ebx
        add	esp, 01100h
        ret	0ch
    loc_005f985e:
        mov	ecx, dword ptr [esp + 01110h]
        push	esi
        push	edi
        lea	edx, [esp + 0ch]
        push	ecx
        push	edx
        push	eax
        xor	esi, esi
        call core::application_instance_005f50c0
        push	eax
        call LoadStringA
        test	eax, eax
        jne	loc_005f98ac
        mov	al, byte ptr [layout_missing_text_enabled_00f72795]
        test	al, al
        je	loc_005f98e8
        xor	eax, eax
    loc_005f988b:
        mov	cl, byte ptr [eax + layout_missing_text_00755dec]
        mov	byte ptr [esp + eax + 0ch], cl
        inc	eax
        test	cl, cl
        jne	loc_005f988b
        lea	edi, [esp + 0ch]
        or	ecx, -01h
        xor	eax, eax
        repne scasb
        not	ecx
        dec	ecx
        mov	eax, ecx
        test	eax, eax
    loc_005f98ac:
        jle	loc_005f98e8
        mov	edx, ebx
        lea	ecx, [esp + 0ch]
        lea	eax, [esp + 0ch]
        sub	edx, ecx
    loc_005f98ba:
        mov	cl, byte ptr [eax]
        mov	byte ptr [edx + eax], cl
        inc	eax
        test	cl, cl
        jne	loc_005f98ba
        lea	edi, [esp + 0ch]
        or	ecx, -01h
        xor	eax, eax
        mov	esi, 01h
        repne scasb
        not	ecx
        dec	ecx
        pop	edi
        mov	byte ptr [ecx + ebx], al
        mov	eax, esi
        pop	esi
        pop	ebx
        add	esp, 01100h
        ret	0ch
    loc_005f98e8:
        mov	eax, esi
        pop	edi
        mov	byte ptr [ebx], 00h
        pop	esi
        pop	ebx
        add	esp, 01100h
        ret	0ch
    }
}
// Separate cursors leave the original public pointer words untouched.
#pragma optimize("", off)
std::uint32_t __cdecl widen_lap_bytes_005faa20(std::uint16_t* volatile output, const std::uint8_t* volatile source, std::int32_t volatile limit) {
    auto* next = source;
    auto* target = output;
    auto current = *reinterpret_cast<const volatile std::uint8_t*>(next);
    if (current) {
        const auto maximum = limit;
        std::int32_t count = 0;
        while (count < maximum) {
            const auto value = *reinterpret_cast<const volatile std::uint8_t*>(next);
            current = *reinterpret_cast<const volatile std::uint8_t*>(next + 1);
            *reinterpret_cast<volatile std::uint16_t*>(target) = value;
            ++target;
            ++next;
            ++count;
            if (!current) break;
        }
    }
    *reinterpret_cast<volatile std::uint16_t*>(target) = 0;
    return reinterpret_cast<std::uint32_t>(next);
}
#pragma optimize("", on)
}
