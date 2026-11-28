#pragma once

#include <cstddef>
#include <cstdint>

namespace bink {

using YuvWords = std::uint32_t[256];
using YuvSignedWords = std::int32_t[256];

// Setup writes three contiguous windows: zero, value, then mask. A signed
// offset from the middle window can reach either neighbor.
struct YuvChannelWindows {
    std::uint32_t words[3 * 256];
    const std::uint32_t* middle() const { return words + 256; }
};

// Blue indices -258 and -257 read the zero-filled gaps before the scalar
// and paired groups in stock. Those gaps are outside the declared windows.

// Scalar consumers add luma to a signed chroma term before clipping. Packed
// consumers use two copies of each signed 16-bit term. The clip window follows
// the active chroma words: its lowest blue indices can reach red_v_pair.
struct YuvChromaTables {
    enum Window { blue_u, green_v, green_u, red_v, blue_u_pair, green_v_pair, green_u_pair, red_v_pair };
    static constexpr std::size_t word_count = 8 * 256;
};

extern std::uint32_t yuv_chroma_and_clip_30045ce8[YuvChromaTables::word_count + 3 * 256];
extern std::uint32_t yuv_chroma_original_30049118[YuvChromaTables::word_count];
extern YuvSignedWords yuv_luma_3004b538;
extern YuvWords yuv_luma_byte_offsets_300458d8;
extern const std::uint32_t* yuv_clip_for_luma_3004b118[256];

extern YuvWords yuv_gray_pixel_30048904;
extern YuvWords yuv_gray_rgb24_30048d04;
extern YuvWords yuv_gray_pixel_pair_3004d57c;
extern YuvWords yuv_high_nibble_3004d168;
extern YuvChannelWindows yuv_blue_30044c7c, yuv_green_30043454, yuv_red_30044068;
extern YuvChannelWindows yuv_blue_high_30041c34, yuv_green_high_3004d97c, yuv_red_high_3004b948;
extern YuvChannelWindows yuv_blue_pair_30042844, yuv_green_pair_3004e58c, yuv_red_pair_3004c558;

// MMX consumes each shift as a complete 64-bit count.
extern std::uint64_t yuv_left_shifts_3004f1a0[3];
extern std::uint64_t yuv_right_shifts_3004f1b8[3];
extern const std::uint64_t yuv_luma_bias_3003e8a8, yuv_luma_scale_3003e8b0, yuv_clip_bias_3003e8b8;
extern std::uint64_t yuv_packed_mask_3003e8c0, yuv_packed_scale_3003e8c8, yuv_packed_clip_3003e8d0;
extern std::int32_t yuv_timestamp_status_3004f1d0, yuv_mmx_available_30041c30;
extern std::uint32_t yuv_prefix_timestamp_30049104;
extern std::int32_t yuv_chroma_swapped_3004f1d4;

void select_yuv_chroma(std::uint32_t flags);

} // namespace bink

extern "C" std::uint32_t __stdcall YUV_init(std::int32_t format);
