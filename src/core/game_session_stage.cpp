#if !defined(NR2003_STAGE_COMMON)
#include "game_server_status_packets.h"
#include "vehicle_state_startup.h"
#include "../physics/pit_lane_query.h"
#endif
#include <cstddef>
#include <cstdint>

namespace nr2003::session_stage {
using Byte = std::uint8_t;
using Word = std::uint32_t;

#if defined(NR2003_STAGE_COMMON)
using StageTick = void (__fastcall*)(void*, void*, Byte*);
using StagePosition = void (__fastcall*)(void*, void*, Byte*, void*, void*, void*);

#if defined(NDEBUG) && !defined(__clang__)
#pragma optimize("y", on)
#endif

static void dispatch_stage_tick(void* stage, void* padding, Byte* car) {
    (*static_cast<StageTick* const*>(stage))[1](stage, padding, car);
}

void __fastcall dispatch_practice_00409ef0(void* stage, void* padding, Byte* car) {
    dispatch_stage_tick(stage, padding, car);
}

void __fastcall dispatch_lone_qualify_0040a3b0(void* stage, void* padding, Byte* car) {
    dispatch_stage_tick(stage, padding, car);
}

void __fastcall dispatch_race_0040b410(void* stage, void* padding, Byte* car) {
    dispatch_stage_tick(stage, padding, car);
}

void __fastcall dispatch_position_0040bda0(void* stage, void* padding, Byte* car,
                                          void* x, void* y, void* z) {
    (*static_cast<StagePosition* const*>(stage))[4](stage, padding, car, x, y, z);
}

#if defined(NDEBUG) && !defined(__clang__)
#pragma optimize("", on)
#endif

// These native slots return immediately; the four-word and one-word ABIs differ.
void __fastcall ignore_practice_event_00409f00(void*, void*, Byte*, Word, Word, const void*) {}
void __fastcall ignore_lone_qualify_event_0040a3c0(void*, void*, Byte*, Word, Word, const void*) {}
void __fastcall ignore_pace_car_event_0040bd10(void*, void*, Byte*, Word, Word, const void*) {}
void __fastcall ignore_practice_grid_0040bdc0(void*, void*, Byte*, void*, void*, void*) {}
void __fastcall ignore_lone_qualify_grid_0040bdd0(void*, void*, Byte*, void*, void*, void*) {}
void __fastcall ignore_stage_lap_0040bdb0(void*, void*, Byte*) {}
void __fastcall ignore_pace_car_auxiliary_0040bd90(void*, void*, Byte*) {}
std::uint8_t __fastcall lone_qualify_flag_0040a400(void*, void*, Byte*) { return 0; }
std::uint8_t __fastcall pace_car_flag_0040bd80(void*, void*, Byte*) { return 0; }
#endif

namespace {

template<class T>
volatile T& field(void* object, std::size_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<Byte*>(object) + offset);
}

template<class T>
const volatile T& field(const void* object, std::size_t offset) {
    return *reinterpret_cast<const volatile T*>(static_cast<const Byte*>(object) + offset);
}

#if !defined(NR2003_STAGE_COMMON)
// The two native load orders differ when outputs alias the source triple.
template<bool ReadThirdBeforeSecondStore>
void write_position(const void* position, void* x, void* y, void* z) {
    field<Word>(x, 0) = field<Word>(position, 0);
    const auto second = field<Word>(position, 4);
    if constexpr (ReadThirdBeforeSecondStore) {
        const auto third = field<Word>(position, 8);
        field<Word>(y, 0) = second;
        field<Word>(z, 0) = third;
    } else {
        field<Word>(y, 0) = second;
        field<Word>(z, 0) = field<Word>(position, 8);
    }
}

void read_grid_position(const Byte* grid, const Byte* car, void* x, void* y, void* z) {
    // Main 00536080 / Server 00535B90 use a wrapping 32-bit index calculation.
    const auto entry = reinterpret_cast<std::uintptr_t>(grid) + 8u + 12u * field<Word>(car, 0x139b);
    write_position<false>(reinterpret_cast<const void*>(entry), x, y, z);
}

void read_pace_car_position(const Byte* grid, void* x, void* y, void* z) {
    // Main 005360B0 / Server 00535BC0.
    write_position<true>(grid + 0x308, x, y, z);
}

void read_lone_qualify_position(const void* lane_map, void* x, void* y, void* z) {
    // Main 00536320 / Server 00535E30 select lane zero and its +0x37c triple.
    write_position<true>(static_cast<const Byte*>(lane_map) + 0x0c + 0x37c, x, y, z);
}
#endif

} // namespace

#if defined(NR2003_STAGE_COMMON)
// Main 0052A1B0 / Server 00529CC0. Save the prior state before the exit/entry calls.
void __fastcall change_vehicle_state(void* car, void*, void* next) {
    using Callback = void (__thiscall*)(void*, void*);
    auto* const current = field<void*>(car, 0x13a7);
    const auto old_kind = field<Word>(current, 8);
    if (old_kind != 1 && old_kind != 2) {
        field<void*>(car, 0x13ab) = current;
        const auto next_kind = field<Word>(next, 8);
        field<void*>(car, 0x13af) = next_kind == 1 || next_kind == 2 ? field<void*>(car, 0x13b3) : nullptr;
    }
    const auto current_kind = field<Word>(current, 8);
    if (current_kind == field<Word>(next, 8)) return;
    field<Callback>(field<void*>(current, 0), 4)(current, car);
    field<void*>(car, 0x13a7) = next;
    field<Callback>(field<void*>(next, 0), 0)(next, car);
}
#endif
} // namespace nr2003::session_stage

#if !defined(NR2003_STAGE_COMMON) && !defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace nr2003::core {
using namespace session_stage;
extern Byte main_zero_prefix_00760b30[0x4d0];
extern Byte main_zero_state_00761000[0x84f000];

namespace {
constexpr const auto* starting_grid = main_zero_state_00761000 + (0x00bddf40 - 0x00761000);
}

__declspec(noinline) void __fastcall read_practice_position_00409f10(void*, void*, Byte* car, void* x, void* y, void* z) {
    write_position<false>(nr::physics::pit_lane_map_00bdbd98.entry_00536280(field<std::int32_t>(car, 0x1397)), x, y, z);
}

void __fastcall read_lone_qualify_position_0040a3d0(void*, void*, Byte*, void* x, void* y, void* z) {
    read_lone_qualify_position(&nr::physics::pit_lane_map_00bdbd98, x, y, z);
}

void __fastcall read_race_position_0040b4c0(void*, void*, Byte* car, void* x, void* y, void* z) {
    read_practice_position_00409f10(main_zero_prefix_00760b30 + (0x00760ff4 - 0x00760b30), nullptr, car, x, y, z);
}

void __fastcall read_race_grid_0040b4d0(void*, void*, Byte* car, void* x, void* y, void* z) {
    read_grid_position(starting_grid, car, x, y, z);
}

void __fastcall read_pace_car_pit_position_0040bd20(void*, void*, Byte*, void* x, void* y, void* z) {
    write_position<true>(nr::physics::pit_lane_map_00bdbd98.special_entry_005362d0(-1), x, y, z);
}

void __fastcall read_pace_car_grid_0040bd50(void*, void*, Byte*, void* x, void* y, void* z) {
    read_pace_car_position(starting_grid, x, y, z);
}

void __fastcall set_practice_auxiliary_00409fe0(void*, void*, Byte* car) {
    auto* const auxiliary = reinterpret_cast<VehicleAuxiliaryControl*>(car + 0x61f);
    auxiliary->set_kind_00523590(5);
    auxiliary->set_first_005234b0(1, 0);
    auxiliary->set_second_00523520(1, 0);
}

void __fastcall set_lone_qualify_auxiliary_0040a410(void*, void*, Byte* car) {
    auto* const auxiliary = reinterpret_cast<VehicleAuxiliaryControl*>(car + 0x61f);
    auxiliary->set_kind_00523590(0);
    auxiliary->set_first_005234b0(0, 0);
    auxiliary->set_second_00523520(0, 0);
}

void __fastcall set_race_auxiliary_0040b740(void*, void*, Byte* car) {
    field<Byte>(car, 0x1fb5) = 1;
    const auto phase = game_server_model_mode_00509b60(-1);
    auto* const auxiliary = reinterpret_cast<VehicleAuxiliaryControl*>(car + 0x61f);
    if (phase > 4) {
        auxiliary->set_kind_00523590(0);
        auxiliary->set_first_005234b0(0, 0);
        auxiliary->set_second_00523520(0, 0);
        auxiliary->activate_005237b0(0);
        return;
    }
    const auto kind = field<Word>(car, 0x1dcf);
    auxiliary->set_kind_00523590(kind <= 5 ? kind : 0);
    const auto mode = field<Word>(car, 0x1dcb);
    auxiliary->set_first_005234b0(mode == 1 || mode == 3, 0);
    auxiliary->set_second_00523520(mode == 2 || mode == 3, 0);
    auxiliary->activate_005237b0(field<Byte>(car, 0x1dd3));
}
} // namespace nr2003::core
#elif !defined(NR2003_STAGE_COMMON)
namespace nr2003::server {
using namespace session_stage;
struct TrackRangePoint;
struct TrackRangeDirectory;
const TrackRangePoint* __fastcall resolve_stage_range_point_00535d90(TrackRangeDirectory*, void*, std::int32_t);
extern Byte server_zero_state_00760000[0x84f000];
extern Byte track_range_directory_00bdae08[];

namespace {
constexpr const auto* starting_grid = server_zero_state_00760000 + (0x00bdcfb0 - 0x00760000);
}

__declspec(noinline) void __fastcall read_practice_position_00409f10(void*, void*, Byte* car, void* x, void* y, void* z) {
    auto* const ranges = reinterpret_cast<TrackRangeDirectory*>(track_range_directory_00bdae08);
    write_position<false>(resolve_stage_range_point_00535d90(
        ranges, nullptr, field<std::int32_t>(car, 0x1397)), x, y, z);
}

void __fastcall read_lone_qualify_position_0040a3d0(void*, void*, Byte*, void* x, void* y, void* z) {
    read_lone_qualify_position(track_range_directory_00bdae08, x, y, z);
}

void __fastcall read_race_position_0040b4c0(void*, void*, Byte* car, void* x, void* y, void* z) {
    read_practice_position_00409f10(server_zero_state_00760000 + 0x64, nullptr, car, x, y, z);
}

void __fastcall read_race_grid_0040b4d0(void*, void*, Byte* car, void* x, void* y, void* z) {
    read_grid_position(starting_grid, car, x, y, z);
}

void __fastcall read_pace_car_pit_position_0040bd20(void*, void*, Byte*, void* x, void* y, void* z) {
    // Server 00535DE0 resolves -1 to the current lane and returns its special triple.
    const auto lane = field<Word>(track_range_directory_00bdae08, 8);
    const auto entry = reinterpret_cast<std::uintptr_t>(track_range_directory_00bdae08) + 0x0cu + lane * 0x394u + 0x364u;
    write_position<true>(reinterpret_cast<const void*>(entry), x, y, z);
}

void __fastcall read_pace_car_grid_0040bd50(void*, void*, Byte*, void* x, void* y, void* z) {
    read_pace_car_position(starting_grid, x, y, z);
}

void __fastcall set_practice_auxiliary_00409fe0(void*, void*, Byte* car) {
    // With both values set to 1, the Server setters never read the fallback parameters.
    auto* const auxiliary = car + 0x61f;
    if (field<Byte>(auxiliary, 0xfc)) field<Word>(auxiliary, 0xd6) = 5;
    if (field<Byte>(auxiliary, 0xfc)) {
        const auto alternate = field<Byte>(auxiliary, 0xfe);
        field<Byte>(auxiliary, 0xd2) = 1;
        field<Byte>(auxiliary, alternate ? 0xd4 : 0xd5) = 1;
        const auto parameter_reset = field<Byte>(auxiliary, 0x8d);
        (void)parameter_reset;
    }
    if (field<Byte>(auxiliary, 0xfc)) {
        const auto alternate = field<Byte>(auxiliary, 0xfe);
        field<Byte>(auxiliary, 0xd3) = 1;
        field<Byte>(auxiliary, alternate ? 0xd5 : 0xd4) = 1;
        const auto parameter_reset = field<Byte>(auxiliary, 0x8d);
        (void)parameter_reset;
    }
}
} // namespace nr2003::server
#endif
