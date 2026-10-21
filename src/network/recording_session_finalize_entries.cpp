#include "recording_session_results.h"
#include "recording_playback_reset.h"
#include "core/session_result_gate.h"
#include "physics/model_wear.h"
namespace nr2003::network {
// Main 00539D60.
__declspec(naked) void __thiscall SessionResults::enter_finalize_00539d60() {
    __asm {
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 0127dh]
        test	al, al
        jne branch_00539d8d
        mov	eax, dword ptr [esi]
        call	dword ptr [eax + 040h]
        cmp	eax, 06h
        jge branch_00539d85
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 030h]
        mov	ecx, eax
        call RecordedGridView::clear_00543410
    branch_00539d85:
        mov	ecx, esi
        pop	esi
        jmp SessionResults::finalize_00539ed0
    branch_00539d8d:
        pop	esi
        ret
    }
}

// Main 00539E30.
__declspec(naked) void __thiscall SessionResults::update_finalize_00539e30() {
    __asm {
        push	esi
        push	edi
        mov	esi, ecx
        call nr::physics::model_time_00509a20
        fadd	qword ptr [esi + 04h]
        xor	edi, edi
        fstp	qword ptr [esi + 0ch]
    branch_00539e41:
        mov	al, byte ptr [esi + edi + 0290c6h]
        test	al, al
        je branch_00539e5f
        push	edi
        mov	ecx, esi
        call core::SessionResultGate::pit_ready_0053a660
        test	al, al
        jne branch_00539e5f
        mov	byte ptr [esi + edi + 0290c6h], al
    branch_00539e5f:
        inc	edi
        cmp	edi, 030h
        jl branch_00539e41
        mov	eax, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [eax + 040h]
        cmp	eax, 06h
        jne branch_00539e84
        mov	al, byte ptr [esi + 0127dh]
        test	al, al
        jne branch_00539e84
        mov	ecx, esi
        pop	edi
        pop	esi
        jmp SessionResults::finalize_00539ed0
    branch_00539e84:
        pop	edi
        pop	esi
        ret
    }
}

}
