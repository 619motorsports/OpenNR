#include "loopback_fields.h"
#include <intrin.h>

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

// Main 005CF560..005CF5F8. Read the output home between the DWORD and residual-byte copies.
#pragma runtime_checks("", off)
__declspec(noinline) bool __cdecl receive_loopback_005cf560(SocketObject*, std::uint32_t*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word client = *reinterpret_cast<const volatile Word*>(reinterpret_cast<Word>(&loopback_client_00f5c240) + 8u);
    const Word object = homes[0];
    const Word server = *reinterpret_cast<const volatile Word*>(reinterpret_cast<Word>(&loopback_server_00f5c234) + 8u);
    const bool receiving_server = object == reinterpret_cast<Word>(&loopback_server_00f5c234);
    const Word peer = reinterpret_cast<Word>(receiving_server ? &loopback_client_00f5c240 : &loopback_server_00f5c234);
    Word source = receiving_server ? client + 4u : server + 0x218u;
    Word destination = receiving_server ? server + 4u : client + 0x218u;
    const Word table = *reinterpret_cast<const volatile Word*>(peer + 4u);
    const Word target = *reinterpret_cast<const volatile Word*>(table + 12u);
    const auto state = reinterpret_cast<SocketStateGetter>(target)(reinterpret_cast<SocketObject*>(peer));
    if (state == 4) {
        const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
        *reinterpret_cast<volatile Word*>(data) = 4;
        return false;
    }
    const Word record = *reinterpret_cast<const volatile Word*>(peer + 8u);
    if (*reinterpret_cast<const volatile std::uint8_t*>(record + 0x620u) == 0) return false;
    const Word amount = *reinterpret_cast<const volatile Word*>(record + 0x61cu);
    Word words = amount >> 2u;
    while (words != 0) {
        const Word value = *reinterpret_cast<const volatile Word*>(source);
        *reinterpret_cast<volatile Word*>(destination) = value;
        source += 4u;
        destination += 4u;
        --words;
    }
    const Word output = homes[1];
    Word bytes = amount & 3u;
    while (bytes != 0) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = value;
        source += 1u;
        destination += 1u;
        --bytes;
    }
    const Word published = *reinterpret_cast<const volatile Word*>(record + 0x61cu);
    *reinterpret_cast<volatile std::uint8_t*>(record + 0x620u) = 0;
    *reinterpret_cast<volatile Word*>(output) = published;
    return true;
}
#pragma runtime_checks("", restore)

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
