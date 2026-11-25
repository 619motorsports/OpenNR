#if !defined(NR2003_EXTENDED_X87)
#error This callback requires the extended x87 compiler rule.
#endif
#include "vehicle_state_startup.h"
#include "../network/discovery_configuration.h"
#include <winsock2.h>
#include "game_server_track_initialize.h"
#include "game_server_session_transition.h"
#include "../physics/track_coordinates.h"
#include "../physics/model_damage_input.h"
#include "../physics/model_damage_totals.h"
#include "../physics/damage_classification.h"
#include "../network/session_protected_double.h"
#include "../physics/track_model_resources.h"
#include "../physics/track_model_binding.h"
#include "model_row_condition.h"
#include "background_configuration_file.h"
#include "game_server_track_extended.h"
#include "game_server_track_response.h"
#include "game_server_phase_service.h"
#include "game_server.h"
#include "game_server_model_damage_adjust.h"
#include "game_server_track_state.h"
#include "game_server_track_step.h"
#include "game_server_track_dependencies.h"
#include "game_server_track_frame.h"
#include "game_server_track_controller.h"
#include "../network/socket_service.h"
#include "../menus/sound_curves.h"
#include <cstring>
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");

namespace nr2003::core {
namespace vehicle_extended_abi {
long double __cdecl random_uniform_005f56b0(unsigned)
    __asm__("?random_uniform_005f56b0@core@nr2003@@YAXI@Z");
long double __cdecl model_time_00509a20()
    __asm__("?model_time_00509a20@physics@nr@@YAXXZ");

// Main 00509A20 snapshots the tick count before asking for the task rate.
__declspec(noinline) long double __cdecl model_time_00509a20() {
    struct [[gnu::packed, gnu::may_alias]] ElapsedTicks { std::int32_t value; };
    game_server_phase_00544e60();
    const auto* ticks = reinterpret_cast<const volatile ElapsedTicks*>(game_server_session_00bebd38 + 0xbd);
    const volatile double elapsed = static_cast<double>(ticks->value);
    const auto rate = network::task_rate_005f7c50();
    return static_cast<long double>(elapsed) / rate;
}

long double __cdecl get_damage_scale_00547ec0()
    __asm__("?get_damage_scale_00547ec0@physics@nr@@YAMXZ");
}

// Main 00403720, 117 bytes. Keep the random sample extended until integer conversion.
__declspec(noinline) std::uint32_t __thiscall VehicleStateCallbacks::begin_garage_slow_00403720(void*) {
    using Word = std::uint32_t;
    const Word car = *reinterpret_cast<const volatile Word*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    const Word flags = *reinterpret_cast<const volatile Word*>(car + 0x139fu);
    *reinterpret_cast<volatile Word*>(car + 0x16bau) = 0;
    const Word stop = reinterpret_cast<Word>(vehicle_control_stop_00bd78f8);
    *reinterpret_cast<volatile Word*>(car + 0x1b91u) = stop;
    *reinterpret_cast<volatile Word*>(car + 0x139fu) = flags & ~0x200u;
    const Word table = *reinterpret_cast<const volatile Word*>(stop);
    *reinterpret_cast<volatile Word*>(car + 0x13b7u) = stop;
    *reinterpret_cast<volatile Word*>(car + 0x13b3u) = stop;
    const Word entry = *reinterpret_cast<const volatile Word*>(table);
    using Begin = void (__thiscall*)(void*, void*);
    reinterpret_cast<Begin>(entry)(reinterpret_cast<void*>(stop), reinterpret_cast<void*>(car));
    const long double sample = vehicle_extended_abi::random_uniform_005f56b0(0);
    const auto* scale = reinterpret_cast<const volatile double*>(vehicle_garage_delay_006ea440);
    const auto delay = static_cast<Word>(static_cast<long long>(sample * scale[0]));
    *reinterpret_cast<volatile Word*>(car + 0x1b0au) = delay;
    const Word result = reinterpret_cast<VehicleAuxiliaryControl*>(car + 0x61fu)->stop_00521ea0();
    *reinterpret_cast<volatile std::uint8_t*>(car + 0x1b37u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(car + 0x1b32u) = 0;
    return result;
}

// Main 0052F7D0, 700 bytes. Retain the protected-value checks and every timing branch.
__declspec(noinline) void __thiscall VehicleGarageModel::refresh_0052f7d0() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    reinterpret_cast<ModelPreparation*>(this)->reset_children_0052b4c0();
    const Word source = *reinterpret_cast<const volatile Word*>(self + 0x58au);
    union { Word bits; float value; } baseline;
    baseline.bits = *reinterpret_cast<const volatile Word*>(source + 0x24u);
    const long double sample = vehicle_extended_abi::random_uniform_005f56b0(0);
    const long double centered = sample - *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
    const long double spread = centered * *reinterpret_cast<const volatile float*>(vehicle_garage_jitter_00bd79c4);
    volatile double pending = static_cast<double>(spread + static_cast<long double>(baseline.value));
    const Word lock = self + 0x524u;
    network::lock_protected_005f5890(reinterpret_cast<void*>(lock));
    const Word encoded = *reinterpret_cast<const volatile Word*>(self + 0x51cu);
    Word decoded[2];
    for (Word i = 0; i < 2; ++i) {
        const Word value = *reinterpret_cast<const volatile Word*>(encoded + i * 4u);
        const Word mask = *static_cast<const volatile Word*>(&network::protected_double_mask_00f72120[i]);
        decoded[i] = value ^ mask;
    }
    const Word value = *reinterpret_cast<const volatile Word*>(self + 0x518u);
    bool equal = true;
    for (Word i = 0; i < 2; ++i) {
        if (decoded[i] != *reinterpret_cast<const volatile Word*>(value + i * 4u)) {
            equal = false;
            break;
        }
    }
    if (!equal) {
        Word low;
        do {
            low = static_cast<Word>(rdtsc_005cfcfc());
            *static_cast<volatile Word*>(&network::protected_fault_00f7212c) = low;
        } while (low == 0);
    }
    if ((rdtsc_005cfcfc() & 0x3fu) == 0) {
        const Word key = *reinterpret_cast<const volatile Word*>(self + 0x520u);
        for (Word i = 0; i < 2; ++i) {
            const Word low = static_cast<Word>(rdtsc_005cfcfc());
            *reinterpret_cast<volatile Word*>(key + i * 4u) = low;
        }
    }
    const Word key = *reinterpret_cast<const volatile Word*>(self + 0x520u);
    const Word output = *reinterpret_cast<const volatile Word*>(self + 0x518u);
    read_protected_words_0040e980(reinterpret_cast<void*>(output), const_cast<const double*>(&pending), reinterpret_cast<void*>(key), 8);
    const Word current = *reinterpret_cast<const volatile Word*>(self + 0x518u);
    const Word check = *reinterpret_cast<const volatile Word*>(self + 0x51cu);
    read_protected_words_0040e980(reinterpret_cast<void*>(check), network::protected_double_mask_00f72120, reinterpret_cast<void*>(current), 8);
    const Word context = self + 0x518u;
    if ((rdtsc_005cfcfc() & 0x3ffu) == 0) {
        const Word old = *reinterpret_cast<const volatile Word*>(self + 0x520u);
        void* replacement = network::relocate_double_cell_0051c850(reinterpret_cast<void*>(context), nullptr, reinterpret_cast<void*>(old));
        *reinterpret_cast<volatile Word*>(self + 0x520u) = reinterpret_cast<Word>(replacement);
    }
    if ((rdtsc_005cfcfc() & 0x1ffu) == 0) {
        const Word old = *reinterpret_cast<const volatile Word*>(self + 0x518u);
        void* replacement = network::relocate_double_cell_0051c850(reinterpret_cast<void*>(context), nullptr, reinterpret_cast<void*>(old));
        *reinterpret_cast<volatile Word*>(self + 0x518u) = reinterpret_cast<Word>(replacement);
    }
    if ((rdtsc_005cfcfc() & 0x7ffu) == 0) {
        const Word old = *reinterpret_cast<const volatile Word*>(self + 0x51cu);
        void* replacement = network::relocate_double_cell_0051c850(reinterpret_cast<void*>(context), nullptr, reinterpret_cast<void*>(old));
        *reinterpret_cast<volatile Word*>(self + 0x51cu) = reinterpret_cast<Word>(replacement);
    }
    network::unlock_protected_005f58a0(reinterpret_cast<void*>(lock));
    *reinterpret_cast<volatile Word*>(self + 0x544u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x548u) = 0xbff00000u;
    for (Word i = 0; i < 4; ++i) {
        const Word cursor = self + 0x1cceu + i * 4u;
        *reinterpret_cast<volatile Word*>(cursor + 0x1cu) = 0;
        *reinterpret_cast<volatile Word*>(cursor - 0x20u) = 0;
        *reinterpret_cast<volatile Word*>(cursor - 0x10u) = 0;
        *reinterpret_cast<volatile Word*>(cursor) = 0x3c23d70au;
        if (nr::physics::race_mode_005099b0() != 5) {
            const Word configuration = reinterpret_cast<Word>(nr::physics::race_configuration_00544bf0());
            const Word level = (*reinterpret_cast<const volatile Word*>(configuration + 0x50u) & 3u) + 1u;
            const long double scaled = static_cast<long double>(level) * *reinterpret_cast<const volatile float*>(cursor);
            *reinterpret_cast<volatile float*>(cursor) = static_cast<float>(scaled);
        }
        *reinterpret_cast<volatile Word*>(self + 0x1a86u) = 0x3f6147aeu;
    }
    *reinterpret_cast<volatile Word*>(self + 0x1ce6u) = 0x3f800000u;
    reinterpret_cast<TrackInitialHistory*>(self + 0x1d9fu)->reset_00541600();
    reinterpret_cast<TrackInitialHistory*>(self + 0x1e51u)->reset_00541600();
    reinterpret_cast<TrackInitialHistory*>(self + 0x1f03u)->reset_00541600();
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1fb5u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1fb6u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1fb7u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1fb8u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1fb9u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x1fbau) = 0;
    const Word configuration = reinterpret_cast<Word>(nr::physics::race_configuration_00544bf0());
    const Word level = (*reinterpret_cast<const volatile Word*>(configuration + 0x50u) & 3u) + 1u;
    const long double scaled = static_cast<long double>(level) * *reinterpret_cast<const volatile float*>(vehicle_garage_scale_006f521c);
    const long double shifted = scaled + *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
    volatile float span = static_cast<float>(shifted - *reinterpret_cast<const volatile float*>(vehicle_garage_floor_006f5218));
    const long double first = vehicle_extended_abi::random_uniform_005f56b0(0) * span;
    *reinterpret_cast<volatile float*>(self + 0x21e0u) = static_cast<float>(first + *reinterpret_cast<const volatile float*>(vehicle_garage_floor_006f5218));
    const long double second = vehicle_extended_abi::random_uniform_005f56b0(0) * span;
    const Word index = *reinterpret_cast<const volatile Word*>(self + 0x5b2u);
    *reinterpret_cast<volatile Word*>(self + 0x21d4u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x21d8u) = 0;
    *reinterpret_cast<volatile float*>(self + 0x21e4u) = static_cast<float>(second + *reinterpret_cast<const volatile float*>(vehicle_garage_floor_006f5218));
    auto* snapshot = nr::physics::snapshot_model_damage_00567630(static_cast<int>(index));
    reinterpret_cast<ServerSessionPacket*>(snapshot)->construct_0054b3c0(index);
    auto* damage = nr::physics::get_model_damage_00567610(static_cast<int>(index));
    nr::physics::apply_damage_conditions_0052e270(this, nullptr, reinterpret_cast<Word>(damage), snapshot);
    nr::physics::restore_model_damage_00567660(static_cast<int>(index));
}

// Main 00521BC0, 728 bytes. Preserve every field publication before its dependent operation.
// Keep Clang from scheduling the selector read after the model index read.
__attribute__((optnone)) __declspec(noinline) void __thiscall VehicleAuxiliaryControl::start_auxiliary_00521bc0() {
    // Keep argument stores when callees read their original stack homes.
    void (VehicleAuxiliaryControl::* volatile first_setter)(std::uint8_t, std::uint8_t) = &VehicleAuxiliaryControl::set_first_005234b0;
    void (VehicleAuxiliaryControl::* volatile second_setter)(std::uint8_t, std::uint8_t) = &VehicleAuxiliaryControl::set_second_00523520;
    void (VehicleAuxiliaryControl::* volatile slot_setter)(std::uint32_t, float) = &VehicleAuxiliaryControl::set_slot_005235b0;
    void (VehicleAuxiliaryControl::* volatile group_writer)(void*, std::uint32_t, std::uint8_t) = &VehicleAuxiliaryControl::write_group_00523b00;
    float (VehicleAuxiliaryParameters::* volatile parameter_reader)(std::uint32_t) = &VehicleAuxiliaryParameters::read_float_00557e40;

    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = reinterpret_cast<Word>(this);
    *reinterpret_cast<volatile Word*>(self + 0x8fu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xabu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xa7u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x93u) = 2;
    *reinterpret_cast<volatile Word*>(self + 0xb3u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0xb7u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0xb8u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xb9u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xbdu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xc1u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x9fu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xa3u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x82u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x86u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0xfcu) = 1;
    *reinterpret_cast<volatile Byte*>(self + 0xfdu) = 1;
    *reinterpret_cast<volatile Word*>(self + 0x104u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x108u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x10eu) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x10du) = 1;
    *reinterpret_cast<volatile Byte*>(self + 0x111u) = 1;
    *reinterpret_cast<volatile Byte*>(self + 0x10fu) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x110u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x112u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x113u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x100u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x101u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x102u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x103u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xc5u) = 0;
    (this->*first_setter)(1, 0);
    (this->*second_setter)(1, 0);
    set_kind_00523590(5);
    for (Word i = 0; i < 4; ++i) (this->*slot_setter)(i, 0.0f);
    Word model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    if (*reinterpret_cast<const volatile Byte*>(model + 0x59bu) != 0) refresh_binding_00521950();
    *reinterpret_cast<volatile Byte*>(self + 0x8eu) = 0;
    set_enabled_00521ee0(1);
    for (std::int32_t i = 0; i < auxiliary_flag_count_0040ece0(); ++i)
        *reinterpret_cast<volatile Byte*>(self + 0xb3bu + static_cast<Word>(i)) = 0;
    for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0(); ++i)
        nr::physics::initialize_track_model_binding_0051fdc0(
            reinterpret_cast<Byte*>(self + 0x282u + static_cast<Word>(i) * 0xcbu), nullptr,
            reinterpret_cast<Byte*>(self), static_cast<Word>(i));
    const Byte mode = *reinterpret_cast<const volatile Byte*>(self + 0x8du);
    model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    auto* switches = reinterpret_cast<VehicleAuxiliarySwitches*>(self + 0x114u);
    switches->initialize_00520130(reinterpret_cast<void*>(model), mode, reinterpret_cast<void*>(self));
    for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0(); ++i) {
        const Word cursor = self + 0x287u + static_cast<Word>(i) * 0xcbu;
        *reinterpret_cast<volatile Byte*>(cursor - 5u) = 1;
        for (Word j = 0; j < 5; ++j) *reinterpret_cast<volatile Word*>(cursor - 4u + j * 4u) = 0;
    }
    if (*reinterpret_cast<const volatile Byte*>(self + 0x8du) != 0) {
        snapshot_mode_00523ac0(auxiliary_shared_snapshot_00bd2318);
        for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0(); ++i)
            (this->*group_writer)(reinterpret_cast<void*>(reinterpret_cast<Word>(auxiliary_shared_groups_00bd0ef0)
                + static_cast<Word>(i) * 0x34u), static_cast<Word>(i), 0);
        set_auxiliary_positions_005503d0(-1000000.0f, -1000000.0f);
        auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
        for (Word i = 0; i < 4; ++i)
            *reinterpret_cast<volatile float*>(self + 0xdau + i * 4u) = static_cast<float>((parameters->*parameter_reader)(i));
        auto* words = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
        const Word first = words->read_word_00557ee0(0x40);
        *reinterpret_cast<volatile Word*>(self + 0xeau) = first;
        *reinterpret_cast<volatile float*>(self + 0xeeu) = static_cast<float>((parameters->*parameter_reader)(0x2e));
        const Word second = words->read_word_00557ee0(0x3b);
        *reinterpret_cast<volatile Word*>(self + 0xf2u) = second;
        switches->activate_00520330(1);
    } else {
        model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
        Word index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
        snapshot_mode_00523ac0(reinterpret_cast<void*>(reinterpret_cast<Word>(auxiliary_model_snapshots_00bd64e8) + index * 0x68u));
        for (Word i = 0; i < 2; ++i) {
            model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
            const Word selector = *static_cast<const volatile Word*>(&auxiliary_group_selectors_0074ba58[i]);
            index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
            (this->*group_writer)(reinterpret_cast<void*>(reinterpret_cast<Word>(auxiliary_model_groups_00bd44a8)
                + (i + index * 2u) * 0x34u), selector, 0);
        }
        model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
        const Word value = *reinterpret_cast<const volatile Word*>(model + 0x1aeeu);
        *reinterpret_cast<volatile Word*>(model + 0x18eeu) = 0;
        *reinterpret_cast<volatile Word*>(model + 0x1af2u) = value;
    }
}

// Main 00522320, 466 bytes. The final unordered comparison takes the high branch.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::finish_mode_00522320() {
    // Keep argument stores when callees read their original stack homes.
    void (VehicleAuxiliaryControl::* volatile first_setter)(std::uint8_t, std::uint8_t) = &VehicleAuxiliaryControl::set_first_005234b0;
    void (VehicleAuxiliaryControl::* volatile second_setter)(std::uint8_t, std::uint8_t) = &VehicleAuxiliaryControl::set_second_00523520;

    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = reinterpret_cast<Word>(this);
    const Byte blocked = *reinterpret_cast<const volatile Byte*>(self + 0x87u);
    *reinterpret_cast<volatile Word*>(self + 0x93u) = 2;
    *reinterpret_cast<volatile Byte*>(self + 0x86u) = 1;
    Byte ready = 0;
    if (!blocked) {
        const float value = *reinterpret_cast<const volatile float*>(self + 0xa7u);
        const float limit = *reinterpret_cast<const volatile float*>(model_row_view_006ed67c);
        if (value < limit && *reinterpret_cast<const volatile Byte*>(self + 0xd2u)
            && *reinterpret_cast<const volatile Byte*>(self + 0xd3u)) ready = 1;
    }
    *reinterpret_cast<volatile Byte*>(self + 0xc9u) = ready;
    const Byte enabled = *reinterpret_cast<const volatile Byte*>(self + 0x10du);
    *reinterpret_cast<volatile Byte*>(self + 0xfcu) = 1;
    *reinterpret_cast<volatile Byte*>(self + 0xfdu) = 1;
    if (enabled && *reinterpret_cast<const volatile Byte*>(self + 0x111u)) {
        (this->*first_setter)(1, 1);
        (this->*second_setter)(1, 1);
    }
    auto* switches = reinterpret_cast<VehicleAuxiliarySwitches*>(self + 0x114u);
    switches->stop_005202f0();
    const float initial = *reinterpret_cast<const volatile float*>(self + 0x109u);
    const float half = *reinterpret_cast<const volatile float*>(&menus::audio_fade_step_006ea4cc);
    if (initial >= half) *reinterpret_cast<volatile Byte*>(self + 0xc9u) = 0;
    if (*reinterpret_cast<const volatile Byte*>(self + 0x8du)) {
        void* object = background_model_interface_00538b40();
        const Byte flag = *reinterpret_cast<const volatile Byte*>(self + 0xc9u);
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        const Word entry = *reinterpret_cast<const volatile Word*>(table + 0x2cu);
        using Set = void (__thiscall*)(void*, Byte, Byte);
        reinterpret_cast<Set>(entry)(object, flag, 0);
        reinterpret_cast<VehicleAuxiliaryBackground*>(server_background_interface_00538b20())->noop_00540880();
    } else {
        const Word model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
        const Word index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
        const double time = static_cast<double>(vehicle_extended_abi::model_time_00509a20());
        Word words[2];
        __builtin_memcpy(words, &time, sizeof(time));
        reinterpret_cast<ServerTransferModel*>(nr::physics::model_interface_00538ab0())
            ->receive_time_0053b270(static_cast<std::int32_t>(index), words[0], words[1]);
        if (*reinterpret_cast<const volatile Byte*>(self + 0x10du) && *reinterpret_cast<const volatile Byte*>(self + 0x111u)) {
            const Word current = *reinterpret_cast<const volatile Word*>(self + 0x89u);
            reinterpret_cast<ModelPreparationWeights*>(current + 0x16beu)->sample_secondary_004f7650();
        }
    }
    const float value = *reinterpret_cast<const volatile float*>(self + 0x109u);
    const float limit = *reinterpret_cast<const volatile float*>(&menus::audio_fade_step_006ea4cc);
    if (!(value < limit)) {
        const Word bits = *reinterpret_cast<const volatile Word*>(self + 0x109u);
        *reinterpret_cast<volatile Byte*>(self + 0x10eu) = 1;
        *reinterpret_cast<volatile Word*>(self + 0xb9u) = bits;
    } else {
        *reinterpret_cast<volatile Byte*>(self + 0x10eu) = 0;
        if (switches->active_00520f40() == 0) {
            *reinterpret_cast<volatile Byte*>(self + 0x8eu) = 0;
            set_enabled_00521ee0(1);
            if (*reinterpret_cast<const volatile Byte*>(self + 0x8du)) {
                void* object = background_model_interface_00538b40();
                const Byte flag = *reinterpret_cast<const volatile Byte*>(self + 0xc9u);
                const Word table = *reinterpret_cast<const volatile Word*>(object);
                const Word entry = *reinterpret_cast<const volatile Word*>(table + 0x2cu);
                using Set = void (__thiscall*)(void*, Byte, Byte);
                reinterpret_cast<Set>(entry)(object, flag, 1);
                reinterpret_cast<VehicleAuxiliaryBackground*>(server_background_interface_00538b20())->noop_00540880();
            }
        }
    }
    Word model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    *reinterpret_cast<volatile Byte*>(self + 0x100u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x101u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x102u) = 0;
    *reinterpret_cast<volatile Byte*>(self + 0x103u) = 0;
    reinterpret_cast<VehicleAuxiliaryModelModes*>(model + 0xcu)->first_0051a7d0(1);
    model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    reinterpret_cast<VehicleAuxiliaryModelModes*>(model + 0xcu)->second_0051a800(1);
}

// Main 005234B0, 109 bytes. Read the live flag before the first argument byte.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::set_first_005234b0(std::uint8_t, std::uint8_t) {
    float (VehicleAuxiliaryParameters::* volatile parameter_reader)(std::uint32_t) = &VehicleAuxiliaryParameters::read_float_00557e40;
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word home = reinterpret_cast<Word>(__builtin_frame_address(0)) + 8u;
    if (*reinterpret_cast<const volatile Byte*>(self + 0xfcu) == 0
        && *reinterpret_cast<const volatile Byte*>(home + 4u) == 0) return;
    const Byte alternate = *reinterpret_cast<const volatile Byte*>(self + 0xfeu);
    const Byte value = *reinterpret_cast<const volatile Byte*>(home);
    *reinterpret_cast<volatile Byte*>(self + 0xd2u) = value;
    if (alternate) *reinterpret_cast<volatile Byte*>(self + 0xd4u) = value;
    else *reinterpret_cast<volatile Byte*>(self + 0xd5u) = value;
    if (*reinterpret_cast<const volatile Byte*>(self + 0x8du) && value == 0) {
        auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
        *reinterpret_cast<volatile float*>(self + 0xdau) = static_cast<float>((parameters->*parameter_reader)(0));
        *reinterpret_cast<volatile float*>(self + 0xe2u) = static_cast<float>((parameters->*parameter_reader)(2));
    }
}

// Main 00523520, 109 bytes.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::set_second_00523520(std::uint8_t, std::uint8_t) {
    float (VehicleAuxiliaryParameters::* volatile parameter_reader)(std::uint32_t) = &VehicleAuxiliaryParameters::read_float_00557e40;
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word home = reinterpret_cast<Word>(__builtin_frame_address(0)) + 8u;
    if (*reinterpret_cast<const volatile Byte*>(self + 0xfcu) == 0
        && *reinterpret_cast<const volatile Byte*>(home + 4u) == 0) return;
    const Byte alternate = *reinterpret_cast<const volatile Byte*>(self + 0xfeu);
    const Byte value = *reinterpret_cast<const volatile Byte*>(home);
    *reinterpret_cast<volatile Byte*>(self + 0xd3u) = value;
    if (alternate) *reinterpret_cast<volatile Byte*>(self + 0xd5u) = value;
    else *reinterpret_cast<volatile Byte*>(self + 0xd4u) = value;
    if (*reinterpret_cast<const volatile Byte*>(self + 0x8du) && value == 0) {
        auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
        *reinterpret_cast<volatile float*>(self + 0xdeu) = static_cast<float>((parameters->*parameter_reader)(1));
        *reinterpret_cast<volatile float*>(self + 0xe6u) = static_cast<float>((parameters->*parameter_reader)(3));
    }
}

// Main 005235B0, 164 bytes. Clamp through the original public FLOAT argument home.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::set_slot_005235b0(std::uint32_t, float) {
    float (VehicleAuxiliaryParameters::* volatile parameter_reader)(std::uint32_t) = &VehicleAuxiliaryParameters::read_float_00557e40;
    // Keep argument stores when callees read their original stack homes.
    void (VehicleAuxiliaryControl::* volatile first_setter)(std::uint8_t, std::uint8_t) = &VehicleAuxiliaryControl::set_first_005234b0;
    void (VehicleAuxiliaryControl::* volatile second_setter)(std::uint8_t, std::uint8_t) = &VehicleAuxiliaryControl::set_second_00523520;

    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0xfcu) == 0) return;
    const Word home = reinterpret_cast<Word>(__builtin_frame_address(0)) + 8u;
    auto* value = reinterpret_cast<volatile float*>(home + 4u);
    auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
    const long double lower = parameters->minimum_00557d80(0);
    const long double before_lower = *value;
    if (before_lower < lower) *value = static_cast<float>(lower);
    const long double upper = parameters->maximum_00557dc0(0);
    const long double before_upper = *value;
    if (before_upper > upper) *value = static_cast<float>(upper);
    volatile long double stored = *value;
    const Word index = *reinterpret_cast<const volatile Word*>(home);
    *reinterpret_cast<volatile float*>(self + 0xdau + index * 4u) = static_cast<float>(stored);
    auto* extended = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
    const long double original = (extended->*parameter_reader)(index);
    const long double current = *value;
    if (original != current) {
        if (index == 0 || index == 2) (this->*first_setter)(1, 0);
        else (this->*second_setter)(1, 0);
    }
}

// Main 00523B00, 724 bytes. Preserve FLOAT stores and the unbounded angle loops.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::write_group_00523b00(void*, std::uint32_t, std::uint8_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word home = reinterpret_cast<Word>(__builtin_frame_address(0)) + 8u;
    const Word output = *reinterpret_cast<const volatile Word*>(home);
    if (!output) return;
    const Word index = *reinterpret_cast<const volatile Word*>(home + 4u);
    *reinterpret_cast<volatile Word*>(output) = 0;
    const Word group = self + 0x282u + index * 0xcbu;
    if (group_enabled_0040ee50(index) == 0) return;
    Word model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    const Word active = *reinterpret_cast<const volatile Word*>(model + 4u);
    if (!(active && *reinterpret_cast<const volatile Byte*>(home + 8u) == 0)
        && *reinterpret_cast<const volatile Byte*>(group + 0xcau) == 0) return;
    if (*reinterpret_cast<const volatile Word*>(group + 0xc2u) == 0) return;
    if (*reinterpret_cast<const volatile Byte*>(self + 0x64u) == 0) return;
    if (*reinterpret_cast<const volatile Byte*>(group) == 0) return;
    if (*reinterpret_cast<const volatile Byte*>(self + 0x88u) != 0) return;
    if (auxiliary_all_flags_0040edc0() == 0
        && *reinterpret_cast<const volatile std::int32_t*>(group + 0xc6u) <= 0) return;
    if (*reinterpret_cast<const volatile Byte*>(group + 0xcau) == 0) {
        model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
        if (track_model_alternate_00535410(reinterpret_cast<void*>(model)) == 0) {
            model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
            if (auxiliary_model_kind_five_00535440(reinterpret_cast<void*>(model)) == 0) return;
        }
    }
    Word flags = *reinterpret_cast<const volatile Word*>(output);
    flags |= 1u;
    *reinterpret_cast<volatile Word*>(output) = flags;
    if (*reinterpret_cast<const volatile std::int32_t*>(group + 0xc6u) > 0)
        *reinterpret_cast<volatile Word*>(output) = flags | 2u;

    long double first = *reinterpret_cast<const volatile float*>(group + 1u);
    first *= *reinterpret_cast<const volatile float*>(self + 0x58u);
    first += *reinterpret_cast<const volatile float*>(self);
    long double second = *reinterpret_cast<const volatile float*>(group + 5u);
    second *= *reinterpret_cast<const volatile float*>(self + 0x5cu);
    *reinterpret_cast<volatile float*>(output + 4u) = static_cast<float>(first - second);
    first = *reinterpret_cast<const volatile float*>(group + 5u);
    first *= *reinterpret_cast<const volatile float*>(self + 0x58u);
    second = *reinterpret_cast<const volatile float*>(self + 0x5cu);
    second *= *reinterpret_cast<const volatile float*>(group + 1u);
    first += second;
    first += *reinterpret_cast<const volatile float*>(self + 4u);
    *reinterpret_cast<volatile float*>(output + 8u) = static_cast<float>(first);
    first = *reinterpret_cast<const volatile float*>(self + 0x60u);
    first += *reinterpret_cast<const volatile float*>(group + 9u);
    *reinterpret_cast<volatile float*>(output + 0x10u) = static_cast<float>(first);

    first = *reinterpret_cast<const volatile float*>(self + 0x82u);
    model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    first *= *reinterpret_cast<const volatile float*>(group + 0x11u);
    const Word model_active = *reinterpret_cast<const volatile Word*>(model + 4u);
    auto* factor = reinterpret_cast<volatile float*>(home + 8u);
    *factor = static_cast<float>(first);
    bool blend = false;
    if (model_active && *reinterpret_cast<const volatile Byte*>(self + 0x81u)) {
        const long double amount = *factor;
        const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
        blend = amount > zero;
    }
    if (blend) {
        long double inverse = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
        const Word bits = *reinterpret_cast<const volatile Word*>(home + 8u);
        inverse -= *factor;
        *reinterpret_cast<volatile Word*>(output + 0x20u) = bits;
        first = *reinterpret_cast<const volatile float*>(self + 0x71u);
        first *= *reinterpret_cast<const volatile float*>(group + 1u);
        first += *reinterpret_cast<const volatile float*>(self + 0x79u);
        second = *reinterpret_cast<const volatile float*>(group + 5u);
        second *= *reinterpret_cast<const volatile float*>(self + 0x75u);
        first -= second;
        first *= *factor;
        second = inverse * *reinterpret_cast<const volatile float*>(output + 4u);
        *reinterpret_cast<volatile float*>(output + 4u) = static_cast<float>(first + second);
        first = *reinterpret_cast<const volatile float*>(self + 0x75u);
        first *= *reinterpret_cast<const volatile float*>(group + 1u);
        second = *reinterpret_cast<const volatile float*>(group + 5u);
        second *= *reinterpret_cast<const volatile float*>(self + 0x71u);
        first += second;
        first += *reinterpret_cast<const volatile float*>(self + 0x7du);
        first *= *factor;
        second = inverse * *reinterpret_cast<const volatile float*>(output + 8u);
        *reinterpret_cast<volatile float*>(output + 8u) = static_cast<float>(first + second);
        long double angle = *reinterpret_cast<const volatile float*>(self + 0x6du);
        angle += *reinterpret_cast<const volatile float*>(group + 9u);
        first = *reinterpret_cast<const volatile float*>(output + 0x10u);
        first -= *reinterpret_cast<const volatile float*>(track_frame_angle_006f4a4c);
        auto* bound = reinterpret_cast<volatile float*>(home);
        *bound = static_cast<float>(first);
        while (angle < static_cast<long double>(*bound))
            angle += *reinterpret_cast<const volatile float*>(auxiliary_turn_006ee484);
        first = *reinterpret_cast<const volatile float*>(output + 0x10u);
        first += *reinterpret_cast<const volatile float*>(track_frame_angle_006f4a4c);
        *bound = static_cast<float>(first);
        while (angle > static_cast<long double>(*bound))
            angle -= *reinterpret_cast<const volatile float*>(auxiliary_turn_006ee484);
        angle *= *factor;
        second = inverse * *reinterpret_cast<const volatile float*>(output + 0x10u);
        *reinterpret_cast<volatile float*>(output + 0x10u) = static_cast<float>(angle + second);
    } else *reinterpret_cast<volatile Word*>(output + 0x20u) = 0;

    long double angle = *reinterpret_cast<const volatile float*>(output + 0x10u);
    if (angle < *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454)) {
        do { angle += *reinterpret_cast<const volatile float*>(auxiliary_turn_006ee484); }
        while (angle < *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454));
        *reinterpret_cast<volatile float*>(output + 0x10u) = static_cast<float>(angle);
    }
    angle = *reinterpret_cast<const volatile float*>(output + 0x10u);
    if (angle >= *reinterpret_cast<const volatile float*>(auxiliary_turn_006ee484)) {
        do { angle -= *reinterpret_cast<const volatile float*>(auxiliary_turn_006ee484); }
        while (angle >= *reinterpret_cast<const volatile float*>(auxiliary_turn_006ee484));
        *reinterpret_cast<volatile float*>(output + 0x10u) = static_cast<float>(angle);
    }
    for (Word i = 0; i < 3; ++i) {
        const Word value = *reinterpret_cast<const volatile Word*>(self + 0x24u + 4u * i);
        *reinterpret_cast<volatile Word*>(output + 0x14u + 4u * i) = value;
    }
    const Word height = *reinterpret_cast<const volatile Word*>(self + 8u);
    *reinterpret_cast<volatile Word*>(output + 0xcu) = height;
    const Word first_value = *reinterpret_cast<const volatile Word*>(group + 0xdu);
    *reinterpret_cast<volatile Word*>(output + 0x24u) = first_value;
    const Word second_value = *reinterpret_cast<const volatile Word*>(group + 0x15u);
    *reinterpret_cast<volatile Word*>(output + 0x28u) = second_value;
    model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    const Word current_index = *reinterpret_cast<const volatile Word*>(home + 4u);
    const Word model_index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    *reinterpret_cast<volatile Word*>(output + 0x30u) = current_index;
    *reinterpret_cast<volatile Word*>(output + 0x2cu) = model_index;
    if (*reinterpret_cast<const volatile Byte*>(self + 0xfeu)) {
        flags = *reinterpret_cast<const volatile Word*>(output);
        *reinterpret_cast<volatile Word*>(output) = flags | 4u;
    }
}

// Main 00557E40, 151 bytes. Every return reloads the original FLOAT argument home.
__declspec(noinline) float __thiscall VehicleAuxiliaryParameters::read_float_00557e40(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word address = reinterpret_cast<Word>(__builtin_frame_address(0)) + 8u;
    auto* home = reinterpret_cast<volatile Word*>(address);
    auto* floating_home = reinterpret_cast<volatile float*>(address);
    const Word index = *home;
    volatile Word value = *reinterpret_cast<const volatile Word*>(self + 4u * index);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        reinterpret_cast<Word>(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    const Word entry = *reinterpret_cast<const volatile Word*>(descriptor + 0x16u);
    using Read = Word (__cdecl*)(Word);
    const Word bits = reinterpret_cast<Read>(entry)(value);
    const Word normalize = *reinterpret_cast<const volatile Word*>(descriptor + 0x12u);
    *home = bits;
    if (normalize) {
        const auto kind = *reinterpret_cast<const volatile std::uint16_t*>(descriptor);
        *home = bits;
        std::int32_t rounded;
        if (kind == 3) {
            const Word lower = *reinterpret_cast<const volatile Word*>(descriptor + 2u);
            const auto difference = static_cast<std::int32_t>(bits - lower);
            const auto step = *reinterpret_cast<const volatile std::int32_t*>(descriptor + 0xau);
            rounded = difference / step;
        } else {
            long double amount = *floating_home;
            amount -= *reinterpret_cast<const volatile float*>(descriptor + 2u);
            amount /= *reinterpret_cast<const volatile float*>(descriptor + 0xau);
            amount += *reinterpret_cast<const volatile float*>(&menus::audio_fade_step_006ea4cc);
            *floating_home = static_cast<float>(amount);
            amount = *floating_home;
            // Native FISTP uses the current x87 rounding mode, unlike a C++ cast.
            __asm__ volatile("fistpl %0" : "=m"(rounded) : "t"(amount) : "st");
        }
        const auto output_kind = *reinterpret_cast<const volatile std::uint16_t*>(descriptor);
        *home = static_cast<Word>(rounded);
        if (output_kind == 4) {
            const auto integer = *reinterpret_cast<const volatile std::int32_t*>(address);
            long double result = integer;
            result *= *reinterpret_cast<const volatile float*>(descriptor + 0xau);
            result += *reinterpret_cast<const volatile float*>(descriptor + 2u);
            *floating_home = static_cast<float>(result);
            const Word stored = *home;
            *home = stored;
            return *floating_home;
        }
        const Word step = *reinterpret_cast<const volatile Word*>(descriptor + 0xau);
        const Word lower = *reinterpret_cast<const volatile Word*>(descriptor + 2u);
        *home = step * static_cast<Word>(rounded) + lower;
    }
    return *floating_home;
}

namespace {
// Native ordered comparisons signal invalid for quiet NaNs.
inline std::uint16_t compare_ordered(long double left, long double right) {
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(left), "u"(right) : "st", "st(1)");
    return status;
}
}

// Main 0054B4F0, 89 bytes. Compare the extended sum after its FLOAT publication.
__declspec(noinline) std::uint8_t __thiscall TrackFrameDamage::accumulate_0054b4f0(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 12u);
    if ((flags & 0x02000000u) == 0) return 0;
    const auto* home = reinterpret_cast<const volatile float*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
    const long double input = *home;
    volatile long double value;
    if ((compare_ordered(zero, input) & 0x4100u) == 0)
        value = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
    else
        value = *home;
    const long double previous = *reinterpret_cast<const volatile float*>(self + 100u);
    volatile long double sum = value + previous;
    *reinterpret_cast<volatile float*>(self + 100u) = static_cast<float>(sum);
    const long double limit = *reinterpret_cast<const volatile float*>(track_frame_damage_limit_006f5878);
    if ((compare_ordered(sum, limit) & 0x4100u) != 0) return 0;
    *reinterpret_cast<volatile Word*>(self + 100u) = 0;
    *reinterpret_cast<volatile Word*>(self + 12u) = flags & 0xfdffffffu;
    return 1;
}

// Main 005208C0, 73 bytes. Every qualifying slot contributes an extended difference.
__declspec(noinline) long double __thiscall VehicleAuxiliarySwitches::pending_total_005208c0() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word model = *reinterpret_cast<const volatile Word*>(self);
    volatile long double total = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
    if (model == 0) return total;
    for (Word index = 0; index < 27u; ++index) {
        const Word address = self + 15u + 4u * index;
        const long double current = *reinterpret_cast<const volatile float*>(address);
        const long double history = *reinterpret_cast<const volatile float*>(address + 0xd8u);
        if ((compare_ordered(current, history) & 0x4100u) != 0) continue;
        const long double fresh = *reinterpret_cast<const volatile float*>(address);
        const long double limit = *static_cast<const volatile float*>(auxiliary_activity_thresholds_0071f2b8 + index);
        const auto status = compare_ordered(fresh, limit) & 0x4100u;
        if (status != 0x100u && status != 0x4000u) continue;
        const long double latest = *reinterpret_cast<const volatile float*>(address);
        const long double baseline = *reinterpret_cast<const volatile float*>(address + 0xd8u);
        volatile long double difference = latest - baseline;
        total = total + difference;
    }
    return total;
}

// Main 00520170, 228 bytes. Keep the queried receiver separate from the late timing source.
__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::update_00520170() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 9u) == 0) {
        const Word prior_bits = *reinterpret_cast<const volatile Word*>(self + 11u);
        refresh_samples_00521000();
        volatile long double total = pending_total_005208c0();
        const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
        const auto status = compare_ordered(total, zero);
        *reinterpret_cast<volatile float*>(self + 11u) = static_cast<float>(total);
        if ((status & 0x4100u) == 0) {
            float prior;
            std::memcpy(&prior, &prior_bits, sizeof(prior));
            volatile long double difference = static_cast<long double>(prior) - total;
            const long double magnitude = __builtin_fabsl(difference);
            const long double threshold = *reinterpret_cast<const volatile double*>(auxiliary_update_threshold_006f4a20);
            if ((compare_ordered(magnitude, threshold) & 0x4100u) == 0)
                *reinterpret_cast<volatile std::uint8_t*>(self + 10u) = 1;
            if (any_active_00520e50() != 0) *reinterpret_cast<volatile std::uint8_t*>(self + 10u) = 1;
        } else {
            *reinterpret_cast<volatile std::uint8_t*>(self + 10u) = 0;
        }
        if (*reinterpret_cast<const volatile std::uint8_t*>(self + 4u) == 0) return;
        Word model = *reinterpret_cast<const volatile Word*>(self);
        if (*reinterpret_cast<const volatile Word*>(model + 0x5aeu) == 0) return;
        const Word table = *reinterpret_cast<const volatile Word*>(model);
        const Word query = *reinterpret_cast<const volatile Word*>(table + 8u);
        using Query = void* (__thiscall*)(void*);
        auto* damage = reinterpret_cast<TrackFrameDamage*>(reinterpret_cast<Query>(query)(reinterpret_cast<void*>(model)));
        model = *reinterpret_cast<const volatile Word*>(self);
        const Word timing = *reinterpret_cast<const volatile Word*>(model + 0x5aeu);
        const std::int32_t rate = network::task_rate_005f7c50();
        const long double numerator = *reinterpret_cast<const volatile float*>(timing + 0x44u);
        volatile long double quotient = numerator / static_cast<long double>(rate);
        const float argument = static_cast<float>(quotient);
        Word packet;
        std::memcpy(&packet, &argument, sizeof(packet));
        std::uint8_t (TrackFrameDamage::* volatile accumulate)(Word) = &TrackFrameDamage::accumulate_0054b4f0;
        (damage->*accumulate)(packet);
        return;
    }
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 4u) == 0) return;
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0x15eu) == 0) return;
    Word model = *reinterpret_cast<const volatile Word*>(self);
    if ((*reinterpret_cast<const volatile Word*>(model + 0x554u) & 0x20u) == 0) return;
    reinterpret_cast<VehicleAuxiliaryModelModes*>(model + 12u)->first_0051a7d0(0);
    model = *reinterpret_cast<const volatile Word*>(self);
    reinterpret_cast<VehicleAuxiliaryModelModes*>(model + 12u)->second_0051a800(0);
}

// Main 00521000, 232 bytes. Compare the sample before publishing its rounded current value.
__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::refresh_samples_00521000() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 9u) != 0) return;
    float (VehicleAuxiliarySwitches::* volatile read_sample)(Word, const void*) = &VehicleAuxiliarySwitches::sample_00520910;
    for (Word index = 0; index < 27u; ++index) {
        const Word current_address = self + 15u + 4u * index;
        volatile long double sample = (this->*read_sample)(index, nullptr);
        const long double peak = *reinterpret_cast<const volatile float*>(current_address + 0x6cu);
        const auto status = compare_ordered(sample, peak);
        *reinterpret_cast<volatile float*>(current_address) = static_cast<float>(sample);
        if ((status & 0x4100u) != 0) continue;
        *reinterpret_cast<volatile float*>(current_address + 0x6cu) = static_cast<float>(sample);
        volatile long double first_scale = vehicle_extended_abi::get_damage_scale_00547ec0();
        const long double first_one = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
        const long double first_factor = *static_cast<const volatile float*>(auxiliary_refresh_factors_0071f1d8 + index);
        volatile long double first = first_one - first_factor;
        first = first * first_scale;
        first = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8) - first;
        const long double current = *reinterpret_cast<const volatile float*>(current_address);
        volatile float adjustment = static_cast<float>(first * current);
        volatile long double second_scale = vehicle_extended_abi::get_damage_scale_00547ec0();
        const long double second_one = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
        const long double second_factor = *static_cast<const volatile float*>(auxiliary_refresh_limits_0071f248 + index);
        volatile long double second = second_one - second_factor;
        second = second * second_scale;
        second = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8) - second;
        const long double rounded_adjustment = adjustment;
        if ((compare_ordered(rounded_adjustment, second) & 0x4100u) == 0) adjustment = static_cast<float>(second);
        const long double live_current = *reinterpret_cast<const volatile float*>(current_address);
        volatile long double history = live_current - static_cast<long double>(adjustment);
        *reinterpret_cast<volatile float*>(current_address + 0xd8u) = static_cast<float>(history);
        if (index > 10u) continue;
        const long double third_scale = vehicle_extended_abi::get_damage_scale_00547ec0();
        const long double quarter = *reinterpret_cast<const volatile float*>(&nr::physics::surface_quarter_006ea50c);
        adjustment = static_cast<float>(third_scale * quarter);
        const long double stored_history = *reinterpret_cast<const volatile float*>(current_address + 0xd8u);
        const long double floor = adjustment;
        if ((compare_ordered(stored_history, floor) & 0x4500u) != 0x100u) continue;
        volatile long double value = *reinterpret_cast<const volatile float*>(current_address);
        const long double candidate = adjustment;
        if ((compare_ordered(candidate, value) & 0x4500u) == 0x100u) value = static_cast<long double>(adjustment);
        *reinterpret_cast<volatile float*>(current_address + 0xd8u) = static_cast<float>(value);
    }
}

// Main 00520860, 96 bytes. The activity query runs for its effects; its result does not gate cleanup.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliarySwitches::finish_if_idle_00520860() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    std::uint8_t idle = 1;
    for (Word index = 0; index < 27u; ++index) {
        const Word current_address = self + 15u + 4u * index;
        const long double current = *reinterpret_cast<const volatile float*>(current_address);
        const long double history = *reinterpret_cast<const volatile float*>(current_address + 0xd8u);
        if ((compare_ordered(current, history) & 0x4100u) != 0) continue;
        const long double fresh = *reinterpret_cast<const volatile float*>(current_address);
        const long double limit = *static_cast<const volatile float*>(auxiliary_activity_thresholds_0071f2b8 + index);
        const auto status = compare_ordered(fresh, limit) & 0x4100u;
        if (status == 0x100u || status == 0x4000u) idle = 0;
    }
    if (idle != 0) {
        any_active_00520e50();
        if (*reinterpret_cast<const volatile std::uint8_t*>(self + 10u) != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(self + 10u) = 0;
            const Word model = *reinterpret_cast<const volatile Word*>(self + 5u);
            auto* count = reinterpret_cast<volatile std::uint8_t*>(model + 0xb3fu);
            const auto previous = *count;
            *count = static_cast<std::uint8_t>(previous - 1u);
        }
    }
    return idle;
}

// Main 00520260, 141 bytes. Capture the context and model only at the native read points.
__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::start_00520260() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    refresh_samples_00521000();
    for (Word index = 0; index < 6u; ++index) *reinterpret_cast<volatile Word*>(self + 0x153u + 4u * index) = 0;
    *reinterpret_cast<volatile std::uint16_t*>(self + 0x16bu) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x16du) = 0;
    const Word context = *reinterpret_cast<const volatile Word*>(self + 5u);
    *reinterpret_cast<volatile std::uint8_t*>(self + 9u) = 1;
    if (*reinterpret_cast<const volatile std::uint8_t*>(context + 0x10du) == 0
        || *reinterpret_cast<const volatile std::uint8_t*>(context + 0x111u) == 0)
        *reinterpret_cast<volatile std::uint8_t*>(self + 10u) = 0;
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 10u) != 0) {
        const long double value = *reinterpret_cast<const volatile float*>(self + 0x47u);
        const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
        if ((compare_ordered(value, zero) & 0x4100u) == 0) {
            const Word model = *reinterpret_cast<const volatile Word*>(self);
            *reinterpret_cast<volatile Word*>(self + 0x47u) = 0;
            if (*reinterpret_cast<const volatile std::uint8_t*>(model + 0x59bu) == 0) {
                void (VehicleAuxiliarySwitches::* volatile apply)(Word, float, void*) = &VehicleAuxiliarySwitches::apply_slot_00520af0;
                (this->*apply)(14, 0.0f, nullptr);
            }
        }
    }
    finish_if_idle_00520860();
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 10u) != 0) {
        const Word model = *reinterpret_cast<const volatile Word*>(self + 5u);
        auto* count = reinterpret_cast<volatile std::uint8_t*>(model + 0xb3fu);
        const auto previous = *count;
        *count = static_cast<std::uint8_t>(previous + 1u);
    }
}

// Main 00520440, 238 bytes. Keep captured counts and the FLOAT store before the activity query.
__declspec(noinline) long double __thiscall VehicleAuxiliarySwitches::score_slot_00520440(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    auto* home = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const Word index = home[0];
    const auto limit = *static_cast<const volatile std::uint8_t*>(auxiliary_selection_limits_0071f0d8 + index);
    const auto count = *reinterpret_cast<const volatile std::uint8_t*>(self + 0x153u + index);
    if (count >= limit) return *static_cast<const volatile float*>(&menus::exponential_curve_negative_one_006ea4a8);
    const long double current = *reinterpret_cast<const volatile float*>(self + 15u + 4u * index);
    const long double threshold = *static_cast<const volatile float*>(auxiliary_activity_thresholds_0071f2b8 + index);
    if ((compare_ordered(current, threshold) & 0x4100u) == 0)
        return *static_cast<const volatile float*>(&menus::exponential_curve_negative_one_006ea4a8);
    const long double history = *reinterpret_cast<const volatile float*>(self + 0xe7u + 4u * index);
    volatile long double delta = current - history;
    volatile long double factor = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
    bool select_bank = index <= 10u;
    if (select_bank && index == 4u) {
        const long double value = *reinterpret_cast<const volatile float*>(self + 0x1fu);
        const long double half = *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
        if ((compare_ordered(value, half) & 0x4500u) != 0x100u) select_bank = false;
    }
    if (select_bank) {
        const Word bank = *reinterpret_cast<const volatile Word*>(model_weight_selection_00bdbd00);
        switch (bank) {
        case 0: factor = *reinterpret_cast<const volatile float*>(&nr::physics::surface_quarter_006ea50c); break;
        case 1:
        case 5: factor = *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c); break;
        case 2:
        case 3: factor = *reinterpret_cast<const volatile float*>(&nr::physics::surface_three_quarters_006ed6c8); break;
        default: break;
        }
    }
    home[0] = count;
    volatile long double ratio = static_cast<std::int32_t>(home[0]);
    home[0] = static_cast<Word>(limit) + 1u;
    ratio = ratio / static_cast<std::int32_t>(home[0]);
    volatile long double score = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8) - ratio;
    score = score * *static_cast<const volatile float*>(auxiliary_selection_weights_0071f0f8 + index);
    score = score * factor;
    score = score * delta;
    auto* rounded = reinterpret_cast<volatile float*>(home);
    *rounded = static_cast<float>(score);
    std::uint8_t (VehicleAuxiliarySwitches::* volatile active)(Word) = &VehicleAuxiliarySwitches::active_slot_00520df0;
    const auto enabled = (this->*active)(index);
    const long double result = *rounded;
    if (enabled != 0) return result * *reinterpret_cast<const volatile float*>(network::preparation_literal_006f0e78);
    return result;
}

// Main 005203D0, 99 bytes. A successful scan with no positive winner increments offset 0x152.
__declspec(noinline) std::int32_t __thiscall VehicleAuxiliarySwitches::select_slot_005203d0() {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 9u) == 0) return -1;
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 10u) == 0) return -1;
    volatile float best = 0;
    std::int32_t winner = -1;
    long double (VehicleAuxiliarySwitches::* volatile score)(Word) = &VehicleAuxiliarySwitches::score_slot_00520440;
    for (Word index = 0; index < 27u; ++index) {
        const long double candidate = (this->*score)(index);
        const long double previous = best;
        if ((compare_ordered(previous, candidate) & 0x4500u) == 0x100u) {
            best = static_cast<float>(candidate);
            winner = static_cast<std::int32_t>(index);
        }
    }
    auto* count = reinterpret_cast<volatile std::uint8_t*>(self + 0x153u + static_cast<Word>(winner));
    const auto value = *count;
    *count = static_cast<std::uint8_t>(value + 1u);
    return winner;
}

// Main 0054B5A0, 111 bytes. Compare before publication, then reload the original argument slot.
__declspec(noinline) void __thiscall TrackStepDamage::set_ratio_0054b5a0(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double input = *reinterpret_cast<const volatile float*>(home);
    const long double scale = *reinterpret_cast<const volatile float*>(controller_damage_scale_006ee5c8);
    volatile long double product = input * scale;
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word quantized = static_cast<Word>(static_cast<long long>(product));
    volatile long double previous = *reinterpret_cast<const volatile float*>(self + 0x58u);
    const long double current = *reinterpret_cast<const volatile float*>(home);
    const long double threshold = *reinterpret_cast<const volatile float*>(&menus::audio_fade_threshold_006f3e30);
    const auto status = compare_ordered(current, threshold);
    *reinterpret_cast<volatile Word*>(self + 12u) = flags ^ ((quantized ^ flags) & 0x3fu);
    *reinterpret_cast<volatile Word*>(self + 0x58u) = *home;
    if ((status & 0x4100u) != 0) return;
    const long double late = *reinterpret_cast<const volatile float*>(home);
    volatile long double difference = late - previous;
    const long double limit = *reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470);
    if ((compare_ordered(difference, limit) & 0x4100u) != 0) return;
    const Word model = *reinterpret_cast<const volatile Word*>(self + 4u);
    queue_controller_damage_00549be0(model & 0x7fu);
}

// Main 0054B800, 51 bytes. Publish the raw value before the packed flag word.
// shortcut: invalid casts require the checked x87 output, revisit when the compiler changes.
__declspec(noinline) void __thiscall ModelDamageState::set_value_0054b800(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double input = *reinterpret_cast<const volatile float*>(home);
    const long double scale = *reinterpret_cast<const volatile float*>(&nr::physics::track_field_three_006ea62c);
    volatile long double scaled = input * scale;
    const Word quantized = static_cast<Word>(static_cast<long long>(scaled));
    const auto flags = *reinterpret_cast<const volatile std::uint16_t*>(self + 2u);
    const Word bits = *home;
    *reinterpret_cast<volatile Word*>(self + 0x54u) = bits;
    *reinterpret_cast<volatile std::uint16_t*>(self + 2u) = (flags & 0x3fffu) ^ static_cast<std::uint16_t>(quantized << 14);
}

// Main 0054B840, 49 bytes. Capture flags before conversion and reload the value after the flag store.
__declspec(noinline) void __thiscall ModelDamageState::set_value_0054b840(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double input = *reinterpret_cast<const volatile float*>(home);
    const long double scale = *reinterpret_cast<const volatile float*>(&nr::physics::track_field_three_006ea62c);
    volatile long double scaled = input * scale;
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word quantized = static_cast<Word>(static_cast<long long>(scaled));
    *reinterpret_cast<volatile Word*>(self + 12u) = flags ^ (((quantized << 8) ^ flags) & 0x300u);
    *reinterpret_cast<volatile Word*>(self + 0x60u) = *home;
}

// Main 0054B880, 49 bytes. The flag write precedes the late input read.
__declspec(noinline) void __thiscall ModelDamageState::set_value_0054b880(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double input = *reinterpret_cast<const volatile float*>(home);
    const long double scale = *reinterpret_cast<const volatile float*>(&nr::physics::track_field_three_006ea62c);
    volatile long double scaled = input * scale;
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word quantized = static_cast<Word>(static_cast<long long>(scaled));
    *reinterpret_cast<volatile Word*>(self + 12u) = flags ^ (((quantized << 6) ^ flags) & 0xc0u);
    *reinterpret_cast<volatile Word*>(self + 0x5cu) = *home;
}

// Main 0054B8C0, 49 bytes. Keep the first-word flags live until after conversion.
__declspec(noinline) void __thiscall ModelDamageState::set_value_0054b8c0(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double input = *reinterpret_cast<const volatile float*>(home);
    const long double scale = *reinterpret_cast<const volatile float*>(&nr::physics::track_field_three_006ea62c);
    volatile long double scaled = input * scale;
    const Word quantized = static_cast<Word>(static_cast<long long>(scaled));
    const auto flags = *reinterpret_cast<const volatile std::uint16_t*>(self);
    const Word bits = *home;
    *reinterpret_cast<volatile Word*>(self + 0x4cu) = bits;
    *reinterpret_cast<volatile std::uint16_t*>(self) = (flags & 0x3fffu) ^ static_cast<std::uint16_t>(quantized << 14);
}

// Main 0054B900, 51 bytes. Preserve the low flag word across conversion.
__declspec(noinline) void __thiscall ModelDamageState::set_value_0054b900(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const long double input = *reinterpret_cast<const volatile float*>(home);
    const long double scale = *reinterpret_cast<const volatile float*>(&nr::physics::track_field_three_006ea62c);
    volatile long double scaled = input * scale;
    const Word flags = *reinterpret_cast<const volatile std::uint16_t*>(self + 2u);
    const Word quantized = static_cast<Word>(static_cast<long long>(scaled));
    *reinterpret_cast<volatile std::uint16_t*>(self + 2u) = flags ^ (((quantized << 12) ^ flags) & 0x3000u);
    *reinterpret_cast<volatile Word*>(self + 0x50u) = *home;
}

// Main 0054B6C0, 268 bytes. The packed clear can change the live input and descriptor reads.
__declspec(noinline) void __thiscall ModelDamageState::set_indexed_value_0054b6c0(std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    volatile long double initial = *reinterpret_cast<const volatile float*>(home + 1);
    const Word index = home[0];
    const Word descriptor = reinterpret_cast<Word>(session_packet_fields_006f56b8) + 21u * index;
    const Word mask = *reinterpret_cast<const volatile Word*>(descriptor + 4u);
    const Word shift = *reinterpret_cast<const volatile Word*>(descriptor);
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 8u);
    const Word cleared = flags & ~(mask << (shift & 31u));
    *reinterpret_cast<volatile Word*>(self + 8u) = cleared;
    const bool special = *reinterpret_cast<const volatile std::uint8_t*>(descriptor + 8u) != 0;
    Word coefficient;
    bool convert;
    if (special) {
        const long double two = *static_cast<const volatile float*>(&session_packet_two_006ea4a0);
        const auto status = compare_ordered(initial, two) & 0x4500u;
        coefficient = *reinterpret_cast<const volatile Word*>(descriptor + 4u);
        convert = status != 0x4000u;
    } else {
        const long double one = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
        const auto status = compare_ordered(initial, one) & 0x4100u;
        coefficient = *reinterpret_cast<const volatile Word*>(descriptor + 4u);
        convert = status != 0;
    }
    Word quantized = coefficient;
    if (convert) {
        if (special) --coefficient;
        volatile long double numerator = static_cast<long long>(coefficient);
        const long double late = *reinterpret_cast<const volatile float*>(home + 1);
        volatile long double product = numerator * late;
        quantized = static_cast<Word>(static_cast<long long>(product));
    }
    const long double upper_value = *reinterpret_cast<const volatile float*>(home + 1);
    const long double one = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
    volatile long double stored;
    if ((compare_ordered(upper_value, one) & 0x4100u) == 0) {
        stored = special ? *static_cast<const volatile float*>(&session_packet_two_006ea4a0)
                         : *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
    } else {
        const long double lower_value = *reinterpret_cast<const volatile float*>(home + 1);
        const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
        if ((compare_ordered(lower_value, zero) & 0x4500u) == 0x100u)
            stored = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
        else
            stored = *reinterpret_cast<const volatile float*>(home + 1);
    }
    const Word final_shift = *reinterpret_cast<const volatile Word*>(descriptor);
    *reinterpret_cast<volatile Word*>(self + 8u) = cleared | (quantized << (final_shift & 31u));
    *reinterpret_cast<volatile float*>(self + 16u + 4u * index) = static_cast<float>(stored);
}

// Main 0054B9F0, 85 bytes. Capture the final FLOAT before publishing its packed flags.
__declspec(noinline) void __thiscall ModelDamageState::set_indexed_value_0054b9f0(std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    const Word index = home[0];
    const Word shift = (index * 2u) & 31u;
    const long double input = *reinterpret_cast<const volatile float*>(home + 1);
    const long double three = *reinterpret_cast<const volatile float*>(&nr::physics::track_field_three_006ea62c);
    volatile long double product = input * three;
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 4u);
    const Word cleared = flags & ((~(3u << shift) << 7) | 0xffff807fu);
    const Word quantized = static_cast<Word>(static_cast<long long>(product));
    volatile long double stored = *reinterpret_cast<const volatile float*>(home + 1);
    *reinterpret_cast<volatile Word*>(self + 4u) = cleared | (((quantized << shift) & 0xffu) << 7);
    *reinterpret_cast<volatile float*>(self + 0x3cu + 4u * index) = static_cast<float>(stored);
}

// Main 00520AF0, 655 code bytes. The third argument home becomes the prior FLOAT sample.
__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::apply_slot_00520af0(std::uint32_t, float, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    auto* home = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    auto* floating_home = reinterpret_cast<volatile float*>(home + 1);
    const long double lower_value = *floating_home;
    const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
    if ((compare_ordered(lower_value, zero) & 0x4500u) == 0x100u) {
        home[1] = 0;
    } else {
        const long double upper_value = *floating_home;
        const long double two = *static_cast<const volatile float*>(&session_packet_two_006ea4a0);
        if ((compare_ordered(upper_value, two) & 0x4100u) == 0) home[1] = 0x40000000u;
    }
    Word owner = *reinterpret_cast<const volatile Word*>(self);
    Word damage;
    if (*reinterpret_cast<const volatile std::uint8_t*>(owner + 0x59bu) == 0) {
        const Word table = *reinterpret_cast<const volatile Word*>(owner);
        const Word query = *reinterpret_cast<const volatile Word*>(table + 8u);
        using Query = void* (__thiscall*)(void*);
        damage = reinterpret_cast<Word>(reinterpret_cast<Query>(query)(reinterpret_cast<void*>(owner)));
    } else {
        damage = home[2];
    }
    if (damage == 0) return;
    owner = *reinterpret_cast<const volatile Word*>(self);
    const Word index = home[0];
    home[2] = 0;
    if (*reinterpret_cast<const volatile std::uint8_t*>(owner + 0x59bu) == 0) {
        // Keep the callee's actual argument homes visible to the compiler.
        float (VehicleAuxiliarySwitches::* volatile sample)(Word, const void*) = &VehicleAuxiliarySwitches::sample_00520910;
        *reinterpret_cast<volatile float*>(home + 2) = (this->*sample)(index, nullptr);
    }
    auto* record = reinterpret_cast<ModelDamageState*>(damage);
    if (index < 11u) {
        static constexpr Word channels[] = {2, 3, 4, 5, 6, 1, 0, 9, 8, 7, 10};
        const Word bits = home[1];
        void (ModelDamageState::* volatile setter)(Word, Word) = &ModelDamageState::set_indexed_value_0054b6c0;
        (record->*setter)(channels[index], bits);
    } else {
        switch (index) {
        case 11: {
            void (TrackStepDamage::* volatile setter)(Word) = &TrackStepDamage::set_ratio_0054b5a0;
            (reinterpret_cast<TrackStepDamage*>(record)->*setter)(home[1]);
            break;
        }
        case 12:
        case 13:
        case 14:
        case 15:
        case 16: {
            using Setter = void (ModelDamageState::*)(Word);
            static constexpr Setter setters[] = {
                &ModelDamageState::set_value_0054b840, &ModelDamageState::set_value_0054b880,
                &ModelDamageState::set_value_0054b800, &ModelDamageState::set_value_0054b8c0,
                &ModelDamageState::set_value_0054b900
            };
            Setter volatile setter = setters[index - 12u];
            (record->*setter)(home[1]);
            break;
        }
        case 17:
        case 18: {
            const long double value = *floating_home;
            const long double limit = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
            const Word status = compare_ordered(value, limit) & 0x4100u;
            nr::physics::set_damage_boolean_0054ba50(record, nullptr, index - 17u, status | (status == 0 ? 1u : 0u));
            break;
        }
        case 19:
        case 20:
        case 21:
        case 22: {
            void (ModelDamageState::* volatile setter)(Word, Word) = &ModelDamageState::set_indexed_value_0054b9f0;
            (record->*setter)(index - 19u, home[1]);
            break;
        }
        case 23:
        case 24:
        case 25:
        case 26: {
            Word state = 3;
            const long double first = *floating_home;
            const long double margin = *reinterpret_cast<const volatile float*>(&server_phase_margin_006f3fe8);
            if ((compare_ordered(first, margin) & 0x4500u) == 0x100u) {
                state = 0;
            } else {
                const long double second = *floating_home;
                const long double half = *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
                const auto status = compare_ordered(second, half) & 0x4100u;
                if (status == 0x100u || status == 0x4000u) {
                    state = 1;
                } else {
                    const long double third = *floating_home;
                    const long double one = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
                    if ((compare_ordered(third, one) & 0x4500u) == 0x100u) state = 2;
                }
            }
            nr::physics::set_damage_suspension_state_0054b9b0(record, nullptr, index - 23u, state);
            break;
        }
        default: break;
        }
    }
    owner = *reinterpret_cast<const volatile Word*>(self);
    if (*reinterpret_cast<const volatile std::uint8_t*>(owner + 0x59bu) != 0) return;
    float (VehicleAuxiliarySwitches::* volatile sample)(Word, const void*) = &VehicleAuxiliarySwitches::sample_00520910;
    const long double current = (this->*sample)(index, reinterpret_cast<const void*>(damage));
    const long double previous = *reinterpret_cast<const volatile float*>(home + 2);
    if ((compare_ordered(current, previous) & 0x4500u) == 0x4000u) return;
    owner = *reinterpret_cast<const volatile Word*>(self);
    const Word table = *reinterpret_cast<const volatile Word*>(owner);
    const Word finish = *reinterpret_cast<const volatile Word*>(table + 12u);
    using Finish = void (__thiscall*)(void*);
    reinterpret_cast<Finish>(finish)(reinterpret_cast<void*>(owner));
}

// Main 005236B0, 166 bytes. Only ordered clamping paths rewrite the public FLOAT home.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::set_float_005236b0(float) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0xfdu) == 0) return;
    const Word home = reinterpret_cast<Word>(__builtin_frame_address(0)) + 8u;
    auto* value = reinterpret_cast<volatile float*>(home);
    auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
    const long double lower = parameters->minimum_00557d80(0x2e);
    const long double before_lower = *value;
    if ((compare_ordered(before_lower, lower) & 0x4500u) == 0x100u) *value = static_cast<float>(lower);
    const long double upper = parameters->maximum_00557dc0(0x2e);
    const long double before_upper = *value;
    if ((compare_ordered(before_upper, upper) & 0x4500u) == 0) *value = static_cast<float>(upper);
    const Word model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    const Word kind = *reinterpret_cast<const volatile Word*>(model + 0x58eu);
    if (kind == 1 || kind == 5) {
        float (VehicleAuxiliaryParameters::* volatile reader)(std::uint32_t) = &VehicleAuxiliaryParameters::read_float_00557e40;
        const long double original = (parameters->*reader)(0x2d);
        const long double current = *value;
        if ((compare_ordered(current, original) & 0x4500u) == 0x100u) {
            *value = static_cast<float>(original);
            const Word bits = *reinterpret_cast<const volatile Word*>(home);
            *reinterpret_cast<volatile Word*>(self + 0xeeu) = bits;
            return;
        }
    }
    const Word bits = *reinterpret_cast<const volatile Word*>(home);
    *reinterpret_cast<volatile Word*>(self + 0xeeu) = bits;
}

// Main 005238D0, 185 bytes. Forward copies preserve overlap with the receiver.
__declspec(noinline) std::uint32_t __thiscall VehicleAuxiliaryControl::write_controls_005238d0(void*, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const Byte*>(__builtin_frame_address(0)) + 8u);
    const Word flags = home[1];
    if ((flags & 0x5e8u) == 0) return 1;
    const Word kind = *reinterpret_cast<const volatile Word*>(self + 0xd6u);
    const Word output = home[0];
    *reinterpret_cast<volatile Word*>(output + 1u) = kind;
    *reinterpret_cast<volatile Word*>(output + 5u) = 0;
    if (*reinterpret_cast<const volatile Byte*>(self + 0xd2u)) *reinterpret_cast<volatile Word*>(output + 5u) = 1;
    if (*reinterpret_cast<const volatile Byte*>(self + 0xd3u)) {
        const Word current = *reinterpret_cast<const volatile Word*>(output + 5u);
        *reinterpret_cast<volatile Word*>(output + 5u) = current | 2u;
    }
    for (Word i = 0; i < 4; ++i) {
        const Word value = *reinterpret_cast<const volatile Word*>(self + 0xdau + i * 4u);
        *reinterpret_cast<volatile Word*>(output + 9u + i * 4u) = value;
    }
    for (Word i = 0; i < 3; ++i) {
        const Word value = *reinterpret_cast<const volatile Word*>(self + 0xeau + i * 4u);
        *reinterpret_cast<volatile Word*>(output + 0x19u + i * 4u) = value;
    }
    const Byte active = *reinterpret_cast<const volatile Byte*>(self + 0x11eu);
    *reinterpret_cast<volatile Byte*>(output + 0x25u) = active;
    const long double value = *reinterpret_cast<const volatile float*>(self + 0x11fu);
    const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
    const auto status = compare_ordered(value, zero);
    *reinterpret_cast<volatile Byte*>(output + 0x26u) = (status & 0x4500u) != 0x4000u;
    return 1;
}

// Main 00523990, 301 bytes. The last native test also accepts unordered comparisons.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliaryControl::requires_attention_00523990() {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word first_model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    const Word table = *reinterpret_cast<const volatile Word*>(first_model);
    const Word entry = *reinterpret_cast<const volatile Word*>(table + 4u);
    using Current = void* (__thiscall*)(void*);
    const Word descriptor = reinterpret_cast<Word>(reinterpret_cast<Current>(entry)(reinterpret_cast<void*>(first_model)));
    if (!descriptor) return 0;
    const Word flags = *reinterpret_cast<const volatile std::uint16_t*>(descriptor + 2u) & 0xfffu;
    Word active = 0;
    for (Word i = 0; i < 4; ++i) if ((flags >> (2u * i)) & 3u) ++active;
    if (active > 1) return 1;
    const Word model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    const Word state = *reinterpret_cast<const volatile Word*>(model + 0x5aeu);
    if (state) {
        const long double value = *reinterpret_cast<const volatile float*>(state + 0x78u);
        const long double zero = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
        if ((compare_ordered(value, zero) & 0x4500u) == 0x100u) return 1;
    }
    network::lock_protected_005f5890(reinterpret_cast<void*>(model + 0x524u));
    const Word key = *reinterpret_cast<const volatile Word*>(model + 0x520u);
    const Word values = *reinterpret_cast<const volatile Word*>(model + 0x518u);
    Word decoded[2];
    for (Word i = 0; i < 2; ++i) {
        const Word value = *reinterpret_cast<const volatile Word*>(values + 4u * i);
        const Word mask = *reinterpret_cast<const volatile Word*>(key + 4u * i);
        decoded[i] = value ^ mask;
    }
    network::unlock_protected_005f58a0(reinterpret_cast<void*>(model + 0x524u));
    double decoded_value;
    std::memcpy(&decoded_value, decoded, sizeof(decoded_value));
    const long double value = decoded_value;
    const long double margin = *reinterpret_cast<const volatile float*>(&server_phase_margin_006f3fe8);
    if ((compare_ordered(value, margin) & 0x4500u) == 0x100u) return 1;
    update_contact_flags_005215c0();
    const long double current = *reinterpret_cast<const volatile float*>(self + 0x104u);
    const long double one = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
    if ((compare_ordered(current, one) & 0x100u) == 0) return 0;
    if ((*reinterpret_cast<const volatile Word*>(descriptor + 0xcu) & 0x3fu) == 0x3fu) return 1;
    return (*reinterpret_cast<const volatile Byte*>(descriptor + 0xeu) & 0x80u) != 0;
}

// Main 00520910, 347 bytes. The index stays live until after the descriptor callback.
__declspec(noinline) float __thiscall VehicleAuxiliarySwitches::sample_00520910(std::uint32_t, const void*) {
    using Word = std::uint32_t;
    const float fallback = *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
    const Word owner = *reinterpret_cast<const volatile Word*>(this);
    if (!owner) return fallback;
    const auto* home = reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    Word descriptor = home[1];
    if (!descriptor) {
        const Word table = *reinterpret_cast<const volatile Word*>(owner);
        const Word entry = *reinterpret_cast<const volatile Word*>(table + 4u);
        using Current = void* (__thiscall*)(void*);
        descriptor = reinterpret_cast<Word>(reinterpret_cast<Current>(entry)(reinterpret_cast<void*>(owner)));
        if (!descriptor) return fallback;
    }
    const Word index = home[0];
    static constexpr Word offsets[] = {
        0x18, 0x1c, 0x20, 0x24, 0x28, 0x14, 0x10, 0x34, 0x30,
        0x2c, 0x38, 0x58, 0x60, 0x5c, 0x54, 0x4c, 0x50
    };
    if (index < 17u) return *reinterpret_cast<const volatile float*>(descriptor + offsets[index]);
    if (index < 19u) {
        const Word flags = *reinterpret_cast<const volatile Word*>(descriptor + 0xcu);
        if ((flags >> (index + 12u)) & 1u) return *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
        return *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
    }
    if (index < 23u) return *reinterpret_cast<const volatile float*>(descriptor + 4u * index - 0x10u);
    if (index < 27u) {
        const Word flags = *reinterpret_cast<const volatile std::uint16_t*>(descriptor);
        const Word pair = (flags >> (6u + 2u * (index - 23u))) & 3u;
        if (pair == 0) return *static_cast<const volatile float*>(&nr::physics::track_zero_006ea454);
        if (pair == 1) return *reinterpret_cast<const volatile float*>(controller_smoothing_new_006ea674);
        if (pair == 2) return *reinterpret_cast<const volatile float*>(controller_smoothing_old_006ea670);
        return *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
    }
    return fallback;
}

// Main 00520DF0, 82 bytes. Both tests run for index15, including when the first is true.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliarySwitches::active_slot_00520df0(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word index = *reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    std::uint8_t active = 0;
    if (index == 11u || index == 15u) {
        const long double first = *reinterpret_cast<const volatile float*>(self + 0x4bu);
        const long double second = *reinterpret_cast<const volatile float*>(self + 0x3bu);
        volatile long double sum = first + second;
        const long double threshold = *reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470);
        if ((compare_ordered(sum, threshold) & 0x4500u) == 0) active = 1;
    }
    if (index == 14u || index == 15u || index == 16u) {
        const long double value = *reinterpret_cast<const volatile float*>(self + 0xfu + 4u * index);
        const long double threshold = *reinterpret_cast<const volatile float*>(controller_step_constant_006ee4c4);
        if ((compare_ordered(value, threshold) & 0x4500u) == 0) return 1;
    }
    return active;
}

// Main 00520E80, 185 bytes. Index15 still runs the second section after a first-section hit.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliarySwitches::active_history_slot_00520e80(std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const Word index = *reinterpret_cast<const volatile Word*>(static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    std::uint8_t active = 0;
    if (index == 11u || index == 15u) {
        const long double first = *reinterpret_cast<const volatile float*>(self + 0x123u);
        const long double second = *reinterpret_cast<const volatile float*>(self + 0x113u);
        volatile long double sum = first + second;
        const long double threshold = *reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470);
        std::uint16_t status = compare_ordered(sum, threshold);
        for (Word i = 0; (status & 0x4100u) != 0 && i < 2u; ++i) {
            const long double value = *reinterpret_cast<const volatile float*>(self + 0x3bu + 16u * i);
            const long double limit = *static_cast<const volatile float*>(auxiliary_activity_thresholds_0071f2b8 + 11u + 4u * i);
            status = compare_ordered(value, limit);
        }
        if ((status & 0x4100u) == 0) active = 1;
    }
    if (index == 14u || index == 15u || index == 16u) {
        const long double value = *reinterpret_cast<const volatile float*>(self + 0xe7u + 4u * index);
        const long double threshold = *reinterpret_cast<const volatile float*>(controller_step_constant_006ee4c4);
        std::uint16_t status = compare_ordered(value, threshold);
        for (Word i = 0; (status & 0x4100u) != 0 && i < 3u; ++i) {
            const long double sample = *reinterpret_cast<const volatile float*>(self + 0x47u + 4u * i);
            const long double limit = *static_cast<const volatile float*>(auxiliary_activity_thresholds_0071f2b8 + 14u + i);
            status = compare_ordered(sample, limit);
        }
        if ((status & 0x4100u) == 0) return 1;
    }
    return active;
}

// Main 00521150, 13 bytes. The backend takes a real stack pointer argument and returns extended ST0.
__declspec(noinline) long double __thiscall VehicleAuxiliarySwitches::activity_total_00521150() {
    // Keep the original stack argument when the backend is defined here.
    using Total = long double (__stdcall*)(const void*);
    Total volatile total = &auxiliary_value_total_00521160;
    return total(reinterpret_cast<const void*>(reinterpret_cast<std::uint32_t>(this) + 0xe7u));
}

// Main 00520F80, 48 bytes. The reference read follows the backend and division precedes the threshold read.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliarySwitches::relative_activity_00520f80() {
    const auto self = reinterpret_cast<std::uint32_t>(this);
    const auto model = *reinterpret_cast<const volatile std::uint32_t*>(self);
    if (model == 0 || *reinterpret_cast<const volatile std::uint8_t*>(model + 0x59bu) == 0) return 0;
    const long double total = activity_total_00521150();
    const long double reference = *reinterpret_cast<const volatile float*>(track_reference_00b8fa5c);
    volatile long double ratio = total / reference;
    const long double threshold = *reinterpret_cast<const volatile float*>(&nr2003::menus::audio_fade_step_006ea4cc);
    return (compare_ordered(ratio, threshold) & 0x4100u) == 0;
}

// Original four-byte owners used by the total calculation and existing callers.
alignas(4) std::uint8_t model_weight_selection_00bdbd00[4]{};
alignas(4) extern const std::uint8_t damage_selection_threshold_006ea470[4] = {0xcd, 0xcc, 0xcc, 0x3e};
alignas(4) extern const std::uint8_t controller_step_constant_006ef640[4] = {0x9a, 0x99, 0x99, 0x3e};
alignas(4) extern const std::uint8_t controller_step_constant_006efb28[4] = {0xcd, 0xcc, 0x4c, 0x3f};
alignas(4) extern const std::uint8_t controller_step_constant_006f47ac[4] = {0x8f, 0xc2, 0xf5, 0x3c};
extern const float auxiliary_total_factor_006ea4e0 = 0.07f;
extern const float auxiliary_total_limit_006f4a28 = 1.001f;

// Main 00521160..00521529, 970 bytes. Keep the three chains and their original read order.
__declspec(noinline) long double __stdcall auxiliary_value_total_00521160(const void*) {
    using Word = std::uint32_t;
    const Word mode = *reinterpret_cast<const volatile Word*>(model_weight_selection_00bdbd00);
    volatile long double lower_weight = *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
    volatile long double upper_weight = *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
    float first_weight = 0.3f;
    switch (mode) {
    case 0:
        lower_weight = *reinterpret_cast<const volatile float*>(nr::physics::track_link_constant_006f4658);
        upper_weight = *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
        first_weight = 0.05f;
        break;
    case 1:
        lower_weight = *reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470);
        upper_weight = *reinterpret_cast<const volatile float*>(nr::physics::track_link_constant_006f4658);
        first_weight = 0.15f;
        break;
    case 2:
        lower_weight = *reinterpret_cast<const volatile float*>(nr::physics::track_link_constant_006f4658);
        upper_weight = *reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470);
        first_weight = 0.35f;
        break;
    case 3:
        lower_weight = *reinterpret_cast<const volatile float*>(nr::physics::track_link_constant_006ec6d8);
        upper_weight = *reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470);
        first_weight = 0.45f;
        break;
    case 4:
        lower_weight = *reinterpret_cast<const volatile float*>(&nr::physics::surface_three_quarters_006ed6c8);
        upper_weight = *reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470);
        first_weight = 0.65f;
        break;
    default:
        break;
    }
    const Word fields = *reinterpret_cast<const volatile Word*>(
        static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8u);
    volatile long double baseline = upper_weight + lower_weight;
    baseline = baseline + static_cast<long double>(first_weight);
    auto clamp = [&](Word index) -> long double {
        long double value = *reinterpret_cast<const volatile float*>(fields + 4u * index);
        const long double limit = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
        if ((compare_ordered(value, limit) & 0x4100u) == 0) {
            value = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
        }
        return value;
    };
    auto divisor = [&](long double value, const volatile float* coefficient) -> long double {
        volatile long double product = value * *coefficient;
        return *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8) - product;
    };
    const auto* low_step = reinterpret_cast<const volatile float*>(&menus::audio_fade_step_006ea4cc);
    const auto* medium = static_cast<const volatile float*>(&auxiliary_total_factor_006ea4e0);
    volatile long double first = static_cast<long double>(first_weight) / divisor(clamp(0), low_step);
    for (Word index = 1; index < 4; ++index) {
        first = first / divisor(clamp(index), index == 1 ? low_step : medium);
    }
    long double fourth = *reinterpret_cast<const volatile float*>(fields + 16u);
    const long double fourth_limit = *static_cast<const volatile float*>(&auxiliary_total_limit_006f4a28);
    if ((compare_ordered(fourth, fourth_limit) & 0x4100u) == 0) {
        fourth = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
    } else {
        const long double half = *static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
        if ((compare_ordered(fourth, half) & 0x100u) == 0) {
            fourth = fourth * *static_cast<const volatile float*>(&network::discovery_minimum_interval_006e9804);
            volatile long double adjustment = *low_step;
            adjustment = adjustment * fourth;
            adjustment = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8) - adjustment;
            adjustment = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8) / adjustment;
            lower_weight = lower_weight * adjustment;
            upper_weight = upper_weight * adjustment;
        }
    }
    first = first / divisor(fourth, low_step);
    for (Word index = 5; index < 10; ++index) {
        const auto* coefficient = index == 5 ? low_step : index == 6
            ? reinterpret_cast<const volatile float*>(controller_step_constant_006f47ac) : medium;
        first = first / divisor(clamp(index), coefficient);
    }
    const long double last_first = clamp(10);
    volatile long double upper = upper_weight;
    for (Word index = 17; index < 27; ++index) {
        const long double value = *reinterpret_cast<const volatile float*>(fields + 4u * index);
        const auto* coefficient = index < 23
            ? reinterpret_cast<const volatile float*>(controller_step_constant_006ef640)
            : static_cast<const volatile float*>(&nr::physics::track_half_006ea44c);
        upper = upper / divisor(value, coefficient);
    }
    volatile long double lower = lower_weight;
    for (Word index = 11; index < 17; ++index) {
        const long double value = *reinterpret_cast<const volatile float*>(fields + 4u * index);
        const auto* coefficient = index == 11
            ? reinterpret_cast<const volatile float*>(&nr::physics::surface_three_quarters_006ed6c8)
            : index < 14 ? reinterpret_cast<const volatile float*>(damage_selection_threshold_006ea470)
            : reinterpret_cast<const volatile float*>(controller_step_constant_006efb28);
        lower = lower / divisor(value, coefficient);
    }
    volatile long double combined = upper + lower;
    volatile long double adjusted_first = first / divisor(last_first, medium);
    combined = combined + adjusted_first;
    combined = combined - baseline;
    return combined * *reinterpret_cast<const volatile float*>(track_reference_00b8fa5c);
}

}
