#include "track_coordinates.h"
#include "core/x87_integer.h"

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_TRACK_SURFACE)
namespace nr2003::server {
using nr::physics::track_five_006ea514;
using nr::physics::track_one_006e97d8;
using nr::physics::track_surface_noise_006f41d8;
using nr::physics::track_zero_006ea454;
extern float track_surface_resolution_00bb9610;
float track_surface_scale_0074b3d4 = 1.0f;
#else
namespace nr::physics {
#endif
namespace {
using Word = std::uint32_t;
using Signed = std::int32_t;

struct SurfaceRecord {
    std::uintptr_t address;
    SurfaceRecord operator+(Word offset) const { return {address + offset}; }
    SurfaceRecord pointer(Word offset) const { return {number<Word>(offset)}; }
    template<class Scalar = float> Scalar number(Word offset) const {
        return *reinterpret_cast<const volatile Scalar*>(address + offset);
    }
};

__forceinline unsigned compare(long double left, float right) {
    unsigned short flags;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(flags) : "t"(left), "m"(right) : "st");
    return flags;
}

__forceinline bool above(long double left, float right) {
    return (compare(left, right) & 0x4100u) == 0;
}

struct Edge { SurfaceRecord record; bool interpolate; };

template<Word Stride>
__forceinline Edge select_edge(SurfaceRecord first, Signed count, const volatile float& progress,
                               const volatile float& lateral, volatile float& threshold) {
    for (Signed index = count - 1; index >= 0; --index) {
        const auto row = first + Stride * index;
        threshold = static_cast<float>(static_cast<long double>(progress) * row.number(8) + row.number(0));
        if (above(lateral, threshold)) return {row, index != count - 1};
    }
    return {first, false};
}
}

#if defined(NR2003_SERVER_TRACK_SURFACE)
// Server 005139BA..00513C32 uses its own scale and resolution.
__declspec(noinline) void __cdecl adjust_track_surface_005139ba(void*, Word, float, float, float, float*, float*) {
    const auto& resolution = static_cast<const volatile float&>(track_surface_resolution_00bb9610);
    const auto& scale = static_cast<const volatile float&>(track_surface_scale_0074b3d4);
#else
// Main 00513EAA..00514122: curve and noise materials share the height output.
__declspec(noinline) void __cdecl adjust_track_surface_00513eaa(void*, Word, float, float, float, float*, float*) {
    const auto& resolution = static_cast<const volatile float&>(track_surface_resolution_00bba5a0);
    const auto& scale = static_cast<const volatile float&>(track_surface_scale_0074c36c);
#endif
    auto* const home = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    auto* const value = reinterpret_cast<volatile float*>(home);
    const Word material = home[1];
    if (material - 1 > 7) return;

    if (material > 4) {
        value[4] = static_cast<float>(static_cast<long double>(value[2]) * track_five_006ea514);
        nr2003::core::binding_store_rounded_integer(home[2], value[4]);
        value[4] = static_cast<float>(static_cast<long double>(value[3]) * track_five_006ea514);
        nr2003::core::binding_store_rounded_integer(home[3], value[4]);
        const Word row = home[2] & 15;
        const Word column = home[3] & 15;
        const long double gain = scale;
        const auto* const noise = static_cast<const volatile Word*>(track_surface_noise_006f41d8);
        auto* const height = reinterpret_cast<volatile float*>(home[5]);
        const float sample = __builtin_bit_cast(float, noise[16 * row + column]);
        *height = static_cast<float>(gain * sample + *height);
        return;
    }

    const SurfaceRecord segment{home[0]};
    auto& progress = value[4];
    const auto& lateral = value[3];
    long double correction = track_zero_006ea454;
    if (segment.number<Signed>(0x1540) > 0) {
        value[2] = static_cast<float>(static_cast<long double>(resolution) * value[2]);
        nr2003::core::binding_store_rounded_integer(home[1], value[2]);
        auto index = static_cast<Signed>(home[1] - segment.number<Word>(0x1538));
        if (index < 0) index = 0;
        const auto samples = segment.number<Signed>(0x153c);
        if (index >= samples) index = static_cast<Signed>(static_cast<Word>(samples) - 1);
        if ((compare(progress, track_zero_006ea454) & 0x0500u) == 0x0100u) home[4] = 0;
        else if (above(progress, track_one_006e97d8)) home[4] = 0x3f800000u;

        const auto count = segment.number<Signed>(0x1540);
        *reinterpret_cast<volatile std::uint8_t*>(home + 2) = 0;
        const auto first = segment.pointer(0x1544);
        const auto edge = count == 1 ? Edge{first, false} : select_edge<20>(first, count, progress, lateral, value[1]);
        if (edge.interpolate) {
            const long double distance = static_cast<long double>(lateral) - value[1];
            const long double width = static_cast<long double>(progress) * edge.record.number(12) + edge.record.number(4);
            const auto sample = edge.record.pointer(16) + 8u * index;
            correction = distance / width * sample.number(4) + sample.number(0);
        } else {
            correction = (edge.record.pointer(16) + 8u * index).number(0);
        }
    }

    if (const auto count = segment.number<Signed>(0x1548); count > 0) {
        const auto first = segment.pointer(0x154c);
        const auto edge = count == 1 ? Edge{first, false} : select_edge<32>(first, count, progress, lateral, value[2]);
        long double factor;
        if (edge.interpolate) {
            const long double distance = static_cast<long double>(lateral) - value[2];
            const long double width = static_cast<long double>(progress) * edge.record.number(12) + edge.record.number(4);
            long double fraction = distance / width;
            // Keep space for four live caller values on the x87 stack.
            __asm__ volatile("" : "+t"(fraction));
            const long double delta = static_cast<long double>(progress) * edge.record.number(28) + edge.record.number(20);
            factor = fraction * delta + static_cast<long double>(progress) * edge.record.number(24);
        } else {
            factor = static_cast<long double>(progress) * edge.record.number(24);
        }
        correction *= factor + edge.record.number(16);
    }
    const long double gain = scale;
    auto* const height = reinterpret_cast<volatile float*>(home[5]);
    *height = static_cast<float>(gain * correction + *height);
}

}

