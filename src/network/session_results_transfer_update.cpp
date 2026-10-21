#include "session_results_table.h"
#include "session_transfer_external.h"
#include "session_transfer_match.h"
#include "communication.h"
#include "core/game_server_phases.h"
#include "physics/model_damage_totals.h"
#include "physics/model_wear.h"
namespace nr2003::network {
// Preserve the exposed 32-byte frame, mutable receiver home and forward overlap copies.
// Main 0053B040.
__declspec(naked) void __thiscall SessionResultTransport::update_0053b040() {
    __asm {
        sub	esp, 010h
        push	ebx
        push	ebp
        push	esi
        push	edi
        mov	edi, ecx
        mov	dword ptr [esp + 010h], edi
        // Store the extended clock sum as binary64.
        call nr::physics::model_time_00509a20
        fadd	qword ptr [edi + 014h]
        lea	eax, [edi + 0293f6h]
        mov ebp,offset nr::physics::model_records_00acca30 + 0138fh
        mov	dword ptr [esp + 018h], eax
        fstp	qword ptr [edi + 01ch]
    next_result_recipient:
        mov	eax, dword ptr [ebp]
        test	eax, eax
        je advance_result_recipient
        mov	cl, byte ptr [ebp - 0df5h]
        test	cl, cl
        je advance_result_recipient
        push	eax
        call core::game_server_record_state_00544d20
        add	esp, 04h
        cmp	eax, 03h
        jne advance_result_recipient
        mov	ecx, dword ptr [esp + 018h]
        mov	eax, 08h
        mov	dword ptr [esp + 01ch], eax
        lea	ebx, [edi + 0106ch]
        mov	dword ptr [esp + 014h], ecx
    next_session_result:
        mov	cl, byte ptr [edi + eax + 01274h]
        test	cl, cl
        je advance_session_result
        mov	edx, dword ptr [esp + 014h]
        cmp	byte ptr [edx], 00h
        jne advance_session_result
        // Keep the index argument beneath all five send words.
        mov	eax, dword ptr [ebp]
        push	00h
        push	0c0h
        push	eax
        call matching_context_transfer_005c37f0
        add	esp, 0ch
        test	al, al
        jne advance_session_result
        mov	ecx, dword ptr [ebp]
        push	ecx
        call context_index_005c2e10
        mov	edx, eax
        mov	ecx, 082h
        shl	edx, 06h
        add	edx, eax
        mov	esi, ebx
        push	00h
        lea	eax, [edi + 8*edx + 01287h]
        mov	edi, eax
        push	eax
        rep movsd
        mov	eax, dword ptr [ebp]
        push	0208h
        push	0c0h
        push	eax
        call submit_external_transfer_005c3760
        mov	edi, dword ptr [esp + 028h]
        add	esp, 018h
        test	eax, eax
        je advance_session_result
        mov	ecx, dword ptr [esp + 014h]
        mov	byte ptr [ecx], 01h
    advance_session_result:
        mov	eax, dword ptr [esp + 01ch]
        mov	edx, dword ptr [esp + 014h]
        dec	eax
        sub	ebx, 0208h
        sub	edx, 030h
        mov	dword ptr [esp + 01ch], eax
        test	eax, eax
        mov	dword ptr [esp + 014h], edx
        jge next_session_result
    advance_result_recipient:
        mov	ecx, dword ptr [esp + 018h]
        add	ebp, 02214h
        inc	ecx
        cmp ebp,offset nr::physics::model_records_00acca30 + 06774fh
        mov	dword ptr [esp + 018h], ecx
        jl next_result_recipient
        // The phase query uses the receiver restored from the exposed frame.
        mov	edx, dword ptr [edi]
        mov	ecx, edi
        call	dword ptr [edx + 03ch]
        cmp	eax, 07h
        jne done
        mov	al, byte ptr [edi + 0127dh]
        test	al, al
        je done
        mov	dword ptr [esp + 014h], 00h
        mov ebp,offset nr::physics::model_records_00acca30 + 0138fh
    next_completion_recipient:
        mov	eax, dword ptr [ebp]
        test	eax, eax
        je advance_completion_recipient
        mov	cl, byte ptr [ebp - 0df5h]
        test	cl, cl
        je advance_completion_recipient
        push	eax
        call core::game_server_record_state_00544d20
        add	esp, 04h
        cmp	eax, 03h
        jne advance_completion_recipient
        mov	eax, dword ptr [esp + 014h]
        mov	cl, byte ptr [eax + edi + 029426h]
        test	cl, cl
        jne advance_completion_recipient
        mov	ecx, dword ptr [ebp]
        push	00h
        push	0c1h
        push	ecx
        call matching_context_transfer_005c37f0
        add	esp, 0ch
        test	al, al
        jne advance_completion_recipient
        // Copy the captured byte count, then reload the packet length.
        mov	edx, dword ptr [ebp]
        push	edx
        call context_index_005c2e10
        mov	esi, eax
        call session_completion_packet_00535840
        lea	ecx, [esi + 4*esi]
        push	00h
        lea	ecx, [esi + 2*ecx]
        mov	esi, eax
        lea	edx, [ecx + 4*ecx]
        xor	ecx, ecx
        mov	cx, word ptr [eax + 03h]
        shl	edx, 04h
        mov	ebx, ecx
        lea	edx, [edx + edi + 06be7h]
        mov	edi, edx
        push	edx
        shr	ecx, 02h
        rep movsd
        mov	ecx, ebx
        and	ecx, 03h
        rep movsb
        mov	edx, dword ptr [ebp]
        xor	ecx, ecx
        mov	cx, word ptr [eax + 03h]
        push	ecx
        push	0c1h
        push	edx
        call submit_external_transfer_005c3760
        mov	edi, dword ptr [esp + 028h]
        add	esp, 018h
        test	eax, eax
        je advance_completion_recipient
        mov	ecx, dword ptr [esp + 014h]
        mov	eax, edi
        mov	byte ptr [ecx + eax + 029426h], 01h
    advance_completion_recipient:
        mov	edx, dword ptr [esp + 014h]
        add	ebp, 02214h
        inc	edx
        cmp ebp,offset nr::physics::model_records_00acca30 + 06774fh
        mov	dword ptr [esp + 014h], edx
        jl next_completion_recipient
    done:
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 010h
        ret
    }
}

// Main 00535840.
__declspec(naked) std::uint8_t* __cdecl session_completion_packet_00535840() {
    __asm {
        mov eax,offset session_completion_packet_00bdb270
        ret
    }
}

}
