#include "session_results_table.h"
#include "core/game_server_phases.h"
#include "core/game_server_receive.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_status_packets.h"
#include "core/session_result_clock_view.h"
#include "physics/model_wear.h"
namespace nr2003::network {
// Native tails preserve raw scalar, partial-register and extended ST0 results.
// Main 00539B70.
__declspec(naked) void __thiscall SessionResultTransport::release_00539b70() {
    __asm {
        jmp SessionResultTransport::clear_mode_flags_005397d0
    }
}

// Main 005397D0.
__declspec(naked) void __thiscall SessionResultTransport::clear_mode_flags_005397d0() {
    __asm {
        xor	al, al
        mov	byte ptr [ecx + 01286h], al
        mov	byte ptr [ecx + 010327h], al
        ret
    }
}

// Main 00539DD0.
__declspec(naked) void __thiscall SessionResultTransport::clear_context_flags_00539dd0(std::uint32_t) {
    __asm {
        push	esi
        mov	esi, dword ptr [esp + 08h]
        mov	edx, 09h
        lea	eax, [esi + ecx + 029276h]
    branch_00539de1:
        mov	byte ptr [eax], 00h
        add	eax, 030h
        dec	edx
        jne branch_00539de1
        mov	byte ptr [esi + ecx + 029426h], 00h
        mov	byte ptr [esi + ecx + 0290c6h], 00h
        pop	esi
        ret	04h
    }
}

// Main 00539E00.
__declspec(naked) void __thiscall SessionResultTransport::forward_clear_00539e00(std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx]
        jmp	dword ptr [eax + 010h]
    }
}

// Main 00539E20.
__declspec(naked) void __thiscall SessionResultTransport::forward_clear_00539e20(std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx]
        jmp	dword ptr [eax + 010h]
    }
}

// Main 00539E10.
__declspec(naked) void __thiscall SessionResultTransport::empty_00539e10(std::uint32_t) {
    __asm {
        ret	04h
    }
}

// Main 00539D90.
__declspec(naked) void* __thiscall SessionResultTransport::grid_00539d90(std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi]
        call	dword ptr [eax + 034h]
        cmp	dword ptr [esp + 08h], eax
        je branch_00539da4
        xor	eax, eax
        pop	esi
        ret	04h
    branch_00539da4:
        lea	eax, [esi + 010332h]
        pop	esi
        ret	04h
    }
}

// Main 00539DB0.
__declspec(naked) void* __thiscall SessionResultTransport::current_grid_00539db0() {
    __asm {
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esi]
        call	dword ptr [edi + 034h]
        push	eax
        mov	ecx, esi
        call	dword ptr [edi + 02ch]
        pop	edi
        pop	esi
        ret
    }
}

// Main 00539610.
__declspec(naked) std::uint32_t __thiscall SessionResultTransport::session_index_00539610() {
    __asm {
        jmp core::game_server_session_index_00509990
    }
}

// Main 00539620.
__declspec(naked) std::uint32_t __thiscall SessionResultTransport::session_mode_00539620() {
    __asm {
        jmp core::game_server_session_mode_005099a0
    }
}

// Main 00539630.
__declspec(naked) std::int32_t __thiscall SessionResultTransport::race_mode_00539630() {
    __asm {
        jmp nr::physics::race_mode_005099b0
    }
}

// Main 00539640.
__declspec(naked) std::int32_t __thiscall SessionResultTransport::model_mode_00539640() {
    __asm {
        push	-01h
        call core::game_server_model_mode_00509b60
        add	esp, 04h
        ret
    }
}

// Main 00539650.
__declspec(naked) std::int32_t __thiscall SessionResultTransport::session_laps_00539650() {
    __asm {
        jmp core::server_session_laps_00509a00
    }
}

// Main 00539660.
__declspec(naked) void __thiscall SessionResultTransport::session_seconds_00539660() {
    __asm {
        jmp core::session_seconds_005099e0
    }
}

// Main 00539670.
__declspec(naked) void __thiscall SessionResultTransport::time_00539670() {
    __asm {
        jmp nr::physics::model_time_00509a20
    }
}

// Main 00539680.
__declspec(naked) std::uint32_t __thiscall SessionResultTransport::session_count_00539680() {
    __asm {
        jmp core::game_server_session_count_005099d0
    }
}

// Main 00539690.
__declspec(naked) std::uint8_t* __thiscall SessionResultTransport::configuration_00539690() {
    __asm {
        mov eax,offset core::game_server_session_00bebd38
        ret
    }
}

}
