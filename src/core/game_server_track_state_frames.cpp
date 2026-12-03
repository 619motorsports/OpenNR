#include "game_server_track_state.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::model_interface_00538ab0;
using nr::physics::race_interface_00538ae0;
using nr::physics::ModelLapRecords;
using nr::physics::ModelLapFlags;
using nr::physics::track_constant_006ea4b0;
using network::client_race_interface_00538b30;
using network::lock_protected_005f5890;
using network::unlock_protected_005f58a0;

static const float controller_scale_origin_006f47d8 = 275.0f;

namespace {
double read_protected_time(std::uint8_t* self) {
    void* const lock_obj = self + 0x518;
    lock_protected_005f5890(lock_obj);
    const auto* src_a = server_packet_field<const std::uint32_t*>(self, 0x50C);
    const auto* src_b = server_packet_field<const std::uint32_t*>(self, 0x514);
    std::uint32_t words[2];
    words[0] = src_a[0] ^ src_b[0];
    words[1] = src_a[1] ^ src_b[1];
    unlock_protected_005f58a0(lock_obj);
    double value = 0.0;
    std::memcpy(&value, words, sizeof(value));
    return value;
}
} // namespace

// Main 0051BE00, 25 bytes. Declared void in header; binary ABI returns float in x87 ST(0).
void TrackControllerState::scale_0051be00(std::uint32_t value_bits) {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    float value = 0.0f;
    std::memcpy(&value, &value_bits, sizeof(value));
    const float numerator = *reinterpret_cast<const float*>(controller_scale_numerator_006f4784);
    const double result = static_cast<double>(controller_scale_origin_006f47d8) -
        (static_cast<double>(numerator) / static_cast<double>(server_packet_field<float>(self, 0x438))) *
        static_cast<double>(value);
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld qword ptr [result]
}

// Main 0051BE20, 232 bytes.
void TrackControllerState::snapshot_time_0051be20(std::uint32_t update_flag) {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    const double prev_time = server_packet_field<double>(self, 0x538);
    const double threshold = *reinterpret_cast<const double*>(track_constant_006ea4b0);
    if (prev_time > threshold && (update_flag & 0xFFu) != 0) {
        const double current_time = read_protected_time(self);
        const float smooth_new = *reinterpret_cast<const float*>(controller_smoothing_new_006ea674);
        const float smooth_old = *reinterpret_cast<const float*>(controller_smoothing_old_006ea670);
        const double smoothed = (prev_time - current_time) * static_cast<double>(smooth_new) +
                                static_cast<double>(server_packet_field<float>(self, 0x540)) *
                                    static_cast<double>(smooth_old);
        server_packet_field<float>(self, 0x540) = static_cast<float>(smoothed);
    }
    server_packet_field<double>(self, 0x538) = read_protected_time(self);
}

// Main 0051BF10, 201 bytes.
void TrackControllerState::update_background_lap_0051bf10() {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    auto* model = server_packet_field<std::uint8_t*>(self, 0x56E);
    if (model == nullptr)
        return;
    auto* state_obj = server_packet_field<std::uint8_t*>(model, 0x5AE);
    if (state_obj != nullptr) {
        const auto mode = server_packet_field<std::uint32_t>(state_obj, 0x50);
        if (mode == 2 || mode == 4)
            server_packet_field<std::uint8_t>(self, 0x565) = 1;
    }

    using GetRecordsFn = void* (__thiscall*)(void*);
    using GetFlagFn = std::uint32_t (__thiscall*)(void*);

    const auto car_index = server_packet_field<std::int32_t>(model, 0x5B2);
    auto* bg = reinterpret_cast<std::uint8_t*>(background_first_object_00538b00());
    auto* bg_vt = server_packet_field<std::uint8_t*>(bg, 0);
    auto* records = static_cast<ModelLapRecords*>(server_packet_field<GetRecordsFn>(bg_vt, 0x30)(bg));
    const auto lap_count = records->lap_count_005443c0(car_index);

    if (lap_count <= server_packet_field<std::int32_t>(self, 0x544))
        return;

    server_packet_field<std::int32_t>(self, 0x544) = lap_count;
    auto* client_race = reinterpret_cast<std::uint8_t*>(client_race_interface_00538b30());
    auto* race_vt = server_packet_field<std::uint8_t*>(client_race, 0);
    const std::uint8_t race_flag_zero = (server_packet_field<GetFlagFn>(race_vt, 0x34)(client_race) == 0) ? 1u : 0u;

    model = server_packet_field<std::uint8_t*>(self, 0x56E);
    const auto car_index_2 = server_packet_field<std::int32_t>(model, 0x5B2);
    bg = reinterpret_cast<std::uint8_t*>(background_first_object_00538b00());
    bg_vt = server_packet_field<std::uint8_t*>(bg, 0);
    auto* lap_flags = static_cast<ModelLapFlags*>(server_packet_field<GetRecordsFn>(bg_vt, 0x30)(bg));
    const bool lap_flag_clear = ((lap_flags->lap_flag_005438c0(car_index_2, lap_count) & 0xFFu) == 0);

    const std::uint8_t should_update =
        (race_flag_zero != 0 && lap_flag_clear &&
         server_packet_field<std::uint8_t>(self, 0x564) != 0 &&
         server_packet_field<std::uint8_t>(self, 0x565) == 0)
            ? 1u
            : 0u;
    snapshot_time_0051be20(should_update);
    server_packet_field<std::uint8_t>(self, 0x564) = race_flag_zero;
    server_packet_field<std::uint8_t>(self, 0x565) = 0;
}

// Main 0051BFE0, 201 bytes.
void ServerStepModel::prepare_0051bfe0() {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    auto* model = server_packet_field<std::uint8_t*>(self, 0x56E);
    if (model == nullptr)
        return;
    auto* state_obj = server_packet_field<std::uint8_t*>(model, 0x5AE);
    if (state_obj != nullptr) {
        const auto mode = server_packet_field<std::uint32_t>(state_obj, 0x50);
        if (mode == 2 || mode == 4)
            server_packet_field<std::uint8_t>(self, 0x565) = 1;
    }

    using GetRecordsFn = void* (__thiscall*)(void*);
    using GetFlagFn = std::uint32_t (__thiscall*)(void*);

    const auto car_index = server_packet_field<std::int32_t>(model, 0x5B2);
    auto* iface = reinterpret_cast<std::uint8_t*>(model_interface_00538ab0());
    auto* iface_vt = server_packet_field<std::uint8_t*>(iface, 0);
    auto* records = static_cast<ModelLapRecords*>(server_packet_field<GetRecordsFn>(iface_vt, 0x30)(iface));
    const auto lap_count = records->lap_count_005443c0(car_index);

    if (lap_count <= server_packet_field<std::int32_t>(self, 0x544))
        return;

    server_packet_field<std::int32_t>(self, 0x544) = lap_count;
    auto* race_iface = reinterpret_cast<std::uint8_t*>(race_interface_00538ae0());
    auto* race_vt = server_packet_field<std::uint8_t*>(race_iface, 0);
    const std::uint8_t race_flag_zero = (server_packet_field<GetFlagFn>(race_vt, 0x38)(race_iface) == 0) ? 1u : 0u;

    model = server_packet_field<std::uint8_t*>(self, 0x56E);
    const auto car_index_2 = server_packet_field<std::int32_t>(model, 0x5B2);
    iface = reinterpret_cast<std::uint8_t*>(model_interface_00538ab0());
    iface_vt = server_packet_field<std::uint8_t*>(iface, 0);
    auto* lap_flags = static_cast<ModelLapFlags*>(server_packet_field<GetRecordsFn>(iface_vt, 0x30)(iface));
    const bool lap_flag_clear = ((lap_flags->lap_flag_005438c0(car_index_2, lap_count) & 0xFFu) == 0);

    const std::uint8_t should_update =
        (race_flag_zero != 0 && lap_flag_clear &&
         server_packet_field<std::uint8_t>(self, 0x564) != 0 &&
         server_packet_field<std::uint8_t>(self, 0x565) == 0)
            ? 1u
            : 0u;
    reinterpret_cast<TrackControllerState*>(self)->snapshot_time_0051be20(should_update);
    server_packet_field<std::uint8_t>(self, 0x564) = race_flag_zero;
    server_packet_field<std::uint8_t>(self, 0x565) = 0;
}

}
