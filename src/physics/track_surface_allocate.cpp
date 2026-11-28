#include "track_initialization.h"

#include "core/x87_integer.h"
#include "core/x87_trig.h"
#include "runtime/rts.h"

#include <intrin.h>

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t* track_segments_00bce7a4;
extern std::int32_t track_segment_count_00bac990;
extern float track_length_00bac988;
extern float track_surface_resolution_00bb9610;
void __cdecl free_track_surface_samples_00510590();
}
#endif

namespace {
using namespace nr2003::core;
using Byte = std::uint8_t;
using Word = std::uint32_t;

template<class T> volatile T& cell(const void* object, unsigned offset = 0) {
    struct [[gnu::packed, gnu::may_alias]] Field { T value; };
    return reinterpret_cast<volatile Field*>(reinterpret_cast<std::uintptr_t>(object) + offset)->value;
}

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
using namespace nr2003::server;
auto& segments = track_segments_00bce7a4;
auto& segment_count = track_segment_count_00bac990;
auto& distance = track_length_00bac988;
auto& resolution = track_surface_resolution_00bb9610;
bool allocate(void** slot, Word bytes) { return ::_memAlloc(slot, bytes) != 0; }
constexpr auto release = free_track_surface_samples_00510590;
auto& total_samples() { return cell<Word>(server_zero_state_00760000, 0x00ba62bc - 0x00760000); }
#else
using namespace nr::physics;
auto& segments = track_segments_00bcf734;
auto& segment_count = track_segment_count_00bad920;
auto& distance = track_length_value_00bad918;
auto& resolution = track_surface_resolution_00bba5a0;
constexpr auto allocate = nr2003::menus::mem_allocate_005cfce4;
constexpr auto release = free_track_surface_samples_00510a80;
auto& total_samples() { return cell<Word>(&track_word_00ba724c); }
#endif

Word round_sample_index(long double value) {
    float rounded;
    binding_store_float(&rounded, value);
    Word index;
    binding_store_rounded_integer(index, binding_load_float(rounded));
    return index;
}

void clear_allocation(void* volatile& slot, Word bytes) {
    __stosd(static_cast<unsigned long*>(slot), 0, bytes / 4u);
}

Word allocate_surface_samples(const void* const volatile& request) {
    constexpr float spacing = 0x1.99999ap-3f;
    binding_store_float(&resolution, binding_divide_float(1.0L, spacing));
    const auto count = round_sample_index(binding_multiply_float(binding_load_float(distance), resolution));
    total_samples() = count + 1u;

    for (std::int32_t i = 0; i < static_cast<volatile std::int32_t&>(segment_count); ++i) {
        auto* const segment = static_cast<Byte* volatile&>(segments) + static_cast<Word>(i) * 0x1550u;
        const auto start = binding_multiply_float(binding_load_float(resolution), cell<float>(segment, 4));
        const auto* const rows = cell<const void* const*>(request, 0xc);
        const auto* const source = static_cast<const void* const volatile*>(rows)[i];
        cell<Word>(segment, 0x1538) = round_sample_index(start);
        const auto length = binding_multiply_float(binding_load_float(resolution), cell<float>(segment, 8));
        const auto samples = round_sample_index(length) + 1u;
        cell<Word>(segment, 0x153c) = samples;
        const auto lanes = cell<std::int32_t>(source, 0x5a);
        const auto row_count = static_cast<Word>(lanes >= 1 ? lanes : 1);

        auto& first = cell<void*>(segment, 0x1544);
        if (!allocate(const_cast<void**>(&first), (samples * 8u + 20u) * row_count)) {
            release();
            return 0;
        }
        clear_allocation(first, (cell<Word>(segment, 0x153c) * 8u + 20u) * row_count);
        cell<Word>(segment, 0x1540) = 0;
        const auto extra_rows = cell<std::int32_t>(source, 0x5e);
        if (extra_rows > 0) {
            const auto bytes = static_cast<Word>(extra_rows) * 32u;
            auto& second = cell<void*>(segment, 0x154c);
            if (!allocate(const_cast<void**>(&second), bytes)) {
                release();
                return 0;
            }
            clear_allocation(second, bytes);
        }
        cell<Word>(segment, 0x1548) = 0;
    }
    return 1;
}
}

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
namespace nr2003::server {
// Server 00510400.
std::uint32_t __cdecl allocate_track_surface_samples_00510400(const void* request) {
#else
namespace nr::physics {
// Main 005108F0.
std::uint32_t __cdecl allocate_track_surface_samples_005108f0(const void* request) {
#endif
    __asm__ volatile("" : : "m"(request));
    const auto* const home = static_cast<const Byte*>(__builtin_frame_address(0)) + 8;
    return allocate_surface_samples(cell<const void*>(home));
}
}
