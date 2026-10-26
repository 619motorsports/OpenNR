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

// Main 00539DD0..00539DFD, 46 bytes. Capture the index before any overlapping byte store.
__declspec(noinline) void* __thiscall SessionResultTransport::clear_context_flags_00539dd0(std::uint32_t volatile index_home) {
    using Word = std::uint32_t;
    const Word index = index_home;
    const Word base = reinterpret_cast<Word>(this) + index;
    Word field = base + 0x29276u;
    Word remaining = 9;
    do {
        *reinterpret_cast<volatile std::uint8_t*>(field) = 0;
        field += 0x30u;
    } while (--remaining != 0);
    *reinterpret_cast<volatile std::uint8_t*>(base + 0x29426u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(base + 0x290C6u) = 0;
    return reinterpret_cast<void*>(field);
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

// Main 00539D90..00539DAD, 30 bytes. Read the original index home after the query.
__declspec(noinline) void* __thiscall SessionResultTransport::grid_00539d90(std::uint32_t volatile session) {
    using Query = std::uint32_t (__thiscall*)(SessionResultTransport*);
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(this);
    const auto query = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x34u);
    const auto current = reinterpret_cast<Query>(query)(this);
    if (session != current) return nullptr;
    return reinterpret_cast<void*>(reinterpret_cast<std::uint32_t>(this) + 0x10332u);
}

// Main 00539DB0..00539DC1, 18 bytes. Reuse the captured table after the query.
__declspec(noinline) void* __thiscall SessionResultTransport::current_grid_00539db0() {
    using Query = std::uint32_t (__thiscall*)(SessionResultTransport*);
    using Grid = void* (__thiscall*)(SessionResultTransport*, std::uint32_t);
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(this);
    const auto query = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x34u);
    const auto current = reinterpret_cast<Query>(query)(this);
    const auto grid = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x2Cu);
    return reinterpret_cast<Grid>(grid)(this, current);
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
