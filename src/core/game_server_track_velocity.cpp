#include "game_server_track_initialize.h"
#include "../physics/track_frame.h"
#include "../physics/pit_lane_query.h"
#include "x87_trig.h"
#include "x87_integer.h"
#include "game_main.h"
#include "game_server_status_packets.h"
#include "game_server_session_step.h"
#include "task_scheduler.h"
#include "../graphics/main_model_render_selection.h"
#include "../network/context_protocol.h"
#include "../network/context_protected_values.h"
#include "../network/record_bank_insertion.h"
#include "../network/record_controller_finish.h"
#include "../network/session_protected_double.h"
#include "../physics/track_coordinates.h"

#if defined(NR2003_SERVER_FRAME_POSITION)
#include "short_model_decode.h"
#include "menus/audio_tick.h"
#endif

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error Track velocity requires the Clang i386 extended precision rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003 {
#if defined(NR2003_SERVER_FRAME_POSITION)
namespace server {
void __cdecl derive_controller_coefficients(void*, const void*);
void __cdecl build_controller_response(void*, const void*);
void __cdecl build_corrected_controller_response(void*, const void*);
bool __cdecl in_background_005f8380();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl race_phase_00544970();
std::uint8_t* __cdecl background_recorder_00538630();
extern std::uint8_t server_zero_state_00760000[0x84f000];
}
#else
namespace core {
void __cdecl derive_controller_coefficients(void*, const void*);
void __cdecl build_controller_response(void*, const void*);
void __cdecl build_corrected_controller_response(void*, const void*);
}
#endif

namespace {
using ControllerWord = std::uint32_t;
using Byte = std::uint8_t;

template<class T = ControllerWord>
volatile T& controller_field(const void* base, unsigned offset = 0) {
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
    return reinterpret_cast<volatile Cell*>(reinterpret_cast<std::uintptr_t>(base) + offset)->value;
}

#if defined(NR2003_SERVER_FRAME_POSITION)
namespace controller_lane = server;
constexpr auto controller_lock = server::lock_protected_005f53a0;
constexpr auto controller_unlock = server::unlock_protected_005f53b0;
constexpr auto controller_timestamp = server::rdtsc_005cf80c;
constexpr auto controller_refill = server::refill_key_004f63d0;
constexpr auto controller_relocate = server::relocate_protected_0051c0e0;
constexpr auto controller_in_background = server::in_background_005f8380;
constexpr auto controller_race_mode = server::race_mode_005094c0;
constexpr auto controller_insert_bank = network::insert_outer_record_bank_00540690;
constexpr auto controller_recorder = server::background_recorder_00538630;
const float controller_enabled_006e87d8 = 1.0f;
const float controller_disabled_006e9454 = 0.0f;
const float controller_scale = 700.0f; // 006F373C

constexpr Byte* controller_server_cell(ControllerWord address) {
    return server::server_zero_state_00760000 + (address - 0x00760000u);
}
auto* const controller_mask = controller_server_cell(0x00f71188);
auto* const controller_fault = controller_server_cell(0x00f7119c);
const auto& controller_enabled = controller_enabled_006e87d8;
const auto& controller_disabled = controller_disabled_006e9454;

std::int32_t controller_background_kind() {
    // 00566D90 reads the selected row even if 0055A210 returns null.
    auto* const selection = controller_server_cell(0x00c05848);
    const void* row = nullptr;
    if (controller_field(selection) != 0xffffffffu) {
        const auto index = controller_field(selection);
        row = reinterpret_cast<const void*>(
            reinterpret_cast<std::uintptr_t>(controller_server_cell(0x00c05a05)) + index * 8u);
    }
    std::int32_t kind;
    __asm__ volatile("movswl (%1), %0" : "=r"(kind) : "r"(row) : "memory");
    return kind;
}

std::int32_t controller_background_stage() {
    return controller_field<std::int32_t>(controller_server_cell(0x00c05850)); // 00566DF0 -> 0055A240
}

std::int32_t controller_foreground_stage() {
    // 00509670 with -1 refreshes the race phase and returns the phase word.
    server::race_phase_00544970();
    return controller_field<std::int32_t>(controller_server_cell(0x00beae61));
}

const void* selected_track_controller() {
    // 00519B10 reselects the model and adds 0xC even if the model is null.
    const auto model = server::model_render_record_00562a80(server::selected_model_index_0055a610());
    return reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(model) + 0xc);
}
#else
namespace controller_lane = core;
constexpr auto controller_lock = network::lock_protected_005f5890;
constexpr auto controller_unlock = network::unlock_protected_005f58a0;
constexpr auto controller_timestamp = core::rdtsc_005cfcfc;
constexpr auto controller_refill = network::refill_key_004f68c0;
constexpr auto controller_relocate = network::relocate_protected_0051c5d0;
constexpr auto controller_in_background = core::in_background_005f8870;
constexpr auto controller_race_mode = nr::physics::race_mode_005099b0;
constexpr auto controller_background_kind = network::selected_session_kind_00567280;
constexpr auto controller_background_stage = network::controller_stage_thunk_005672e0;
constexpr auto selected_track_controller = network::selected_double_controller_0051a000;
constexpr auto controller_insert_bank = network::insert_outer_record_bank_00540b80;
constexpr auto controller_recorder = core::server_background_interface_00538b20;
constexpr auto* controller_mask = &network::protected_mask_00f72118;
constexpr auto* controller_fault = &network::protected_fault_00f7212c;
const auto& controller_enabled = nr::physics::track_one_006e97d8;
const auto& controller_disabled = nr::physics::track_zero_006ea454;
const float controller_scale = 700.0f; // 006F473C

std::int32_t controller_foreground_stage() {
    return core::game_server_model_mode_00509b60(-1);
}
#endif

template<bool DirectCheck>
void write_controller_float(Byte* record, ControllerWord& decoded, const ControllerWord& input) {
    auto* const lock = record + 0xc;
    const auto xor_word = [&](void* output, const void* left, const void* right) {
        network::xor_bytes_00425e80(record, nullptr, output, left, right, 4);
    };
    const auto draw = [] { return static_cast<ControllerWord>(controller_timestamp()); };
    controller_lock(lock);
    const auto* check = controller_field<const void*>(record, 4);
    if constexpr (DirectCheck) {
        const auto mask = controller_field(controller_mask);
        decoded = controller_field(check) ^ mask;
    } else {
        xor_word(&decoded, check, controller_mask);
    }
    const auto* plain = controller_field<const void*>(record);
    if (decoded != controller_field(plain)) {
        ControllerWord fault;
        do {
            fault = draw();
            controller_field(controller_fault) = fault;
        } while (fault == 0);
    }

    if ((draw() & 0x3f) == 0)
        controller_refill(record, nullptr, controller_field<void*>(record, 8), 4);
    const auto* key = controller_field<const void*>(record, 8);
    auto* data = controller_field<void*>(record);
    xor_word(data, &input, key);
    data = controller_field<void*>(record);
    auto* encoded = controller_field<void*>(record, 4);
    xor_word(encoded, controller_mask, data);

    const auto relocate = [&](unsigned offset) {
        auto* previous = controller_field<void*>(record, offset);
        controller_field<void*>(record, offset) = controller_relocate(record, nullptr, previous);
    };
    if ((draw() & 0x3ff) == 0) relocate(8);
    if ((draw() & 0x1ff) == 0) relocate(0);
    if ((draw() & 0x7ff) == 0) relocate(4);
    controller_unlock(lock);
}

void initialize_track_controller(Byte* controller, ControllerWord environment) {
    using namespace controller_lane;
    const auto configuration = [&] { return controller_field<const void*>(controller, 0x56a); };
    const auto* config = configuration();
    const auto initial = controller_field(config, 0x2c);
    controller_field(controller, 0x478) = environment;
    controller_field(controller, 0x438) = initial;
    controller_field(controller, 0x10) = 0;
    controller_field(controller, 0x14) = 0x3ba3d70a;
    controller_field(controller, 0x18) = 0x80;
    controller_field(controller, 0x224) = 0;
    controller_field(controller, 0x228) = 0x3ba3d70a;
    controller_field(controller, 0x22c) = 0x80;
    derive_controller_coefficients(controller, config);

    ControllerWord decoded;
    ControllerWord input = 0x42ba0000;
    write_controller_float<true>(controller + 0x4a4, decoded, input);
    build_controller_response(controller, configuration());
    build_corrected_controller_response(controller, configuration());

    config = configuration();
    input = 0;
    const auto response = controller_field(config, 0x34);
    controller_field(controller, 0x4d0) = 0x402e2650;
    controller_field(controller, 0x4a0) = response;
    controller_field(controller, 0x49c) = controller_field(config, 0x38);
    write_controller_float<false>(controller + 0x4d4, decoded, input);

    config = configuration();
    controller_field(controller, 0x43c) = controller_field(config, 0x3c);
    controller_field(controller, 0x440) = controller_field(config, 0x40);
    controller_field(controller, 0x508) = 0;
    controller_field(controller, 0x558) = 0;
    auto& flags = controller_field(controller, 0x548);
    flags = flags & ~0x3fu;
    controller_field(controller, 0x504) = 0x415ccccd;

    const auto mode = controller_in_background() ? controller_background_kind() : controller_race_mode();
    const auto stage = controller_in_background() ? controller_background_stage() : controller_foreground_stage();
    if (mode == 7 && stage < 2) flags = (flags & ~2u) ^ 2u;
    else flags = flags | 0x22u;

    const auto use_scale = (flags & 0x20u) != 0;
    controller_field(controller, 0x54c) = 0xffffffffu;
    controller_field(controller, 0x550) = 0x3e800000;
    auto scale = core::binding_load_float(use_scale ? controller_enabled : controller_disabled);
    // Keep the scale on the x87 stack after writing its single-precision copy.
    __asm__ volatile("fsts %1; fmuls %2"
                     : "+t"(scale), "=m"(controller_field<float>(controller, 0x554))
                     : "m"(controller_scale) : "memory");
    controller_field(controller, 0x55c) = 0x488d9a00;
    controller_field(controller, 0x560) = 0;
    controller_field(controller, 0x494) = 0;
    controller_field(controller, 0x498) = 0;
    controller_field(controller, 0x48c) = 0;
    controller_field(controller, 0x490) = 0;
    __asm__ volatile("fstps %0"
                     : "=m"(controller_field<float>(controller, 0x484))
                     : "t"(scale) : "st", "memory");
    controller_field<Byte>(controller, 0x564) = 0;
    controller_field<Byte>(controller, 0x565) = 0;

    if (selected_track_controller() == controller) {
        auto* recorder = static_cast<Byte*>(controller_recorder());
        controller_insert_bank(recorder, nullptr, 3, controller, 0x470, 0);
    }
}

template<auto Convert, class Truncate>
__forceinline void write_frame_position(void* volatile& output, const void* volatile& input,
    Truncate truncate) {
    using Word = std::uint32_t;
    const auto* source = static_cast<const volatile Word*>(input);
    auto* destination = static_cast<unsigned char*>(output);
    auto* words = reinterpret_cast<volatile Word*>(destination);
    words[0] = source[0];
    words[1] = source[1];
    const auto z = source[2];
    const auto bank = words[0x54 / 4];
    words[2] = z;

    const auto input_z = source[2];
    const auto input_y = source[1];
    const auto input_x = source[0];
    auto* const along_home = reinterpret_cast<volatile Word*>(&input);
    auto* const across_home = reinterpret_cast<volatile Word*>(&output);
    const auto state = Convert(
        destination + 0x3c, destination + 0x40, destination + 0x18,
        destination + 0x1c, destination + 0x20, destination + 0x30,
        destination + 0x24, destination + 0x28, destination + 0x2c,
        destination + 0x34, destination + 0x38, along_home, across_home,
        input_x, input_y, input_z, bank);

    const auto along = __builtin_bit_cast(float, *along_home);
    words[0x54 / 4] = state;
    const auto along_integer = truncate(along);
    const auto across = __builtin_bit_cast(float, *across_home);
    words[0x4c / 4] = along_integer;
    words[0x50 / 4] = truncate(across);
}
}
}

#if defined(NR2003_SERVER_FRAME_POSITION)
namespace nr2003::server {
// Server 00519B30 uses ECX for the controller and consumes one stack word.
void __thiscall initialize_track_controller_00519b30(void* controller, std::uint32_t environment) {
    initialize_track_controller(static_cast<Byte*>(controller), environment);
}

std::uint32_t __cdecl convert_track_position_0051321a(
    void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*,
    volatile std::uint32_t*, volatile std::uint32_t*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t);

// Server 005F53E0 uses the Server coordinate solver and the same caller slots as Main.
__declspec(noinline) void __cdecl write_track_position_005f53e0(void* output, const void* input) {
    write_frame_position<convert_track_position_0051321a>(output, input, [](long double value) {
        return static_cast<std::uint32_t>(core::binding_truncate_integer(value));
    });
}

// The paired entries use the same stack words and return the same EAX values.
__declspec(noinline) std::uint32_t __cdecl write_track_angles_005f55a0(
    void* frame, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    [[clang::musttail]] return core::write_track_angles_005f5a90(frame, first, second, third);
}

__declspec(noinline) std::uint32_t __cdecl set_track_velocity_005f55d0(
    std::uint32_t frame, const void* linear, const void* angular) {
    [[clang::musttail]] return core::set_track_velocity_005f5ac0(frame, linear, angular);
}

__declspec(noinline) std::uint32_t __cdecl transform_replay_vector_005f6830(
    float* output, const float* matrix, const float* input) {
    [[clang::musttail]] return menus::transform_audio_voice_vector_005f6d20(output, matrix, input);
}
}
#else

namespace nr2003::core {
// Main 0051A020 uses ECX for the controller and consumes one stack word.
void __thiscall TrackInitialController::initialize_0051a020(std::uint32_t environment) {
    initialize_track_controller(reinterpret_cast<Byte*>(this), environment);
}

namespace track_velocity_abi {
void __cdecl calculate_track_frame_words(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)
    __asm__("?calculate_track_frame_005f5960@physics@nr@@YAXPAXMMM@Z");
}

// Main 005F5A40..005F5A5C. Pass the raw words to the native frame provider.
__declspec(noinline) void __cdecl set_track_pose_005f5a40(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    const auto* homes = reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto height = homes[3];
    const auto lateral = homes[2];
    const auto distance = homes[1];
    const auto frame = homes[0];
    [[clang::musttail]] return track_velocity_abi::calculate_track_frame_words(frame, distance, lateral, height);
}

// Main 0052C540..0052C63A. The geometry callback writes the angle into the model argument home.
__declspec(noinline) void __cdecl prepare_track_pose_0052c540(void*) {
    using Word = std::uint32_t;
    struct Scratch {
        Word distance, offset;
        union { float cosine; Word frame; };
        Word input, output;
        float vector[3];
    };
    static_assert(sizeof(Scratch) == 32);
    volatile Scratch scratch;
    auto* const model_home = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto* const model = reinterpret_cast<unsigned char*>(*model_home);
    auto* geometry = server_packet_field<std::uint8_t*>(model, 0x13a3);
    using Prepare = void (__thiscall*)(void*, void*, volatile Word*, volatile Word*, volatile Word*);
    const auto method = server_packet_field<Prepare>(server_packet_field<std::uint8_t*>(geometry, 0), 0x14);
    method(geometry, model, &scratch.distance, &scratch.offset, model_home);

    const auto offset = scratch.offset;
    const auto distance = scratch.distance;
    auto* const frame = reinterpret_cast<volatile float*>(model + 0x1bf2);
    track_velocity_abi::calculate_track_frame_words(reinterpret_cast<Word>(frame), distance, offset, 0);
    const long double heading_y = frame[14];
    const long double heading_x = frame[13];
    const long double heading = binding_atan(heading_y, heading_x);
    auto* offsets = server_packet_field<unsigned char*>(model, 0x21e8);
    const auto* selected = *static_cast<void* const volatile*>(&nr::physics::selected_model_00760b38);
    const long double angle = heading + __builtin_bit_cast(float, *model_home);
    scratch.cosine = static_cast<float>(binding_cos(angle));
    const long double sine = binding_sin(angle);
    auto* values = reinterpret_cast<const volatile float*>(offsets);
    long double x = values[5];
    long double y = values[6];
    if (model == selected) {
        x = values[7];
        y = values[8];
    }

    const long double x_cosine = x * scratch.cosine;
    const long double y_sine = y * sine;
    auto* const vector = const_cast<float*>(scratch.vector);
    scratch.vector[2] = 0.0f;
    scratch.input = reinterpret_cast<Word>(vector);
    const long double rotated_x = x_cosine - y_sine;
    scratch.output = reinterpret_cast<Word>(vector);
    scratch.vector[0] = static_cast<float>(rotated_x);
    const long double x_sine = x * sine;
    const long double y_cosine = y * scratch.cosine;
    scratch.frame = reinterpret_cast<Word>(frame);
    scratch.vector[1] = static_cast<float>(x_sine + y_cosine);

    auto* const output = reinterpret_cast<volatile float*>(scratch.output);
    const auto* const input = reinterpret_cast<const volatile float*>(scratch.input);
    const auto* const origin = reinterpret_cast<const volatile float*>(scratch.frame);
    const long double world_x = static_cast<long double>(input[0]) + origin[0];
    const long double world_y = static_cast<long double>(input[1]) + origin[1];
    const long double world_z = static_cast<long double>(input[2]) + origin[2];
    output[0] = static_cast<float>(world_x);
    output[1] = static_cast<float>(world_y);
    output[2] = static_cast<float>(world_z);
    write_track_position_005f58d0(model + 0x1c4a, vector);
}

// Main 005F58D0..005F5952. The converter writes both public argument homes.
__declspec(noinline) void __cdecl write_track_position_005f58d0(void* output, const void* input) {
    write_frame_position<convert_track_position_0051370a>(output, input, [](long double value) {
        return nr::physics::x87_abi::legacy_ftol_006c5018(value).low;
    });
}

// Main 00541600. Each history record leaves its nine-byte tail alone.
void* __thiscall TrackInitialHistory::reset_00541600() {
    auto* bytes = reinterpret_cast<std::uint8_t*>(this);
    auto store = [](std::uint8_t* address, std::uint32_t value) {
        *reinterpret_cast<volatile std::uint32_t*>(address) = value;
    };
    store(bytes, 0xDE7AD7E3u);
    store(bytes + 4, 0x71C33234u);
    for (std::uint32_t offset = 8; offset <= 0x18; offset += 4)
        store(bytes + offset, 0);
    auto* cursor = bytes + 0x24;
    for (std::uint32_t count = 6; count != 0; --count, cursor += 0x19) {
        store(cursor - 8, 0);
        store(cursor - 4, 0xBFF00000u);
        store(cursor, 0);
        store(cursor + 4, 0x3FF00000u);
    }
    return cursor;
}
}
#endif
