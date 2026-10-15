#include "game_server_status_packets.h"
#include "random.h"
#include "../physics/model_wear.h"
#include "../network/socket_service.h"
#include "../network/socket_startup.h"

namespace nr2003::core {

// NR2003.exe 00544BB0 and 00544BE0, six bytes each. These views claim no storage extent.
std::uint32_t __cdecl game_server_mode_00544bb0() {
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_active_0074c86c);
}
std::uint32_t __cdecl game_server_sequence_00544be0() {
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_session_00bebd38 + 0x40);
}

// NR2003.exe 00546530, 34 bytes.
void __cdecl clear_server_pending_packet_00546530(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    server_record_field<std::uint8_t>(index, 4) = 0;
}

// NR2003.exe 00545290, 115 bytes. Only AL is defined for the actual callers.
std::uint8_t __cdecl send_server_pending_packet_00545290(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    if (server_record_field<std::uint8_t>(index, 4) == 0) return 0;
    if (network::context_send_available_005c2e40(context) <= 0) return 0;
    std::uint8_t packet[16];
    network::set_packet_count_005c3670(packet, 6);
    const auto value = *reinterpret_cast<volatile std::uint32_t*>(game_server_packet_value_00be1010);
    server_packet_field<std::uint8_t>(packet, 0) &= 0xBF;
    server_packet_field<std::uint32_t>(packet, 4) = value;
    network::enqueue_context_packets_005c2ec0(context, 1, packet);
    clear_server_pending_packet_00546530(context);
    return 1;
}

// NR2003.exe 005451F0, 146 bytes. The x87 status test retains unordered behavior.
void __cdecl send_server_model_status_005451f0(std::uint8_t* context) {
    if (network::context_send_available_005c2e40(context) < 1) return;
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    if (send_server_pending_packet_00545290(context) != 0) return;
    auto* previous = &server_record_field<double>(index, -0x18F);
    std::uint16_t status;
    using nr::physics::model_time_00509a20;
    __asm {
        call model_time_00509a20
        mov edx, previous
        fsub qword ptr [edx]
        fcomp qword ptr [random_five_006ed050]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) == 0 || server_record_field<std::uint8_t>(index, -0x187) != 0) {
        send_server_status_00544eb0(context);
        if (game_server_phase_count_00544e90() < 2) return;
        if (network::context_send_available_005c2e40(context) < 1) return;
    }
    if (game_server_record_state_00544d20(context) == 3)
        send_server_model_packet_00545310(context);
}

// NR2003.exe 00545310, 308 bytes. The selected age stays extended until the native comparison.
std::uint8_t __cdecl send_server_model_packet_00545310(std::uint8_t* context) {
    if (network::context_send_available_005c2e40(context) < 1) return 0;
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    void* cursor = nullptr;
    std::uint8_t* selected = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* candidate = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (*reinterpret_cast<std::uint8_t* volatile*>(candidate + 0x138F) == context) continue;
        auto* mask = reinterpret_cast<volatile std::uint32_t*>(candidate + 0x131B + (index >> 5) * 4u);
        if ((*mask & (1u << (index & 31u))) != 0) continue;
        if (selected != nullptr) {
            const auto now = static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
            std::int32_t delta = static_cast<std::int32_t>(now - *reinterpret_cast<volatile std::uint32_t*>(candidate + 0x1323));
            float elapsed;
            __asm {
                fild delta
                fstp elapsed
            }
            std::int32_t rate = network::task_rate_005f7c50();
            float candidate_age;
            __asm {
                fild rate
                fdivr elapsed
                fstp candidate_age
            }
            const auto selected_now = static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
            delta = static_cast<std::int32_t>(selected_now - *reinterpret_cast<volatile std::uint32_t*>(selected + 0x1323));
            __asm {
                fild delta
                fstp elapsed
            }
            rate = network::task_rate_005f7c50();
            std::uint16_t status;
            __asm {
                fild rate
                fdivr elapsed
                fcomp candidate_age
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x4100) != 0) continue;
            candidate = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        }
        selected = candidate;
    }
    if (selected == nullptr) return 0;
    network::enqueue_context_packets_005c2ec0(context, 1, selected + 0x1327);
    auto* mask = reinterpret_cast<volatile std::uint32_t*>(selected + 0x131B + (index >> 5) * 4u);
    *mask |= 1u << (index & 31u);
    return 1;
}
}
