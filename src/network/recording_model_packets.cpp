#include "recording_handler_startup.h"
#include "recording_playback_reset.h"
#include "recording_lifecycle.h"
#include "recording_metadata.h"
#include "socket_service.h"
#include "core/background_configuration_file.h"
#include "core/game_server_receive.h"
#include "core/game_server_track_initialize.h"
#include "core/short_model_decode.h"
#include "core/vehicle_state_startup.h"
#include "core/x87_trig.h"
#include "graphics/main_model_render_update.h"
#include "physics/track_frame.h"
#include "physics/track_initialization.h"
#include "menus/sound_resource_startup.h"
#include "menus/sound_curves.h"
#include <atomic>

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error Recording packets require their Clang i386 compiler rule.
#endif
static_assert(sizeof(void*) == 4);

namespace nr2003::network {
// Main 00557750..005577C1. The first three words form an optional position.
__declspec(noinline) void __cdecl recording_callback_00557750(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    const auto* homes = reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    if (static_cast<std::int32_t>(homes[1]) <= 0)
        return;
    const auto* packet = reinterpret_cast<const std::uint32_t*>(homes[2]);
    if (packet == nullptr)
        return;
    const void* position = recording_word(packet) != 0 || recording_word(packet + 1) != 0
        || recording_word(packet + 2) != 0 ? packet : nullptr;
    const auto gain = recording_word(packet + 3);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    const auto index = recording_word(packet + 4);
    const auto table = reinterpret_cast<std::uintptr_t>(menus::sound_resources_00d8c358);
    const auto resource = recording_word(reinterpret_cast<const void*>(table + index * 4u));
    play_recorded_sound_00557480(resource, position, 2, 0, gain, 6, 0, 0, 0, 1);
}

// Main 005ABFA0..005AC01A. Reload the payload index after the model calls.
void __cdecl recording_callback_005abfa0(
    std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    const auto* homes = reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto bytes_remaining = homes[1];
    std::atomic_signal_fence(std::memory_order_seq_cst);
    auto* packet = reinterpret_cast<std::uint8_t*>(homes[2]);
    while (bytes_remaining != 0) {
        const auto index = recording_byte(reinterpret_cast<std::uintptr_t>(packet + 7u)) & 0x7fu;
        auto* const model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
        if (recording_byte(reinterpret_cast<std::uintptr_t>(model + 0x59au)) != 0) {
            const auto auxiliary_index = recording_byte(reinterpret_cast<std::uintptr_t>(packet + 7u));
            const auto rate = recording_word(recording_rate_00e4d4c4);
            auto* const auxiliary = reinterpret_cast<core::ShortModelAuxiliary*>(
                recording_auxiliary_00e4d4c8 + (auxiliary_index & 0x7fu) * 0x32cu);
            auxiliary->decode_packet_005a0030(packet, rate);
            core::decode_short_model_state_005a2fd0(model, packet);
            reinterpret_cast<core::ServerModelReceiver*>(model)->receive_short_005a1810(packet);
            const auto seen_index = recording_byte(reinterpret_cast<std::uintptr_t>(packet + 7u)) & 0x7fu;
            const auto seen = reinterpret_cast<std::uintptr_t>(recording_descriptor_00e7336c) + 0x18u;
            recording_byte(seen + seen_index) = 1;
        }
        packet += 16u;
        bytes_remaining -= 16u;
    }
}
}

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
std::uint8_t __cdecl compare_damage_packets_0054b280(const void*, const void*);
}

namespace nr2003::network {

extern std::uint32_t recording_previous_phase_00e73348[4];
extern std::uint32_t recording_previous_direction_00e73454[4];
extern std::uint32_t recording_previous_wrap_00e73278[4];
extern const float recording_position_scale_006f6918 = 0x1.0624dep-11f;
extern const float recording_phase_scale_006f7150 = 0x1.921fb6p-8f;
extern const float recording_signed_channel_scale_006f714c = 0x1.008040p-9f;

namespace {
#pragma pack(push, 1)
struct ModelPacketFloat { float value; };
#pragma pack(pop)
static_assert(sizeof(ModelPacketFloat) == 4 && alignof(ModelPacketFloat) == 1);

__forceinline const volatile float& model_packet_float(const void* address) {
    return reinterpret_cast<const volatile ModelPacketFloat*>(address)->value;
}

__forceinline volatile float& model_packet_float(void* address) {
    return reinterpret_cast<volatile ModelPacketFloat*>(address)->value;
}

__forceinline void store_scaled_model_packet(volatile float& field, long double value,
                                            const void* scale) {
    field = static_cast<float>(value * model_packet_float(scale));
}

constexpr std::int32_t signed_packet_field(std::uint32_t word, unsigned shift, unsigned width) {
    return static_cast<std::int32_t>(word << (32u - shift - width)) >> (32u - width);
}

__forceinline bool model_event_time_is_negative(const void* time_home) {
    // FCOMP/TEST AH,5 takes the negative path only for ordered less-than.
    const long double time = model_packet_float(time_home);
    const long double zero = model_packet_float(&nr::physics::track_zero_006ea454);
    return time < zero;
}

struct ModelPhaseHistory {
    std::uint32_t phase;
    std::uint32_t direction;
    std::uint32_t wrap;
};

template <bool MarkValid>
__forceinline ModelPhaseHistory save_model_phase_history(const std::uint8_t* packet,
                                                        volatile std::uint8_t& valid) {
    const auto phase = (recording_word(packet + 0x10) >> 2) & 0x3ffu;
    recording_word(recording_previous_phase_00e73348) = phase;
    recording_word(recording_previous_phase_00e73348 + 1) = recording_word(packet + 0x10) >> 22;
    recording_word(recording_previous_phase_00e73348 + 2) = (recording_word(packet + 0x14) >> 12) & 0x3ffu;
    recording_word(recording_previous_phase_00e73348 + 3) = (recording_word(packet + 0x18) >> 2) & 0x3ffu;
    const auto direction = (recording_word(packet) >> 30) & 1u;
    recording_word(recording_previous_direction_00e73454) = direction;
    recording_word(recording_previous_direction_00e73454 + 1) = recording_word(packet + 0x10) & 1u;
    recording_word(recording_previous_direction_00e73454 + 2) = recording_word(packet + 0x14) & 1u;
    recording_word(recording_previous_direction_00e73454 + 3) = recording_word(packet + 0x18) & 1u;
    const auto wrap = recording_word(packet) >> 31;
    recording_word(recording_previous_wrap_00e73278) = wrap;
    recording_word(recording_previous_wrap_00e73278 + 1) = (recording_word(packet + 0x10) >> 1) & 1u;
    recording_word(recording_previous_wrap_00e73278 + 2) = (recording_word(packet + 0x14) >> 1) & 1u;
    const auto last_wrap = (recording_word(packet + 0x18) >> 1) & 1u;
    if constexpr (MarkValid)
        valid = 1;
    recording_word(recording_previous_wrap_00e73278 + 3) = last_wrap;
    return {phase, direction, wrap};
}

__forceinline void store_model_phase_rate(volatile float& field, std::uint32_t phase,
                                        ModelPhaseHistory previous, bool subtract_turn) {
    auto difference = static_cast<std::int32_t>(phase - previous.phase);
    if (subtract_turn ? difference > 0 : difference < 0)
        difference += subtract_turn ? -0x400 : 0x400;
    const long double angle = static_cast<long double>(difference)
                            * model_packet_float(&recording_phase_scale_006f7150);
    const long double turn = static_cast<long double>(static_cast<std::int32_t>(previous.wrap))
                           * model_packet_float(core::auxiliary_turn_006ee484);
    field = static_cast<float>(subtract_turn ? angle - turn : angle + turn);
    const auto rate = task_rate_005f7c50();
    field = static_cast<float>(static_cast<long double>(rate) * field);
}

template <unsigned Lane, unsigned Shift>
__forceinline void update_model_phase_rate(volatile float& field, const std::uint8_t* encoded,
                                         const void* time_home) {
    ModelPhaseHistory previous;
    if (model_event_time_is_negative(time_home)) {
        previous.wrap = recording_word(recording_previous_wrap_00e73278 + Lane);
        previous.direction = recording_word(recording_previous_direction_00e73454 + Lane);
    } else {
        const auto flags = recording_word(encoded);
        previous.wrap = (flags >> 1) & 1u;
        previous.direction = flags & 1u;
    }
    const bool subtract_turn = (previous.direction ^ model_event_time_is_negative(time_home)) != 0;
    const auto phase = (recording_word(encoded) >> Shift) & 0x3ffu;
    previous.phase = recording_word(recording_previous_phase_00e73348 + Lane);
    store_model_phase_rate(field, phase, previous, subtract_turn);
}
}

// Main 005AC080..005AC9B1. The payload and time are read from their incoming homes.
__declspec(noinline) void __cdecl recording_callback_005ac080(
    std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    const auto* homes = reinterpret_cast<const std::uint32_t*>(
        static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8);
    if (recording_word(homes + 1) != 0x24u)
        return;

    const auto index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    auto* const model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
    const auto* const packet = reinterpret_cast<const std::uint8_t*>(recording_word(homes + 2));
    const auto packet_word = [packet](unsigned offset) -> std::uint32_t { return recording_word(packet + offset); };
    const auto model_word = [model](unsigned offset) -> volatile std::uint32_t& { return recording_word(model + offset); };
    const auto model_float = [model](unsigned offset) -> volatile float& { return model_packet_float(model + offset); };

    float pose[3];
    const auto distance = packet_word(0) & 0x03ffffffu;
    const auto lateral_code = signed_packet_field(packet_word(4), 0, 20);
    store_scaled_model_packet(model_packet_float(pose), distance, &recording_position_scale_006f6918);
    const long double lateral = core::unpack_track_descriptor_005beaf0(recording_descriptor_00e7336c, lateral_code);
    const auto height_code = packet_word(4) >> 20;
    model_packet_float(pose + 1) = static_cast<float>(lateral);
    const long double height = core::unpack_track_descriptor_005beaf0(recording_descriptor_00e73240, height_code);
    const auto channel_1508 = packet_word(8) & 0x3ffu;
    model_packet_float(pose + 2) = static_cast<float>(height);
    model_float(0x1508) = static_cast<float>(
        core::unpack_track_descriptor_005beaf0(recording_descriptor_00e733e8, channel_1508));
    model_word(0x150c) = 0;
    const auto yaw_code = signed_packet_field(packet_word(8), 10, 12);
    store_scaled_model_packet(model_float(0x1530), yaw_code, core::short_model_literal_006f6f20);
    model_float(0x1534) = static_cast<float>(core::unpack_track_descriptor_005beaf0(
        recording_descriptor_00e7325c, signed_packet_field(packet_word(8), 22, 10)));
    const long double roll = core::unpack_track_descriptor_005beaf0(
        recording_descriptor_00e733cc, signed_packet_field(packet_word(0x0c), 0, 10));
    const auto state = model_word(0x5ae);
    model_float(0x1538) = static_cast<float>(roll);

    // The frame at native ESP+0x24 is the same 38-word span passed to all three providers.
    std::uint32_t frame[38];
    recording_word(frame + 0x54 / 4) = state ? recording_word(reinterpret_cast<const void*>(state + 0x54)) : 0;
    const auto z = recording_word(pose + 2);
    const auto y = recording_word(pose + 1);
    const auto x = recording_word(pose);
    core::set_track_pose_005f5a40(reinterpret_cast<std::uintptr_t>(frame), x, y, z);
    const auto roll_bits = model_word(0x1538);
    const auto pitch_bits = model_word(0x1534);
    const auto yaw_bits = model_word(0x1530);
    core::write_track_angles_005f5a90(frame, yaw_bits, pitch_bits, roll_bits);

    const auto mode = 0u - (packet_word(0x20) & 1u);
    const auto tick = recorded_tick_005aa6a0();
    const auto auxiliary_index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    const auto rate_bits = recording_word(recording_rate_00e4d4c4);
    auto* const auxiliary = reinterpret_cast<core::ShortModelAuxiliary*>(
        recording_auxiliary_00e4d4c8 + auxiliary_index * 0x32cu);
    auxiliary->accept_frame_005a01e0(auxiliary_index, frame, tick, rate_bits, mode);

    const auto byte_unit = &menus::bezier_curve_sample_step_006f3820;
    const auto phase_unit = &recording_phase_scale_006f7150;
    const auto channel_1510 = (packet_word(0x0c) >> 17) & 0xffu;
    model_word(0x1514) = 0;
    store_scaled_model_packet(model_float(0x1510), channel_1510, byte_unit);
    model_float(0x1554) = static_cast<float>(core::unpack_track_descriptor_005beaf0(
        recording_descriptor_00e73404, signed_packet_field(packet_word(0x0c), 25, 7)));
    const auto flag_bits = (packet_word(0) >> 23) & 8u;
    const auto flags = (model_word(0x14fc) & ~0x18u) | flag_bits;
    model_word(0x14fc) = flags;
    model_word(0x14fc) = (flags & ~7u) | ((packet_word(0) >> 27) & 7u);
    store_scaled_model_packet(model_float(0x1568), (packet_word(0x10) >> 2) & 0x3ffu, phase_unit);
    store_scaled_model_packet(model_float(0x156c), packet_word(0x10) >> 22, phase_unit);
    store_scaled_model_packet(model_float(0x1570), (packet_word(0x14) >> 12) & 0x3ffu, phase_unit);
    store_scaled_model_packet(model_float(0x1574), (packet_word(0x18) >> 2) & 0x3ffu, phase_unit);

    auto& valid = recording_byte(reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x69u);
    ModelPhaseHistory previous;
    if (valid == 0)
        previous = save_model_phase_history<false>(packet, valid);
    else {
        previous.phase = recording_word(recording_previous_phase_00e73348);
        previous.direction = recording_word(recording_previous_direction_00e73454);
        previous.wrap = recording_word(recording_previous_wrap_00e73278);
    }
    const auto* const time_home = homes + 3;
    if (!model_event_time_is_negative(time_home)) {
        const auto packed = packet_word(0);
        previous.wrap = packed >> 31;
        previous.direction = (packed >> 30) & 1u;
    }
    const bool subtract_turn = (previous.direction ^ model_event_time_is_negative(time_home)) != 0;
    const auto phase = (packet_word(0x10) >> 2) & 0x3ffu;
    store_model_phase_rate(model_float(0x1578), phase, previous, subtract_turn);
    update_model_phase_rate<1, 22>(model_float(0x157c), packet + 0x10, time_home);
    update_model_phase_rate<2, 12>(model_float(0x1580), packet + 0x14, time_home);
    update_model_phase_rate<3, 2>(model_float(0x1584), packet + 0x18, time_home);
    save_model_phase_history<true>(packet, valid);

    const auto signed_unit = &recording_signed_channel_scale_006f714c;
    store_scaled_model_packet(model_float(0x1558), signed_packet_field(packet_word(0x10), 12, 10), signed_unit);
    store_scaled_model_packet(model_float(0x155c), signed_packet_field(packet_word(0x14), 2, 10), signed_unit);
    store_scaled_model_packet(model_float(0x1560), signed_packet_field(packet_word(0x14), 22, 10), signed_unit);
    store_scaled_model_packet(model_float(0x1564), signed_packet_field(packet_word(0x18), 12, 10), signed_unit);
    const long double channel_151c = (packet_word(0x18) >> 22) & 0x7fu;
    model_word(0x152c) = 0x415ccccdu;
    store_scaled_model_packet(model_float(0x151c), channel_151c, &recording_track_scale_006f7148);

    const auto* const offset = static_cast<const std::uint8_t*>(model_render_offset_00562f50(model));
    const auto low_offset_bits = static_cast<std::int32_t>(packet_word(0x18) >> 29);
    const auto x_offset_code = signed_packet_field(packet_word(0x1c), 0, 4) * 8 + low_offset_bits;
    const long double x_offset = core::unpack_track_descriptor_005beaf0(recording_descriptor_00e73430, x_offset_code);
    model_float(0x153c) = static_cast<float>(x_offset + model_packet_float(offset));
    const long double y_offset = core::unpack_track_descriptor_005beaf0(
        recording_descriptor_00e73430, signed_packet_field(packet_word(0x1c), 4, 7));
    model_float(0x1540) = static_cast<float>(y_offset + model_packet_float(offset + 4));
    long double z_offset = core::unpack_track_descriptor_005beaf0(
        recording_descriptor_00e73430, signed_packet_field(packet_word(0x1c), 11, 7));
    z_offset += model_packet_float(offset + 8);
    model_word(0x1548) = model_word(0x1530);
    model_float(0x1544) = static_cast<float>(z_offset);
    const long double pitch_offset = core::unpack_track_descriptor_005beaf0(
        recording_descriptor_00e733b4, signed_packet_field(packet_word(0x1c), 18, 7));
    model_float(0x154c) = static_cast<float>(pitch_offset + model_float(0x1534));
    const long double roll_offset = core::unpack_track_descriptor_005beaf0(
        recording_descriptor_00e733b4, signed_packet_field(packet_word(0x1c), 25, 7));
    model_float(0x1550) = static_cast<float>(roll_offset + model_float(0x1538));

    store_scaled_model_packet(model_float(0x1500), (packet_word(0x20) >> 1) & 0xffu, byte_unit);
    store_scaled_model_packet(model_float(0x1504), (packet_word(0x20) >> 9) & 0xffu, byte_unit);
    store_scaled_model_packet(model_float(0x15b4), (packet_word(0x20) >> 17) & 0xffu, byte_unit);
    const auto seen_index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    const auto seen = reinterpret_cast<std::uintptr_t>(recording_descriptor_00e7336c) + 0x18u;
    recording_byte(seen + seen_index) = 1;
}

namespace {
constexpr auto* incident_damage_packets_00e73288 =
    core::main_zero_state_00761000 + (0x00e73288u - 0x00761000u);
constexpr float incident_displacement_minimum_006f7158 = __builtin_bit_cast(float, 0x3d7e4b18u);

// Main 005AD090 stores the subtraction to binary32 before clearing the sign bit.
__declspec(noinline) std::uint32_t __cdecl incident_displacement_005ad090(float first, float second) {
    float delta;
    core::binding_store_float(&delta, core::binding_subtract_float(core::binding_load_float(first), second));
    const auto magnitude = __builtin_bit_cast(float, __builtin_bit_cast(std::uint32_t, delta) & 0x7fffffffu);
    return core::binding_compare_float(core::binding_load_float(magnitude), incident_displacement_minimum_006f7158)
        == core::X87Order::greater;
}

// Main 005AD0D0 ignores the second argument and aliases nine coordinate outputs to the first home.
__declspec(noinline) std::uint32_t __cdecl incident_wrong_way_005ad0d0(float, float, float) {
    auto* const homes = reinterpret_cast<float*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    auto* const discarded = homes;
    float axis_x, axis_y;
    nr::physics::calculate_track_coordinates_005150fa(
        discarded, discarded, discarded, discarded, discarded, discarded, discarded,
        &axis_x, &axis_y, discarded, discarded, *static_cast<volatile float*>(homes), 0.0f, 0);
    unsigned short status;
    __asm__ volatile("flds %1; fcos; fmuls %2; flds %1; fsin; fmuls %3; "
                     "faddp; fcompl %4; fnstsw %%ax"
                     : "=a"(status)
                     : "m"(static_cast<volatile float&>(homes[2])), "m"(axis_x), "m"(axis_y),
                       "m"(nr::physics::track_constant_006ea4b0)
                     : "st", "st(1)");
    return (status & 0x0500u) == 0x0100u;
}

__forceinline void store_incident_distance(float* output, std::uint32_t code) {
    core::binding_store_float(output,
        core::binding_multiply_float(static_cast<long double>(code), recording_position_scale_006f6918));
}
}

// Main 005AD150: load both codes before checking activity, and round both even for inactive models.
__declspec(noinline) bool __cdecl match_selected_incident_005ad150(
    std::uintptr_t, std::uintptr_t, volatile std::uint32_t&) {
    auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8);
    const auto model = reinterpret_cast<std::uintptr_t>(
        recorded_model_at_005aa360(static_cast<std::uint32_t>(core::selected_server_model_0055ab00())));
    const auto packet = homes[0];
    const auto distance_code = recording_word(reinterpret_cast<const void*>(packet)) & 0x3ffffffu;
    const auto heading_code = recording_word(reinterpret_cast<const void*>(packet + 8u));
    const auto active = recording_byte(model + 0x59au);
    float distance, heading;
    store_incident_distance(&distance, distance_code);
    const auto signed_heading = static_cast<std::int32_t>(heading_code << 10) >> 20;
    const auto& scale = *reinterpret_cast<const volatile float*>(core::short_model_literal_006f6f20);
    core::binding_store_float(&heading, core::binding_multiply_float(static_cast<long double>(signed_heading), scale));
    if (!active || !incident_wrong_way_005ad0d0(distance, 0.0f, heading))
        return false;
    const auto previous = homes[1];
    float previous_distance;
    store_incident_distance(&previous_distance,
        recording_word(reinterpret_cast<const void*>(previous)) & 0x3ffffffu);
    if (!incident_displacement_005ad090(distance, previous_distance))
        return false;
    recording_word(reinterpret_cast<void*>(homes[2])) = model;
    return true;
}

// Main 005AD220: the previous packet cursor advances monotonically across qualifying current packets.
__declspec(noinline) bool __cdecl match_short_model_incident_005ad220(
    std::uintptr_t, std::uint32_t, std::uintptr_t, std::uint32_t, volatile std::uint32_t&) {
    auto* const homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    auto remaining = homes[1];
    auto current = homes[0];
    auto previous = homes[2];
    auto* const discarded = const_cast<std::uint32_t*>(homes);
    auto* const distance = discarded + 2;
    while (remaining != 0) {
        const auto index = recording_byte(current + 7u) & 0x7fu;
        const auto model = reinterpret_cast<std::uintptr_t>(recorded_model_at_005aa360(index));
        std::uint32_t lateral, heading;
        core::unpack_short_frame_005a2cc0(distance, &lateral, discarded, &heading, discarded,
            discarded, reinterpret_cast<const void*>(current));
        if (recording_byte(model + 0x59au) &&
            incident_wrong_way_005ad0d0(__builtin_bit_cast(float, homes[2]),
                __builtin_bit_cast(float, lateral), __builtin_bit_cast(float, heading))) {
            auto previous_size = homes[3];
            if (previous_size != 0) {
                while ((recording_byte(previous + 7u) & 0x7fu) != index) {
                    previous += 0x10u;
                    previous_size -= 0x10u;
                    if (previous_size == 0)
                        break;
                }
                homes[3] = previous_size;
                if (previous_size != 0) {
                    core::unpack_short_frame_005a2cc0(&lateral, discarded, discarded, discarded,
                        discarded, discarded, reinterpret_cast<const void*>(previous));
                    if (incident_displacement_005ad090(__builtin_bit_cast(float, homes[2]),
                            __builtin_bit_cast(float, lateral))) {
                        recording_word(reinterpret_cast<void*>(homes[4])) = model;
                        return true;
                    }
                }
            }
        }
        current += 0x10u;
        remaining = homes[1] - 0x10u;
        homes[1] = remaining;
    }
    return false;
}

// Main 005AD330: seed all 48 comparators from the corresponding live model's damage packet.
__declspec(noinline) void __cdecl prime_incident_damage_packets_005ad330() {
    for (std::uint32_t index = 0; index != 48; ++index) {
        const auto model = reinterpret_cast<std::uintptr_t>(recorded_model_at_005aa360(index));
        recording_word(incident_damage_packets_00e73288 + 4u * index) = model + 0x1493u;
    }
}

// Main 005AD350 clears the same table used by 005AD330 and 005AD370.
__declspec(noinline) void __cdecl clear_incident_damage_packets_005ad350() {
    auto* table = incident_damage_packets_00e73288;
    unsigned count = 48;
    __asm__ volatile("rep stosl" : "+D"(table), "+c"(count) : "a"(0u) : "memory");
}

__declspec(noinline) bool __cdecl match_damage_incident_005ad370(
    std::uintptr_t, std::uint8_t, volatile std::uint32_t&) {
    auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8);
    const auto packet = homes[0];
    const auto index = recording_word(reinterpret_cast<const void*>(packet + 4u)) & 0x7fu;
    const auto model = reinterpret_cast<std::uintptr_t>(recorded_model_at_005aa360(index));
    if (!recording_byte(model + 0x59au))
        return false;
    const auto reverse = recording_byte(reinterpret_cast<std::uintptr_t>(homes + 1));
    auto& previous = recording_word(incident_damage_packets_00e73288 + 4u * index);
    const auto saved = previous;
    const auto* first = reinterpret_cast<const void*>(reverse ? saved : packet);
    const auto* second = reinterpret_cast<const void*>(reverse ? packet : saved);
    if (core::compare_damage_packets_0054b280(first, second)) {
        recording_word(reinterpret_cast<void*>(homes[2])) = model;
        return true;
    }
    if (core::compare_damage_packets_0054b280(second, first))
        previous = homes[0];
    return false;
}
}
