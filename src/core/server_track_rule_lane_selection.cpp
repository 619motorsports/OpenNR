#include <cstdint>

namespace nr2003::server {

struct StartupSession;
struct StartupTrackRules;
StartupSession* __cdecl server_session_interface_005385d0();
extern void* active_model_head_00acba94;
extern void* selected_model_0075fba8;
extern std::uint8_t track_range_directory_00bdae08[];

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

// FCOMP's C0/C2/C3 distinguish less, unordered, equal and greater.
constexpr unsigned less = 0x0100;
constexpr unsigned equal = 0x4000;
constexpr unsigned comparison_bits = 0x4500;

unsigned compare_float(const void* lhs, const void* rhs) {
    std::uint16_t status;
    __asm {
        mov edx, lhs
        mov ecx, rhs
        fld dword ptr [edx]
        fcomp dword ptr [ecx]
        fnstsw ax
        mov status, ax
    }
    return status & comparison_bits;
}

bool clears_lane_threshold(const Byte* pose) {
    static const double threshold = 0x1.1e147ae147ae1p+2; // Server 006EBFF0.
    std::uint16_t status;
    __asm {
        mov edx, pose
        fld dword ptr [edx + 0x44]
        fcomp qword ptr [threshold]
        fnstsw ax
        mov status, ax
    }
    return (status & comparison_bits) == 0;
}

// 00536020: the lower bound is open; the upper bound is closed.
bool range_contains(const Byte* range, const Byte* coordinate) {
    const auto mode = read_field<Byte>(range, 0x16);
    if (mode != 0 && mode != 1) return false;
    const bool past_start = compare_float(coordinate, range + 0x17) == 0;
    if (past_start == (mode == 1)) return past_start;
    const auto end = compare_float(coordinate, range + 0x1b);
    return end == less || end == equal;
}

// 005360D0 with a null output index, as called at 00417EA6.
bool pose_in_track_range(const Byte* pose) {
    const auto* const directory = track_range_directory_00bdae08;
    if (!pose || read_field<Index>(directory, 0) <= 0) return false;
    const auto type = read_field<Index>(pose, 0x50);
    if (type != 2 && type != 4) return false;

    static constexpr float zero = 0.0f;
    const auto* range = directory;
    for (Index index = 0;; range += 0x394) {
        if (range_contains(range, pose + 0x3c)) {
            const auto side = compare_float(pose + 0x40, &zero);
            if (side == (read_field<Byte>(range, 0x14) ? less : 0u)) return true;
        }
        if (++index >= read_field<Index>(directory, 0)) return false;
    }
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
                    !pose_in_track_range(read_field<const Byte*>(model, 0x5ae))) {
                    pose = read_field<const Byte*>(model, 0x5ae);
                    if (clears_lane_threshold(pose) &&
                        compare_float(pose + 0x3c, &best_distance_bits) == 0) {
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
