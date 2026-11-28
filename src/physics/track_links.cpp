#include "track_initialization.h"
#include "track_links.h"
#include "core/x87_trig.h"

#include <cstddef>

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
#include "runtime/rts_startup.h"

namespace nr2003::server {
extern std::uint8_t* track_segments_00bce7a4;
extern std::int32_t track_segment_count_00bac990;
#else
namespace nr::physics {
#endif

namespace {
using nr::physics::build_track_bounds_005125ba;
using nr::physics::build_track_edge_planes_00512dea;
using nr::physics::track_bounds_overlap_0051236a;
using nr::physics::track_link_constant_006ed098;
using nr::physics::track_link_constant_006ef4c8;
using nr::physics::track_link_constant_006f4650;
using nr2003::core::X87Order;
using nr2003::core::X87DoubleBytes;
using nr2003::core::binding_add_float;
using nr2003::core::binding_compare_double;
using nr2003::core::binding_load_float;
using nr2003::core::binding_subtract_float;

using Word = std::uint32_t;
using Index = std::int32_t;
static_assert(sizeof(void*) == sizeof(Word));

constexpr Word segment_stride = 0x1550;
constexpr Word band_stride = 0x48;
constexpr Word edge_stride = 0x108;
constexpr Word edge_start = 0x8d8;
constexpr Word band_count = 0x54;
constexpr Word edge_count = 0x5c;
constexpr Word overlap_head = 0x1c;

__forceinline bool allocate_link(void** output) {
#if defined(NR2003_SERVER_TRACK_INITIALIZE)
    return static_cast<int>(::_memAlloc(output, 8)) != 0; // Server 005CF7F4
#else
    return nr2003::menus::mem_allocate_005cfce4(output, 8) != 0;
#endif
}

template<class T>
__forceinline volatile T& field(Word address, Word offset) {
    return *reinterpret_cast<volatile T*>(address + offset);
}

__forceinline Index signed_word(Word word) {
    return __builtin_bit_cast(Index, word);
}

// Server 006EC098 has the same binary64 bits as Main 006ED098.
__forceinline X87Order compare_band_position(const volatile float& start,
                                           const volatile float& change,
                                           const volatile float& next) {
    auto delta = binding_add_float(binding_load_float(start), change);
    delta = binding_subtract_float(delta, next);
    __asm__ volatile("fabs" : "+t"(delta));
    return binding_compare_double(delta, track_link_constant_006ed098);
}

void link_bands(Word current, Word next) {
    const Word flags = field<Word>(current, 0x18) & ~3u;
    field<Word>(current, 0x18) = flags;
    const auto count = field<Index>(current, band_count);
    if (count == field<Index>(next, band_count)) {
        Word boundary = 1;
        Word offset = 0xb0;
        for (; signed_word(boundary) < count; ++boundary, offset += band_stride) {
            // Unlike individual bands, the whole seam accepts equality and unordered.
            if (compare_band_position(field<float>(current, offset + 4),
                                      field<float>(current, offset),
                                      field<float>(next, offset)) == X87Order::greater)
                break;
        }
        if (signed_word(boundary) == count) {
            field<Word>(current, 0x18) = flags | 1u;
            const Word next_flags = field<Word>(next, 0x18);
            field<Word>(next, 0x18) = next_flags | 2u;
        }
    }

    if (field<Index>(current, band_count) <= 0) return;
    Word i = 0;
    Word from = current + 0x68;
    do {
        if (field<Index>(next, band_count) > 0) {
            Word j = 0;
            Word to = next + 0x68;
            do {
                if (compare_band_position(field<float>(from, 0), field<float>(from, 4),
                                          field<float>(to, 0)) == X87Order::less &&
                    compare_band_position(field<float>(from, 0xc), field<float>(from, 8),
                                          field<float>(to, 8)) == X87Order::less) {
                    field<Word>(from, 0x10) = j;
                    field<Word>(to, 0x14) = i;
                }
                to += band_stride;
            } while (signed_word(++j) < field<Index>(next, band_count));
        }
        from += band_stride;
    } while (signed_word(++i) < field<Index>(current, band_count));
}

enum class EdgeWindow { before, within, after };

__forceinline EdgeWindow compare_edge_window(Word current_edge, Word next_edge) {
    const auto delta = binding_subtract_float(binding_load_float(field<float>(current_edge, 0x54)),
                                             field<float>(next_edge, 0x50));
    // Server 006F3650 and 006EE4C8 match Main's binary64 operands.
    const auto& lower = *reinterpret_cast<const volatile X87DoubleBytes*>(track_link_constant_006f4650);
    unsigned short status;
    __asm__ volatile("fcoml %2; fnstsw %%ax" : "=a"(status) : "t"(delta), "m"(lower));
    if (status & 0x0100u) { // Less than the lower limit, or unordered.
        __asm__ volatile("fstp %%st(0)" : : "t"(delta) : "st");
        return EdgeWindow::before;
    }
    const auto order = binding_compare_double(delta, track_link_constant_006ef4c8);
    return order == X87Order::less || order == X87Order::equal ? EdgeWindow::within : EdgeWindow::after;
}

// Both images have the same edge-plane, bounds and overlap providers after
// relocating their immutable operands. None accesses image-specific writable state.
void link_edges(Word current, Word next) {
    Word next_edge = 0;
    Word j = 0;
    if (field<Index>(next, edge_count) > 0) {
        next_edge = next + edge_start;
        field<std::uint8_t>(next_edge, 8) = 1;
    }
    if (field<Index>(current, edge_count) <= 0) return;
    Word i = 0;
    Word edge = current + edge_start;
    do {
        build_track_edge_planes_00512dea(reinterpret_cast<void*>(edge),
            reinterpret_cast<const void*>(current), reinterpret_cast<const void*>(next));
        field<std::uint8_t>(edge, 9) = 1;
        if (next_edge != 0) {
            for (;;) {
                const auto window = compare_edge_window(edge, next_edge);
                if (window == EdgeWindow::before) break;
                if (window == EdgeWindow::within) {
                    field<std::uint8_t>(edge, 9) = 0;
                    field<std::uint8_t>(next_edge, 8) = 0;
                }
                if (signed_word(++j) >= field<Index>(next, edge_count)) {
                    next_edge = 0;
                    break;
                }
                next_edge += edge_stride;
                field<std::uint8_t>(next_edge, 8) = 1;
            }
        }
        edge += edge_stride;
    } while (signed_word(++i) < field<Index>(current, edge_count));
}

struct Bounds {
    Word count;
    float x[8];
    float y[8];
};
static_assert(sizeof(Bounds) == 0x44 && offsetof(Bounds, y) == 0x24);

struct OverlapScratch {
    void* volatile allocation;
    volatile Word candidate_offset;
    volatile Word candidate;
    Bounds candidate_bounds;
    Bounds current_bounds;
};
static_assert(offsetof(OverlapScratch, candidate_bounds) == 0x0c &&
              offsetof(OverlapScratch, current_bounds) == 0x50);

__forceinline void publish_link(void* volatile& allocation, Word segment) {
    // Re-read the allocation slot after each store through it.
    const Word node = reinterpret_cast<Word>(allocation);
    field<Word>(node, 4) = field<Word>(segment, overlap_head);
    field<Word>(segment, overlap_head) = reinterpret_cast<Word>(allocation);
}
}

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
// Server 00511B9A..00511E74.
__declspec(noinline) void __cdecl build_track_links_00511b9a(std::int32_t index_arg) {
    const volatile Index& count_cell = track_segment_count_00bac990;
    auto* volatile& base_cell = track_segments_00bce7a4;
#else
// Main 0051208A..00512364.
__declspec(noinline) void __cdecl build_track_links_0051208a(std::int32_t index_arg) {
    const volatile Index& count_cell = track_segment_count_00bad920;
    auto* volatile& base_cell = track_segments_00bcf734;
#endif
    __asm__ volatile("" : : "m"(index_arg));
    const auto* home = reinterpret_cast<const volatile Word*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    const Index initial_count = count_cell;
    const Word initial_index = *home;
    const Word following_index = initial_index + 1u;
    const Word next_index = signed_word(following_index) < initial_count ? following_index : 0u;
    const Word base = reinterpret_cast<Word>(base_cell);
    const Word current = base + initial_index * segment_stride;
    const Word next = base + next_index * segment_stride;
    link_bands(current, next);
    link_edges(current, next);

    OverlapScratch scratch;
    build_track_bounds_005125ba(reinterpret_cast<const void*>(current), &scratch.current_bounds);
    const Word scan_origin = *home;
    auto count = count_cell;
    Word candidate_index = scan_origin + 1u;
    if (signed_word(candidate_index) >= count) return;

    Word gap = 1;
    Word offset = candidate_index * segment_stride;
    scratch.candidate_offset = offset;
    do {
        const Word distance = signed_word(gap) <= (count >> 1) ? gap : static_cast<Word>(count) - gap;
        if (signed_word(distance) > 2) {
            const Word candidate = reinterpret_cast<Word>(base_cell) + offset;
            scratch.candidate = candidate;
            build_track_bounds_005125ba(reinterpret_cast<const void*>(candidate), &scratch.candidate_bounds);
            if (track_bounds_overlap_0051236a(&scratch.current_bounds, &scratch.candidate_bounds)) {
                auto** output = const_cast<void**>(&scratch.allocation);
                scratch.allocation = nullptr;
                if (allocate_link(output)) {
                    field<Word>(reinterpret_cast<Word>(scratch.allocation), 0) = candidate_index;
                    publish_link(scratch.allocation, current);
                }
                // The second call uses the same slot, even on first-call failure.
                if (allocate_link(output)) {
                    const Word node = reinterpret_cast<Word>(scratch.allocation);
                    const Word reverse_index = *home;
                    const Word reverse_segment = scratch.candidate;
                    field<Word>(node, 0) = reverse_index;
                    publish_link(scratch.allocation, reverse_segment);
                }
            }
            count = count_cell;
        }
        offset = scratch.candidate_offset + segment_stride;
        ++candidate_index;
        ++gap;
        scratch.candidate_offset = offset;
    } while (signed_word(candidate_index) < count);
}

}

