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

// 00536210 returns extended ST0 under the original member symbol.
long double __thiscall pit_lane_distance_00536210(void*, std::int32_t)
    __asm__("?distance_00536210@PitLaneMap@physics@nr@@QAEXH@Z");

long double __thiscall pit_lane_distance_00536210(void* receiver, std::int32_t index) {
    if (index == 0x7fffffff) return *reinterpret_cast<const float*>(track_constant_006ea478);
    auto* lane = select_lane(static_cast<PitLaneMap*>(receiver), index);
    const auto method = reinterpret_cast<long double (__thiscall*)(void*, std::int32_t)>(lane->table[1]);
    [[clang::musttail]] return method(lane, index);
}

// 00536280 shares the caller's index slot with the selected lane.
float* __thiscall pit_lane_entry_00536280(void*, std::int32_t)
    __asm__("?entry_00536280@PitLaneMap@physics@nr@@QAEPAMH@Z");

float* __thiscall pit_lane_entry_00536280(void* receiver, std::int32_t index) {
    auto* map = static_cast<PitLaneMap*>(receiver);
    if (index == 0x7fffffff) return map->special_entry_005362d0(map->selected);
    auto* lane = select_lane(map, index);
    const auto method = reinterpret_cast<float* (__thiscall*)(void*, std::int32_t)>(lane->table[0]);
    [[clang::musttail]] return method(lane, index);
}

// Main 005362D0.
__declspec(naked) float* __thiscall PitLaneMap::special_entry_005362d0(std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        test	eax, eax
        jge branch_005362db
        mov	eax, dword ptr [ecx + 08h]
    branch_005362db:
        lea	edx, [eax + 8*eax]
        lea	edx, [eax + 2*edx]
        lea	edx, [edx + 2*edx]
        lea	eax, [eax + 4*edx]
        lea	ecx, [ecx + 4*eax + 0ch]
        call PitLaneSegment::special_entry_00536010
        ret	04h
    }
}

}
