#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "pit_lane_query.h"
#include "track_initialization.h"
namespace nr::physics {
namespace {

PitLaneSegment* select_lane(PitLaneMap* map, std::int32_t& index) {
    const auto segment = static_cast<std::uint32_t>(map->select_00536180(index, &index));
    const auto base = reinterpret_cast<std::uintptr_t>(map);
    return reinterpret_cast<PitLaneSegment*>(base + 0x0cu + segment * 0x394u);
}

} // namespace

// Main 00536200 loads the entry's binary32 angle directly into ST0.
__declspec(noinline) long double __thiscall PitLaneMap::entry_angle_00536200(std::int32_t index) {
    const float* entry = entry_00536280(index);
    return static_cast<long double>(entry[2]);
}

// 00536210 returns extended ST0 under the original member symbol.
long double __thiscall pit_lane_distance_00536210(void*, std::int32_t)
    NR_MSVC_ALIAS("?distance_00536210@PitLaneMap@physics@nr@@QAEXH@Z");

long double __thiscall pit_lane_distance_00536210(void* receiver, std::int32_t index) {
    if (index == 0x7fffffff) return *reinterpret_cast<const float*>(track_constant_006ea478);
    auto* lane = select_lane(static_cast<PitLaneMap*>(receiver), index);
    const auto method = reinterpret_cast<long double (__thiscall*)(void*, std::int32_t)>(lane->table[1]);
    [[clang::musttail]] return method(lane, index);
}

// 00536280 shares the caller's index slot with the selected lane.
float* __thiscall pit_lane_entry_00536280(void*, std::int32_t)
    NR_MSVC_ALIAS("?entry_00536280@PitLaneMap@physics@nr@@QAEPAMH@Z");

float* __thiscall pit_lane_entry_00536280(void* receiver, std::int32_t index) {
    auto* map = static_cast<PitLaneMap*>(receiver);
    if (index == 0x7fffffff) return map->special_entry_005362d0(map->selected);
    auto* lane = select_lane(map, index);
    const auto method = reinterpret_cast<float* (__thiscall*)(void*, std::int32_t)>(lane->table[0]);
    [[clang::musttail]] return method(lane, index);
}

// Main 005362D0..005362F2, 35 bytes. Keep the native wrapped segment address and actual backend call.
__declspec(noinline) float* __thiscall PitLaneMap::special_entry_005362d0(std::int32_t index) {
    const auto self = nr::platform::ptr_to_u32(this);
    const auto requested = *reinterpret_cast<const volatile std::int32_t*>(&index);
    const auto segment = requested < 0 ? *reinterpret_cast<const volatile std::uint32_t*>(self + 8u)
                                      : static_cast<std::uint32_t>(requested);
    const auto receiver = self + segment * 0x394u + 0x0Cu;
    return reinterpret_cast<PitLaneSegment*>(receiver)->special_entry_00536010();
}

}
