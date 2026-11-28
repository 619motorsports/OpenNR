#include "ogl_depth_atlas.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {
static_assert(__LDBL_MANT_DIG__ == 64, "Curve endpoints require x87 extended precision");
using Word = std::uint32_t;

// The phase fields are unaligned; the raw word and float views can alias.
template<class T>
struct [[gnu::packed, gnu::may_alias]] Field {
    T value;
};

template<class T>
volatile Field<T>& field(void* object, unsigned offset) {
    return *reinterpret_cast<volatile Field<T>*>(static_cast<unsigned char*>(object) + offset);
}

template<class T>
const volatile Field<T>& field(const void* object, unsigned offset) {
    return *reinterpret_cast<const volatile Field<T>*>(static_cast<const unsigned char*>(object) + offset);
}

template<class Limit>
std::uint16_t ordered_status(long double value, const Limit& limit) {
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(limit) : "st");
    return status;
}

__attribute__((always_inline)) inline long double endpoint_delta(void* object, unsigned lane) {
    long double value = field<float>(object, 0xb4 + lane).value;
    const auto& start = field<float>(object, 0xa4 + lane);
    __asm__ volatile("fsubs %1" : "+t"(value) : "m"(start));
    return value;
}

__attribute__((always_inline)) inline long double scale_delta(void* object, unsigned phase, long double value) {
    const auto& factor = field<float>(object, phase);
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}

__attribute__((always_inline)) inline void store_endpoint_lane(
    void* object, void* vertices, unsigned output, unsigned lane, long double scaled) {
    const auto& start = field<float>(object, 0xa4 + lane);
    __asm__ volatile("fadds %1" : "+t"(scaled) : "m"(start));
    field<float>(vertices, output + lane).value = static_cast<float>(scaled);
}

__attribute__((always_inline)) inline void interpolate_lane(
    void* object, void* vertices, unsigned output, unsigned lane, unsigned phase) {
    const auto delta = endpoint_delta(object, lane);
    store_endpoint_lane(object, vertices, output, lane, scale_delta(object, phase, delta));
}

template<unsigned FirstPhase, unsigned LastPhase>
void clip_endpoints(void* object, void* vertices, void* parameters) {
    const auto first_status = ordered_status(field<float>(object, FirstPhase).value, ogl_timing_seconds_100661b4);
    // TEST AH, 5 / JP: only one of C0 and C2 set takes the copy path.
    const auto first_order = first_status & 0x0500;
    if (first_order == 0x0100 || first_order == 0x0400) {
        field<Word>(vertices, 0).value = field<Word>(object, 0xa4).value;
        const auto second = field<Word>(object, 0xa8).value;
        field<Word>(parameters, 0).value = 0;
        field<Word>(vertices, 4).value = second;
        field<Word>(vertices, 8).value = field<Word>(object, 0xac).value;
        field<Word>(vertices, 12).value = field<Word>(object, 0xb0).value;
    } else {
        const auto delta = endpoint_delta(object, 0);
        const auto phase_bits = field<Word>(object, FirstPhase).value;
        const auto scaled = scale_delta(object, FirstPhase, delta);
        // An aliased time output can change the base added to the live product.
        field<Word>(parameters, 0).value = phase_bits;
        store_endpoint_lane(object, vertices, 0, 0, scaled);
        for (unsigned lane = 4; lane != 16; lane += 4)
            interpolate_lane(object, vertices, 0, lane, FirstPhase);
    }

    const auto& last_limit = *reinterpret_cast<const float*>(ogl_depth_atlas_view_10066620);
    const auto last_status = ordered_status(field<float>(object, LastPhase).value, last_limit);
    if ((last_status & 0x4100) == 0) {
        field<Word>(parameters, 8).value = 0x3f800000;
        for (unsigned lane = 0; lane != 16; lane += 4)
            field<Word>(vertices, 32 + lane).value = field<Word>(object, 0xb4 + lane).value;
    } else {
        for (unsigned lane = 0; lane != 16; lane += 4)
            interpolate_lane(object, vertices, 32, lane, LastPhase);
        field<Word>(parameters, 8).value = field<Word>(object, LastPhase).value;
    }
}
}

// rend_ogl.dll 10043740, 362 bytes.
__declspec(noinline) void __fastcall clip_ogl_curve_endpoints_10043740(
    void* object, void*, void* vertices, void* parameters) {
    clip_endpoints<0x289, 0x28d>(object, vertices, parameters);
}

// rend_ogl.dll 10044430, 362 bytes.
__declspec(noinline) void __fastcall clip_ogl_curve_endpoints_10044430(
    void* object, void*, void* vertices, void* parameters) {
    clip_endpoints<0x25b, 0x25f>(object, vertices, parameters);
}

namespace {
using Byte = std::uint8_t;
enum class CornerPass { Atlas, Lower, Upper };

// 1004B794, 1004BA54, and 1004BA74 select separate addition orders.
constexpr unsigned corner_axes[3][8][3]{
    {{2,1,0}, {2,1,0}, {1,2,0}, {2,1,0}, {0,2,1}, {0,2,1}, {0,1,2}, {0,2,1}},
    {{2,1,0}, {2,1,0}, {1,2,0}, {2,1,0}, {0,2,1}, {2,0,1}, {1,0,2}, {2,1,0}},
    {{2,1,0}, {1,0,2}, {2,0,1}, {0,2,1}, {2,1,0}, {1,2,0}, {2,1,0}, {2,1,0}},
};

template<unsigned Corner, unsigned Axis>
__attribute__((always_inline)) inline long double project_corner_axis(const void* bounds, const void* plane) {
    constexpr auto index = Axis + 3 * ((Corner >> (2 - Axis)) & 1u);
    long double value = field<float>(bounds, index * 4).value;
    const auto& normal = field<float>(plane, Axis * 4);
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(normal));
    return value;
}

template<CornerPass Pass, unsigned Selector>
std::uint16_t compare_corner(const void* bounds, const void* plane) {
    constexpr auto& order = corner_axes[static_cast<unsigned>(Pass)][Selector];
    constexpr auto corner = Pass == CornerPass::Upper ? Selector ^ 7u : Selector;
    const auto first = project_corner_axis<corner, order[0]>(bounds, plane);
    const auto second = project_corner_axis<corner, order[1]>(bounds, plane);
    const auto partial = first + second;
    const auto dot = partial + project_corner_axis<corner, order[2]>(bounds, plane);
    const auto limit = -static_cast<long double>(field<float>(plane, 12).value);
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(limit), "u"(dot) : "st", "st(1)");
    return status;
}

template<CornerPass Pass>
std::uint16_t compare_plane(const void* bounds, const void* plane) {
    Word middle;
    Word last;
    if constexpr (Pass == CornerPass::Atlas) {
        middle = field<Word>(plane, 4).value;
        last = field<Word>(plane, 8).value;
    } else {
        last = field<Word>(plane, 8).value;
        middle = field<Word>(plane, 4).value;
    }
    const Word first = field<Word>(plane, 0).value;
    const auto selector = ((first >> 31) << 2) | ((middle >> 31) << 1) | (last >> 31);
    switch (selector) {
    case 0: return compare_corner<Pass, 0>(bounds, plane);
    case 1: return compare_corner<Pass, 1>(bounds, plane);
    case 2: return compare_corner<Pass, 2>(bounds, plane);
    case 3: return compare_corner<Pass, 3>(bounds, plane);
    case 4: return compare_corner<Pass, 4>(bounds, plane);
    case 5: return compare_corner<Pass, 5>(bounds, plane);
    case 6: return compare_corner<Pass, 6>(bounds, plane);
    default: return compare_corner<Pass, 7>(bounds, plane);
    }
}

template<CornerPass Pass>
bool crosses_plane(const void* bounds, const Byte* planes, Word& status) {
    for (unsigned i = 0; i != 6; ++i) {
        status = compare_plane<Pass>(bounds, planes + 16 * i);
        // The native parity test accepts unordered comparisons.
        const auto comparison = status & 0x0500;
        if (comparison == 0x0100 || comparison == 0x0400) return true;
    }
    return false;
}

const Byte* frame_planes(void* manager) {
    return field<const Byte*>(manager, 0x1804).value + 0x60;
}
} // namespace

Word __fastcall atlas_bounds_worker(void* manager, void*, const void* bounds, Word incoming) {
    if (!field<Byte>(bounds, 0x18).value || field<Byte>(manager, 0x186a).value)
        return (incoming & 0xffffff00u) | 1u;
    Word status;
    const auto outside = crosses_plane<CornerPass::Atlas>(bounds, frame_planes(manager), status);
    return (status & 0xff00u) | !outside;
}

Word __fastcall tracked_atlas_bounds_worker(void* manager, void*, const void* bounds, Byte* saved, Word incoming) {
    auto& inside = field<Byte>(manager, 0x186a).value;
    const auto previous = inside;
    *static_cast<volatile Byte*>(saved) = previous;
    if (!field<Byte>(bounds, 0x18).value || previous) return (incoming & 0xffffff00u) | 1u;

    const auto* planes = frame_planes(manager);
    Word status;
    if (crosses_plane<CornerPass::Lower>(bounds, planes, status)) {
        inside = 0;
        return status & 0xff00u;
    }
    inside = !crosses_plane<CornerPass::Upper>(bounds, planes, status);
    return (status & 0xff00u) | 1u;
}
}
