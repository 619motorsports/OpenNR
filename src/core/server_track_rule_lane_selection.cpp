#include "server_flag_rule_common.h"

#include <cstdint>

namespace nr2003::server {

struct StartupSession;
struct StartupTrackRules;
StartupSession* __cdecl server_session_interface_005385d0();
extern void* active_model_head_00acba94;
extern void* selected_model_0075fba8;

namespace {
using Byte = std::uint8_t;
using Index = std::int32_t;

#pragma pack(push, 1)
template<class T> struct Field { T value; };
#pragma pack(pop)

template<class T>
T read_field(const void* object, std::uint32_t offset) {
    return reinterpret_cast<const volatile Field<T>*>(
        static_cast<const Byte*>(object) + offset)->value;
}

bool greater_float(const void* lhs, const void* rhs) {
    return read_field<float>(lhs, 0) > read_field<float>(rhs, 0);
}

bool clears_lane_threshold(const Byte* pose) {
    static constexpr double threshold = 0x1.1e147ae147ae1p+2; // Server 006EBFF0.
    return static_cast<long double>(read_field<float>(pose, 0x44)) >
           static_cast<long double>(threshold);
}

} // namespace

std::int32_t __thiscall select_track_rule_lane_00417e10(StartupTrackRules* self) {
    if (read_field<Index>(self, 0x3f54) == 7) return -1; // 00417FC0.

    auto& head = static_cast<void* volatile&>(active_model_head_00acba94);
    auto& selected = static_cast<void* volatile&>(selected_model_0075fba8);
    const auto* const rules = reinterpret_cast<const Byte*>(self);
    Index best_lane = -1;
    std::uint32_t best_distance_bits = 0;
    for (auto* model = head; model;) {
        if (model != selected) {
            const auto* pose = read_field<const Byte*>(model, 0x5ae);
            if (pose && read_field<Index>(pose, 0x50) == 1) { // 00535040.
                const auto lane = read_field<Index>(model, 0x5b2);
                if ((read_field<Byte>(rules + 0xfb + lane, 0) ||
                     lane == read_field<Index>(server_session_interface_005385d0(), 0x28)) &&
                    !select_directional_rule_range_005360d0(
                        track_range_directory_00bdae08,
                        read_field<const Byte*>(model, 0x5ae), nullptr)) {
                    pose = read_field<const Byte*>(model, 0x5ae);
                    if (clears_lane_threshold(pose) &&
                        greater_float(pose + 0x3c, &best_distance_bits)) {
                        best_distance_bits = read_field<std::uint32_t>(pose, 0x3c);
                        best_lane = read_field<Index>(model, 0x5b2);
                    }
                }
            }
        }
        // The intrusive link stores the address of the next model's link slot.
        const auto link = read_field<std::uintptr_t>(model, 4);
        model = link ? reinterpret_cast<void*>(link - 4u) : nullptr;
        if (model == head) break;
    }
    return best_lane;
}

} // namespace nr2003::server
