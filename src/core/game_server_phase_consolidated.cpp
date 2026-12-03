#include "game_server_phases.h"
#include "../network/communication.h"
#include "../network/context_protocol.h"
#include "../network/session_queues.h"
#include "game_server_phase_service.h"
#include "task_clock_math.h"
#include "../menus/audio_root.h"
#include "../physics/track_coordinates.h"
#include "../physics/model_damage_totals.h"
#include "../network/socket_startup.h"
#include <intrin.h>

// === src/core/game_server_phase_visitors.cpp ===
namespace nr2003::core {

// NR2003.exe 00545710, 67 bytes; 00545CD0, 67 bytes.
void __cdecl visit_server_phase_one_00545710(std::uint8_t* context) {
    const auto state = network::context_state_005c2d40(context);
    if (state == 2) {
        update_server_transfer_005a7210(context);
        if (game_server_phase_00544e60() == 1) update_server_phase_one_context_005455d0(context);
    } else if (state > 2 && state <= 4) disconnect_game_server_model_00544d80(context);
}

void __cdecl visit_server_phase_two_00545cd0(std::uint8_t* context) {
    const auto state = network::context_state_005c2d40(context);
    if (state == 2) {
        update_server_transfer_005a7210(context);
        if (game_server_phase_00544e60() == 2) update_server_phase_two_context_005458a0(context);
    } else if (state > 2 && state <= 4) disconnect_game_server_model_00544d80(context);
}

// NR2003.exe 00545E60, 30 bytes; 00546650, 54 bytes.
void __cdecl visit_server_phase_two_tail_00545e60(std::uint8_t* context) {
    if (network::context_state_005c2d40(context) == 2) update_server_phase_two_tail_00545d20(context);
}

void __cdecl visit_server_phase_three_00546650(std::uint8_t* context) {
    const auto state = network::context_state_005c2d40(context);
    if (state == 2) {
        update_server_transfer_005a7210(context);
        network::clear_context_received_005c2fb0(context);
    } else if (state > 2 && state <= 4) disconnect_game_server_model_00544d80(context);
}

// NR2003.exe 00546690, 143 bytes. The native packet retains all sixteen bytes, including its uninitialized tail.
void __cdecl visit_server_phase_three_tail_00546690(std::uint8_t* context) {
    if (network::context_state_005c2d40(context) != 2) return;
    if (network::context_send_available_005c2e40(context) > 0) {
        prepare_server_phase_three_packet_00545090(context);
        if (network::context_send_available_005c2e40(context) > 0) {
            std::uint8_t packet[16];
            network::set_packet_count_005c3670(packet, 6);
            *static_cast<volatile std::uint8_t*>(packet) |= 0x40;
            const auto count = static_cast<std::uint32_t>(network::server_count_005f7cc0());
            const auto previous = *reinterpret_cast<volatile std::uint32_t*>(game_server_packet_count_00bebca8);
            *reinterpret_cast<volatile std::uint32_t*>(packet + 4) = count - previous;
            network::enqueue_context_packets_005c2ec0(context, 1, packet);
        }
    }
    network::context_index_005c2e10(context);
    const auto state = game_server_record_state_00544d20(context);
    if (state >= 2 && state <= 3) update_server_model_context_004fa490(context);
}

}

// === src/core/game_server_phase_service_state.cpp ===
namespace nr2003::core {
namespace {
template<class T> T volatile& field(std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(server_phase_service_00e0bef0) + offset);
}
std::uintptr_t model_address(std::int32_t model) {
    return reinterpret_cast<std::uintptr_t>(nr::physics::model_records_00acca30)
        + static_cast<std::uint32_t>(model) * 0x2214u;
}
}

// NR2003.exe 005A81B0, 89 bytes. The clear is only 148 DWORDs, not the complete service state.
void __cdecl initialize_server_phase_service_005a81b0() {
    __stosd(reinterpret_cast<unsigned long*>(server_phase_service_00e0bef0), 0, 0x94);
    const auto value = server_phase_percentage_00751ac4;
    if (value < 50) server_phase_percentage_00751ac4 = 50;
    else if (value > 99) server_phase_percentage_00751ac4 = 99;
    const float percent_scale = *reinterpret_cast<const float*>(&nr2003::menus::audio_percent_scale_006ea4a4);
    field<float>(0x2e8) = static_cast<float>(server_phase_percentage_00751ac4) * percent_scale;
}

// NR2003.exe 005A8420, 92 bytes. The context pointer reload follows the actual validity call.
std::uint32_t __cdecl eligible_server_response_005a8420(std::int32_t model) {
    if (model < 0 || model >= 48) return 0;
    const auto base = model_address(model);
    auto* context = reinterpret_cast<std::uint8_t* volatile*>(base + 0x138Fu);
    if (!network::valid_context_005c2cf0(*context)) return 0;
    if (network::context_state_005c2d40(*context) != 2) return 0;
    return *reinterpret_cast<volatile std::uint8_t*>(base + 0x1233u) != 0 ? 1 : 0;
}

// NR2003.exe 005A8480, 151 bytes.
void __cdecl record_server_response_005a8480(std::int32_t model, std::uint32_t response) {
    const float margin = *reinterpret_cast<const float*>(&server_phase_margin_006f3fe8);
    const double ratio = static_cast<double>(field<float>(0x2e8)) + static_cast<double>(margin);
    field<std::int32_t>(0x0c + response * 4u) = field<std::int32_t>(0x0c + response * 4u) + 1;
    const auto row_offset = static_cast<std::uint32_t>(model) * 10u;
    field<std::uint32_t>(0x1e + row_offset) = response;
    field<std::uint8_t>(0x1d + row_offset) = 0;
    const auto required = static_cast<std::int32_t>(
        ratio * static_cast<double>(field<std::int32_t>(8))
        + static_cast<double>(nr::physics::track_one_006e97d8));
    const auto accepted = field<std::int32_t>(0x18);
    const auto other = field<std::int32_t>(0x14);
    const auto rejected = field<std::int32_t>(0x10);
    const auto passed = accepted >= required;
    if (!passed) {
        const auto count = field<std::uint32_t>(8);
        const auto remaining = count - static_cast<std::uint32_t>(required) + 1u;
        const auto failed = static_cast<std::uint32_t>(other) + static_cast<std::uint32_t>(rejected);
        if (static_cast<std::int32_t>(failed) < static_cast<std::int32_t>(remaining)) return;
    }
    auto* receiver = field<void*>(0);
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    using Finish = void (__fastcall*)(void*, void*, std::uint32_t, std::int32_t, std::int32_t, std::int32_t);
    const auto flag_word = (response & 0xFFFFFF00u) | static_cast<std::uint8_t>(passed);
    reinterpret_cast<Finish>(static_cast<void* volatile*>(table)[3])(
        receiver, nullptr, flag_word, accepted, rejected, other);
    close_server_phase_service_005a8520(0);
}

// NR2003.exe 005A8520, 40 bytes. Notifications precede the final pointer clear.
void __cdecl close_server_phase_service_005a8520(std::int32_t code) {
    if (code != 0) {
        report_server_phase_code_005a8760(0x8A2);
        report_server_phase_code_005a8760(code);
    }
    field<std::uint32_t>(0) = 0;
}

// NR2003.exe 005A8550, 104 bytes. Error stores can alias later service reads.
std::uint32_t __cdecl choose_server_response_005a8550(std::uint32_t* error, std::uint32_t response, std::int32_t model) {
    auto* output = static_cast<volatile std::uint32_t*>(error);
    if (field<void*>(0) == nullptr) { *output = 0x899; return 0; }
    *output = 0x89D;
    const auto offset = static_cast<std::uint32_t>(model) * 10u;
    if (field<std::uint8_t>(0x1C + offset) == 0) return 0;
    *output = 0x89E;
    if (field<std::uint32_t>(0x1E + offset) != 0) return 0;
    if (response == 0) { *output = 0x89F; return 0; }
    record_server_response_005a8480(model, response);
    return 1;
}

}

// === src/core/game_server_phase_service_data.cpp ===
namespace nr2003::core {
volatile std::int32_t server_phase_percentage_00751ac4 = 50;
const std::uint32_t server_phase_margin_006f3fe8 = 0x38D1B717;
}
