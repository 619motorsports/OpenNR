#include "game_server_session_control.h"
#include "../network/socket_service.h"
#include "../network/session_contexts.h"

#pragma runtime_checks("", off)
namespace nr2003::core {
using network::next_socket_context_005c2d60;
using network::next_state_context_005c2db0;
using network::context_mode_005c2d20;
using network::context_index_005c2e10;
using network::server_count_005f7cc0;

// Main 004F7ED0, 74 bytes. The iterator result and final cursor are separate tests.
std::uint32_t __cdecl server_contexts_idle_004f7ed0() {
    std::uint8_t* volatile context=nullptr;
    auto** iterator=const_cast<std::uint8_t**>(&context);
    while (next_socket_context_005c2d60(iterator)) {
        if (context_mode_005c2d20(context)!=1) break;
    }
    return context==nullptr;
}

// Main 00546750, 130 bytes. Tick subtraction and record offsets wrap as DWORDs.
void __cdecl resume_server_clock_00546750() {
    const auto ticks=server_ticks_00509a60();
    const auto count=static_cast<std::uint32_t>(server_count_005f7cc0());
    const auto shift=ticks-count;
    const auto base=reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20);
    for (std::uint32_t index=0;index<48;++index) {
        auto* auxiliary=reinterpret_cast<ServerSessionAuxiliary*>(base+index*0x32cu);
        auxiliary->shift_ticks_005a0b20(shift);
    }
    set_server_phase_count_00544ea0(2);
    std::uint8_t* volatile context=nullptr;
    auto** iterator=const_cast<std::uint8_t**>(&context);
    while (next_state_context_005c2db0(iterator)) {
        const auto index=static_cast<std::uint32_t>(context_index_005c2e10(context));
        const auto record=reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu-0x187u;
        *reinterpret_cast<volatile std::uint8_t*>(record)=1;
    }
}
}
