#include "session_result_gate.h"
#include "game_server_model_prepare.h"
#include "physics/model_damage_totals.h"
#include "physics/pit_lane_query.h"
namespace nr2003::core {
// Retain the sampled state across the ordinary C++ rank getter.
// Main 0053A660.
__declspec(naked) std::uint32_t __thiscall SessionResultGate::pit_ready_0053a660(std::int32_t) {
    __asm {
        push	esi
        mov	esi, dword ptr [esp + 08h]
        push	edi
        push	esi
        mov	edi, ecx
        call nr::physics::get_model_record_004f5970
        mov	ecx, dword ptr [eax + 04h]
        add	eax, 04h
        add	esp, 04h
        test	ecx, ecx
        je branch_0053a6b9
        push	esi
        mov	ecx, edi
        call ModelPrepareInterface::rank_0053a580
        cmp	eax, -01h
        jle branch_0053a6b9
        push	esi
        call nr::physics::get_model_record_004f5970
        mov	edx, dword ptr [eax + 05aeh]
        add	esp, 04h
        mov	ecx, edi
        push edx
        push	esi
        call ModelPrepareInterface::rank_0053a580
        pop edx
        push	eax
        push	edx
        mov ecx,offset nr::physics::pit_lane_map_00bdbd98
        call nr::physics::PitLaneMap::slow_entry_00536960
        test	al, al
        je branch_0053a6b9
        pop	edi
        mov	eax, 01h
        pop	esi
        ret	04h
    branch_0053a6b9:
        pop	edi
        xor	eax, eax
        pop	esi
        ret	04h
    }
}

}
