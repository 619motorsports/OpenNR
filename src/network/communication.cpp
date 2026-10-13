#include "communication.h"

#include <cstring>

namespace nr2003::network {

core::TaskCommunication network_communication_00753024{{
    reinterpret_cast<void*>(communication_query_005c3220),
    reinterpret_cast<void*>(primary_first_tick_005cd4b0),
    reinterpret_cast<void*>(alternative_second_tick_005cd620),
    reinterpret_cast<void*>(alternative_first_tick_005cd590),
    reinterpret_cast<void*>(primary_second_tick_005cd520)
}};

void __cdecl primary_first_tick_005cd4b0() {
    auto* context = primary_context_005c2d50();
    if (context == nullptr) return;
    SocketObject* socket;
    std::memcpy(&socket, context + 9, 4);
    socket->dispatch->first_tick(socket);
    switch (context_state_005c2d40(context)) {
    case 1: context_first_state1_005cd6b0(context); return;
    case 2: context_first_state2_005cdac0(context); return;
    case 3: context_first_state3_005ce210(context); return;
    case 4: context_state4_005ce400(context);
    }
}

void __cdecl primary_second_tick_005cd520() {
    auto* context = primary_context_005c2d50();
    if (context == nullptr) return;
    SocketObject* socket;
    std::memcpy(&socket, context + 9, 4);
    socket->dispatch->second_tick(socket);
    switch (context_state_005c2d40(context)) {
    case 1: context_second_state1_005cd910(context); return;
    case 2: context_second_state2_005cdbe0(context); return;
    case 3: context_second_state3_005ce3b0(context); return;
    case 4: context_state4_005ce400(context);
    }
}

void __cdecl alternative_first_tick_005cd590() {
    poll_first_tick_005ccb40();
    std::uint8_t* context = nullptr;
    while (next_state_context_005c2db0(&context)) {
        SocketObject* socket;
        std::memcpy(&socket, context + 9, 4);
        socket->dispatch->first_tick(socket);
        switch (context_state_005c2d40(context)) {
        case 1: context_first_state1_005cd6b0(context); break;
        case 2: context_first_state2_005cdac0(context); break;
        case 3: context_first_state3_005ce210(context); break;
        case 4: context_state4_005ce400(context);
        }
    }
}

void __cdecl alternative_second_tick_005cd620() {
    poll_second_tick_005cced0();
    std::uint8_t* context = nullptr;
    while (next_state_context_005c2db0(&context)) {
        SocketObject* socket;
        std::memcpy(&socket, context + 9, 4);
        socket->dispatch->second_tick(socket);
        switch (context_state_005c2d40(context)) {
        case 1: context_second_state1_005cd910(context); break;
        case 2: context_second_state2_005cdbe0(context); break;
        case 3: context_second_state3_005ce3b0(context); break;
        case 4: context_state4_005ce400(context);
        }
    }
}

}
