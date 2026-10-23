#include "game_server_track_dependencies.h"

namespace nr2003::core {
using namespace network;
using nr::physics::track_zero_006ea454;
using menus::audio_fade_threshold_006f3e30;

// Main 0040BDE0. Preserve published words and native x87 order.
__declspec(naked) void TrackStepProtected::replace_0040bde0(const void*) {
    __asm {
        sub	esp, 0ch
        push	ebx
        push	ebp
        mov	ebp, ecx
        push	esi
        push	edi
        lea	eax, [ebp + 0ch]
        push	eax
        mov	dword ptr [esp + 01ch], eax
        call lock_protected_005f5890
        mov	ecx, dword ptr [ebp + 04h]
        add	esp, 04h
        mov	edx, offset protected_double_mask_00f72120
        lea	eax, [esp + 010h]
        mov	esi, 02h
    L0040be0a:
        mov	edi, dword ptr [ecx]
        mov	ebx, dword ptr [edx]
        xor	edi, ebx
        add	ecx, 04h
        mov	dword ptr [eax], edi
        add	eax, 04h
        add	edx, 04h
        dec	esi
        jne L0040be0a
        mov	ebx, dword ptr [ebp]
        mov	ecx, 02h
        mov	edi, ebx
        lea	esi, [esp + 010h]
        xor	eax, eax
        repe cmpsd
        je L0040be40
    L0040be32:
        call rdtsc_005cfcfc
        test	eax, eax
        mov	dword ptr [protected_fault_00f7212c], eax
        je L0040be32
    L0040be40:
        call rdtsc_005cfcfc
        and	eax, 03fh
        xor	edx, edx
        or	eax, edx
        jne L0040be63
        mov	esi, dword ptr [ebp + 08h]
        mov	edi, 02h
    L0040be56:
        call rdtsc_005cfcfc
        mov	dword ptr [esi], eax
        add	esi, 04h
        dec	edi
        jne L0040be56
    L0040be63:
        mov	edx, dword ptr [ebp + 08h]
        mov	ecx, dword ptr [esp + 020h]
        mov	dword ptr [esp + 010h], edx
        mov	eax, ebx
        mov	esi, 02h
    L0040be75:
        mov	edi, dword ptr [ecx]
        add	eax, 04h
        xor	edi, dword ptr [edx]
        add	ecx, 04h
        add	edx, 04h
        dec	esi
        mov	dword ptr [eax - 04h], edi
        jne L0040be75
        mov	eax, dword ptr [ebp + 04h]
        mov	edx, ebx
        mov	ecx, offset protected_double_mask_00f72120
        mov	esi, 02h
    L0040be97:
        mov	edi, dword ptr [ecx]
        mov	ebx, dword ptr [edx]
        xor	edi, ebx
        add	ecx, 04h
        mov	dword ptr [eax], edi
        add	eax, 04h
        add	edx, 04h
        dec	esi
        jne L0040be97
        call rdtsc_005cfcfc
        and	eax, 03ffh
        xor	edx, edx
        or	eax, edx
        jne L0040bf29
        mov	al, byte ptr [protected_double_ready_00f7212b]
        test	al, al
        jne L0040beef
        push	05h
        push	01800h
        push	offset protected_double_storage_00f6f118
        mov	ecx, offset protected_double_pool_00f6f108
        call initialize_background_double_pool_0040c1f0
        push	08h
        push	offset protected_double_mask_00f72120
        mov	ecx, ebp
        mov	byte ptr [protected_double_ready_00f7212b], 01h
        call fill_double_cycles_0040c050
    L0040beef:
        mov	eax, dword ptr [esp + 010h]
        mov	edi, eax
        mov	ecx, dword ptr [eax]
        mov	edx, dword ptr [eax + 04h]
        mov	dword ptr [esp + 010h], ecx
        mov	ecx, offset protected_double_pool_00f6f108
        mov	dword ptr [esp + 014h], edx
        call allocate_background_double_cell_0040c090
        push	edi
        mov	ecx, offset protected_double_pool_00f6f108
        mov	esi, eax
        call return_background_double_cell_0040c120
        mov	eax, dword ptr [esp + 010h]
        mov	ecx, dword ptr [esp + 014h]
        mov	dword ptr [esi], eax
        mov	dword ptr [esi + 04h], ecx
        mov	dword ptr [ebp + 08h], esi
    L0040bf29:
        call rdtsc_005cfcfc
        and	eax, 01ffh
        xor	edx, edx
        or	eax, edx
        jne L0040bfa6
        mov	al, byte ptr [protected_double_ready_00f7212b]
        mov	esi, dword ptr [ebp]
        test	al, al
        jne L0040bf70
        push	05h
        push	01800h
        push	offset protected_double_storage_00f6f118
        mov	ecx, offset protected_double_pool_00f6f108
        call initialize_background_double_pool_0040c1f0
        push	08h
        push	offset protected_double_mask_00f72120
        mov	ecx, ebp
        mov	byte ptr [protected_double_ready_00f7212b], 01h
        call fill_double_cycles_0040c050
    L0040bf70:
        mov	edx, dword ptr [esi]
        mov	eax, dword ptr [esi + 04h]
        mov	ecx, offset protected_double_pool_00f6f108
        mov	dword ptr [esp + 010h], edx
        mov	dword ptr [esp + 014h], eax
        mov	edi, esi
        call allocate_background_double_cell_0040c090
        push	edi
        mov	ecx, offset protected_double_pool_00f6f108
        mov	esi, eax
        call return_background_double_cell_0040c120
        mov	ecx, dword ptr [esp + 010h]
        mov	edx, dword ptr [esp + 014h]
        mov	dword ptr [esi], ecx
        mov	dword ptr [esi + 04h], edx
        mov	dword ptr [ebp], esi
    L0040bfa6:
        call rdtsc_005cfcfc
        and	eax, 07ffh
        xor	edx, edx
        or	eax, edx
        jne L0040c02a
        mov	al, byte ptr [protected_double_ready_00f7212b]
        mov	ebx, dword ptr [ebp + 04h]
        test	al, al
        jne L0040bff6
        push	05h
        push	01800h
        push	offset protected_double_storage_00f6f118
        mov	ecx, offset protected_double_pool_00f6f108
        call initialize_background_double_pool_0040c1f0
        mov	byte ptr [protected_double_ready_00f7212b], 01h
        mov	esi, offset protected_double_mask_00f72120
        mov	edi, 02h
    L0040bfe9:
        call rdtsc_005cfcfc
        mov	dword ptr [esi], eax
        add	esi, 04h
        dec	edi
        jne L0040bfe9
    L0040bff6:
        mov	ecx, dword ptr [ebx + 04h]
        mov	eax, dword ptr [ebx]
        mov	dword ptr [esp + 014h], ecx
        mov	ecx, offset protected_double_pool_00f6f108
        mov	dword ptr [esp + 010h], eax
        call allocate_background_double_cell_0040c090
        push	ebx
        mov	ecx, offset protected_double_pool_00f6f108
        mov	esi, eax
        call return_background_double_cell_0040c120
        mov	edx, dword ptr [esp + 010h]
        mov	eax, dword ptr [esp + 014h]
        mov	dword ptr [esi], edx
        mov	dword ptr [esi + 04h], eax
        mov	dword ptr [ebp + 04h], esi
    L0040c02a:
        mov	ecx, dword ptr [esp + 018h]
        push	ecx
        call unlock_protected_005f58a0
        mov	edx, dword ptr [esp + 024h]
        add	esp, 04h
        fld	qword ptr [edx]
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 0ch
        ret	04h
    }
}

// Main 0054B5A0. Preserve published words and native x87 order.
__declspec(naked) void TrackStepDamage::set_ratio_0054b5a0(std::uint32_t) {
    __asm {
        fld	dword ptr [esp + 04h]
        fmul	dword ptr [controller_damage_scale_006ee5c8]
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esi + 0ch]
        call ftol_006c5018
        fld	dword ptr [esi + 058h]
        fld	dword ptr [esp + 0ch]
        fcomp	dword ptr [audio_fade_threshold_006f3e30]
        xor	eax, edi
        and	eax, 03fh
        xor	eax, edi
        mov	dword ptr [esi + 0ch], eax
        mov	eax, dword ptr [esp + 0ch]
        mov	dword ptr [esi + 058h], eax
        fnstsw	ax
        and	eax, 04100h
        jne L0054b608
        fld	dword ptr [esp + 0ch]
        fsub	st, st(1)
        fcomp	dword ptr [damage_selection_threshold_006ea470]
        fnstsw	ax
        and	eax, 04100h
        fstp	st(0)
        jne L0054b60a
        mov	ecx, dword ptr [esi + 04h]
        and	ecx, 07fh
        push	ecx
        call queue_controller_damage_00549be0
        add	esp, 04h
        pop	edi
        pop	esi
        ret	04h
    L0054b608:
        fstp	st(0)
    L0054b60a:
        pop	edi
        pop	esi
        ret	04h
    }
}

// Main 00551E10. Preserve published words and native x87 order.
__declspec(naked) void __cdecl write_selected_controller_feedback_00551e10(std::uint32_t, std::uint32_t) {
    __asm {
        fld	dword ptr [esp + 04h]
        fcom	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp L00551e2b
        fstp	st(0)
        fld	dword ptr [track_zero_006ea454]
        jmp L00551e42
    L00551e2b:
        fcom	dword ptr [controller_feedback_limit_006f59d4]
        fnstsw	ax
        and	eax, 04100h
        jne L00551e42
        fstp	st(0)
        fld	dword ptr [controller_feedback_limit_006f59d4]
    L00551e42:
        fmul	dword ptr [track_reset_channel_scale_006f51f0]
        fstp	dword ptr [esp + 04h]
        call selected_server_model_0055ab00
        push	eax
        call server_model_interface_00562f70
        mov	ecx, dword ptr [esp + 08h]
        mov	dword ptr [eax + 01510h], ecx
        call selected_server_model_0055ab00
        push	eax
        call server_model_interface_00562f70
        mov	edx, dword ptr [esp + 010h]
        add	esp, 08h
        mov	dword ptr [eax + 01508h], edx
        ret
    }
}

}
