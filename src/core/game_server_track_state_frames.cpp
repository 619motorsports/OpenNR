#include "game_server_track_state.h"

namespace nr2003::core {
using nr::physics::model_interface_00538ab0;
using nr::physics::race_interface_00538ae0;
using nr::physics::ModelLapRecords;
using nr::physics::ModelLapFlags;
using nr::physics::track_constant_006ea4b0;
using network::client_race_interface_00538b30;
using network::lock_protected_005f5890;
using network::unlock_protected_005f58a0;

static const float controller_scale_origin_006f47d8 = 275.0f;

// Main 0051BE00, 25 bytes. Preserve the native public and pending words.
__declspec(naked) void TrackControllerState::scale_0051be00(std::uint32_t) {
    __asm {
        fld	dword ptr [controller_scale_numerator_006f4784]
        fdiv	dword ptr [ecx + 0438h]
        fmul	dword ptr [esp + 04h]
        fsubr	dword ptr [controller_scale_origin_006f47d8]
        ret	04h
    }
}

// Main 0051BE20, 232 bytes. Preserve the native public and pending words.
__declspec(naked) void TrackControllerState::snapshot_time_0051be20(std::uint32_t) {
    __asm {
        sub	esp, 08h
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        push	edi
        fld	qword ptr [esi + 0538h]
        fcomp	qword ptr [track_constant_006ea4b0]
        fnstsw	ax
        and	eax, 04100h
        jne	L0051beaa
        mov	al, byte ptr [esp + 01ch]
        test	al, al
        je	L0051beaa
        lea	ebx, [esi + 0518h]
        push	ebx
        call lock_protected_005f5890
        mov	edx, dword ptr [esi + 0514h]
        mov	ecx, dword ptr [esi + 050ch]
        add	esp, 04h
        lea	eax, [esp + 010h]
        mov	edi, 02h
    L0051be6a:
        mov	ebp, dword ptr [ecx]
        add	eax, 04h
        xor	ebp, dword ptr [edx]
        add	ecx, 04h
        add	edx, 04h
        dec	edi
        mov	dword ptr [eax - 04h], ebp
        jne	L0051be6a
        push	ebx
        call unlock_protected_005f58a0
        fld	qword ptr [esi + 0538h]
        fsub	qword ptr [esp + 014h]
        add	esp, 04h
        fmul	dword ptr [controller_smoothing_new_006ea674]
        fld	dword ptr [esi + 0540h]
        fmul	dword ptr [controller_smoothing_old_006ea670]
        faddp	st(1), st(0)
        fstp	dword ptr [esi + 0540h]
    L0051beaa:
        lea	ebx, [esi + 0518h]
        push	ebx
        call lock_protected_005f5890
        mov	edx, dword ptr [esi + 0514h]
        mov	ecx, dword ptr [esi + 050ch]
        add	esp, 04h
        lea	eax, [esp + 010h]
        mov	edi, 02h
    L0051bece:
        mov	ebp, dword ptr [ecx]
        add	eax, 04h
        xor	ebp, dword ptr [edx]
        add	ecx, 04h
        add	edx, 04h
        dec	edi
        mov	dword ptr [eax - 04h], ebp
        jne	L0051bece
        push	ebx
        call unlock_protected_005f58a0
        mov	eax, dword ptr [esp + 014h]
        mov	ecx, dword ptr [esp + 018h]
        add	esp, 04h
        mov	dword ptr [esi + 0538h], eax
        mov	dword ptr [esi + 053ch], ecx
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 08h
        ret	04h
    }
}

// Main 0051BF10, 201 bytes. Preserve the native public and pending words.
__declspec(naked) void TrackControllerState::update_background_lap_0051bf10() {
    __asm {
        push	esi
        mov	esi, ecx
        push	edi
        mov	eax, dword ptr [esi + 056eh]
        mov	ecx, dword ptr [eax + 05aeh]
        test	ecx, ecx
        je	L0051bf38
        mov	ecx, dword ptr [ecx + 050h]
        cmp	ecx, 02h
        je	L0051bf31
        cmp	ecx, 04h
        jne	L0051bf38
    L0051bf31:
        mov	byte ptr [esi + 0565h], 01h
    L0051bf38:
        mov	edi, dword ptr [eax + 05b2h]
        call background_first_object_00538b00
        mov	edx, dword ptr [eax]
        push	edi
        mov	ecx, eax
        call	dword ptr [edx + 030h]
        mov	ecx, eax
        call ModelLapRecords::lap_count_005443c0
        mov	edi, eax
        mov	eax, dword ptr [esi + 0544h]
        cmp	edi, eax
        jle	L0051bfd6
        push	ebx
        push	ebp
        mov	dword ptr [esi + 0544h], edi
        call client_race_interface_00538b30
        mov	edx, dword ptr [eax]
        mov	ecx, eax
        call	dword ptr [edx + 034h]
        test	eax, eax
        mov	eax, dword ptr [esi + 056eh]
        sete	bl
        mov	ebp, dword ptr [eax + 05b2h]
        call background_first_object_00538b00
        mov	edx, dword ptr [eax]
        push	edi
        push	ebp
        mov	ecx, eax
        call	dword ptr [edx + 030h]
        mov	ecx, eax
        call ModelLapFlags::lap_flag_005438c0
        test	al, al
        sete	al
        test	bl, bl
        je	L0051bfbd
        test	al, al
        je	L0051bfbd
        mov	al, byte ptr [esi + 0564h]
        test	al, al
        je	L0051bfbd
        mov	al, byte ptr [esi + 0565h]
        test	al, al
        jne	L0051bfbd
        mov	al, 01h
        jmp	L0051bfbf
    L0051bfbd:
        xor	al, al
    L0051bfbf:
        push	eax
        mov	ecx, esi
        call TrackControllerState::snapshot_time_0051be20
        mov	byte ptr [esi + 0564h], bl
        pop	ebp
        mov	byte ptr [esi + 0565h], 00h
        pop	ebx
    L0051bfd6:
        pop	edi
        pop	esi
        ret
    }
}

// Main 0051BFE0, 201 bytes. Preserve the native public and pending words.
__declspec(naked) void ServerStepModel::prepare_0051bfe0() {
    __asm {
        push	esi
        mov	esi, ecx
        push	edi
        mov	eax, dword ptr [esi + 056eh]
        mov	ecx, dword ptr [eax + 05aeh]
        test	ecx, ecx
        je	L0051c008
        mov	ecx, dword ptr [ecx + 050h]
        cmp	ecx, 02h
        je	L0051c001
        cmp	ecx, 04h
        jne	L0051c008
    L0051c001:
        mov	byte ptr [esi + 0565h], 01h
    L0051c008:
        mov	edi, dword ptr [eax + 05b2h]
        call model_interface_00538ab0
        mov	edx, dword ptr [eax]
        push	edi
        mov	ecx, eax
        call	dword ptr [edx + 030h]
        mov	ecx, eax
        call ModelLapRecords::lap_count_005443c0
        mov	edi, eax
        mov	eax, dword ptr [esi + 0544h]
        cmp	edi, eax
        jle	L0051c0a6
        push	ebx
        push	ebp
        mov	dword ptr [esi + 0544h], edi
        call race_interface_00538ae0
        mov	edx, dword ptr [eax]
        mov	ecx, eax
        call	dword ptr [edx + 038h]
        test	eax, eax
        mov	eax, dword ptr [esi + 056eh]
        sete	bl
        mov	ebp, dword ptr [eax + 05b2h]
        call model_interface_00538ab0
        mov	edx, dword ptr [eax]
        push	edi
        push	ebp
        mov	ecx, eax
        call	dword ptr [edx + 030h]
        mov	ecx, eax
        call ModelLapFlags::lap_flag_005438c0
        test	al, al
        sete	al
        test	bl, bl
        je	L0051c08d
        test	al, al
        je	L0051c08d
        mov	al, byte ptr [esi + 0564h]
        test	al, al
        je	L0051c08d
        mov	al, byte ptr [esi + 0565h]
        test	al, al
        jne	L0051c08d
        mov	al, 01h
        jmp	L0051c08f
    L0051c08d:
        xor	al, al
    L0051c08f:
        push	eax
        mov	ecx, esi
        call TrackControllerState::snapshot_time_0051be20
        mov	byte ptr [esi + 0564h], bl
        pop	ebp
        mov	byte ptr [esi + 0565h], 00h
        pop	ebx
    L0051c0a6:
        pop	edi
        pop	esi
        ret
    }
}

}
