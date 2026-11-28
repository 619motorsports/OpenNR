#include "bink_yuv_setup.h"

#include <windows.h>
#include <intrin.h>

#include <cstddef>
#include <cstring>

namespace bink {

static_assert(sizeof(void*) == 4);
static_assert(sizeof(YuvChannelWindows) == 0xc00);

std::uint32_t yuv_chroma_and_clip_30045ce8[YuvChromaTables::word_count + 3 * 256];
std::uint32_t yuv_chroma_original_30049118[YuvChromaTables::word_count];
YuvSignedWords yuv_luma_3004b538;
YuvWords yuv_luma_byte_offsets_300458d8;
const std::uint32_t* yuv_clip_for_luma_3004b118[256];

YuvWords yuv_gray_pixel_30048904;
YuvWords yuv_gray_rgb24_30048d04;
YuvWords yuv_gray_pixel_pair_3004d57c;
YuvWords yuv_high_nibble_3004d168;
YuvChannelWindows yuv_blue_30044c7c, yuv_green_30043454, yuv_red_30044068;
YuvChannelWindows yuv_blue_high_30041c34, yuv_green_high_3004d97c, yuv_red_high_3004b948;
YuvChannelWindows yuv_blue_pair_30042844, yuv_green_pair_3004e58c, yuv_red_pair_3004c558;

std::uint64_t yuv_left_shifts_3004f1a0[3];
std::uint64_t yuv_right_shifts_3004f1b8[3];
const std::uint64_t yuv_luma_bias_3003e8a8 = 0x0010001000100010ULL;
const std::uint64_t yuv_luma_scale_3003e8b0 = 0x4a854a854a854a85ULL;
const std::uint64_t yuv_clip_bias_3003e8b8 = 0x7f007f007f007f00ULL;
std::uint64_t yuv_packed_mask_3003e8c0 = 0x0421042104210421ULL;
std::uint64_t yuv_packed_scale_3003e8c8 = 0x4a854a854a854a85ULL;
std::uint64_t yuv_packed_clip_3003e8d0 = 0x7f007f007f007f00ULL;
std::int32_t yuv_timestamp_status_3004f1d0;
std::uint32_t yuv_prefix_timestamp_30049104;
std::int32_t yuv_mmx_available_30041c30;
std::int32_t yuv_chroma_swapped_3004f1d4;

// 3000e000: both packed and RGB drivers share this active table.
void select_yuv_chroma(std::uint32_t flags) {
    const std::int32_t swapped = (flags & 0x10000) != 0;
    if (yuv_chroma_swapped_3004f1d4 == swapped) return;
    yuv_chroma_swapped_3004f1d4 = swapped;
    auto* const active = yuv_chroma_and_clip_30045ce8;
    const auto* const original = yuv_chroma_original_30049118;
    if (!swapped) {
        std::memcpy(active, original, sizeof(yuv_chroma_original_30049118));
        return;
    }
    for (unsigned window = 0; window != 8; ++window)
        std::memcpy(active + 256 * window, original + 256 * (window ^ 3), 256 * sizeof(*active));
}

namespace {

std::int32_t yuv_format_3003db90 = -1;
std::int32_t yuv_tables_ready_3004f1e4;

// 3000c5a0: the probe discards the timestamp and catches processor exceptions.
void probe_timestamp() {
    yuv_timestamp_status_3004f1d0 = -1;
    __try {
        __asm rdtsc
        yuv_timestamp_status_3004f1d0 = 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        yuv_timestamp_status_3004f1d0 = -1;
    }
}

// 3001e070: restore the original ID flag before querying CPUID leaf 1.
std::int32_t probe_mmx() {
    std::uint32_t changed;
    __asm {
        pushfd
        pop eax
        mov ecx, eax
        xor eax, 0x200000
        push eax
        popfd
        pushfd
        pop eax
        push ecx
        popfd
        xor eax, ecx
        mov changed, eax
    }
    if (changed == 0) return 0;
    int registers[4];
    __cpuid(registers, 1);
    return (registers[3] >> 23) & 1;
}

constexpr std::uint32_t repeat_word(std::uint32_t word) {
    return (word << 16) + word;
}

constexpr std::uint64_t repeat_dword(std::uint32_t word) {
    return (static_cast<std::uint64_t>(word) << 32) | word;
}

// 3000bef3: the signed divisions truncate toward zero, including negative chroma.
void build_common_tables() {
    auto* const chroma = yuv_chroma_and_clip_30045ce8;
    const auto store_chroma = [chroma](YuvChromaTables::Window scalar, YuvChromaTables::Window pair,
                                  std::int32_t i, std::int32_t term) {
        chroma[256 * scalar + i] = static_cast<std::uint32_t>(term);
        chroma[256 * pair + i] = repeat_word(static_cast<std::uint16_t>(term));
    };
    for (std::int32_t i = 0; i != 256; ++i) {
        const std::int32_t luma = ((i <= 16 ? 0 : i >= 235 ? 219 : i - 16) * 0x950a) / 0x8000;
        yuv_luma_3004b538[i] = luma;
        yuv_luma_byte_offsets_300458d8[i] = static_cast<std::uint32_t>(4 * luma);
        const std::int32_t delta = i - 128;
        store_chroma(YuvChromaTables::green_v, YuvChromaTables::green_v_pair, i, (-0x680f * delta) / 0x8000);
        store_chroma(YuvChromaTables::green_u, YuvChromaTables::green_u_pair, i, (-0x3225 * delta) / 0x8000);
        store_chroma(YuvChromaTables::red_v, YuvChromaTables::red_v_pair, i, (0xcc4b * delta) / 0x8000);
        store_chroma(YuvChromaTables::blue_u, YuvChromaTables::blue_u_pair, i, (0x10235 * delta) / 0x8000);
    }

    // 3000c029: each pointer is biased into the middle window by scaled luma.
    auto* const clip_30047ce8 = chroma + YuvChromaTables::word_count;
    for (std::int32_t i = 0; i != 256; ++i) {
        clip_30047ce8[i] = 0;
        clip_30047ce8[256 + i] = i;
        clip_30047ce8[512 + i] = 255;
        yuv_clip_for_luma_3004b118[i] = clip_30047ce8 + 256 + yuv_luma_3004b538[i];
    }

    // 3000c063: 3000e000 restores this copy or swaps U and V from it.
    std::memcpy(yuv_chroma_original_30049118, chroma, sizeof(yuv_chroma_original_30049118));
    yuv_tables_ready_3004f1e4 = 1;
}

struct Channel {
    std::uint32_t bits;
    std::uint32_t left_shift;

    std::uint32_t right_shift() const { return 8 - bits; }
    std::uint32_t mask() const { return ((1u << bits) - 1) << left_shift; }
    std::uint32_t pack(std::uint32_t value) const { return (value >> right_shift()) << left_shift; }
};

void set_packed_constants(std::uint32_t mask, std::uint32_t scale, std::uint32_t clip) {
    yuv_packed_mask_3003e8c0 = repeat_dword(mask);
    yuv_packed_scale_3003e8c8 = repeat_dword(scale);
    yuv_packed_clip_3003e8d0 = repeat_dword(clip);
}

void write_channel(YuvChannelWindows& scalar, YuvChannelWindows& high, YuvChannelWindows& pair,
    std::uint32_t i, std::uint32_t value, std::uint32_t mask) {
    scalar.words[i] = high.words[i] = pair.words[i] = 0;
    scalar.words[256 + i] = value;
    scalar.words[512 + i] = mask;
    high.words[256 + i] = value << 16;
    high.words[512 + i] = mask << 16;
    pair.words[256 + i] = repeat_word(value);
    pair.words[512 + i] = repeat_word(mask);
}

// 3000c0a5: formats outside 7 through 12 use zero-width channels and leave
// the previous packed constants in place.
void build_format_tables(std::int32_t format) {
    Channel blue{0, 0}, green{0, 0}, red{0, 0};
    switch (format) {
    case 7:
        blue = {4, 0}; green = {4, 4}; red = {4, 8};
        set_packed_constants(0x01110111, 0x12a112a1, 0x7ff07ff0);
        break;
    case 8:
    case 9:
        blue = {5, 0}; green = {5, 5}; red = {5, 10};
        set_packed_constants(0x04210421, 0x25422542, 0x7fe07fe0);
        break;
    case 10:
        blue = {5, 0}; green = {6, 5}; red = {5, 11};
        set_packed_constants(0x08410841, 0x25422542, 0x7fe07fe0);
        break;
    case 11:
        blue = {6, 0}; green = {5, 6}; red = {5, 11};
        set_packed_constants(0x08420842, 0x25422542, 0x7fe07fe0);
        break;
    case 12:
        blue = {6, 0}; green = {6, 6}; red = {4, 12};
        set_packed_constants(0x11041104, 0x12a112a1, 0x7ff07ff0);
        break;
    }

    yuv_left_shifts_3004f1a0[0] = blue.left_shift;
    yuv_left_shifts_3004f1a0[1] = green.left_shift;
    yuv_left_shifts_3004f1a0[2] = red.left_shift;
    yuv_right_shifts_3004f1b8[0] = blue.right_shift();
    yuv_right_shifts_3004f1b8[1] = green.right_shift();
    yuv_right_shifts_3004f1b8[2] = red.right_shift();

    const auto blue_mask = blue.mask();
    const auto green_mask = green.mask();
    const auto red_mask = red.mask();
    // 3000c309: -0xff0 + 0xff*i is scaled by signed division by 219.
    for (std::uint32_t i = 0; i != 256; ++i) {
        const std::int32_t scaled = (static_cast<std::int32_t>(i) - 16) * 255;
        const std::uint32_t gray = scaled <= 0 ? 0 : scaled >= 0xda25 ? 255 : scaled / 219;
        const std::uint32_t pixel = blue.pack(gray) | green.pack(gray) | red.pack(gray);
        yuv_gray_pixel_30048904[i] = pixel;
        yuv_gray_pixel_pair_3004d57c[i] = (pixel << 16) | pixel;
        yuv_gray_rgb24_30048d04[i] = gray * 0x010101u;
        yuv_high_nibble_3004d168[i] = (i & 0xf0u) << 8;
        write_channel(yuv_blue_30044c7c, yuv_blue_high_30041c34, yuv_blue_pair_30042844,
            i, blue.pack(i), blue_mask);
        write_channel(yuv_green_30043454, yuv_green_high_3004d97c, yuv_green_pair_3004e58c,
            i, green.pack(i), green_mask);
        write_channel(yuv_red_30044068, yuv_red_high_3004b948, yuv_red_pair_3004c558,
            i, red.pack(i), red_mask);
    }
}

} // namespace
} // namespace bink

// 3000bed0
extern "C" std::uint32_t __stdcall YUV_init(std::int32_t format) {
    using namespace bink;
    if (yuv_timestamp_status_3004f1d0 == 0) probe_timestamp();
    if (yuv_tables_ready_3004f1e4 == 0) build_common_tables();
    yuv_mmx_available_30041c30 = probe_mmx();
    if (format == yuv_format_3003db90 || format == -1) return static_cast<std::uint32_t>(format);
    yuv_format_3003db90 = format;
    build_format_tables(format);
    return 0xef10;
}
