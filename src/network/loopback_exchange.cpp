#include "loopback_fields.h"

namespace nr2003::network {
// NR2003.exe 005CF4E0, 87 bytes. Keep the native signed division faults.
__declspec(noinline) bool __cdecl loopback_ready_005cf4e0(SocketObject* input_object) {
    struct Capture { SocketObject* object; std::int32_t remainder, count; } volatile captured;
    captured.object = input_object;
    if (captured.object == &loopback_server_00f5c234) {
        captured.count = server_count_005f7cc0();
        __asm {
            mov eax, captured.count
            cdq
            idiv dword ptr [loopback_server_frequency_00753e8c]
            mov captured.remainder, edx
        }
    } else {
        captured.count = background_count_005f7cb0();
        __asm {
            mov eax, captured.count
            cdq
            idiv dword ptr [loopback_client_frequency_00753e94]
            mov captured.remainder, edx
        }
    }
    if (captured.remainder != 0) return false;
    auto* data = loopback_field<void*>(captured.object, 8);
    return loopback_field<std::uint8_t>(data, 0x620) == 0;
}

// NR2003.exe 005CF540, 27 bytes. The native result is AL only.
__declspec(noinline) bool __cdecl send_loopback_005cf540(SocketObject* object, std::uint32_t bytes) {
    auto* data = loopback_field<void*>(object, 8);
    loopback_field<std::uint32_t>(data, 0x61C) = bytes;
    loopback_field<std::uint8_t>(data, 0x620) = 1;
    return true;
}

// NR2003.exe 005CF560, 153 bytes. Normal cdecl entry requires DF clear.
__declspec(noinline) bool __cdecl receive_loopback_005cf560(
    SocketObject* input_object, std::uint32_t* volatile input_output) {
    struct Captures {
        SocketObject* object;
        SocketObject* peer;
        std::uint8_t* source;
        std::uint8_t* destination;
        std::uint8_t* record;
        std::uint32_t* output;
        std::uint8_t* client;
        std::uint8_t* server;
        std::int32_t state;
        std::uint32_t amount, bytes;
    } volatile captured;
    captured.client = loopback_field<std::uint8_t*>(&loopback_client_00f5c240, 8);
    captured.object = input_object;
    if (captured.object == &loopback_server_00f5c234) {
        captured.server = loopback_field<std::uint8_t*>(&loopback_server_00f5c234, 8);
        captured.peer = &loopback_client_00f5c240;
        captured.source = captured.client + 4;
        captured.destination = captured.server + 4;
    } else {
        captured.server = loopback_field<std::uint8_t*>(&loopback_server_00f5c234, 8);
        captured.peer = &loopback_server_00f5c234;
        captured.destination = captured.client + 0x218;
        captured.source = captured.server + 0x218;
    }
    captured.state = loopback_field<SocketStateGetter>(
        loopback_field<void*>(captured.peer, 4), 0xC)(captured.peer);
    if (captured.state == 4) {
        loopback_field<std::uint32_t>(loopback_field<void*>(captured.object, 8), 0) = 4;
        return false;
    }
    captured.record = loopback_field<std::uint8_t*>(captured.peer, 8);
    if (loopback_field<std::uint8_t>(captured.record, 0x620) == 0) return false;
    captured.amount = loopback_field<std::uint32_t>(captured.record, 0x61C);
    __asm {
        mov esi, captured.source
        mov edi, captured.destination
        mov ecx, captured.amount
        mov edx, ecx
        shr ecx, 2
        rep movsd
        mov ecx, edx
        mov edx, input_output
        mov captured.output, edx
        and ecx, 3
        rep movsb
    }
    captured.bytes = loopback_field<std::uint32_t>(captured.record, 0x61C);
    loopback_field<std::uint8_t>(captured.record, 0x620) = 0;
    *captured.output = captured.bytes;
    return true;
}

// NR2003.exe 005CF600..615 and 005CF620..6C8, 191 code bytes. Ten padding bytes are not code.
__declspec(noinline) void __cdecl first_loopback_tick_005cf600(SocketObject* volatile input_object) {
    struct Captures { SocketObject* object; std::uint8_t* record; void* target; bool server; } volatile captured;
    captured.object = input_object;
    if (loopback_field<std::int32_t>(loopback_field<void*>(captured.object, 8), 0) != 1) return;
    input_object = captured.object;
    captured.object = input_object;
    captured.server = captured.object == &loopback_server_00f5c234;
    auto* context = captured.server ? primary_loopback_context_005cf720() : alternative_loopback_context_005cf6e0();
    if (context == nullptr) return;
    auto* peer = loopback_field<void*>(context, 9);
    captured.record = loopback_field<std::uint8_t*>(peer, 8);
    const auto state = loopback_field<std::int32_t>(captured.record, 0);
    if (state != 1 && (state != 2 || loopback_field<std::uint8_t>(captured.record, 0x632) == 0)) return;
    if (loopback_field<std::uint8_t>(captured.record, 0x632) == 1) {
        if (captured.server) {
            captured.target = loopback_field<void*>(captured.object, 8);
            loopback_field<std::uint8_t>(captured.record, 0x632) = 0;
            loopback_field<std::uint32_t>(captured.target, 0) = 2;
        } else {
            loopback_field<std::uint8_t>(captured.record, 0x632) = 0;
            loopback_field<std::uint32_t>(loopback_field<void*>(captured.object, 8), 0) = 2;
        }
    }
    loopback_field<std::uint8_t>(loopback_field<void*>(captured.object, 8), 0x632) = 1;
}

// NR2003.exe 005CF6E0, 61 bytes. Retain the cursor word after an unsuccessful iterator call.
__declspec(noinline) std::uint8_t* __cdecl alternative_loopback_context_005cf6e0() {
    std::uint8_t* context = nullptr;
    while (next_state_context_005c2db0(&context)) {
        if (loopback_field<std::uint32_t>(loopback_field<void*>(context, 9), 0) == 1) break;
    }
    return context;
}
// NR2003.exe 005CF720, 20 bytes.
__declspec(noinline) std::uint8_t* __cdecl primary_loopback_context_005cf720() {
    auto* context = primary_context_005c2d50();
    if (context == nullptr || loopback_field<std::uint32_t>(loopback_field<void*>(context, 9), 0) != 1)
        return nullptr;
    return context;
}
}
