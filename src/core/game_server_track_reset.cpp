#include "game_server_track_reset.h"

#include "x87_trig.h"

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error The car reset requires its Clang i386 strict80 compiler rule.
#endif
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384 && sizeof(void*) == 4);

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
void* __cdecl write_track_reset_coordinates_0051dcd0(
    void*, std::uint32_t, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
void __fastcall smooth_track_reset_0052d6c0(void*);
std::uint32_t __cdecl track_reset_mode_005a1a90(void*);
void __cdecl build_track_reset_packet_005a2490(void*, void*);
std::uint32_t __cdecl build_track_reset_three_005a26d0(void*, volatile std::uint32_t*, void*, void*);
std::uint32_t __cdecl build_track_reset_two_005a2720(void*, volatile std::uint32_t*, void*);
std::uint32_t __fastcall receive_track_reset_short_005a1320(void*, void*, std::uint8_t*);
std::uint32_t __fastcall receive_track_reset_three_005a1390(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall receive_track_reset_two_005a13e0(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl server_simulation_tick_00546350();

struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(TrackRangeFrame*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl set_track_velocity_005f55d0(std::uint32_t, const void*, const void*);
}
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr2003::core::binding_add_float;
using nr2003::core::binding_atan;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_copy_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::X87Order;

#pragma pack(push, 1)
template<class T> struct __attribute__((may_alias)) PackedField { T value; };
#pragma pack(pop)

template<class T = Word>
__forceinline volatile T& field(void* object, unsigned offset = 0) {
    auto* bytes = static_cast<Byte*>(object);
    return reinterpret_cast<volatile PackedField<T>*>(bytes + offset)->value;
}

__forceinline long double load_scalar(void* base, unsigned offset) {
    return binding_load_float(field<float>(base, offset));
}

__forceinline long double multiply_float(long double value, const volatile float& factor) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}

__forceinline long double product(void* base, unsigned offset, void* rhs, unsigned rhs_offset) {
    return multiply_float(load_scalar(base, offset), field<float>(rhs, rhs_offset));
}

__forceinline long double yaw(void* base, unsigned y_offset, unsigned x_offset) {
    const auto y = load_scalar(base, y_offset);
    const auto x = load_scalar(base, x_offset);
    return binding_atan(y, x);
}

__forceinline long double project_x(Byte* frame, Byte* vector) {
    const auto x = product(vector, 0, frame, 0x58);
    const auto z = product(vector, 8, frame, 0x70);
    const auto xz = x + z;
    const auto y = product(vector, 4, frame, 0x64);
    return xz + y;
}

#if defined(NR2003_SERVER_TRACK_RESET)
namespace lane = nr2003::server;
constexpr auto write_coordinates = lane::write_track_reset_coordinates_0051dcd0;
constexpr auto reset_mode = lane::track_reset_mode_005a1a90;
constexpr auto build_packet = lane::build_track_reset_packet_005a2490;
constexpr auto build_three = lane::build_track_reset_three_005a26d0;
constexpr auto build_two = lane::build_track_reset_two_005a2720;
constexpr auto simulation_tick = lane::server_simulation_tick_00546350;
constexpr auto set_velocity = lane::set_track_velocity_005f55d0;
// Server 006F41EC, 006F41DC, 006EE678.
constexpr float angle_limit = 0x1.d208a8p-16f;
constexpr float projection_scale = 0x1.8f952ep+1f;
constexpr float projection_bias = 0x1.e74bc6p+0f;

__forceinline void set_pose(Word frame, Word along, Word lateral, Word height) {
    // Server 005F5550 forwards these words unchanged.
    lane::calculate_track_range_frame_005f5470(reinterpret_cast<lane::TrackRangeFrame*>(frame), along, lateral, height);
}

__forceinline void smooth(Byte* car) { lane::smooth_track_reset_0052d6c0(car); }
__forceinline Word receive_short(Byte* car, Byte* packet) { return lane::receive_track_reset_short_005a1320(car, nullptr, packet); }
__forceinline Word receive_three(Byte* car, Word tick, Word first, Word second, Word third) {
    return lane::receive_track_reset_three_005a1390(car, nullptr, tick, first, second, third);
}
__forceinline Word receive_two(Byte* car, Word tick, Word first, Word second) {
    return lane::receive_track_reset_two_005a13e0(car, nullptr, tick, first, second);
}
__forceinline void set_reset_state(Byte* car) { field(car, 0x5b6) = 11; } // Server 005A1240.
#else
namespace lane = nr2003::core;
constexpr auto write_coordinates = lane::write_track_reset_coordinates_0051e1c0;
constexpr auto reset_mode = lane::track_reset_mode_005a1f80;
constexpr auto build_packet = lane::build_track_reset_packet_005a2980;
constexpr auto build_three = lane::build_track_reset_three_005a2bc0;
constexpr auto build_two = lane::build_track_reset_two_005a2c10;
constexpr auto simulation_tick = lane::server_simulation_tick_00546840;
constexpr auto set_pose = lane::set_track_pose_005f5a40;
constexpr auto set_velocity = lane::set_track_velocity_005f5ac0;
const volatile float& angle_limit = *reinterpret_cast<const float*>(lane::track_reset_angle_limit_006f51ec);
const volatile float& projection_scale = *reinterpret_cast<const float*>(lane::track_reset_projection_scale_006f51dc);
const volatile float& projection_bias = *reinterpret_cast<const float*>(lane::track_finish_limit_006ef678);

__forceinline void smooth(Byte* car) { reinterpret_cast<lane::TrackInitialModel*>(car)->smooth_0052dbb0(); }
__forceinline Word receive_short(Byte* car, Byte* packet) {
    return reinterpret_cast<lane::ServerModelReceiver*>(car)->receive_short_005a1810(packet);
}
__forceinline Word receive_three(Byte* car, Word tick, Word first, Word second, Word third) {
    return reinterpret_cast<lane::TrackResetReceiver*>(car)->receive_three_005a1880(tick, first, second, third);
}
__forceinline Word receive_two(Byte* car, Word tick, Word first, Word second) {
    return reinterpret_cast<lane::TrackResetReceiver*>(car)->receive_two_005a18d0(tick, first, second);
}
__forceinline void set_reset_state(Byte* car) { reinterpret_cast<lane::ModelPreparation*>(car)->set_state_005a1730(); }
#endif

__forceinline Word reset_model(Byte* car, volatile Word& incoming) {
    auto& flag = reinterpret_cast<volatile Byte&>(incoming);
    const auto initial_flag = flag;
    auto* frame = field<Byte*>(car, 0x1a76);
    if (initial_flag == 0) {
        if (auto* backup = field<Byte*>(car, 0x5ae)) {
            for (unsigned offset = 0; offset < 0x98; offset += sizeof(Word))
                field(frame, offset) = field(backup, offset);
            frame = backup;
        }
    }

    const auto frame_yaw = yaw(frame, 0x38, 0x34);
    const auto refresh = field(car, 0x139f) & 0x10000000u;
    binding_store_float(car + 0x1a92, frame_yaw);
    if (refresh || initial_flag) {
        auto* child = field<Byte*>(car, 0x13a7);
        using Refresh = void (__thiscall*)(void*, void*);
        const auto callback = field<Refresh>(field<Byte*>(child), 0x10);
        callback(child, car);
    }

    auto* const direction = car + 0x1ab2;
    write_coordinates(frame, field(car, 0x18d2), car + 0x186a, car + 0x1886, car + 0x18b6, car + 0x18aa,
                      car + 0x1872, car + 0x188a, car + 0x18ba, car + 0x18ae, car + 0x1aa6, direction);
    if (flag != 0) {
        const auto along = field(car, 0x186a);
        const auto lateral = field(car, 0x1886);
        const auto speed = field(car, 0x18aa);
        field(car, 0x1b54) = along;
        field(car, 0x1b50) = lateral;
        field(car, 0x1b58) = speed;
    }

    const auto travel_z = product(frame, 0x14, frame, 0x74);
    const auto travel_y = product(frame, 0x10, frame, 0x68);
    // The flag home is now a raw float word, then the builders' second output.
    incoming = field(car, 0x1862);
    const auto travel_zy = travel_z + travel_y;
    const auto travel_x = product(frame, 0x5c, frame, 0x0c);
    const auto travel_projection_y = -(travel_zy + travel_x);
    const auto travel_projection_x = project_x(frame, frame + 0x0c);
    binding_store_float(car + 0x197e, binding_atan(travel_projection_y, travel_projection_x));

    binding_store_float(car + 0x1a9e, project_x(frame, direction));
    const auto direction_z = product(direction, 8, frame, 0x74);
    const auto direction_y = product(direction, 4, frame, 0x68);
    const auto direction_zy = direction_z + direction_y;
    const auto direction_x = product(frame, 0x5c, direction, 0);
    const auto direction_projection_y = direction_zy + direction_x;
    // Only the first projection is reloaded from binary32 for FPATAN.
    binding_copy_float(car + 0x1aa2, direction_projection_y);
    const auto direction_projection_x = load_scalar(car, 0x1a9e);
    binding_store_float(car + 0x18a6, binding_atan(direction_projection_x, direction_projection_y));

    Word magnitude = incoming & 0x7fffffffu;
    const auto order = binding_compare_float(load_scalar(&magnitude, 0), angle_limit);
    if (order == X87Order::less) {
        field(car, 0x197a) = field(car, 0x18a6);
    } else {
        binding_store_float(car + 0x197a, yaw(car, 0x188a, 0x1872));
    }

    incoming = field(car, 0x1a9e);
    magnitude = incoming & 0x7fffffffu;
    const auto absolute_projection = load_scalar(&magnitude, 0);
    const auto active = field(car, 4);
    const auto scaled = multiply_float(absolute_projection, projection_scale);
    binding_store_float(car + 0x18f2, binding_add_float(scaled, projection_bias));

    Word result = 0;
    if (active) {
        smooth(car);
        const auto mode = reset_mode(car);
        switch (mode) {
        case 2: {
            Word packet[4];
            // The short builder masks into the native stack bytes before replacing their fields.
            __asm__ volatile("" : "=m"(packet));
            build_packet(packet, car);
            return receive_short(car, reinterpret_cast<Byte*>(packet));
        }
        case 1: {
            Word endpoints[2];
            build_three(&endpoints[0], &incoming, &endpoints[1], car);
            const auto tick = simulation_tick();
            const auto third_word = static_cast<volatile Word*>(endpoints)[1];
            const auto second_word = incoming;
            const auto first_word = static_cast<volatile Word*>(endpoints)[0];
            return receive_three(car, tick, first_word, second_word, third_word);
        }
        case 0: {
            Word first;
            build_two(&first, &incoming, car);
            const auto tick = simulation_tick();
            const auto second_word = incoming;
            const auto first_word = *static_cast<volatile Word*>(&first);
            return receive_two(car, tick, first_word, second_word);
        }
        default:
            result = mode - 2u;
            break;
        }
    }
    set_reset_state(car);
    return result;
}

// Main 0052D210 / Server 0052CD20.
template<class Reset>
__forceinline void reset_position(Byte* car, Reset reset) {
    constexpr Word height = 0x3ee9e6efu;
    const auto along = field(car, 0x186a);
    constexpr unsigned clear[] = {
        0x1876, 0x194a, 0x1872, 0x1882, 0x187e, 0x188e, 0x194e, 0x188a,
        0x1892, 0x18a2, 0x189e, 0x18be, 0x18ba, 0x18b2, 0x18ae,
    };
    for (unsigned offset : clear)
        field(car, offset) = 0;

    const auto flags = field(car, 0x139f);
    const auto frame = field(car, 0x1a76);
    field(car, 0x187a) = 0x3f800000u;
    field(car, 0x139f) = flags | 0x10u;
    const auto lateral = field(car, 0x1886);
    field(car, 0x18b6) = height;
    set_pose(frame, along, lateral, height);

    const auto velocity_frame = field(car, 0x1a76);
    Word still[3]{};
    set_velocity(velocity_frame, still, still);
    auto* const updated_frame = field<Byte*>(car, 0x1a76);
    field(car, 0x1866) = field(updated_frame, 0x54) & 0x7fffu;
    reset(car);
}
}

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
// Server 0052D420. Packet builders receive the actual mutable stack word.
__declspec(noinline) void __fastcall reset_embedded_car_0052d420(void* car, void*, std::uint32_t flag) {
    __asm__ volatile("" : : "m"(flag));
    auto* const home = static_cast<Byte*>(__builtin_frame_address(0)) + 8;
    reset_model(static_cast<Byte*>(car), *reinterpret_cast<volatile Word*>(home));
}

void __fastcall reset_car_position_0052cd20(std::uint8_t* car) {
    reset_position(car, [](Byte* model) { reset_embedded_car_0052d420(model, nullptr, 1); });
}
}
#else
namespace nr2003::core {
// Main 0052D910. Packet builders receive the actual mutable stack word.
__declspec(noinline) std::uint32_t __thiscall TrackInitialModel::reset_0052d910(std::uint32_t flag) {
    __asm__ volatile("" : : "m"(flag));
    auto* const home = static_cast<Byte*>(__builtin_frame_address(0)) + 8;
    return reset_model(reinterpret_cast<Byte*>(this), *reinterpret_cast<volatile Word*>(home));
}

void __fastcall reset_car_position_0052d210(std::uint8_t* car) {
    reset_position(car, [](Byte* model) { reinterpret_cast<TrackInitialModel*>(model)->reset_0052d910(1); });
}
}
#endif
