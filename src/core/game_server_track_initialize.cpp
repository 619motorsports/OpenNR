#include "../platform/msvc_alias.h"
#include "game_server_track_initialize.h"
#include "embedded_car_interface.h"
#include "series_flag.h"
#include "task_scheduler.h"
#include "x87_trig.h"
#include "network/session_protected_double.h"
#include "physics/coefficient_table.h"
#include "physics/track_path_geometry.h"

namespace nr::physics {
long double __cdecl evaluate_track_path_power(long double base, long double exponent);
}

namespace nr2003::core {
using nr::physics::race_mode_005099b0;
using nr::physics::surface_quarter_006ea50c;
using nr::physics::surface_three_quarters_006ed6c8;
using menus::audio_fade_step_006ea4cc;
using nr::physics::coefficient_records_0074aa70;

long double __cdecl initial_model_time() NR_MSVC_ALIAS("?model_time_00509a20@physics@nr@@YAXXZ");

namespace {
constexpr unsigned coefficient_value(unsigned index) {
    return index * sizeof(nr::physics::CoefficientRecord) +
           offsetof(nr::physics::CoefficientRecord, value);
}

enum : unsigned {
    grip_modifier = coefficient_value(68),
    drag_modifier = coefficient_value(69),
    qual_modifier = coefficient_value(71),
    arcade_grip_modifier = coefficient_value(75),
    arcade_drag_modifier = coefficient_value(76),
    arcade_qual_modifier = coefficient_value(77),
};

const volatile float& float_cell(const void* object, unsigned offset = 0) {
    return *reinterpret_cast<const volatile float*>(static_cast<const std::uint8_t*>(object) + offset);
}

void scale_track_limits(const std::uint8_t* coefficients, unsigned first_scale, unsigned second_scale, bool divide_second) {
    const auto first = binding_load_float(float_cell(coefficients, first_scale));
    binding_store_float(track_initial_first_0074bc0c, first * float_cell(track_initial_first_0074bc0c));
    if (divide_second) {
        const auto second = binding_load_float(float_cell(track_initial_second_0074bc10));
        binding_store_float(track_initial_second_0074bc10, second / float_cell(coefficients, second_scale));
    } else {
        const auto second = binding_load_float(float_cell(coefficients, second_scale));
        binding_store_float(track_initial_second_0074bc10, second * float_cell(track_initial_second_0074bc10));
    }
}
}

// Main 00401B90. The selector at 00424640 reads one mode, then 00424210 picks the template word.
void __cdecl configure_track_controller_00401b90(void* storage) {
    const auto mode = in_background_005f8870() ? network::selected_session_kind_00567280() : race_mode_005099b0();
    auto* const config = static_cast<std::uint8_t*>(
        nr::physics::selected_track_path_model_00432d10(first_nonzero_class_004233c0()));
    const auto template_index = server_packet_field<std::uint32_t>(config, mode == 5 || mode == 6 ? 4 : 0);
    auto* const model = static_cast<std::uint8_t*>(storage);
    auto* const geometry = server_packet_field<std::uint8_t*>(model, 0x58A);
    const auto setup = server_packet_field<std::uint32_t>(geometry, 0x98);
    configure_embedded_car_0051a730(model + 0xC, nullptr, model, template_index, setup);
}

// Main 0052C120 reloads the live model between setup calls.
__declspec(noinline) void __cdecl initialize_track_frame_0052c120() {
    struct Scratch {
        std::uint8_t* model;
        std::uint32_t decoded[2];
    };
    volatile Scratch scratch;
    scratch.model = nullptr;
    auto* const coefficients = reinterpret_cast<std::uint8_t*>(coefficient_records_0074aa70);
    const auto first = server_packet_field<std::uint32_t>(coefficients, grip_modifier);
    const auto second = server_packet_field<std::uint32_t>(coefficients, drag_modifier);
    server_packet_field<std::uint32_t>(track_initial_first_0074bc0c, 0) = first;
    server_packet_field<std::uint32_t>(track_initial_second_0074bc10, 0) = second;
    if (race_mode_005099b0() == 5 || race_mode_005099b0() == 6)
        scale_track_limits(coefficients, qual_modifier, qual_modifier, true);
    if (server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0x4C) & 0x2000000u) {
        scale_track_limits(coefficients, arcade_grip_modifier, arcade_drag_modifier, false);
        if (race_mode_005099b0() == 5 || race_mode_005099b0() == 6)
            scale_track_limits(coefficients, arcade_qual_modifier, arcade_qual_modifier, true);
    }
    while (nr::physics::next_enabled_model_004f5f70(reinterpret_cast<void**>(const_cast<std::uint8_t**>(&scratch.model)))) {
        auto* model = scratch.model;
        const auto row = server_packet_field<std::uint32_t>(server_packet_field<std::uint8_t*>(model, 0x21E8), 0);
        server_packet_field<std::uint8_t*>(model, 0x13BB) =
            server_packet_field<std::uint8_t*>(track_initial_rows_0074bb5c, row * 4u);
        if (server_packet_field<std::uint8_t>(scratch.model, 0x59B) == 0) continue;
        prepare_track_pose_0052c540(scratch.model);
        auto* car = scratch.model;
        const auto pose_height = server_packet_field<std::uint32_t>(car, 0x18b6);
        const auto lateral = server_packet_field<std::uint32_t>(car, 0x1886);
        const auto along = server_packet_field<std::uint32_t>(car, 0x186a);
        const auto frame = server_packet_field<std::uint32_t>(car, 0x1a76);
        set_track_pose_005f5a40(frame, along, lateral, pose_height);
        const std::uint32_t still[3]{};
        set_track_velocity_005f5ac0(server_packet_field<std::uint32_t>(scratch.model, 0x1a76), still, still);
        car = scratch.model;
        const auto* pose = server_packet_field<std::uint8_t*>(car, 0x1a76);
        const auto segment = *reinterpret_cast<const volatile std::uint32_t*>(pose + 0x54) & 0x7fffu;
        server_packet_field<std::uint32_t>(car, 0x1866) = segment;
        reinterpret_cast<TrackInitialModel*>(scratch.model)->reset_0052d910(1);
        configure_track_controller_00401b90(scratch.model);
        car = scratch.model;
        server_packet_field<std::int32_t>(car, 0x1d2e) = server_packet_field<std::int32_t>(car, 0x5b2) % 9;
        std::uint32_t environment;
        binding_store_float(&environment, binding_load_float(float_cell(track_frame_environment_00e0bb40)));
        reinterpret_cast<TrackInitialController*>(scratch.model + 0xc)->initialize_0051a020(environment);
        car = scratch.model;
        const auto load = binding_load_float(float_cell(car, 0x57e));
        const auto exponent = binding_load_double(track_initial_power_006ef688);
        const auto power = nr::physics::evaluate_track_path_power(load, exponent);
        binding_store_float(car + 0x185e, power * float_cell(track_initial_power_scale_006ea68c));
        for (std::uint32_t offset = 0; offset < 16; offset += 4) {
            server_packet_field<std::uint32_t>(scratch.model, 0x1CEA + offset) = 0;
            server_packet_field<std::uint32_t>(scratch.model, 0x1CAE + offset) = 0;
            server_packet_field<std::uint32_t>(scratch.model, 0x1CBE + offset) = 0;
            server_packet_field<std::uint32_t>(scratch.model, 0x1CCE + offset) = 0x3C23D70Au;
            if (race_mode_005099b0() != 5) {
                auto* weight = scratch.model + 0x1CCE + offset;
                auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
                const auto flags = server_packet_field<std::uint32_t>(configuration, 0x50);
                const auto multiplier = static_cast<long double>((flags & 3u) + 1u);
                binding_store_float(weight, multiplier * float_cell(weight));
            }
        }
        const auto tick = initial_model_time();
        binding_store_float(scratch.model + 0x1caa, tick);
        server_packet_field<std::uint32_t>(scratch.model, 0x1CDE) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x1CE2) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x1CE6) = 0x3F800000u;
        reinterpret_cast<TrackInitialHistory*>(scratch.model + 0x1D9F)->reset_00541600();
        reinterpret_cast<TrackInitialHistory*>(scratch.model + 0x1E51)->reset_00541600();
        reinterpret_cast<TrackInitialHistory*>(scratch.model + 0x1F03)->reset_00541600();
        for (std::uint32_t offset = 0x1FB5; offset < 0x1FBA; ++offset)
            server_packet_field<std::uint8_t>(scratch.model, offset) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x1FBA) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x21D4) = 0;
        server_packet_field<std::uint32_t>(scratch.model, 0x21D8) = 0;
        auto* protected_value = scratch.model + 0x518;
        auto* lock = protected_value + 12;
        network::lock_protected_005f5890(lock);
        const auto mask = server_packet_field<std::uint32_t>(protected_value, 8);
        const auto value = server_packet_field<std::uint32_t>(protected_value, 0);
        read_protected_words_0040e980(const_cast<std::uint32_t*>(scratch.decoded), reinterpret_cast<void*>(value), reinterpret_cast<void*>(mask), 8);
        network::unlock_protected_005f58a0(lock);
        auto height = binding_load_double(scratch.decoded);
        car = scratch.model;
        const auto* setup = server_packet_field<std::uint8_t*>(car, 0x58a);
        height = binding_add_float(height, float_cell(setup, 8));
        height = binding_add_float(height, float_cell(track_frame_height_bias_006f5134));
        binding_store_float(car + 0x190e, height);
        reinterpret_cast<ModelPreparationWeights*>(scratch.model + 0x16BE)->bind_004f6e00(scratch.model);
        auto* geometry = reinterpret_cast<TrackInitialGeometry*>(server_packet_field<std::uint8_t*>(scratch.model, 0x58A));
        const auto first_bank = geometry->bank_0056ed60(0);
        auto* first_record = track_initial_banks_00734368.records[first_bank];
        geometry = reinterpret_cast<TrackInitialGeometry*>(server_packet_field<std::uint8_t*>(scratch.model, 0x58A));
        const auto second_bank = geometry->bank_0056ed60(1);
        auto first_balance = binding_load_float(float_cell(first_record, 0x3c));
        auto* const records = track_initial_banks_00734368.records;
        first_balance *= float_cell(&surface_quarter_006ea50c);
        const auto first_grip = binding_load_float(float_cell(first_record, 0x40));
        const auto* second_record = records[second_bank];
        first_balance /= first_grip * float_cell(track_pair_grip_006f4164);
        auto second_balance = binding_load_float(float_cell(second_record, 0x3c)) * float_cell(&surface_three_quarters_006ed6c8);
        second_balance /= binding_load_float(float_cell(second_record, 0x40)) * float_cell(track_pair_grip_006f4164);
        binding_store_float(scratch.model + 0x196a, first_balance + second_balance);

        const auto left = binding_load_float(float_cell(first_record, 0x40)) * float_cell(&surface_quarter_006ea50c);
        const auto right = binding_load_float(float_cell(second_record, 0x40)) * float_cell(&surface_three_quarters_006ed6c8);
        binding_store_float(scratch.model + 0x196e, (left + right) * float_cell(track_initial_bank_scale_006f51d0));
        auto finish = binding_load_float(float_cell(second_record, 0x2c)) / float_cell(second_record, 0x28);
        finish *= float_cell(track_finish_floor_006ed020);
        binding_store_float(scratch.model + 0x1af6, finish + float_cell(&audio_fade_step_006ea4cc));
    }
}
}
