#include "game_server_track_frame.h"
#include "physics/model_drafting.h"
#include "crt_curve_math.h"
#include "game_server_model_prepare.h"
#include "game_server_session_transition.h"
#include "game_server_track_updates.h"
#include "menus/audio_root.h"
#include "menus/lap_time_class.h"
#include "physics/model_lap_discovery_value.h"
#include "physics/model_wear.h"
#include "physics/track_coordinates.h"
#include "physics/track_frame.h"
#include "platform_input.h"
#include "recorded_model_activation.h"
#include "game_server_track_state.h"
#include "game_server_track_step.h"
#include "game_server_track_dependencies.h"
#include <intrin.h>
#include "game_server_track_geometry.h"
#include "game_server_track_reactions.h"
#include "game_server_track_providers.h"
#include "game_server_track_initialize.h"
#include "startup_ratios.h"
#include "game_server_track_input.h"
#include "../network/session_transition.h"
#include "../physics/coefficient_table.h"
#include "../physics/model_damage_totals.h"
#include "crt_formatted_output.h"
#include "crt_locale.h"
#include "series_profiles.h"
#include <cmath>
#include <cstring>

// === src/core/game_server_track_frame_finish.cpp ===
namespace nr2003::core {

// Main 0051F9B0, 64 bytes. Each callback can change the next link and current head.
void __cdecl finish_track_frame_0051f9b0() {
    if (nr::physics::race_mode_005099b0() == 5) return;
    std::uint8_t* model = nullptr;
    for (;;) {
        if (model) {
            const auto link = server_packet_field<std::uintptr_t>(model, 4);
            model = link ? reinterpret_cast<std::uint8_t*>(link - 4u) : nullptr;
            if (model == server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0)) return;
        } else {
            model = server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0);
        }
        if (!model) return;
        nr::physics::update_model_drafting_005afd80(model);
    }
}

}

// === src/core/game_server_track_frame_bank.cpp ===
namespace nr2003::core {

namespace {
const DWORD length_scale_bits_006f51e0 = 0xba03126fu;

__forceinline void read_recorded_bank_sample(std::uint8_t* record, volatile DWORD& sample) {
    auto* const lock = record + 0x80;
    network::lock_protected_005f5890(lock);
    auto* const key = server_packet_field<const volatile std::uint32_t*>(record, 0x7c);
    auto* const encoded = server_packet_field<const volatile std::uint32_t*>(record, 0x74);
    const auto encoded_bits = *encoded;
    const auto key_bits = *key;
    sample = encoded_bits ^ key_bits;
    network::unlock_protected_005f58a0(lock);
}
} // namespace

// Main 0052D340–0052D464. The packed counters are all read before any are written.
void TrackFrameModel::rewind_segment_0052d340() {
    using menus::audio_percent_scale_006ea4a4;
    using nr::physics::read_model_lap_value_005443e0;
    using nr::physics::track_length_00516e1a;
    using nr::physics::track_one_006e97d8;

    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto counter_1a7a = server_packet_field<std::uint32_t>(model, 0x1a7a);
    const auto counter_1a7e = server_packet_field<std::uint32_t>(model, 0x1a7e);
    const auto counter_1a82 = server_packet_field<std::uint32_t>(model, 0x1a82);
    server_packet_field<std::uint32_t>(model, 0x1a7a) = counter_1a7a + 1u;
    server_packet_field<std::uint32_t>(model, 0x1a7e) = counter_1a7e + 1u;
    server_packet_field<std::uint32_t>(model, 0x1a82) = counter_1a82 + 1u;

    if (nr::physics::race_mode_005099b0() == 7) {
        const float session_laps = static_cast<float>(static_cast<std::int32_t>(server_session_laps_00509a00()));

        auto* model_interface = reinterpret_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0());
        auto* vt = server_packet_field<std::uint8_t*>(model_interface, 0);
        using GetRecordsFn = void* (__thiscall*)(void*);
        void* records = server_packet_field<GetRecordsFn>(vt, 0x30)(model_interface);
        std::uint32_t lap_output = 0;
        const std::int32_t lap_val = static_cast<std::int32_t>(
            read_model_lap_value_005443e0(records, nullptr, &lap_output));
        const float laps_remaining = session_laps - static_cast<float>(lap_val);

        auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
        const auto configured_span = server_packet_field<std::uint32_t>(configuration, 0x60);
        const float percent_scale = *reinterpret_cast<const float*>(&audio_percent_scale_006ea4a4);
        const float span_threshold = *reinterpret_cast<const float*>(&input_span_threshold_006e9824);
        const double scaled_span = static_cast<double>(configured_span) * static_cast<double>(percent_scale);
        const double denom = (scaled_span < static_cast<double>(span_threshold))
            ? (static_cast<double>(span_threshold) / scaled_span) * static_cast<double>(session_laps)
            : static_cast<double>(session_laps);
        const float blend = static_cast<float>(
            static_cast<double>(track_one_006e97d8) - static_cast<double>(laps_remaining) / denom);
        std::uint32_t blend_bits = 0;
        std::memcpy(&blend_bits, &blend, sizeof(blend_bits));
        reinterpret_cast<ModelPreparationWeights*>(model + 0x16be)->set_blend_004f71b0(blend_bits);
    }

    using TrackLengthFn = double (__cdecl*)();
    float length_scale = 0.0f;
    std::memcpy(&length_scale, &length_scale_bits_006f51e0, sizeof(length_scale));
    const double exp_arg = reinterpret_cast<TrackLengthFn>(&track_length_00516e1a)() * static_cast<double>(length_scale);
    const double factor = static_cast<double>(track_one_006e97d8) - std::pow(2.0, exp_arg);
    const float cur_1a86 = server_packet_field<float>(model, 0x1a86);
    auto* controller = server_packet_field<std::uint8_t*>(model, 0x13a3);
    server_packet_field<float>(model, 0x1a86) = static_cast<float>(
        (static_cast<double>(track_one_006e97d8) - static_cast<double>(cur_1a86)) * factor +
        static_cast<double>(cur_1a86));
    auto* ctrl_vt = server_packet_field<std::uint8_t*>(controller, 0);
    using NotifyFn = void (__thiscall*)(void*, void*);
    server_packet_field<NotifyFn>(ctrl_vt, 8)(controller, model);
}

// Main 0052D470–0052D6FD.
void TrackFrameModel::advance_segment_0052d470() {
    using menus::lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40;
    using nr::physics::ModelLapFlags;
    using nr::physics::ModelLapRecords;
    using nr::physics::model_interface_00538ab0;
    using nr::physics::race_interface_00538ae0;
    using nr::physics::surface_quarter_006ea50c;
    using nr::physics::track_one_006e97d8;

    using GetRecordsFn = void* (__thiscall*)(void*);
    using GetRaceFlagFn = std::uint32_t (__thiscall*)(void*);

    auto* const model = reinterpret_cast<std::uint8_t*>(this);
    do {
        if (server_packet_field<std::uint32_t>(model, 0x2210) == 0)
            break;

        const auto car_index = server_packet_field<std::int32_t>(model, 0x5b2);
        auto* iface = reinterpret_cast<std::uint8_t*>(model_interface_00538ab0());
        auto* iface_vt = server_packet_field<std::uint8_t*>(iface, 0);
        auto* records = static_cast<ModelLapRecords*>(server_packet_field<GetRecordsFn>(iface_vt, 0x30)(iface));
        const std::int32_t lap = records->lap_count_005443c0(car_index);
        if (lap < 0)
            break;

        const auto car_index_2 = server_packet_field<std::int32_t>(model, 0x5b2);
        iface = reinterpret_cast<std::uint8_t*>(model_interface_00538ab0());
        iface_vt = server_packet_field<std::uint8_t*>(iface, 0);
        auto* lap_flags = static_cast<ModelLapFlags*>(server_packet_field<GetRecordsFn>(iface_vt, 0x30)(iface));
        if ((lap_flags->lap_flag_005438c0(car_index_2, lap) & 0xFFu) != 0)
            break;

        const auto car_index_3 = server_packet_field<std::uint32_t>(model, 0x5b2);
        iface = reinterpret_cast<std::uint8_t*>(model_interface_00538ab0());
        iface_vt = server_packet_field<std::uint8_t*>(iface, 0);
        void* lap_obj = server_packet_field<GetRecordsFn>(iface_vt, 0x30)(iface);
        const float timestamp = static_cast<float>(
            lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40(
                lap_obj, nullptr, car_index_3, static_cast<std::uint32_t>(lap)));
        const auto slot_idx = server_packet_field<std::uint32_t>(model, 0x21f0);
        server_packet_field<float>(model, 0x21f4u + slot_idx * 4u) = timestamp;

        auto& write_index = server_packet_field<std::uint32_t>(model, 0x21f0);
        const auto incremented = write_index + 1u;
        write_index = incremented;
        if (static_cast<std::int32_t>(incremented) > 5)
            write_index = 0;

        server_packet_field<float>(model, 0x2208) = server_packet_field<float>(model, 0x21f4);
        for (std::uint32_t i = 0; i < 4; ++i) {
            const float candidate = server_packet_field<float>(model, 0x21f8u + i * 4u);
            if (server_packet_field<float>(model, 0x2208) > candidate)
                server_packet_field<float>(model, 0x2208) = candidate;
        }
        if (server_packet_field<float>(model, 0x2208) > track_one_006e97d8) {
            server_packet_field<float>(model, 0x220c) = static_cast<float>(
                static_cast<double>(track_one_006e97d8) / static_cast<double>(server_packet_field<float>(model, 0x2208)));
        } else {
            server_packet_field<std::uint32_t>(model, 0x220c) = 0x3f800000u;
        }

        if (lap >= server_packet_field<std::int32_t>(track_target_count_00bdaa38, 0))
            break;
        if (nr::physics::race_mode_005099b0() != 7)
            break;
        auto* const model_interface = static_cast<std::uint8_t*>(model_interface_00538ab0());
        if (server_packet_field<std::uint8_t>(model_interface, 0x10327) != 0)
            break;

        auto* const session = static_cast<std::uint8_t*>(server_session_interface_00538ac0());
        const auto active = server_packet_field<std::uint8_t>(model, 0x59b);
        const auto selected = server_packet_field<std::uint32_t>(session, 0x30);
        auto* const row = reinterpret_cast<std::uint8_t*>(
            reinterpret_cast<std::uintptr_t>(track_values_00bd7a20) + static_cast<std::uint32_t>(lap) * 24u);
        if (active == 0) {
            server_packet_field<float>(row, 0) = timestamp;
            // The selected CRT initializer constructs these four records.
            volatile DWORD sample0, sample1, sample2, sample3;
            read_recorded_bank_sample(recorded_banks_00bf3a20, sample0);
            read_recorded_bank_sample(recorded_banks_00bf3a20 + 0xa39u, sample1);
            read_recorded_bank_sample(recorded_banks_00bf3a20 + 2 * 0xa39u, sample2);
            read_recorded_bank_sample(recorded_banks_00bf3a20 + 3 * 0xa39u, sample3);
            auto to_float = [](DWORD bits) {
                float v = 0.0f;
                std::memcpy(&v, &bits, sizeof(v));
                return v;
            };
            server_packet_field<float>(row, 4) = static_cast<float>(
                (static_cast<double>(to_float(sample0)) + static_cast<double>(to_float(sample1)) +
                 static_cast<double>(to_float(sample2)) + static_cast<double>(to_float(sample3))) *
                static_cast<double>(*reinterpret_cast<const float*>(&surface_quarter_006ea50c)));
        } else if (server_packet_field<std::uint32_t>(model, 0x5b2) == selected) {
            server_packet_field<float>(row, 0x0c) = timestamp;
            server_packet_field<std::uint32_t>(row, 0x14) = *reinterpret_cast<const std::uint32_t*>(track_target_first_00748520);
            server_packet_field<float>(row, 0x10) = static_cast<float>(
                (static_cast<double>(server_packet_field<float>(model, 0x1cba)) +
                 static_cast<double>(server_packet_field<float>(model, 0x1cb6)) +
                 static_cast<double>(server_packet_field<float>(model, 0x1cb2)) +
                 static_cast<double>(server_packet_field<float>(model, 0x1cae))) *
                static_cast<double>(*reinterpret_cast<const float*>(&surface_quarter_006ea50c)));
        }
    } while (false);

    auto* race_iface = reinterpret_cast<std::uint8_t*>(race_interface_00538ae0());
    auto* race_vt = server_packet_field<std::uint8_t*>(race_iface, 0);
    server_packet_field<std::uint32_t>(model, 0x2210) =
        (server_packet_field<GetRaceFlagFn>(race_vt, 0x38)(race_iface) == 0) ? 1u : 0u;
}

// Main 0052E0A0. The conversion uses the current x87 rounding mode.
void TrackFrameModel::activate_bank_0052e0a0(std::uint32_t amount_bits) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto index = server_packet_field<std::uint32_t>(model, 0x5b2);
    activate_bank_model_00578ec0(server_model_bank_00c74e20, nullptr, index);
    float amount = 0.0f;
    std::memcpy(&amount, &amount_bits, sizeof(amount));
    server_packet_field<std::int32_t>(model, 0x1b12) = static_cast<std::int32_t>(std::lrint(amount));
}

// Main 0052E0D0, 18 bytes.
void TrackFrameModel::detach_bank_0052e0d0() {
    const auto index = server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0x5b2);
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->detach_model_00578f20(index);
}

}

// === src/core/game_server_track_state.cpp ===
namespace nr2003::core {

static const double controller_random_span_006ea4e8 = -90.0;

// Main 0051A9C0, 246 bytes. Service calls can change the countdown and flags.
void TrackControllerState::advance_flags_0051a9c0() {
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    auto flags = server_packet_field<std::uint32_t>(object, 0x548);
    if (flags & 0x20) return;
    if (flags & 2) {
        std::int32_t stage;
        if (in_background_005f8870()) stage = network::controller_stage_thunk_005672e0();
        else {
            if (!in_server_005f8890()) return;
            stage = game_server_model_mode_00509b60(-1);
        }
        if (stage < 2) return;
        const auto count = server_packet_field<std::uint32_t>(object, 0x54c);
        if (static_cast<std::int32_t>(count) < 0) {
            using RandomFn = double (__cdecl*)(std::uint32_t);
            const auto converted = static_cast<std::uint32_t>(
                static_cast<std::int32_t>(reinterpret_cast<RandomFn>(&random_uniform_005f56b0)(0) * controller_random_span_006ea4e8));
            server_packet_field<std::uint32_t>(object, 0x54c) = 90u - converted;
            return;
        }
        const auto next = count - 1u;
        server_packet_field<std::uint32_t>(object, 0x54c) = next;
        if (static_cast<std::int32_t>(next) < 0) {
            flags = server_packet_field<std::uint32_t>(object, 0x548);
            server_packet_field<std::uint32_t>(object, 0x548) = flags | 0x20u;
            server_packet_field<std::uint32_t>(object, 0x550) = 0x3e800000u;
        }
        return;
    }
    flags = server_packet_field<std::uint32_t>(object, 0x548);
    if (((1u << ((flags >> 4) & 1u)) & (flags >> 2) & 3u) == 0) return;
    flags = server_packet_field<std::uint32_t>(object, 0x548);
    if ((flags & 0x10u) >= 0x20u) return;
    const auto selected = ((((flags & 0xfffffff0u) - 1u) ^ flags) & 0x10u) ^ flags;
    server_packet_field<std::uint32_t>(object, 0x548) = selected;
    server_packet_field<std::uint32_t>(object, 0x548) = (selected & 0xfffffffdu) ^ 2u;
}
}

// === src/core/game_server_track_step.cpp ===
namespace nr2003::core {
using namespace nr::physics;
using namespace nr2003::network;
using nr2003::menus::audio_percent_scale_006ea4a4;
using nr2003::menus::audio_fade_step_006ea4cc;

// Little-endian x87 operands, with the width read by 0051AAC0.
alignas(8) const std::uint8_t controller_step_constant_006e9830[]{0, 0, 0, 0, 0, 0, 0, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006ea504[]{0x9a, 0x99, 0x19, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006ea698[]{0xcd, 0xcc, 0xac, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006ec744[]{0x33, 0x33, 0xb3, 0x3e};
alignas(8) const std::uint8_t controller_step_constant_006ecfe8[]{0, 0, 0, 0, 0, 0, 0xe8, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006ed000[]{0, 0, 0x48, 0x42};
alignas(4) const std::uint8_t controller_step_constant_006ee390[]{0xcd, 0xcc, 0xcc, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006ee4c4[]{0x9a, 0x99, 0x19, 0x3e};
alignas(4) const std::uint8_t controller_step_constant_006ee598[]{0, 0, 0x20, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006ee5a4[]{0x00, 0x00, 0xd2, 0x42};
alignas(8) const std::uint8_t controller_step_constant_006ef720[]{0x9a, 0x99, 0x99, 0x99, 0x99, 0x99, 0xc9, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006efac4[]{0x55, 0x55, 0x55, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f053c[]{0x33, 0x33, 0x73, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f21d4[]{0x89, 0x88, 0x88, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006f4714[]{0x00, 0x00, 0x40, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f4768[]{0x4a, 0x77, 0xd6, 0x3d};
alignas(4) const std::uint8_t controller_step_constant_006f476c[]{0x00, 0x90, 0xb0, 0x45};
alignas(8) const std::uint8_t controller_step_constant_006f4770[]{0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0xf3, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f4778[]{0xa1, 0x0e, 0xea, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006f477c[]{0x29, 0x5c, 0x8f, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f4780[]{0x52, 0xb8, 0x7e, 0x3f};
alignas(4) const std::uint8_t controller_scale_numerator_006f4784[]{0x00, 0x00, 0xe6, 0x42};
alignas(4) const std::uint8_t controller_step_constant_006f4788[]{0x89, 0x88, 0x08, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006f478c[]{0xb4, 0xa2, 0x91, 0x3a};
alignas(4) const std::uint8_t controller_step_constant_006f4790[]{0xac, 0xc5, 0x27, 0x36};
alignas(4) const std::uint8_t controller_step_constant_006f4794[]{0xee, 0x68, 0x67, 0x36};
alignas(4) const std::uint8_t controller_step_constant_006f4798[]{0x00, 0xc0, 0xda, 0x46};
alignas(4) const std::uint8_t controller_step_constant_006f479c[]{0xf6, 0x28, 0x3c, 0x3e};
alignas(4) const std::uint8_t controller_step_constant_006f47a0[]{0, 0x80, 0x3b, 0x46};
alignas(4) const std::uint8_t controller_step_constant_006f47a4[]{0x71, 0x3d, 0x4a, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f47a8[]{0xc7, 0xfa, 0x50, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006f47b0[]{0x50, 0x26, 0xae, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006f47b4[]{0x66, 0x66, 0x26, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f47b8[]{0x33, 0x33, 0xeb, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006f47bc[]{0x88, 0xc6, 0xfa, 0x3d};
alignas(4) const std::uint8_t controller_step_constant_006f47c0[]{0x15, 0xbc, 0x1c, 0x3f};
alignas(8) const std::uint8_t controller_step_constant_006f47c8[]{0x00, 0x00, 0x00, 0xe0, 0x4d, 0x62, 0x50, 0x3f};
alignas(8) const std::uint8_t controller_step_constant_006f47d0[]{0xa5, 0x7c, 0x80, 0xe5, 0xb7, 0x16, 0xf3, 0x3d};

namespace {
float step_const_f(const std::uint8_t* ptr) {
    float value = 0.0f;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

double step_const_d(const std::uint8_t* ptr) {
    double value = 0.0;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

std::uint32_t step_float_to_bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

float step_bits_to_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

double step_read_protected_double(std::uint8_t* cell) {
    void* const lock = cell + 0x0C;
    lock_protected_005f5890(lock);
    const auto* a = server_packet_field<const std::uint32_t*>(cell, 0);
    const auto* b = server_packet_field<const std::uint32_t*>(cell, 8);
    std::uint32_t words[2] = {a[0] ^ b[0], a[1] ^ b[1]};
    unlock_protected_005f58a0(lock);
    double value = 0.0;
    std::memcpy(&value, words, sizeof(value));
    return value;
}

float step_read_protected_float(std::uint8_t* cell) {
    void* const lock = cell + 0x0C;
    lock_protected_005f5890(lock);
    const auto* a = server_packet_field<const std::uint32_t*>(cell, 0);
    const auto* b = server_packet_field<const std::uint32_t*>(cell, 8);
    const std::uint32_t bits = a[0] ^ b[0];
    unlock_protected_005f58a0(lock);
    return step_bits_to_float(bits);
}

void step_store_protected_double_zero(std::uint8_t* cell) {
    void* const lock = cell + 0x0C;
    lock_protected_005f5890(lock);
    const auto* shadow = server_packet_field<const std::uint32_t*>(cell, 4);
    const auto* mask = reinterpret_cast<const std::uint32_t*>(protected_double_mask_00f72120);
    const std::uint32_t expected[2] = {shadow[0] ^ mask[0], shadow[1] ^ mask[1]};
    const auto* primary = server_packet_field<const std::uint32_t*>(cell, 0);
    if (expected[0] != primary[0] || expected[1] != primary[1]) {
        std::uint32_t stamp = 0;
        do {
            stamp = static_cast<std::uint32_t>(rdtsc_005cfcfc());
            protected_fault_00f7212c = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x3Fu) == 0) {
        auto* key = server_packet_field<std::uint32_t*>(cell, 8);
        key[0] = static_cast<std::uint32_t>(rdtsc_005cfcfc());
        key[1] = static_cast<std::uint32_t>(rdtsc_005cfcfc());
    }
    const double zero = 0.0;
    read_protected_words_0040e980(
        server_packet_field<void*>(cell, 0), &zero, server_packet_field<const void*>(cell, 8), 8);
    read_protected_words_0040e980(
        server_packet_field<void*>(cell, 4), protected_double_mask_00f72120, server_packet_field<const void*>(cell, 0), 8);
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x3FFu) == 0)
        server_packet_field<void*>(cell, 8) = relocate_double_cell_0051c850(cell, nullptr, server_packet_field<void*>(cell, 8));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x1FFu) == 0)
        server_packet_field<void*>(cell, 0) = relocate_double_cell_0051c850(cell, nullptr, server_packet_field<void*>(cell, 0));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc()) & 0x7FFu) == 0)
        server_packet_field<void*>(cell, 4) = relocate_double_cell_0051c850(cell, nullptr, server_packet_field<void*>(cell, 4));
    unlock_protected_005f58a0(lock);
}
} // namespace

// Main 0051AAC0, 4892 bytes.
void TrackFrameController::step_0051aac0(std::uint32_t dt_bits) {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    const float dt = step_bits_to_float(dt_bits);

    using RandomFn = double (__cdecl*)(std::uint32_t);
    using InterpolateFn = double (__cdecl*)(void*, std::uint32_t);
    using ScaleFn = double (__thiscall*)(void*, std::uint32_t);
    using GetDamageFn = std::uint8_t* (__thiscall*)(void*);
    using CommitDamageFn = void (__thiscall*)(void*);

    auto* const rand_uniform = reinterpret_cast<RandomFn>(&random_uniform_005f56b0);
    auto* const rand_normal = reinterpret_cast<RandomFn>(&random_normal_005f56e0);
    auto* const interpolate = reinterpret_cast<InterpolateFn>(&interpolate_track_controller_005677d1);
    ScaleFn scale_fn = nullptr;
    {
        auto pmf = &TrackControllerState::scale_0051be00;
        std::memcpy(&scale_fn, &pmf, sizeof(scale_fn));
    }

    const bool is_selected = (self == reinterpret_cast<std::uint8_t*>(selected_double_controller_0051a000()));
    if (server_packet_field<float>(self, 0x550) > track_zero_006ea454) {
        const float next_550 = server_packet_field<float>(self, 0x550) - dt;
        server_packet_field<float>(self, 0x550) = (next_550 < track_zero_006ea454) ? 0.0f : next_550;
    }
    if (is_selected)
        reinterpret_cast<TrackControllerState*>(self)->advance_flags_0051a9c0();

    auto* car = server_packet_field<std::uint8_t*>(self, 0x56E);
    auto* car_vt = server_packet_field<std::uint8_t*>(car, 0);
    auto* damage_state = server_packet_field<GetDamageFn>(car_vt, 4)(car);

    const float dmg_58 = server_packet_field<float>(damage_state, 0x58);
    const float const_006f053c = step_const_f(controller_step_constant_006f053c);
    const float link_const = *reinterpret_cast<const float*>(&track_link_constant_006ea508);
    if (dmg_58 < const_006f053c && dmg_58 > link_const && !(rand_uniform(0) > static_cast<double>(dmg_58))) {
        server_packet_field<float>(self, 0x554) = static_cast<float>(
            static_cast<double>(track_one_006e97d8) - static_cast<double>(dmg_58) * static_cast<double>(track_half_006ea44c));
    } else {
        server_packet_field<float>(self, 0x554) = track_one_006e97d8 - dmg_58;
    }

    const float dmg_60 = server_packet_field<float>(damage_state, 0x60);
    const float percent_scale = *reinterpret_cast<const float*>(&audio_percent_scale_006ea4a4);
    if (dmg_60 > percent_scale) {
        if (!(dmg_60 > const_006f053c) && !(rand_uniform(0) < step_const_d(controller_step_constant_006ecfe8))) {
            server_packet_field<float>(self, 0x554) = static_cast<float>(
                static_cast<double>(server_packet_field<float>(self, 0x554)) -
                static_cast<double>(dmg_60) * static_cast<double>(track_half_006ea44c));
        } else {
            server_packet_field<float>(self, 0x554) = server_packet_field<float>(self, 0x554) - dmg_60;
        }
        if (server_packet_field<float>(self, 0x554) < track_zero_006ea454)
            server_packet_field<float>(self, 0x554) = 0.0f;
    }

    const float rpm = server_packet_field<float>(self, 0x484);
    const float power_const = step_const_f(controller_step_constant_006f4768);
    server_packet_field<float>(self, 0x494) = static_cast<float>(
        static_cast<double>(server_packet_field<float>(self, 0x48C)) * static_cast<double>(rpm) * static_cast<double>(power_const));
    server_packet_field<float>(self, 0x498) = static_cast<float>(
        static_cast<double>(server_packet_field<float>(self, 0x490)) * static_cast<double>(rpm) * static_cast<double>(power_const));

    double fuel_burn = scale_fn(self, server_packet_field<std::uint32_t>(self, 0x484)) *
                       static_cast<double>(server_packet_field<float>(self, 0x494)) *
                       static_cast<double>(dt) * step_const_d(controller_step_constant_006f47d0);
    double fuel_mult = 1.0;
    if (in_server_005f8890()) {
        if (race_mode_005099b0() == 5) {
            fuel_mult = static_cast<double>(track_one_006e97d8);
        } else {
            auto* cfg = static_cast<std::uint8_t*>(race_configuration_00544bf0());
            fuel_mult = static_cast<double>((server_packet_field<std::uint32_t>(cfg, 0x50) & 3u) + 1u);
        }
    } else {
        if (selected_session_kind_00567280() == 5) {
            fuel_mult = static_cast<double>(track_one_006e97d8);
        } else {
            auto* cfg = static_cast<std::uint8_t*>(background_configuration_0055a680());
            fuel_mult = static_cast<double>((server_packet_field<std::uint32_t>(cfg, 0x50) & 3u) + 1u);
        }
    }
    fuel_burn *= fuel_mult;

    if (in_server_005f8890()) {
        auto* cfg = static_cast<std::uint8_t*>(race_configuration_00544bf0());
        if ((server_packet_field<std::uint32_t>(cfg, 0x4C) & 0x02000000u) != 0 &&
            server_packet_field<std::uint8_t>(server_packet_field<std::uint8_t*>(self, 0x56E), 0x59B) != 0) {
            const float coeff_778 = *reinterpret_cast<const float*>(
                reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + 0x778);
            fuel_burn *= static_cast<double>(coeff_778);
        }
    }

    auto* fuel_cell = self + 0x50C;
    {
        void* const lock = fuel_cell + 0x0C;
        lock_protected_005f5890(lock);
        double cur_fuel = 0.0;
        read_protected_words_0040e980(
            &cur_fuel, server_packet_field<const void*>(fuel_cell, 0), server_packet_field<const void*>(fuel_cell, 8), 8);
        unlock_protected_005f58a0(lock);
        const double next_fuel = cur_fuel - fuel_burn;
        reinterpret_cast<TrackStepProtected*>(fuel_cell)->replace_0040bde0(&next_fuel);
    }

    auto update_out_of_fuel_flag = [&](std::uint32_t flag_val) {
        auto* c = server_packet_field<std::uint8_t*>(self, 0x56E);
        auto* c_vt = server_packet_field<std::uint8_t*>(c, 0);
        auto* dmg_obj = server_packet_field<GetDamageFn>(c_vt, 8)(c);
        reinterpret_cast<TrackStepDamage*>(dmg_obj)->set_flag_0054b610(flag_val);
        if (in_server_005f8890() && server_packet_field<std::uint8_t>(server_packet_field<std::uint8_t*>(self, 0x56E), 0x59B) != 0) {
            apply_damage_conditions_0052e270(
                server_packet_field<void*>(self, 0x56E), nullptr,
                static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(damage_state)), dmg_obj);
        }
        c = server_packet_field<std::uint8_t*>(self, 0x56E);
        c_vt = server_packet_field<std::uint8_t*>(c, 0);
        server_packet_field<CommitDamageFn>(c_vt, 0x0C)(c);
    };

    const double fuel_after = step_read_protected_double(fuel_cell);
    if (fuel_after <= step_const_d(controller_step_constant_006f47c8)) {
        step_store_protected_double_zero(fuel_cell);
        server_packet_field<std::uint32_t>(self, 0x554) = 0;
        if (((server_packet_field<std::uint32_t>(damage_state, 0x0C) >> 28) & 1u) == 0)
            update_out_of_fuel_flag(1u);
    } else if (((server_packet_field<std::uint32_t>(damage_state, 0x0C) >> 28) & 1u) != 0) {
        update_out_of_fuel_flag(0u);
    }

    double fuel_pressure = static_cast<double>(step_bits_to_float(0x3F1CBC15u));
    if (step_read_protected_double(fuel_cell) < *reinterpret_cast<const double*>(random_five_006ed050)) {
        fuel_pressure = step_read_protected_double(fuel_cell) *
                        step_const_d(controller_step_constant_006ef720) *
                        static_cast<double>(step_const_f(controller_step_constant_006f47c0));
    }

    if ((server_packet_field<std::uint32_t>(self, 0x548) & 0x20u) == 0x20u &&
        server_packet_field<float>(self, 0x554) > track_zero_006ea454) {
        server_packet_field<float>(self, 0x500) = static_cast<float>(fuel_pressure);
    } else {
        double ratio = static_cast<double>(server_packet_field<float>(self, 0x484)) /
                       static_cast<double>(server_packet_field<float>(self, 0x438));
        if (ratio > static_cast<double>(track_one_006e97d8)) ratio = static_cast<double>(track_one_006e97d8);
        else if (ratio < static_cast<double>(track_zero_006ea454)) ratio = static_cast<double>(track_zero_006ea454);
        server_packet_field<std::uint32_t>(self, 0x554) = 0;
        server_packet_field<float>(self, 0x500) = static_cast<float>(ratio * fuel_pressure);
    }

    if (server_packet_field<float>(self, 0x500) < step_const_f(controller_step_constant_006f47bc)) {
        if (static_cast<double>(server_packet_field<float>(self, 0x500)) *
                static_cast<double>(step_const_f(controller_step_constant_006f47b8)) <
            rand_uniform(0)) {
            server_packet_field<float>(self, 0x554) = static_cast<float>(
                static_cast<double>(server_packet_field<float>(self, 0x554)) *
                static_cast<double>(step_const_f(controller_step_constant_006f47b4)));
        }
    }

    const float rpm_limit = server_packet_field<float>(self, 0x438);
    const float rpm_hi = rpm_limit * step_const_f(controller_step_constant_006efb28);
    const float rpm_lo = rpm_limit * step_const_f(controller_step_constant_006ec744);
    auto* spec = server_packet_field<std::uint8_t*>(self, 0x56A);
    const float oil_cap = server_packet_field<float>(spec, 0x34) *
                          *reinterpret_cast<const float*>(&surface_three_quarters_006ed6c8);
    double oil_max = static_cast<double>(step_const_f(controller_step_constant_006f47b0));
    if (server_packet_field<float>(self, 0x4A0) < oil_cap) {
        oil_max = (static_cast<double>(server_packet_field<float>(self, 0x4A0)) / static_cast<double>(oil_cap)) *
                  static_cast<double>(step_const_f(controller_step_constant_006f47b0));
    }
    const float oil_min = static_cast<float>(static_cast<double>(track_half_006ea44c) * oil_max);
    const float phase_margin = *reinterpret_cast<const float*>(&server_phase_margin_006f3fe8);

    if (server_packet_field<float>(self, 0x554) < phase_margin) {
        const float next_oil = static_cast<float>(
            static_cast<double>(server_packet_field<float>(self, 0x4D0)) -
            static_cast<double>(step_const_f(controller_step_constant_006f47ac)) * oil_max);
        server_packet_field<float>(self, 0x4D0) = (next_oil < track_zero_006ea454) ? 0.0f : next_oil;
    } else {
        double target_oil = oil_max;
        const float cur_rpm = server_packet_field<float>(self, 0x484);
        if (cur_rpm > rpm_hi) {
            target_oil = oil_max;
        } else if (cur_rpm < rpm_lo) {
            target_oil = static_cast<double>(oil_min);
        } else {
            target_oil = ((static_cast<double>(cur_rpm) - static_cast<double>(rpm_lo)) *
                          (oil_max - static_cast<double>(oil_min))) /
                             (static_cast<double>(rpm_hi) - static_cast<double>(rpm_lo)) +
                         static_cast<double>(oil_min);
        }
        const float cur_oil = server_packet_field<float>(self, 0x4D0);
        server_packet_field<float>(self, 0x4D0) = static_cast<float>(
            (target_oil - static_cast<double>(cur_oil)) *
                static_cast<double>(step_const_f(controller_step_constant_006ee4c4)) +
            static_cast<double>(cur_oil));
    }

    if (server_packet_field<float>(self, 0x4D0) < step_const_f(controller_step_constant_006f47a8) &&
        server_packet_field<float>(self, 0x484) > rpm_hi) {
        server_packet_field<float>(self, 0x554) = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(self, 0x4D0)) /
             (oil_max * static_cast<double>(step_const_f(controller_step_constant_006ea504)))) *
            static_cast<double>(server_packet_field<float>(self, 0x554)));
    }

    const float airflow_factor = static_cast<float>(
        std::sqrt(static_cast<double>(server_packet_field<float>(self, 0x47C))) *
            (static_cast<double>(track_one_006e97d8) -
             (static_cast<double>(track_one_006e97d8) - static_cast<double>(server_packet_field<float>(self, 0x480))) *
                 static_cast<double>(step_const_f(controller_step_constant_006f47a4))) *
            static_cast<double>(step_const_f(controller_step_constant_006ea698)) +
        static_cast<double>(track_half_006ea44c));

    // Oil temperature cell (+0x4A4).
    auto* oil_temp_cell = self + 0x4A4;
    {
        const double inv_cap = static_cast<double>(dt) /
            ((static_cast<double>(server_packet_field<float>(self, 0x4A0)) + static_cast<double>(*reinterpret_cast<const float*>(&track_field_three_006ea62c))) *
             static_cast<double>(step_const_f(controller_step_constant_006f47a0)));
        const float inv_cap_f = static_cast<float>(inv_cap);
        const float heat_in = static_cast<float>(inv_cap * static_cast<double>(server_packet_field<float>(self, 0x498)));

        void* const lock = oil_temp_cell + 0x0C;
        lock_protected_005f5890(lock);
        float cur_temp = 0.0f;
        xor_bytes_00425e80(oil_temp_cell, nullptr, &cur_temp,
            server_packet_field<const void*>(oil_temp_cell, 0), server_packet_field<const void*>(oil_temp_cell, 8), 4);
        unlock_protected_005f58a0(lock);
        const float warmed = cur_temp + heat_in;
        store_protected_float_0051c3f0(oil_temp_cell, nullptr, &warmed);

        const float temp_after = step_read_protected_float(oil_temp_cell);
        const float cool_out = static_cast<float>(
            (static_cast<double>(temp_after) - static_cast<double>(server_packet_field<float>(self, 0x478))) *
            (static_cast<double>(server_packet_field<float>(self, 0x4D0)) *
             static_cast<double>(step_const_f(controller_step_constant_006f479c))) *
            static_cast<double>(server_packet_field<float>(self, 0x43C)) *
            static_cast<double>(inv_cap_f) * static_cast<double>(airflow_factor));

        lock_protected_005f5890(lock);
        xor_bytes_00425e80(oil_temp_cell, nullptr, &cur_temp,
            server_packet_field<const void*>(oil_temp_cell, 0), server_packet_field<const void*>(oil_temp_cell, 8), 4);
        unlock_protected_005f58a0(lock);
        const float cooled = cur_temp - cool_out;
        store_protected_float_0051c3f0(oil_temp_cell, nullptr, &cooled);
    }

    // Water temperature cell (+0x4D4).
    auto* water_temp_cell = self + 0x4D4;
    {
        const double inv_cap = static_cast<double>(dt) /
            ((static_cast<double>(server_packet_field<float>(self, 0x49C)) + static_cast<double>(*reinterpret_cast<const float*>(&track_field_three_006ea62c))) *
             static_cast<double>(step_const_f(controller_step_constant_006f4798)));
        const float inv_cap_f = static_cast<float>(inv_cap);
        const float heat_in = static_cast<float>(inv_cap * static_cast<double>(server_packet_field<float>(self, 0x494)));

        void* const lock = water_temp_cell + 0x0C;
        lock_protected_005f5890(lock);
        float cur_temp = 0.0f;
        xor_bytes_00425e80(water_temp_cell, nullptr, &cur_temp,
            server_packet_field<const void*>(water_temp_cell, 0), server_packet_field<const void*>(water_temp_cell, 8), 4);
        unlock_protected_005f58a0(lock);
        const float warmed = cur_temp + heat_in;
        store_protected_float_0051c3f0(water_temp_cell, nullptr, &warmed);

        const float temp_after = step_read_protected_float(water_temp_cell);
        const float cool_out = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(self, 0x484)) /
             static_cast<double>(server_packet_field<float>(self, 0x438))) *
            (static_cast<double>(temp_after) - static_cast<double>(server_packet_field<float>(self, 0x478))) *
            static_cast<double>(server_packet_field<float>(self, 0x440)) *
            static_cast<double>(inv_cap_f) * static_cast<double>(airflow_factor));

        lock_protected_005f5890(lock);
        xor_bytes_00425e80(water_temp_cell, nullptr, &cur_temp,
            server_packet_field<const void*>(water_temp_cell, 0), server_packet_field<const void*>(water_temp_cell, 8), 4);
        unlock_protected_005f58a0(lock);
        const float cooled = cur_temp - cool_out;
        store_protected_float_0051c3f0(water_temp_cell, nullptr, &cooled);
    }

    // Oil leak (+0x4C).
    const float leak_oil = server_packet_field<float>(damage_state, 0x4C);
    if (leak_oil > track_zero_006ea454) {
        const float next_oil_amt = static_cast<float>(
            static_cast<double>(server_packet_field<float>(self, 0x4A0)) -
            static_cast<double>(leak_oil) * static_cast<double>(leak_oil) *
                static_cast<double>(dt) * static_cast<double>(*reinterpret_cast<const float*>(&input_span_threshold_006e9824)));
        server_packet_field<float>(self, 0x4A0) = (next_oil_amt < track_zero_006ea454) ? 0.0f : next_oil_amt;
    }

    // Water leak (+0x50).
    const float leak_water = server_packet_field<float>(damage_state, 0x50);
    if (leak_water > track_zero_006ea454) {
        const float next_water_amt = static_cast<float>(
            static_cast<double>(server_packet_field<float>(self, 0x49C)) -
            static_cast<double>(leak_water) * static_cast<double>(leak_water) *
                static_cast<double>(dt) * static_cast<double>(step_const_f(controller_step_constant_006efb28)));
        server_packet_field<float>(self, 0x49C) = (next_water_amt < track_zero_006ea454) ? 0.0f : next_water_amt;
    }

    // Fuel leak (+0x54).
    const float leak_fuel = server_packet_field<float>(damage_state, 0x54);
    if (leak_fuel > track_zero_006ea454) {
        const float fuel_loss = static_cast<float>(
            static_cast<double>(leak_fuel) * static_cast<double>(leak_fuel) *
            static_cast<double>(dt) * static_cast<double>(step_const_f(controller_step_constant_006ee598)) *
            static_cast<double>(step_const_f(controller_step_constant_006f4714)));
        const double next_fuel = step_read_protected_double(fuel_cell) - static_cast<double>(fuel_loss);
        reinterpret_cast<TrackStepProtected*>(fuel_cell)->replace_0040bde0(&next_fuel);
        if (step_read_protected_double(fuel_cell) < *reinterpret_cast<const double*>(track_constant_006ea4b0))
            step_store_protected_double_zero(fuel_cell);
    }

    const float accum_dt = dt + server_packet_field<float>(self, 0x558);
    server_packet_field<float>(self, 0x558) = accum_dt;
    if (is_selected && accum_dt > *reinterpret_cast<const float*>(&input_span_threshold_006e9824)) {
        const double base_prob = static_cast<double>(accum_dt) * static_cast<double>(step_const_f(controller_step_constant_006f4794));
        const double load_raw = (static_cast<double>(server_packet_field<float>(self, 0x494)) +
                                 static_cast<double>(server_packet_field<float>(self, 0x498))) *
                                static_cast<double>(step_const_f(controller_step_constant_006f4790));
        float load_sq = static_cast<float>(load_raw * load_raw);
        if (load_sq > track_one_006e97d8) load_sq = 1.0f;
        else if (load_sq < step_const_f(controller_step_constant_006ef640)) load_sq = step_bits_to_float(0x3E99999Au);

        float fail_prob = static_cast<float>(static_cast<double>(load_sq) * base_prob);
        if (dmg_58 > link_const &&
            static_cast<double>(server_packet_field<float>(self, 0x438)) *
                static_cast<double>(step_const_f(controller_step_constant_006ea504)) <
                static_cast<double>(server_packet_field<float>(self, 0x484))) {
            fail_prob = static_cast<float>(
                static_cast<double>(accum_dt) * static_cast<double>(dmg_58) *
                    static_cast<double>(step_const_f(controller_step_constant_006f478c)) +
                static_cast<double>(fail_prob));
        }

        const float water_thresh = step_const_f(controller_step_constant_006ee5a4);
        if (step_read_protected_float(water_temp_cell) > water_thresh) {
            const double excess = (static_cast<double>(step_read_protected_float(water_temp_cell)) -
                                   static_cast<double>(water_thresh)) *
                                  static_cast<double>(step_const_f(controller_step_constant_006ee390));
            fail_prob = static_cast<float>(
                excess * excess *
                    (static_cast<double>(server_packet_field<float>(self, 0x558)) *
                     static_cast<double>(step_const_f(controller_step_constant_006f4788))) +
                static_cast<double>(fail_prob));
        }

        const float oil_thresh = step_const_f(controller_scale_numerator_006f4784);
        double fail_prob_ext = static_cast<double>(fail_prob);
        if (step_read_protected_float(oil_temp_cell) > oil_thresh) {
            const double excess = (static_cast<double>(step_read_protected_float(oil_temp_cell)) -
                                   static_cast<double>(oil_thresh)) *
                                  static_cast<double>(step_const_f(controller_step_constant_006ee390));
            fail_prob_ext = excess * excess *
                                (static_cast<double>(server_packet_field<float>(self, 0x558)) *
                                 static_cast<double>(step_const_f(controller_step_constant_006f4788))) +
                            static_cast<double>(fail_prob);
        }

        const double overrev_rpm = static_cast<double>(server_packet_field<float>(self, 0x438)) *
                                   static_cast<double>(step_const_f(controller_step_constant_006f4780)) +
                                   static_cast<double>(*reinterpret_cast<const float*>(track_constant_006ed00c));
        if (overrev_rpm < static_cast<double>(server_packet_field<float>(self, 0x484))) {
            server_packet_field<float>(self, 0x508) =
                server_packet_field<float>(self, 0x508) + server_packet_field<float>(self, 0x558);
            const double overrev_span = static_cast<double>(server_packet_field<float>(self, 0x438)) *
                                        static_cast<double>(step_const_f(controller_step_constant_006f477c)) -
                                        overrev_rpm;
            double frac = (static_cast<double>(server_packet_field<float>(self, 0x484)) - overrev_rpm) *
                          (static_cast<double>(track_one_006e97d8) / overrev_span);
            if (frac > static_cast<double>(track_one_006e97d8)) frac = static_cast<double>(track_one_006e97d8);
            const double scaled = frac * static_cast<double>(load_sq);
            fail_prob_ext += scaled * scaled * scaled *
                             (static_cast<double>(server_packet_field<float>(self, 0x558)) *
                              static_cast<double>(*reinterpret_cast<const float*>(track_constant_006ea478)));
        } else {
            server_packet_field<float>(self, 0x508) =
                server_packet_field<float>(self, 0x508) - server_packet_field<float>(self, 0x558);
        }

        float overrev_time = server_packet_field<float>(self, 0x508);
        if (overrev_time < track_zero_006ea454) overrev_time = track_zero_006ea454;
        else if (overrev_time > step_const_f(controller_step_constant_006ed000))
            overrev_time = step_const_f(controller_step_constant_006ed000);
        server_packet_field<float>(self, 0x508) = overrev_time;

        const float fade_step = *reinterpret_cast<const float*>(&audio_fade_step_006ea4cc);
        fail_prob = static_cast<float>(
            (static_cast<double>(overrev_time) * static_cast<double>(fade_step)) *
                (static_cast<double>(server_packet_field<float>(self, 0x558)) * static_cast<double>(fade_step)) +
            fail_prob_ext);

        const float rpm_hi_2 = server_packet_field<float>(self, 0x438) * step_const_f(controller_step_constant_006efb28);
        if (server_packet_field<float>(self, 0x4D0) < step_const_f(controller_step_constant_006f47b0) &&
            server_packet_field<float>(self, 0x484) > rpm_hi_2) {
            const double oil_def = static_cast<double>(track_one_006e97d8) -
                                   static_cast<double>(server_packet_field<float>(self, 0x4D0)) *
                                       static_cast<double>(step_const_f(controller_step_constant_006f479c));
            const double oil_def_sq = oil_def * oil_def;
            double rpm_frac = (static_cast<double>(server_packet_field<float>(self, 0x484)) - static_cast<double>(rpm_hi_2)) /
                              (static_cast<double>(server_packet_field<float>(self, 0x438)) - static_cast<double>(rpm_hi_2));
            if (rpm_frac > static_cast<double>(track_one_006e97d8)) rpm_frac = static_cast<double>(track_one_006e97d8);
            fail_prob = static_cast<float>(
                rpm_frac * rpm_frac * oil_def_sq *
                    (static_cast<double>(server_packet_field<float>(self, 0x558)) *
                     static_cast<double>(step_const_f(controller_step_constant_006f21d4))) +
                static_cast<double>(fail_prob));
        }

        const float fuel_fire = ((server_packet_field<std::uint8_t>(damage_state, 0x0F) & 1u) != 0)
            ? server_packet_field<float>(damage_state, 0x54)
            : track_zero_006ea454;
        if (fuel_fire > track_zero_006ea454) {
            fail_prob = static_cast<float>(
                static_cast<double>(server_packet_field<float>(self, 0x558)) *
                    static_cast<double>(step_const_f(controller_step_constant_006f4778)) *
                    static_cast<double>(fuel_fire) +
                static_cast<double>(fail_prob));
        }

        server_packet_field<float>(self, 0x55C) = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(self, 0x558)) / static_cast<double>(fail_prob)) *
            static_cast<double>(server_packet_field<float>(self, 0x46C)));

        if (rand_uniform(0) * static_cast<double>(server_packet_field<float>(self, 0x46C)) < static_cast<double>(fail_prob)) {
            float dmg_add = static_cast<float>(
                rand_uniform(0) * step_const_d(controller_step_constant_006f4770) +
                static_cast<double>(step_const_f(controller_step_constant_006ea504)));
            if (dmg_add > track_one_006e97d8) dmg_add = 1.0f;

            auto* c = server_packet_field<std::uint8_t*>(self, 0x56E);
            auto* c_vt = server_packet_field<std::uint8_t*>(c, 0);
            auto* dmg_obj = server_packet_field<GetDamageFn>(c_vt, 8)(c);
            float new_ratio = dmg_add + dmg_58;
            if (!(new_ratio < track_one_006e97d8)) {
                server_packet_field<std::uint32_t>(self, 0x554) = 0;
                new_ratio = 1.0f;
                if (server_packet_field<std::uint8_t>(server_packet_field<std::uint8_t*>(self, 0x56E), 0x59B) == 0) {
                    const float drag_mult = static_cast<float>(
                        std::pow(2.0, rand_normal(0) - step_const_d(controller_step_constant_006e9830)));
                    server_packet_field<float>(self, 0x560) = static_cast<float>(
                        interpolate(self + 0x224, server_packet_field<std::uint32_t>(self, 0x438)) *
                        static_cast<double>(drag_mult));
                }
            }
            reinterpret_cast<TrackStepDamage*>(dmg_obj)->set_ratio_0054b5a0(step_float_to_bits(new_ratio));
            if (in_server_005f8890() &&
                server_packet_field<std::uint8_t>(server_packet_field<std::uint8_t*>(self, 0x56E), 0x59B) != 0) {
                apply_damage_conditions_0052e270(
                    server_packet_field<void*>(self, 0x56E), nullptr,
                    static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(damage_state)), dmg_obj);
            }
            c = server_packet_field<std::uint8_t*>(self, 0x56E);
            c_vt = server_packet_field<std::uint8_t*>(c, 0);
            server_packet_field<CommitDamageFn>(c_vt, 0x0C)(c);
        }
        server_packet_field<std::uint32_t>(self, 0x558) = 0;
    }

    const double power_out = static_cast<double>(server_packet_field<float>(self, 0x474)) *
                             static_cast<double>(server_packet_field<float>(self, 0x554)) *
                             static_cast<double>(step_const_f(controller_step_constant_006efac4));
    server_packet_field<float>(self, 0x554) = static_cast<float>(power_out);
    if (!is_selected) return;

    if (power_out < static_cast<double>(phase_margin)) {
        write_selected_controller_feedback_00551e10(0u, 0x43160000u);
        return;
    }
    float feedback_power = static_cast<float>(
        static_cast<double>(server_packet_field<float>(self, 0x498)) * static_cast<double>(track_half_006ea44c) +
        static_cast<double>(server_packet_field<float>(self, 0x494)));
    if (!(feedback_power > step_const_f(controller_step_constant_006f476c)))
        feedback_power = step_bits_to_float(0x45B09000u);
    const float render_const = *reinterpret_cast<const float*>(model_render_constant_006ecff8);
    const float cur_rpm = server_packet_field<float>(self, 0x484);
    const std::uint32_t feedback_rpm = (render_const > cur_rpm) ? 0x43960000u : step_float_to_bits(cur_rpm);
    write_selected_controller_feedback_00551e10(step_float_to_bits(feedback_power), feedback_rpm);
}

// Main 0051C0B0, 236 bytes. Declared void in header; binary ABI returns float/double in x87 ST(0).
void TrackControllerTime::gap_0051c0b0(std::uint32_t lap_arg, std::uint32_t limit_bits) {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    const float limit = step_bits_to_float(limit_bits);
    const std::int32_t lap_delta = static_cast<std::int32_t>(lap_arg - server_packet_field<std::uint32_t>(self, 0x544));
    float est = static_cast<float>(static_cast<double>(lap_delta) * static_cast<double>(server_packet_field<float>(self, 0x540)));
    if (est > limit) est = limit;

    double result = static_cast<double>(track_zero_006ea454);
    if (step_read_protected_double(self + 0x50C) < static_cast<double>(est)) {
        result = static_cast<double>(est) - step_read_protected_double(self + 0x50C);
    }
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld qword ptr [result]
}

}

// === src/core/game_server_track_dependency_values.cpp ===
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr2003::core {
// Main 0054B610, 35 bytes. Only the low input byte selects bit 28.
void __thiscall TrackStepDamage::set_flag_0054b610(std::uint32_t input) {
    auto& flags = server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0xC);
    const auto old = flags;
    flags = (old & ~0x10000000u) | ((input & 0xFFu) != 0 ? 0x10000000u : 0u);
}

// Main 00549BE0, 28 bytes. Native negative cursors are not rejected.
void __cdecl queue_controller_damage_00549be0(std::uint32_t model) {
    auto& cursor = *reinterpret_cast<volatile std::uint32_t*>(server_damage_event_cursor_00bf39ec);
    const auto index = cursor;
    if (static_cast<std::int32_t>(index) < 4) {
        const auto address = reinterpret_cast<std::uintptr_t>(controller_damage_models_00bef710) + index * 4u;
        *reinterpret_cast<volatile std::uint32_t*>(address) = model;
        cursor = index + 1u;
    }
}

// Main 0040C090, 140 bytes. Keep fresh bucket reads around each atomic operation.
std::uint32_t* __fastcall allocate_background_double_cell_0040c090(network::ProtectedPool* input) {
    auto* pool = static_cast<volatile network::ProtectedPool*>(input);
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    if (pool->bucket_count <= 0) return nullptr;
    for (;;) {
        auto* lock = reinterpret_cast<volatile LONG*>(reinterpret_cast<std::uintptr_t>(pool->buckets) + offset);
        if (_InterlockedIncrement(lock) == 0) {
            auto* base = reinterpret_cast<std::uint8_t*>(pool->buckets);
            if (server_packet_field<std::uint32_t*>(base, offset + 8) != nullptr) {
                base = reinterpret_cast<std::uint8_t*>(pool->buckets);
                auto* bucket = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(base) + index * 12u);
                auto* result = server_packet_field<std::uint32_t*>(bucket, 8);
                auto* head = server_packet_field<std::uint32_t*>(bucket, 8);
                const auto next = server_packet_field<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(head), 0);
                server_packet_field<std::uint32_t*>(bucket, 8) = next;
                const auto count = server_packet_field<std::uint32_t>(bucket, 4);
                server_packet_field<std::uint32_t>(bucket, 4) = count - 1u;
                _InterlockedDecrement(reinterpret_cast<volatile LONG*>(bucket));
                return result;
            }
        }
        auto* base = pool->buckets;
        _InterlockedDecrement(reinterpret_cast<volatile LONG*>(reinterpret_cast<std::uintptr_t>(base) + offset));
        const auto count = pool->bucket_count;
        ++index;
        offset += 12u;
        if (static_cast<std::int32_t>(index) >= count) return nullptr;
    }
}
}

// === src/core/game_server_track_dispatch.cpp ===
namespace nr2003::core {
// NR2003.exe 0050F4F0, one byte; 0050F500, 52 bytes.
void __cdecl session_track_noop_0050f4f0() {}
void __thiscall SessionTrackTimer::dispatch_0050f500() {
    auto* timer = reinterpret_cast<std::uint8_t*>(this);
    const auto tick = *reinterpret_cast<volatile std::uint32_t*>(track_timer_tick_00b93298);
    if (tick % server_packet_field<std::uint32_t>(timer, 0) != 0) return;
    using Callback = void (__cdecl*)(void*);
    const auto callback = server_packet_field<Callback>(timer, 4);
    if (callback != nullptr) callback(timer);
    auto* child = server_packet_field<std::uint8_t*>(timer, 8);
    while (child != nullptr) {
        reinterpret_cast<SessionTrackTimer*>(child)->dispatch_0050f500();
        child = server_packet_field<std::uint8_t*>(child, 12);
    }
}

// NR2003.exe 00509230, 38 bytes; 0052BE50, 39 bytes.
std::uint8_t __thiscall SessionTrackModel::needs_controller_update_00509230(void* value, std::uint32_t tick) {
    const auto index = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(value), 0x5B2);
    return ((index * 7u + tick) & 31u) == 0;
}
std::uint32_t __thiscall SessionTrackModel::needs_update_0052be50(std::uint32_t tick) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
    return ((index + tick) & 7u) == 0 || server_packet_field<std::uint8_t>(model, 0x16B9) != 0;
}

static void track_model_callback(std::uint8_t* model, std::uint32_t field, std::uint32_t slot) {
    auto* receiver = server_packet_field<std::uint8_t*>(model, field);
    auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
    using Callback = void (__fastcall*)(void*, void*, void*);
    server_packet_field<Callback>(table, slot)(receiver, nullptr, model);
}

// NR2003.exe 0050F010, 373 bytes. Each model-pointer reload follows the native callback boundary.
void __cdecl update_session_track_0050f010() {
    update_session_input_005af840();
    session_track_noop_0050f4f0();
    update_track_models_0052c640();
    auto& ticks = *reinterpret_cast<volatile std::uint32_t*>(track_timer_tick_00b93298);
    const auto tick = ticks + 1u;
    ticks = tick;
    if (tick % server_packet_field<std::uint32_t>(track_timer_root_00b9300c, 0) == 0) {
        using Callback = void (__cdecl*)(void*);
        const auto callback = server_packet_field<Callback>(track_timer_root_00b9300c, 4);
        if (callback != nullptr) callback(track_timer_root_00b9300c);
        auto* timer = server_packet_field<std::uint8_t*>(track_timer_root_00b9300c, 8);
        while (timer != nullptr) {
            reinterpret_cast<SessionTrackTimer*>(timer)->dispatch_0050f500();
            timer = server_packet_field<std::uint8_t*>(timer, 12);
        }
    }
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (server_packet_field<std::uint8_t>(model, 0x59B) == 0) continue;
        if (server_packet_field<std::uint32_t>(model, 4) != 0) {
            track_model_callback(model, 0x13B3, 0x24);
            const auto now = server_simulation_tick_00546840();
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            if (reinterpret_cast<SessionTrackModel*>(model)->needs_update_0052be50(now)) {
                model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
                reinterpret_cast<SessionTrackModel*>(model)->update_0052b930();
            }
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            reinterpret_cast<SessionTrackModel*>(model)->finish_0052b520();
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        }
        track_model_callback(model, 0x13A7, 8);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto* controller = server_packet_field<SessionTrackModel*>(model, 0x13A3);
        const auto now = server_simulation_tick_00546840();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (controller->needs_controller_update_00509230(model, now)) {
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            track_model_callback(model, 0x13A3, 0x1C);
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            track_model_callback(model, 0x13A3, 4);
        }
    }
    cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (server_packet_field<std::uint8_t>(model, 0x59B) == 0) continue;
        track_model_callback(model, 0x13A7, 12);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto& flags = server_packet_field<std::uint32_t>(model, 0x139F);
        flags = flags & 0xEFFFFFEFu;
    }
}
}

// === src/core/game_server_track_geometry_providers.cpp ===
namespace nr2003::core {
// NR2003.exe 00415210, 6 bytes. The complete rules object remains undefined.
TrackSessionRules* __cdecl track_session_rules_00415210() {
    return reinterpret_cast<TrackSessionRules*>(track_session_rules_0076b230);
}

// NR2003.exe 00417FC0, 7 bytes.
std::int32_t __thiscall TrackSessionRules::mode_00417fc0() {
    return server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0x3F54);
}

// NR2003.exe 00535490, 26 bytes. Only AL carries the result.
std::uint8_t __cdecl track_model_special_00535490(void* model) {
    auto* state = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(model), 0x5AE);
    return state != nullptr && server_packet_field<std::uint32_t>(state, 0x50) == 1;
}

// NR2003.exe 00516F1A, 48 bytes. Declared void in header; binary ABI returns float in x87 ST(0).
void __cdecl track_segment_radius_00516f1a(std::uint32_t index) {
    auto* segment = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(
        *reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::track_segments_00bcf734)) + index * 0x1550u);
    const float result = (server_packet_field<std::uint32_t>(segment, 0) == 2)
        ? server_packet_field<float>(segment, 0x44)
        : nr::physics::track_zero_006ea454;
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld dword ptr [result]
}

// NR2003.exe 00527560, 23 bytes. Declared void in header; binary ABI returns float in x87 ST(0).
void __thiscall TrackPairDefault::limit_00527560(void*, std::uint32_t index) {
    auto* rows = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this), 0xC);
    auto* value = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(rows) + index * 28u);
    const float result = server_packet_field<float>(value, 0x18);
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld dword ptr [result]
}

// NR2003.exe 00527970, 37 bytes. Declared void in header; binary ABI returns double in x87 ST(0).
void __thiscall TrackPairDefault::scale_00527970(void* model) {
    auto* fields = static_cast<std::uint8_t*>(model);
    const auto index = server_packet_field<std::uint32_t>(fields, 0x186E);
    auto* rows = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this), 0xC);
    auto* value = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(rows) + index * 28u);
    const double result = static_cast<double>(server_packet_field<float>(fields, 0x1872)) /
                          static_cast<double>(server_packet_field<float>(value, 0x18));
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld qword ptr [result]
}
}

namespace nr2003::server {
struct StartupTrackRules;
extern StartupTrackRules startup_track_rules_0076a2a0;

// server.exe 00415210, six bytes.
StartupTrackRules* __cdecl track_session_rules_00415210() {
    return &startup_track_rules_0076a2a0;
}
}

// === src/core/game_server_track_pit.cpp ===
namespace nr2003::core {
// NR2003.exe 004FFFA0, 17 bytes; 004FFF80, 23 bytes.
std::uint8_t __thiscall TrackPitSelection::flag_004fffa0() {
    auto* segment = nr::physics::pit_lane_map_00bdbd98.segment_00536260(
        server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0));
    return server_packet_field<std::uint8_t>(reinterpret_cast<std::uint8_t*>(segment), 8);
}
// NR2003.exe 004FFF80, 23 bytes. Declared void in header; binary ABI returns double in x87 ST(0).
void __thiscall TrackPitSelection::speed_004fff80() {
    auto* segment = reinterpret_cast<std::uint8_t*>(nr::physics::pit_lane_map_00bdbd98.segment_00536260(
        server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0)));
    const double result = static_cast<double>(server_packet_field<float>(segment, 0x2B)) *
                          static_cast<double>(*reinterpret_cast<const float*>(track_pair_scale_006e9810));
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld qword ptr [result]
}
}

// === src/core/game_server_track_targets.cpp ===
namespace nr2003::core {
// NR2003.exe 00459380, 31 bytes.
std::int32_t __cdecl remap_track_target_00459380(std::uint32_t index) {
    auto* name = configuration_track_name_00595520(static_cast<std::int32_t>(index));
    const auto canonical = configuration_track_index_005954d0(name);
    return reinterpret_cast<TrackTargetMap*>(track_target_map_008b1e58)->find_00595830(canonical);
}

// NR2003.exe 00459060, 26 bytes.
std::int32_t __thiscall TrackTargetBank::count_00459060() {
    const auto mode = server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0);
    if (mode == -2) return 0;
    if (mode == -1) return configuration_track_count_005954c0();
    return 1;
}

// NR2003.exe 004593A0, 59 bytes.
std::uint32_t __thiscall TrackTargetBank::resolve_004593a0(std::int32_t* output, std::int32_t index) {
    if (index == -2) {
        const auto mode = server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0);
        if (mode == -1 || mode < 0) return 0;
        index = 0;
    } else if (index < 0) return 0;
    if (index >= count_00459060()) return 0;
    *reinterpret_cast<volatile std::int32_t*>(output) = index;
    return 1;
}

// NR2003.exe 00459100, 50 bytes.
std::int32_t __thiscall TrackTargetBank::read_count_00459100(std::int32_t index) {
    if (resolve_004593a0(&index, index) != 1) return 0;
    auto* row = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this),
        0x55u + *reinterpret_cast<volatile std::uint32_t*>(&index) * 4u);
    return row == nullptr ? 0 : server_packet_field<std::int32_t>(row, 0x54);
}

// NR2003.exe 00459240, 52 bytes.
void __thiscall TrackTargetBank::write_target_00459240(std::uint32_t value, std::int32_t index) {
    if (resolve_004593a0(&index, index) != 1) return;
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    auto* row = server_packet_field<std::uint8_t*>(bank, 0x55u + *reinterpret_cast<volatile std::uint32_t*>(&index) * 4u);
    if (row != nullptr) {
        const auto captured = *reinterpret_cast<volatile std::uint32_t*>(&value);
        server_packet_field<std::uint8_t>(bank, 4) = 1;
        server_packet_field<std::uint32_t>(row, 0x2C) = captured;
    }
}

// NR2003.exe 00459280, 52 bytes.
void __thiscall TrackTargetBank::write_count_00459280(std::uint32_t value, std::int32_t index) {
    if (resolve_004593a0(&index, index) != 1) return;
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    auto* row = server_packet_field<std::uint8_t*>(bank, 0x55u + *reinterpret_cast<volatile std::uint32_t*>(&index) * 4u);
    if (row != nullptr) {
        const auto captured = *reinterpret_cast<volatile std::uint32_t*>(&value);
        server_packet_field<std::uint8_t>(bank, 4) = 1;
        server_packet_field<std::uint32_t>(row, 0x54) = captured;
    }
}

// NR2003.exe 0045AD40, 41 bytes.
void __cdecl write_track_target_0045ad40(std::uint32_t, std::uint32_t, std::uint32_t index, std::uint32_t value) {
    const auto slot = remap_track_target_00459380(index);
    if (slot >= 0 && slot < 0x80)
        reinterpret_cast<TrackTargetBank*>(track_target_bank_008b1c00)->write_target_00459240(
            *reinterpret_cast<volatile std::uint32_t*>(&value), slot);
}

// NR2003.exe 0045AD70, 39 bytes.
std::int32_t __cdecl read_track_target_count_0045ad70(std::uint32_t, std::uint32_t, std::uint32_t index) {
    const auto slot = remap_track_target_00459380(index);
    if (slot >= 0 && slot < 0x80)
        return reinterpret_cast<TrackTargetBank*>(track_target_bank_008b1c00)->read_count_00459100(slot);
    return 0;
}

// NR2003.exe 0045ADA0, 41 bytes.
void __cdecl write_track_target_count_0045ada0(std::uint32_t, std::uint32_t, std::uint32_t index, std::uint32_t value) {
    const auto slot = remap_track_target_00459380(index);
    if (slot >= 0 && slot < 0x80)
        reinterpret_cast<TrackTargetBank*>(track_target_bank_008b1c00)->write_count_00459280(
            *reinterpret_cast<volatile std::uint32_t*>(&value), slot);
}
}

// === src/core/game_server_track_pending.cpp ===
namespace nr2003::core {
// NR2003.exe 0050D780, 89 bytes.
void __cdecl release_track_slot_0050d780(std::uint32_t slot) {
    std::uint8_t* row;
    std::uint32_t count;
    if (static_cast<std::int32_t>(slot) < 13) {
        row = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(track_pending_short_rows_00b8f3f0) + slot * 80u);
        count = 20;
    } else {
        row = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(track_pending_long_rows_00b8f930) + (slot - 13u) * 148u);
        count = 37;
    }
    for (std::uint32_t index = 0; index < count; ++index) {
        auto* object = server_packet_field<std::uint8_t*>(row, index * 4u);
        if (object != nullptr) {
            release_track_object_00583aa0(object);
            server_packet_field<std::uint32_t>(row, index * 4u) = 0;
        }
    }
}

// NR2003.exe 00583AA0, 142 bytes.
void __cdecl release_track_object_00583aa0(void* pointer) {
    const auto count = server_packet_field<std::uint32_t>(track_object_count_00d6a5dc, 0);
    auto* object = static_cast<std::uint8_t*>(pointer);
    auto* head = server_packet_field<std::uint8_t*>(track_object_head_00d6a5e0, 0);
    server_packet_field<std::uint32_t>(track_object_count_00d6a5dc, 0) = count - 1u;
    if (object == head) {
        if (object == server_packet_field<std::uint8_t*>(track_object_tail_00d6a5e4, 0))
            server_packet_field<std::uint32_t>(track_object_tail_00d6a5e4, 0) = 0;
        auto* next = server_packet_field<std::uint8_t*>(object, 0xA8);
        server_packet_field<std::uint8_t*>(track_object_head_00d6a5e0, 0) = next;
        if (next != nullptr) server_packet_field<std::uint32_t>(next, 0xAC) = 0;
    } else {
        auto* next = server_packet_field<std::uint8_t*>(object, 0xA8);
        auto* previous = server_packet_field<std::uint8_t*>(object, 0xAC);
        server_packet_field<std::uint8_t*>(previous, 0xA8) = next;
        previous = server_packet_field<std::uint8_t*>(object, 0xAC);
        if (next != nullptr) server_packet_field<std::uint8_t*>(next, 0xAC) = previous;
        else server_packet_field<std::uint8_t*>(track_object_tail_00d6a5e4, 0) = previous;
    }
    server_packet_field<std::uint32_t>(object, 0x28) = 0xFFFFFFFFu;
    auto* free = server_packet_field<std::uint8_t*>(track_object_free_00d6a5d8, 0);
    server_packet_field<std::uint8_t*>(object, 0xA8) = free;
    server_packet_field<std::uint8_t*>(track_object_free_00d6a5d8, 0) = object;
}
}

// === src/core/game_server_track_protected_read.cpp ===
namespace nr2003::core {
// NR2003.exe 0040E980, 88 bytes. Signed short lengths retain the native byte-loop wrap.
__declspec(noinline) void* __stdcall read_protected_words_0040e980(void* out_ptr, const void* in_ptr, const void* key_ptr, std::uint32_t count) {
    auto* key = static_cast<const std::uint8_t*>(key_ptr);
    auto* input = static_cast<const std::uint8_t*>(in_ptr);
    auto* output = static_cast<std::uint8_t*>(out_ptr);
    if (static_cast<std::int32_t>(count) >= 4) {
        auto words = count >> 2;
        count -= words * 4u;
        do {
            const auto value = *reinterpret_cast<const volatile std::uint32_t*>(input);
            const auto bits = *reinterpret_cast<const volatile std::uint32_t*>(key);
            input += 4;
            *reinterpret_cast<volatile std::uint32_t*>(output) = value ^ bits;
            output += 4;
            key += 4;
        } while (--words != 0);
    }
    while (count != 0) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(input);
        const auto bits = *reinterpret_cast<const volatile std::uint8_t*>(key);
        *reinterpret_cast<volatile std::uint8_t*>(output) = value ^ bits;
        ++output;
        ++key;
        ++input;
        --count;
    }
    return output;
}
}

// === src/core/game_server_track_reset_startup_data.cpp ===
namespace nr2003::core {
const float startup_ratio_006e976c = 0x1.2c00000000000p+8f;
const float startup_ratio_006e9770 = 0x1.921fb60000000p+1f;
const float startup_ratio_006e9774 = 0x1.a3d70a0000000p+1f;
const float startup_ratio_006e9778 = 0x1.8000000000000p-1f;
const float startup_ratio_006e977c = 0x1.90a3d80000000p+2f;
const float startup_ratio_006e9780 = 0x1.68db8c0000000p-2f;
const float startup_ratio_006e97e0 = 0x1.4a00000000000p+12f;
}

namespace nr2003::core {
const float startup_ratio_006e9784 = 0x1.5e00000000000p+7f;
const float startup_ratio_006e978c = 0x1.8000000000000p+1f;
const float startup_ratio_006e9790 = 0x1.0400000000000p+6f;
const float startup_ratio_006e9794 = 0x1.3800000000000p+6f;
const float startup_ratio_006e9798 = 0x1.a3d70a0000000p-1f;
const float startup_ratio_006e97f0 = 0x1.1df46a0000000p-6f;
const float startup_ratio_006e9800 = 0x1.3bd3cc0000000p+3f;
}

namespace nr2003::core {
const float startup_ratio_006e9840 = 0x1.2c00000000000p+8f;
const float startup_ratio_006e9844 = 0x1.921fb60000000p+1f;
const float startup_ratio_006e9848 = 0x1.a3d70a0000000p+1f;
const float startup_ratio_006e984c = 0x1.8000000000000p-1f;
const float startup_ratio_006e9850 = 0x1.90a3d80000000p+2f;
const float startup_ratio_006e9854 = 0x1.68db8c0000000p-2f;
const float startup_ratio_006e9858 = 0x1.5e00000000000p+7f;
const float startup_ratio_006e9860 = 0x1.8000000000000p+1f;
const float startup_ratio_006e9864 = 0x1.0400000000000p+6f;
const float startup_ratio_006e9868 = 0x1.3800000000000p+6f;
const float startup_ratio_006e986c = 0x1.a3d70a0000000p-1f;
}

// === src/core/game_server_track_frame_damage.cpp ===
namespace nr2003::core {

// Main 0054B550, 22 bytes. Read the argument home only after the active gate.
__declspec(noinline) void __thiscall TrackFrameDamage::copy_accumulator_0054b550(void*) {
    const auto self = reinterpret_cast<std::uint32_t>(this);
    if ((*reinterpret_cast<const volatile std::uint32_t*>(self + 12u) & 0x02000000u) == 0) return;
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto source = *home;
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(source + 100u);
    *reinterpret_cast<volatile std::uint32_t*>(self + 100u) = value;
}

}

// === src/core/game_server_track_input.cpp ===
extern "C" void __fastcall
input_apply_mechanical_fault(void *, std::int32_t, std::int32_t, std::int32_t,
                             std::int32_t, std::uint32_t, std::uint32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@input_apply_mechanical_fault@28=?apply_mechanical_fault_0052e8a0@physics@nr@@YEXPAUMechanicalFaultTarget@12@HHHEM@Z")

#pragma section(".data$session_input", read, write)
#pragma section(".rdata$session_input", read)

namespace nr2003::core {

static void __cdecl test_input_005af740();
static void __cdecl fail_input_005af2d0();
static void __cdecl set_input_parameter_005af160();
static void __cdecl get_input_parameter_005aef50();
static void __cdecl set_input_pit_stall_005af6d0();
static void __cdecl get_input_pit_stall_005af6a0();

// Main [00751E5C,00751E9C) labels and [00751E9C,00751ECC) command table.
// i386 COFF: one 48-byte array, DIR32 name at row +0 and callback at row +4.
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_test_00751e5c[8] = "test";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_failure_00751e64[8] = "failure";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_set_param_00751e6c[12] =
    "setParam";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_get_param_00751e78[12] =
    "getParam";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_set_pit_stall_00751e84[12] =
    "setPitStall";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_get_pit_stall_00751e90[12] =
    "getPitStall";
alignas(4)
    __declspec(allocate(".data$session_input")) volatile SessionInputCommand
    session_input_commands_00751e9c[6] = {
        {command_test_00751e5c, test_input_005af740},
        {command_failure_00751e64, fail_input_005af2d0},
        {command_set_param_00751e6c, set_input_parameter_005af160},
        {command_get_param_00751e78, get_input_parameter_005aef50},
        {command_set_pit_stall_00751e84, set_input_pit_stall_005af6d0},
        {command_get_pit_stall_00751e90, get_input_pit_stall_005af6a0},
};

alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_none_00751ecc[8] = "NONE";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_suspension_00751ed4[12] =
    "SUSPENSION";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_tires_00751ee0[8] = "TIRES";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_fuel_00751ee8[12] =
    "FUEL_SYSTEM";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_engine_00751ef4[8] = "ENGINE";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_brakes_00751efc[8] = "BRAKES";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_coolant_00751f04[16] =
    "COOLANT_SYSTEM";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_oil_00751f14[12] = "OIL_SYSTEM";
alignas(4) __declspec(allocate(".data$session_input")) static const
    char *volatile failure_components_00751f20[8] = {
        failure_none_00751ecc,    failure_suspension_00751ed4,
        failure_tires_00751ee0,   failure_fuel_00751ee8,
        failure_engine_00751ef4,  failure_brakes_00751efc,
        failure_coolant_00751f04, failure_oil_00751f14,
};

alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_lf_00751f40[4] = "LF";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_rf_00751f44[4] = "RF";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_lr_00751f48[4] = "LR";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_rr_00751f4c[4] = "RR";
alignas(4) __declspec(allocate(".data$session_input")) static const
    char *volatile failure_wheels_00751f50[4] = {
        failure_lf_00751f40,
        failure_rf_00751f44,
        failure_lr_00751f48,
        failure_rr_00751f4c,
};

alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_ok_00751f60[4] = "OK";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_worn_00751f64[8] = "WORN";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_problem_00751f6c[8] = "PROBLEM";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_failure_00751f74[8] = "FAILURE";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_leaky_00751f7c[8] = "LEAKY";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_debris_00751f84[8] = "DEBRIS";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_lock_00751f8c[8] = "LOCK";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_missed_gear_00751f94[12] =
    "MISSED_GEAR";
struct InputFailureType {
  const char *name;
  std::int32_t code;
};
static_assert(sizeof(InputFailureType) == 8 &&
              offsetof(InputFailureType, code) == 4);
alignas(4)
    __declspec(allocate(".data$session_input")) static volatile InputFailureType
    failure_types_00751fa0[8] = {
        {failure_ok_00751f60, 0},      {failure_worn_00751f64, 1},
        {failure_problem_00751f6c, 2}, {failure_failure_00751f74, 4},
        {failure_leaky_00751f7c, 8},   {failure_debris_00751f84, 0x20},
        {failure_lock_00751f8c, 0x22}, {failure_missed_gear_00751f94, 0x23},
};

alignas(4) __declspec(allocate(".data$session_input")) std::uint8_t
    track_input_mode_00751fe0[4]{0x80, 0xff, 0xff, 0xff};
alignas(4) __declspec(allocate(".data$session_input")) static char
    *volatile input_argument_base_00751fe4 = session_input_strings_00e7d1a0 +
                                             0x28;
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_missing_format_00751fe8[20] =
    " - \"%s\" not found";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_substitute_format_00751ffc[24] =
    " - subst \"%s\" for \"%s\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_missing_00752014[20] =
    " - \"%s\" not found";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_substitute_00752028[24] =
    " - subst \"%s\" for \"%s\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char component_missing_00752040[20] =
    " - \"%s\" not found";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char component_substitute_00752054[24] =
    " - subst \"%s\" for \"%s\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_result_00752098[8] =
    "%s = %f";
// Main SHA-256:
// abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2.
// 005AF113/005AF118 read two dwords at 007520A0. 005AF128/005AF130 read a dword
// and byte at 007520A8.
alignas(4) __declspec(allocate(".data$session_input")) std::uint8_t
    session_input_failure_suffix_007520a0[8] = {' ', '-', 'E', 'r',
                                                'r', 'o', 'r', 0};
alignas(4) __declspec(allocate(".data$session_input")) std::uint8_t
    session_input_success_suffix_007520a8[5] = {' ', '-', 'O', 'K', 0};
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_usage_007520b0[40] =
    " -need 1 str param and 1 float param";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_unknown_argument_007520d8[44] =
    " - \"%s\" neither subsystem nor falure_type";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_no_focus_00752104[20] =
    " -no AI focus_car";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_usage_00752118[60] =
    " -expect \"falure system [subsystem] [falure_type] [value]\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char get_pit_stall_result_00752154[12] =
    "pitIdx = %d";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char set_pit_stall_result_00752160[12] =
    "pitIdx = %d";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char set_pit_stall_usage_0075216c[24] =
    " -need 1 int param only";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char test_usage_00752184[40] =
    " -need 1-2 str param and 1 float param";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_float_format_007521ac[4] = "%f";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_float_error_007521b0[24] =
    " - too many float agrs";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_string_error_007521c8[24] =
    " - too many string agrs";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_length_error_007521e0[16] =
    " - arg too long";

alignas(4) __declspec(allocate(
    ".rdata$session_input")) char session_input_stop_token_006f71ec[4] = "...";
alignas(4) __declspec(allocate(
    ".rdata$session_input")) char session_input_delimiters_006f71f0[4] = " \t";

static std::uint32_t input_scan_bytes(const char *text) {
  auto remaining = 0xFFFFFFFFu;
  auto cursor = reinterpret_cast<std::uintptr_t>(text);
  while (remaining != 0) {
    --remaining;
    const auto value = *reinterpret_cast<const volatile std::uint8_t *>(cursor);
    ++cursor;
    if (value == 0)
      break;
  }
  return ~remaining;
}

// A command name matches the start of its argument, not the other way around.
static std::int32_t input_prefix_mismatch(const char *input,
                                          const char *pattern) {
  auto cursor = reinterpret_cast<std::uintptr_t>(pattern);
  const auto delta = reinterpret_cast<std::uintptr_t>(input) - cursor;
  std::uint32_t matched = 0;
  auto value = *reinterpret_cast<const volatile std::int8_t *>(cursor);
  while (value != 0) {
    const auto argument = lower_char_006c6254(
        *reinterpret_cast<const volatile std::int8_t *>(cursor + delta));
    if (lower_char_006c6254(value) != argument)
      return static_cast<std::int32_t>(matched);
    value = *reinterpret_cast<const volatile std::int8_t *>(cursor + 1u);
    ++matched;
    ++cursor;
  }
  return -1;
}

constexpr std::int32_t no_input_match = -128;

template <std::uint32_t Count, class LoadName>
static std::int32_t find_input_name(char *input, LoadName load_name,
                                    const char *missing,
                                    const char *substitute) {
  std::int32_t longest = no_input_match;
  const char *best = nullptr;
  for (std::uint32_t index = 0; index < Count; ++index) {
    const auto *candidate = load_name(index);
    const auto matched = input_prefix_mismatch(input, candidate);
    if (matched == -1)
      return static_cast<std::int32_t>(index);
    if (matched > longest) {
      best = candidate;
      longest = matched;
    }
  }
  char message[128];
  if (longest < 4)
    format_006c4f81(message, missing, input);
  else {
    format_006c4f81(message, substitute, input, best);
    copy_n_006c4b00(input, best, 0x28);
  }
  append_session_input_error_005aef10(message);
  return no_input_match;
}

static void select_session_input() {
  const auto mode = find_input_name<6>(
      session_input_strings_00e7d1a0,
      [](std::uint32_t index) {
        return session_input_commands_00751e9c[index].name;
      },
      session_input_missing_format_00751fe8,
      session_input_substitute_format_00751ffc);
  server_packet_field<std::int32_t>(track_input_mode_00751fe0, 0) = mode;
}

static char *input_argument(std::uint32_t index) {
  return input_argument_base_00751fe4 + index * 0x28u;
}

static std::int32_t find_input_parameter(char *input) {
  const auto &records = nr::physics::coefficient_records_0074aa70;
  return find_input_name<sizeof(records) / sizeof(records[0])>(
      input,
      [&records](std::uint32_t index) {
        return static_cast<const volatile nr::physics::CoefficientRecord &>(
                   records[index])
            .key;
      },
      parameter_missing_00752014, parameter_substitute_00752028);
}

// Main [005AEF50,005AF0C1), 369 bytes.
static void __cdecl get_input_parameter_005aef50() {
  auto *input = input_argument(0);
  const auto index = find_input_parameter(input);
  if (index < 0)
    return;
  const double value =
      static_cast<double>(nr::physics::coefficient_records_0074aa70[index].value);
  char message[128];
  format_006c4f81(message, parameter_result_00752098, input, value);
  clear_session_input_005af0d0(message);
}

// Main [005AF160,005AF2CE), 366 bytes. The usage error does not prevent the
// write.
static void __cdecl set_input_parameter_005af160() {
  if (server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0,
                                        0) != 1 ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198,
                                        0) != 1)
    append_session_input_error_005aef10(parameter_usage_007520b0);
  const auto index = find_input_parameter(input_argument(0));
  if (index < 0)
    return;
  nr::physics::coefficient_records_0074aa70[index].value =
      *reinterpret_cast<const float *>(session_input_floats_00e7d0dc);
}

// Main [005AF2D0,005AF69E), 974 bytes.
static void __cdecl fail_input_005af2d0() {
  if (server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0,
                                        0) < 1 ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198, 0) >
          1) {
    append_session_input_error_005aef10(failure_usage_00752118);
    return;
  }
  const auto component = find_input_name<8>(
      input_argument(0),
      [](std::uint32_t index) { return failure_components_00751f20[index]; },
      component_missing_00752040, component_substitute_00752054);
  if (component == no_input_match)
    return;

  std::int32_t consumed = 1;
  std::int32_t wheel = no_input_match;
  std::int32_t severity = no_input_match;
  if (consumed < server_packet_field<std::int32_t>(
                     session_input_string_count_00e7d0d0, 0)) {
    const auto *input = input_argument(consumed);
    for (std::int32_t index = 0; index < 4; ++index) {
      if (input_prefix_mismatch(input, failure_wheels_00751f50[index]) == -1) {
        wheel = index;
        ++consumed;
        break;
      }
    }
    if (consumed < server_packet_field<std::int32_t>(
                       session_input_string_count_00e7d0d0, 0)) {
      input = input_argument(consumed);
      for (std::uint32_t index = 0; index < 8; ++index) {
        if (input_prefix_mismatch(input, failure_types_00751fa0[index].name) ==
            -1) {
          severity = failure_types_00751fa0[index].code;
          if (severity != no_input_match)
            ++consumed;
          break;
        }
      }
      if (consumed < server_packet_field<std::int32_t>(
                         session_input_string_count_00e7d0d0, 0)) {
        char message[128];
        format_006c4f81(message, failure_unknown_argument_007520d8,
                        input_argument(consumed));
        append_session_input_error_005aef10(message);
        return;
      }
    }
  }

  std::uint32_t amount_bits = 0xc3000000u;
  if (server_packet_field<std::int32_t>(session_input_float_count_00e7d198, 0) >
      0)
    amount_bits =
        server_packet_field<std::uint32_t>(session_input_floats_00e7d0dc, 0);
  auto *transition = reinterpret_cast<std::uint8_t *>(
      network::default_session_transition_0055a610());
  auto *focus = server_packet_field<std::uint8_t *>(transition, 0x0c);
  const auto model_index =
      focus == nullptr ? -1 : server_packet_field<std::int32_t>(focus, 0x5b2);
  if (model_index < 0 ||
      server_packet_field<std::uint8_t>(
          nr::physics::get_model_record_004f5970(model_index), 0x59b) == 0) {
    append_session_input_error_005aef10(failure_no_focus_00752104);
    return;
  }
  auto *model = nr::physics::get_model_record_004f5970(model_index);
  if (severity == 0x22) {
    server_packet_field<std::uint32_t>(model, 0x139f) |= 0x40u;
  } else if (severity == 0x23) {
    server_packet_field<std::uint32_t>(model, 0x139f) |= 0x80u;
  } else {
    input_apply_mechanical_fault(model, wheel, component, severity, wheel, 1,
                                 amount_bits);
  }
}

// Main [005AFB20,005AFB26) and [005AFB30,005AFB36). Both leaves return
// -111; the setter has a cdecl integer argument but does not read it.
static std::int32_t __cdecl get_pit_stall_005afb20() { return -111; }

static std::int32_t __cdecl set_pit_stall_005afb30(std::int32_t) { return -111; }

// Main [005AF6A0,005AF6CC), 44 bytes.
static void __cdecl get_input_pit_stall_005af6a0() {
  const auto index = get_pit_stall_005afb20();
  char message[128];
  format_006c4f81(message, get_pit_stall_result_00752154, index);
  clear_session_input_005af0d0(message);
}

// Main [005AF6D0,005AF734), 100 bytes.
static void __cdecl set_input_pit_stall_005af6d0() {
  if (server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0,
                                        0) != 0 ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198,
                                        0) != 1) {
    append_session_input_error_005aef10(set_pit_stall_usage_0075216c);
    return;
  }
  const std::int32_t requested = static_cast<std::int32_t>(
      std::lrint(*reinterpret_cast<const float *>(session_input_floats_00e7d0dc)));
  const std::int32_t index = set_pit_stall_005afb30(requested);
  char message[128];
  format_006c4f81(message, set_pit_stall_result_00752160, index);
  clear_session_input_005af0d0(message);
}

// Main [005AF740,005AF767), 39 bytes; successful validation has no action.
static void __cdecl test_input_005af740() {
  const auto strings =
      server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0, 0);
  if ((strings != 1 && strings != 2) ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198,
                                        0) != 1)
    append_session_input_error_005aef10(test_usage_00752184);
}

// NR2003.exe 005AEE00, 270 bytes.
void __cdecl reset_session_input_005aee00() { select_session_input(); }

// NR2003.exe 0057AF40, 29 bytes.
std::uint32_t __cdecl session_input_active_0057af40(std::uint32_t index) {
  return server_packet_field<std::uint32_t>(session_input_values_00d35b18,
                                            index * 10u) == 0x3F800000u
             ? 1u
             : 0u;
}

// NR2003.exe 005AF890, 653 bytes.
void __cdecl poll_session_input_005af890() {
  if (*reinterpret_cast<volatile std::uint8_t *>(session_input_text_00e7d100) ==
      0)
    return;
  char *next = session_input_text_00e7d100;
  std::uint32_t strings = 0, floats = 0;
  auto *token = session_input_token_005cff54(
      session_input_delimiters_006f71f0, session_input_text_00e7d100, &next);
  auto output =
      reinterpret_cast<std::uintptr_t>(session_input_strings_00e7d1a0);
  while (token != nullptr) {
    auto left = reinterpret_cast<std::uintptr_t>(token);
    auto right =
        reinterpret_cast<std::uintptr_t>(session_input_stop_token_006f71ec);
    bool equal;
    do {
      const auto a = *reinterpret_cast<const volatile std::uint8_t *>(left);
      const auto b = *reinterpret_cast<const volatile std::uint8_t *>(right);
      equal = a == b;
      if (!equal || a == 0)
        break;
      ++left;
      ++right;
    } while (true);
    if (equal) {
      select_session_input();
      return;
    }
    float value;
    if (scan_006c4ac9(token, session_input_float_format_007521ac, &value) ==
        1) {
      if (floats == 4) {
        append_session_input_error_005aef10(session_input_float_error_007521b0);
        return;
      }
      auto *destination = session_input_floats_00e7d0dc + floats * 4u;
      std::memcpy(destination, &value, sizeof(value));
      ++floats;
    } else {
      if (input_scan_bytes(token) - 1u >= 0x27u) {
        append_session_input_error_005aef10(
            session_input_length_error_007521e0);
        return;
      }
      if (output == reinterpret_cast<std::uintptr_t>(
                        session_input_strings_end_00e7d240)) {
        append_session_input_error_005aef10(
            session_input_string_error_007521c8);
        return;
      }
      ++strings;
      auto destination = output;
      output += 0x28u;
      auto source = reinterpret_cast<std::uintptr_t>(token);
      std::uint8_t byte;
      do {
        byte = *reinterpret_cast<const volatile std::uint8_t *>(source++);
        *reinterpret_cast<volatile std::uint8_t *>(destination++) = byte;
      } while (byte != 0);
    }
    token = session_input_token_005cff54(session_input_delimiters_006f71f0,
                                         next, &next);
  }
  server_packet_field<std::uint32_t>(session_input_float_count_00e7d198, 0) =
      floats;
  server_packet_field<std::uint32_t>(session_input_string_count_00e7d0d0, 0) =
      strings - 1u;
  if (static_cast<std::int32_t>(strings) > -1)
    select_session_input();
}

// NR2003.exe 005AEF10, 59 bytes.
void __cdecl append_session_input_error_005aef10(const char *text) {
  server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) =
      0xFFFFFF80u;
  const auto bytes = input_scan_bytes(text);
  auto source = reinterpret_cast<std::uintptr_t>(text);
  auto destination =
      reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100) +
      input_scan_bytes(session_input_text_00e7d100) - 1u;
  for (std::uint32_t remaining = bytes >> 2; remaining != 0; --remaining) {
    const auto value =
        *reinterpret_cast<const volatile std::uint32_t *>(source);
    *reinterpret_cast<volatile std::uint32_t *>(destination) = value;
    source += 4u;
    destination += 4u;
  }
  for (std::uint32_t remaining = bytes & 3u; remaining != 0; --remaining)
    *reinterpret_cast<volatile std::uint8_t *>(destination++) =
        *reinterpret_cast<const volatile std::uint8_t *>(source++);
}

// NR2003.exe 005AF0D0, 141 bytes.
void __cdecl clear_session_input_005af0d0(const char *text) {
  const auto first =
      *reinterpret_cast<volatile std::uint8_t *>(session_input_text_00e7d100);
  if (first == 0 && text == nullptr)
    return;
  if (text != nullptr)
    copy_n_006c4b00(session_input_text_00e7d100, text, 0x80);
  else {
    const auto mode =
        server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0);
    if (mode == 0xFFFFFF80u) {
      auto destination =
          reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100) +
          input_scan_bytes(session_input_text_00e7d100) - 1u;
      const auto low = server_packet_field<std::uint32_t>(
          session_input_failure_suffix_007520a0, 0);
      const auto high = server_packet_field<std::uint32_t>(
          session_input_failure_suffix_007520a0, 4);
      *reinterpret_cast<volatile std::uint32_t *>(destination) = low;
      *reinterpret_cast<volatile std::uint32_t *>(destination + 4u) = high;
    } else {
      const auto low = server_packet_field<std::uint32_t>(
          session_input_success_suffix_007520a8, 0);
      auto destination =
          reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100) +
          input_scan_bytes(session_input_text_00e7d100) - 1u;
      const auto high = server_packet_field<std::uint8_t>(
          session_input_success_suffix_007520a8, 4);
      *reinterpret_cast<volatile std::uint32_t *>(destination) = low;
      *reinterpret_cast<volatile std::uint8_t *>(destination + 4u) = high;
    }
  }
  write_game_server_report_004fabc0(1, session_input_text_00e7d100);
  *reinterpret_cast<volatile std::uint8_t *>(session_input_text_00e7d100) = 0;
  server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) =
      0xFFFFFF80u;
}
} // namespace nr2003::core

// === src/core/game_server_track_input_token.cpp ===
__declspec(dllimport) char* __cdecl getToken(const char*, char*, char**);

namespace nr2003::core {
// NR2003.exe 005CFF54, 6 bytes. Retain the actual rts.dll import.
char* __cdecl session_input_token_005cff54(const char* delimiters, char* text, char** next) {
    return getToken(delimiters, text, next);
}
}
