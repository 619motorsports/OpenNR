#include "session_control_submit.h"
#include "session_transfer_submit.h"
#include "session_transfer_external.h"
#include "core/game_background.h"

namespace nr2003::network {

// NR2003.exe 005BB1C0..005BB1DB, 28 bytes.
__declspec(noinline) std::uint32_t __cdecl submit_client_report_005bb1c0(const void* input) {
    return submit_context_transfer_005c38b0(core::game_background_context_00c08194, 0x42, 0xAD, input);
}

// NR2003.exe 005BB1E0..005BB21B, 60 bytes. Capture the context before the ordered overlapping copy.
__declspec(noinline) std::uint32_t __cdecl submit_client_external_005bb1e0(const void* input) {
    const auto* source = static_cast<const std::uint8_t*>(input);
    const auto bytes = *reinterpret_cast<const volatile std::uint32_t*>(source + 4) + 8u;
    auto* const context = *static_cast<std::uint8_t* volatile*>(&core::game_background_context_00c08194);
    auto* destination = client_external_packet_00ebbdc8;
    for (auto count = bytes >> 2; count != 0; --count) {
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(source);
        *reinterpret_cast<volatile std::uint32_t*>(destination) = word;
        source += 4;
        destination += 4;
    }
    for (auto count = bytes & 3; count != 0; --count) {
        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
        ++source;
        ++destination;
    }
    return submit_external_transfer_005c3760(context, 0, bytes, client_external_packet_00ebbdc8, 0);
}

// NR2003.exe 005BB220..005BB238, 25 bytes.
__declspec(noinline) std::uint32_t __cdecl submit_client_phase_step_005bb220(const void* input) {
    return submit_context_transfer_005c38b0(core::game_background_context_00c08194, 6, 4, input);
}

// NR2003.exe 005BB240..005BB258, 25 bytes.
__declspec(noinline) std::uint32_t __cdecl submit_client_phase_select_005bb240(const void* input) {
    return submit_context_transfer_005c38b0(core::game_background_context_00c08194, 0xE, 4, input);
}

// NR2003.exe 005BB260..005BB274, 21 bytes.
__declspec(noinline) std::uint32_t __cdecl submit_client_close_request_005bb260() {
    return submit_context_transfer_005c38b0(core::game_background_context_00c08194, 1, 0, nullptr);
}

}
