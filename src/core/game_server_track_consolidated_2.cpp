#include "game_server_track_frame.h"
#include "game_server_track_reactions.h"
#include "game_server_track_input.h"
#include "../physics/pit_lane_query.h"

// === src/core/game_server_track_frame_spacing.cpp ===
namespace nr2003::core {

// Main 0051EFF0, 59 bytes. Declared void in header; binary ABI returns spacing in x87 ST(0).
void __cdecl track_frame_spacing_0051eff0(void* first, void* second) {
    using nr::physics::track_half_006ea44c;
    auto* a = static_cast<std::uint8_t*>(first);
    auto* b = static_cast<std::uint8_t*>(second);
    const float scale = (server_packet_field<float>(a, 0x1AC2) + server_packet_field<float>(b, 0x1AC2)) * track_half_006ea44c;
    const float delta = server_packet_field<float>(a, 0x186A) - server_packet_field<float>(b, 0x186A);
    using WrapFn = double (__cdecl*)(float);
    const double wrapped = reinterpret_cast<WrapFn>(&track_position_wrap_0051700a)(delta);
    const double result = wrapped * static_cast<double>(scale);
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld qword ptr [result]
}

}

// === src/core/game_server_track_controls.cpp ===
namespace nr2003::core {
// NR2003.exe 005AF840, 75 bytes.
void __cdecl update_session_input_005af840() {
    poll_session_input_005af890();
    if (session_input_active_0057af40(0xD4) != 0) reset_session_input_005aee00();
    const auto mode = *reinterpret_cast<volatile std::uint32_t*>(track_input_mode_00751fe0);
    if (mode == 0xFFFFFF80u) return;
    for (std::uint32_t index = 0; index < sizeof(session_input_commands_00751e9c) / sizeof(SessionInputCommand); ++index) {
        if (index == mode) {
            session_input_commands_00751e9c[index].callback();
            break;
        }
    }
    clear_session_input_005af0d0(0);
}

// NR2003.exe 0050D710, 110 bytes.
void __cdecl release_track_pending_0050d710() {
    for (std::uint32_t index = 0; index < 15; ++index) {
        auto& pending = *reinterpret_cast<volatile std::uint8_t*>(track_pending_slots_00b8f20c + index);
        if (pending != 0) {
            release_track_slot_0050d780(index);
            pending = 0;
        }
    }
    auto* first = *reinterpret_cast<void* volatile*>(track_pending_first_00b8faf4);
    if (first != nullptr) release_track_object_00583aa0(first);
    auto* second = *reinterpret_cast<void* volatile*>(track_pending_second_00b8faf8);
    *reinterpret_cast<volatile std::uint32_t*>(track_pending_first_00b8faf4) = 0;
    if (second != nullptr) release_track_object_00583aa0(second);
    auto* third = *reinterpret_cast<void* volatile*>(track_pending_third_00b8fafc);
    *reinterpret_cast<volatile std::uint32_t*>(track_pending_second_00b8faf8) = 0;
    if (third != nullptr) release_track_object_00583aa0(third);
    *reinterpret_cast<volatile std::uint32_t*>(track_pending_third_00b8fafc) = 0;
}

// NR2003.exe 004018D0, 213 bytes.
void __cdecl reset_track_controllers_004018d0() {
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (server_packet_field<std::uint8_t>(model, 0x59B) == 0) continue;
        std::uint8_t* controller;
        if (model == *reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::selected_model_00760b38)) {
            const auto mode = nr::physics::race_mode_005099b0();
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            controller = mode == 7 ? track_selected_controller_00760fc0 : track_default_controller_00b8f1a4;
        } else {
            const auto mode = nr::physics::race_mode_005099b0();
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            if (mode == 4) controller = track_mode_four_controller_00760ff4;
            else if (mode == 5) controller = track_mode_five_controller_00760fec;
            else if (mode == 7) controller = track_race_controller_00761010;
            else controller = track_default_controller_00b8f1a4;
        }
        server_packet_field<std::uint8_t*>(model, 0x13A3) = controller;
        controller = server_packet_field<std::uint8_t*>(model, 0x13A3);
        auto* table = server_packet_field<std::uint8_t*>(controller, 0);
        using Callback = void (__fastcall*)(void*, void*, void*);
        server_packet_field<Callback>(table, 0)(controller, nullptr, model);
    }
}

static std::uint8_t* track_configuration() {
    if (in_server_005f8890()) return static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
    if (in_background_005f8870()) return background_configuration_0055a680();
    return nullptr;
}

// NR2003.exe 0045AE20, 71 bytes; 0045AE70, 69 bytes; 0045AEC0, 71 bytes.
void __cdecl set_track_target_0045ae20(std::uint32_t value) {
    auto* configuration = track_configuration();
    if (configuration == nullptr) return;
    const auto index = configuration_track_index_005954d0(configuration);
    const auto flags = (server_packet_field<std::uint32_t>(configuration, 0x4C) >> 25) & 1u;
    write_track_target_0045ad40(flags, 0, index, *reinterpret_cast<volatile std::uint32_t*>(&value));
}
std::int32_t __cdecl track_target_count_0045ae70() {
    auto* configuration = track_configuration();
    if (configuration == nullptr) return 0;
    const auto index = configuration_track_index_005954d0(configuration);
    const auto flags = (server_packet_field<std::uint32_t>(configuration, 0x4C) >> 25) & 1u;
    return read_track_target_count_0045ad70(flags, 0, index);
}
void __cdecl set_track_target_count_0045aec0(std::uint32_t value) {
    auto* configuration = track_configuration();
    if (configuration == nullptr) return;
    const auto index = configuration_track_index_005954d0(configuration);
    const auto flags = (server_packet_field<std::uint32_t>(configuration, 0x4C) >> 25) & 1u;
    write_track_target_count_0045ada0(flags, 0, index, *reinterpret_cast<volatile std::uint32_t*>(&value));
}
}
