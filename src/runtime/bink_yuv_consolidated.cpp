#include "bink_yuv_setup.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <cstring>
#include "bink_yuv_interpolation.h"
#include <cstdint>

// === src/runtime/bink_yuv_setup.cpp ===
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
        (void)__rdtsc();
        yuv_timestamp_status_3004f1d0 = 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        yuv_timestamp_status_3004f1d0 = -1;
    }
}

// 3001e070: restore the original ID flag before querying CPUID leaf 1.
std::int32_t probe_mmx() {
    const unsigned int original = __readeflags();
    __writeeflags(original ^ 0x200000u);
    const unsigned int toggled = __readeflags();
    __writeeflags(original);
    if ((toggled ^ original) == 0u) return 0;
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

// === src/runtime/bink_yuv_packed.cpp ===
extern "C" void __cdecl BinkNativeYuvPackedInterpolated(
    std::uint32_t uyvy, std::uint8_t* dst, std::uint32_t dx, std::uint32_t dy,
    std::int32_t dstPitch, const std::uint8_t* src, std::uint32_t sx, std::uint32_t sy,
    std::uint32_t width, std::uint32_t height, std::uint32_t srcPitch,
    std::uint32_t srcHeight, std::uint32_t flags);
extern "C" void __cdecl BinkNativeYuvPackedInterpolatedMask(
    std::uint32_t uyvy, std::uint8_t* dst, std::uint32_t dx, std::uint32_t dy,
    std::int32_t dstPitch, const std::uint8_t* mask, std::uint32_t maskPitch,
    const std::uint8_t* src, std::uint32_t width, std::uint32_t height,
    std::uint32_t srcPitch, std::uint32_t srcHeight, std::uint32_t flags);

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

constexpr Word swapChroma = 0x10000;
constexpr Word neutralChroma = 0x20000;
constexpr Word disableMmx = 0x40000;
constexpr Word modeMask = 0x70000000;
constexpr Word interpolateY = 0x10000000;
constexpr Word skipY = 0x20000000;
constexpr Word doubleX = 0x30000000;
constexpr Word doubleXInterpolateY = 0x40000000;
constexpr Word doubleXSkipY = 0x50000000;
constexpr Word field = 0x60000000;

struct Axis {
    Word dst;
    Word src;
    Word length;

    void round_inward() {
        if ((dst | src) & 1) --length;
        dst += dst & 1;
        src += src & 1;
        length &= ~Word{1};
    }
};

bool interpolated(Word mode) {
    return mode == interpolateY || mode == doubleXInterpolateY;
}

std::int32_t displacement(Word offset) {
    return static_cast<std::int32_t>(offset);
}

struct PackedRows {
    Byte* dst;
    const Byte* src;
    Word uBase;
    Word vBase;
    Word pixelBytes;
    bool uyvy;
    bool neutral;

    PackedRows(Byte* output, const Byte* input, Word pitch, Word height, Word flags, bool uyvy)
        : dst(output), src(input), uBase(pitch * height + (pitch >> 1) * (height >> 1)),
          vBase(pitch * height), pixelBytes((flags & modeMask) == doubleX ||
                                            (flags & modeMask) == doubleXSkipY ? 4 : 2),
          uyvy(uyvy), neutral((flags & neutralChroma) != 0) {
        if (flags & swapChroma) {
            const Word first = vBase;
            vBase = uBase;
            uBase = first;
        }
    }

    void row(Word out, Word in, Word chroma, Word pixels) const {
        if (!pixels) return;
        auto* output = dst + displacement(out);
        const auto* input = src + displacement(in);
        for (Word x = 0; x < pixels; x += 2) {
            const Byte u = neutral ? 0x80 : src[displacement(uBase + chroma + x / 2)];
            const Byte v = neutral ? 0x80 : src[displacement(vBase + chroma + x / 2)];
            const Byte y0 = input[x];
            const Byte y1 = input[x + 1];
            if (pixelBytes == 4) {
                pair(output, y0, y0, u, v);
                pair(output + 4, y1, y1, u, v);
            } else {
                pair(output, y0, y1, u, v);
            }
            output += 2 * pixelBytes;
        }
    }

    void pair(Byte* output, Byte y0, Byte y1, Byte u, Byte v) const {
        output[0] = uyvy ? u : y0;
        output[1] = uyvy ? y0 : u;
        output[2] = uyvy ? v : y1;
        output[3] = uyvy ? y1 : v;
    }
};

// The native driver benchmarks two leading-edge sizes; both bulk kernels
// interleave the same samples, but the scalar edge rounds separately.
struct EdgeTiming {
    Word choice;

    void begin(Word height) {
        if ((choice & 1) && choice <= 0x2000) choice += 4 * height;
        else if ((choice & 1) || choice == 0) choice = 0x80;
    }

    Word prefix(Word parity, Word alignment) {
        if (alignment != parity && bink::yuv_timestamp_status_3004f1d0 == 1) {
            if (!(choice & 1)) {
                choice |= 4;
                bink::yuv_prefix_timestamp_30049104 = static_cast<Word>(__rdtsc());
            }
            return choice & 2 ? alignment : parity;
        }
        return parity;
    }

    void finish() {
        if (!(choice & 4)) return;
        const Word elapsed = static_cast<Word>(__rdtsc()) - bink::yuv_prefix_timestamp_30049104;
        bink::yuv_prefix_timestamp_30049104 = elapsed;
        if (!(choice & 2)) {
            choice = (elapsed << 8) | (choice & 0xfd) | 2;
            return;
        }
        const Word step = (choice >> 3) & 31;
        if (elapsed < (choice >> 8)) choice = step == 0 ? 3 : (8 * step - 1) & 0xf8;
        else choice = step == 31 ? 1 : (8 * step + 8) & 0xf8;
    }
};

// Table +84/+8c (scalar), +88/+90 (MMX); horizontal double uses +94..+a0.
EdgeTiming edgeTiming[2][2][2][2];

// 3000dbc0, with the original packed table selected by uyvy.
void blit_packed(bool uyvy, Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
                 const Byte* src, Word sx, Word sy, Word width, Word height,
                 Word srcPitch, Word srcHeight, Word flags) {
    const Word mode = flags & modeMask;
    bink::select_yuv_chroma(flags);
    if (interpolated(mode)) {
        BinkNativeYuvPackedInterpolated(uyvy, dst, dx, dy, dstPitch, src, sx, sy,
                                         width, height, srcPitch, srcHeight, flags);
        return;
    }
    Word pitch = static_cast<Word>(dstPitch);
    if (mode == field) {
        height >>= 1;
        sy >>= 1;
        srcHeight >>= 1;
        srcPitch *= 2;
        dy *= 2;
    }
    const Word baseAdjust = (reinterpret_cast<std::uintptr_t>(dst) & 3) == 2 ? 2 : 0;
    dx += baseAdjust / 2;
    Word out = dy * pitch + 2 * dx - baseAdjust;
    if (mode == skipY || mode == doubleXSkipY || mode == field) pitch *= 2;

    const PackedRows rows(dst, src, srcPitch, srcHeight, flags, uyvy);
    Word in = sy * srcPitch + sx;
    Word chroma = (sy >> 1) * (srcPitch >> 1) + (sx >> 1);
    const Word inRest = srcPitch - width;
    const Word outRest = pitch - rows.pixelBytes * width;
    const Word chromaRest = (srcPitch >> 1) - (width >> 1) - ((width & sx) & 1);
    const Word last = sy + height - 1;
    const auto before_last = [&] { return displacement(sy) < displacement(last); };
    const auto through_last = [&] { return displacement(sy) <= displacement(last); };
    const Word evenWidth = width & ~Word{1};
    if ((sy & 1) && through_last()) {
        rows.row(out, in, chroma, evenWidth);
        out += rows.pixelBytes * evenWidth + outRest;
        in += evenWidth + inRest;
        chroma += (rows.neutral ? 0 : evenWidth / 2) + chromaRest;
        ++sy;
    }

    const bool mmx = bink::yuv_mmx_available_30041c30 != 0 && !(flags & disableMmx);
    auto& timing = edgeTiming[uyvy][rows.pixelBytes == 4][mmx][rows.neutral];
    timing.begin(height);
    const Word alignment = width < ((0 - dx) & 3) ? width : (0 - dx) & 3;
    const Word parity = width < (sx & 1) ? width : sx & 1;
    const Word bulkWidth = mmx && !rows.neutral ? 8 : 4;
    while (before_last()) {
        const Word prefix = timing.prefix(parity, alignment);
        const Word bulk = (width - prefix) & ~(bulkWidth - 1);
        const Word suffix = width - prefix - bulk;
        Word consumed = 0;
        const Word chunks[] = {prefix, bulk, suffix};
        for (const Word count : chunks) {
            if (!count) continue;
            const Word rounded = (count + 1) & ~Word{1};
            const Word uv = chroma + (rows.neutral ? 0 : consumed / 2);
            rows.row(out + rows.pixelBytes * consumed, in + consumed, uv, rounded);
            rows.row(out + pitch + rows.pixelBytes * consumed, in + srcPitch + consumed, uv, rounded);
            consumed += rounded;
        }
        timing.finish();
        in += srcPitch + consumed + inRest;
        out += pitch + rows.pixelBytes * consumed + outRest;
        chroma += (rows.neutral ? 0 : consumed / 2) + chromaRest;
        sy += 2;
    }
    if (through_last()) rows.row(out, in, chroma, evenWidth);
}

void whole_packed(bool uyvy, Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
                  const Byte* src, Word sx, Word sy, Word width, Word height,
                  Word srcPitch, Word srcHeight, Word flags) {
    if ((reinterpret_cast<std::uintptr_t>(dst) & 3) == 2) {
        dst = reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(dst) - 2);
        ++dx;
    }
    Axis horizontal{dx, sx, width};
    horizontal.round_inward();
    blit_packed(uyvy, dst, horizontal.dst, dy, dstPitch, src, horizontal.src, sy,
                horizontal.length, height, srcPitch, srcHeight, flags);
}

// 300168a0: mask cells enable a 16x16 block, not individual pixels.
void masked_packed(bool uyvy, Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
                   const Byte* mask, Word maskPitch, const Byte* src, Word width,
                   Word height, Word srcPitch, Word srcHeight, Word flags) {
    const Word mode = flags & modeMask;
    bink::select_yuv_chroma(flags);
    if (interpolated(mode)) {
        BinkNativeYuvPackedInterpolatedMask(uyvy, dst, dx, dy, dstPitch, mask, maskPitch,
                                             src, width, height, srcPitch, srcHeight, flags);
        return;
    }
    const Word originalHeight = height;
    const Word originalSrcHeight = srcHeight;
    const Word originalSrcPitch = srcPitch;
    const Word otherMaskRow = mode == field ? maskPitch : 0;
    Word pitch = static_cast<Word>(dstPitch);
    const Word origin = dy * pitch + 2 * dx;
    if (mode == field) {
        height >>= 1;
        srcHeight >>= 1;
        srcPitch *= 2;
        maskPitch *= 2;
    }
    if (mode == field || mode == skipY || mode == doubleXSkipY) pitch *= 2;

    const PackedRows rows(dst, src, srcPitch, srcHeight, flags, uyvy);
    const Word blockWidth = width & ~Word{15};
    const Word blockHeight = height & ~Word{15};
    const Word horizontalScale = rows.pixelBytes / 2;
    for (Word y = 0; y < blockHeight; y += 16, mask += maskPitch) {
        for (Word x = 0; x < blockWidth; x += 16) {
            const Word cell = x / 16;
            if (!(mask[cell] || (otherMaskRow && mask[cell + otherMaskRow]))) continue;
            for (Word line = y; line < y + 16; ++line)
                rows.row(origin + line * pitch + x * rows.pixelBytes, line * srcPitch + x,
                         (line / 2) * (srcPitch >> 1) + x / 2, 16);
        }
    }
    // The right and bottom fragments call the shared driver without a mask.
    if (width != blockWidth)
        blit_packed(uyvy, dst, dx + blockWidth * horizontalScale, dy, dstPitch,
                    src, blockWidth, 0, width - blockWidth, originalHeight,
                    originalSrcPitch, originalSrcHeight, flags);
    if (height != blockHeight) {
        const Word sourceY = static_cast<Word>(std::uint64_t{blockHeight} * originalHeight / height);
        const Word destinationY = static_cast<Word>(std::uint64_t{sourceY} * (originalSrcPitch * pitch) /
                                                   (static_cast<Word>(dstPitch) * srcPitch));
        blit_packed(uyvy, dst, dx, dy + destinationY, dstPitch, src, 0, sourceY, width,
                    originalHeight - sourceY, originalSrcPitch, originalSrcHeight, flags);
    }
}

void planar_rows(Byte* dst, Word out, Word outPitch, const Byte* src, Word in,
                 Word inPitch, Word width, Word height, bool neutral) {
    if (!width) return;
    for (Word row = 0; row < height; ++row, out += outPitch, in += inPitch) {
        if (neutral) std::memset(dst + displacement(out), 0x80, width);
        else std::memcpy(dst + displacement(out), src + displacement(in), width);
    }
}

} // namespace

namespace bink {

std::uint32_t& packed_yuv_prefix_history(bool uyvy, bool doubleX, bool neutral, bool mmx) {
    return edgeTiming[uyvy][doubleX][mmx][neutral].choice;
}

} // namespace bink

extern "C" std::int32_t __stdcall YUV_blit_YUY2(Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
    const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch,
    Word srcHeight, Word flags) {
    whole_packed(false, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" std::int32_t __stdcall YUV_blit_UYVY(Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
    const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch,
    Word srcHeight, Word flags) {
    whole_packed(true, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" void __stdcall YUV_blit_YV12(Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
    Word dstHeight, const Byte* src, Word sx, Word sy, Word width, Word height,
    Word srcPitch, Word srcHeight, Word flags) {
    Axis x{dx, sx, width};
    Axis y{dy, sy, height};
    x.round_inward();
    y.round_inward();
    const Word pitch = static_cast<Word>(dstPitch);
    planar_rows(dst, y.dst * pitch + x.dst, pitch, src, y.src * srcPitch + x.src,
                srcPitch, x.length, y.length, false);

    const Word dstChromaPitch = pitch >> 1;
    const Word srcChromaPitch = srcPitch >> 1;
    const Word dstPlaneSpan = dstChromaPitch * dstHeight;
    const Word srcPlaneSpan = srcChromaPitch * srcHeight;
    const Word srcLumaSpan = srcPitch * srcHeight;
    const Word out = (y.dst >> 1) * dstChromaPitch + (x.dst >> 1);
    const Word in = (y.src >> 1) * srcChromaPitch + (x.src >> 1);
    const bool swapped = (flags & swapChroma) != 0;
    const bool neutral = (flags & neutralChroma) != 0;
    const Word first = srcLumaSpan + (swapped ? srcLumaSpan >> 2 : 0);
    const Word second = 2 * srcPlaneSpan + (swapped ? 0 : srcPlaneSpan >> 1);
    planar_rows(dst, pitch * dstHeight + out, dstChromaPitch, src, first + in, srcChromaPitch,
                x.length >> 1, y.length >> 1, neutral);
    planar_rows(dst, 2 * dstPlaneSpan + (dstPlaneSpan >> 1) + out, dstChromaPitch, src, second + in, srcChromaPitch,
                x.length >> 1, y.length >> 1, neutral);
}

extern "C" std::int32_t __stdcall YUV_blit_YUY2_mask(Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
    const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height,
    Word srcPitch, Word srcHeight, Word flags) {
    masked_packed(false, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height,
                  srcPitch, srcHeight, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" std::int32_t __stdcall YUV_blit_UYVY_mask(Byte* dst, Word dx, Word dy, std::int32_t dstPitch,
    const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height,
    Word srcPitch, Word srcHeight, Word flags) {
    masked_packed(true, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height,
                  srcPitch, srcHeight, flags);
    return bink::yuv_mmx_available_30041c30;
}
