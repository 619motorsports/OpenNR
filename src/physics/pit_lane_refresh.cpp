#include "pit_lane_query.h"
#include "track_frame.h"

#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using nr::physics::PitLaneSegment;
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(TrackRangeFrame*, std::uint32_t, std::uint32_t, std::uint32_t);

std::uint8_t __cdecl track_refresh_enabled_0050f2f0() {
    return *static_cast<const volatile std::uint8_t*>(server_zero_state_00760000 + (0xbce7a0 - 0x760000));
}

float __cdecl track_length_0051692a() {
    return *reinterpret_cast<const volatile float*>(server_zero_state_00760000 + (0xbac988 - 0x760000));
}

#define PIT_REFRESH_ENABLED track_refresh_enabled_0050f2f0
#define PIT_TRACK_LENGTH track_length_0051692a
#define PIT_TRACK_FRAME calculate_track_range_frame_005f5470
#else
namespace nr::physics {
#define PIT_REFRESH_ENABLED track_refresh_enabled_0050f7e0
#define PIT_TRACK_LENGTH track_length_00516e1a
#define PIT_TRACK_FRAME calculate_track_frame_005f5960
#endif

namespace {
using Word = std::uint32_t;
using Entry = const volatile Word* (__thiscall*)(PitLaneSegment*, std::int32_t);
using Frame = Word[22];

constexpr float radius_limit = 100.0f;
constexpr float zero = 0.0f;
constexpr float bound_offset = 3.0f;

const volatile Word* entry(PitLaneSegment* segment, std::int32_t index) {
    const auto method = reinterpret_cast<Entry>(segment->table[0]);
    return method(segment, index);
}

void sample_frame(PitLaneSegment* segment, std::int32_t index, Frame& frame) {
    const auto* const x_source = entry(segment, index);
    const Word y = entry(segment, index)[1];
    const Word x = x_source[0];
    auto* const output = frame;
    __asm {
        push 0
        push y
        push x
        push output
        call PIT_TRACK_FRAME
        add esp, 16
    }
}

// Both calls use the same frame so the second sees the first's hint.
void limit_radius(PitLaneSegment* segment, std::int32_t index, std::int32_t neighbor,
                  Frame& frame, float& radius) {
    sample_frame(segment, index, frame);
    const auto old_x = frame[0];
    const auto old_y = frame[1];
    sample_frame(segment, neighbor, frame);
    auto* const output = frame;
    auto* const radius_field = &radius;
    __asm {
        mov ecx, output
        fld dword ptr [ecx]
        fsub dword ptr [old_x]
        fld dword ptr [ecx + 4]
        fsub dword ptr [old_y]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fsqrt
        fstp st(2)
        fstp st(0)
        mov edx, radius_field
        fcom dword ptr [edx]
        fnstsw ax
        test ah, 5
        jp discard_radius
        fstp dword ptr [edx]
        jmp radius_done
    discard_radius:
        fstp st(0)
    radius_done:
    }
}

bool unused_radius(const float& radius) {
    std::uint16_t status;
    __asm {
        mov eax, radius
        fld dword ptr [eax]
        fcomp dword ptr [radius_limit]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4400) == 0x4000;
}

void publish_bounds(PitLaneSegment* segment) {
    auto* const bounds = segment->unknown_08;
    const auto* const last = entry(segment, segment->count - 1);
    const auto index = segment->count - 1;
    const auto distance = segment->table[1];
    std::uint16_t status;
    __asm {
        push index
        mov ecx, segment
        call distance
        mov eax, last
        mov edx, bounds
        fsubr dword ptr [eax]
        fst dword ptr [edx + 3]
        fcomp dword ptr [zero]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500) == 0x0100) {
        __asm {
            call PIT_TRACK_LENGTH
            mov eax, bounds
            fadd dword ptr [eax + 3]
            fstp dword ptr [eax + 3]
        }
    }

    const auto* const first = entry(segment, 0);
    __asm {
        mov eax, first
        mov edx, bounds
        fld dword ptr [eax]
        fadd dword ptr [bound_offset]
        fstp dword ptr [edx + 7]
        call PIT_TRACK_LENGTH
        mov edx, bounds
        fcomp dword ptr [edx + 7]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) == 0x0100 || (status & 0x4100) == 0x4000) {
        __asm {
            call PIT_TRACK_LENGTH
            mov eax, bounds
            fsubr dword ptr [eax + 7]
            fstp dword ptr [eax + 7]
        }
    }
    __asm {
        mov edx, bounds
        fld dword ptr [edx + 3]
        fcomp dword ptr [edx + 7]
        fnstsw ax
        mov status, ax
    }
    bounds[2] = (status & 0x4100) == 0;
}

void refresh_pit_lane(PitLaneSegment* segment) {
    // The previous and next calculations retain separate frame hints.
    Frame previous, next;
    auto* const radii = reinterpret_cast<Word*>(segment->unknown_08 + 0x294);
    for (std::int32_t i = 0; i < segment->count; ++i) {
        float radius = radius_limit;
        if (PIT_REFRESH_ENABLED()) {
            if (i > 0) limit_radius(segment, i, i - 1, previous, radius);
            if (i < segment->count - 1) limit_radius(segment, i, i + 1, next, radius);
            if (unused_radius(radius)) radius = 10.0f;
        } else {
            radius = 10.0f;
        }
        std::memcpy(radii + i, &radius, sizeof(radius));
    }
    if (segment->count > 0) publish_bounds(segment);
}
}

// Main 00535DB0 and Server 005358C0 share the native radius and bound rules.
#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall refresh_pit_lane_segment_005358c0(PitLaneSegment* segment) {
#else
void __fastcall refresh_pit_lane_segment_00535db0(PitLaneSegment* segment) {
#endif
    refresh_pit_lane(segment);
}
}

