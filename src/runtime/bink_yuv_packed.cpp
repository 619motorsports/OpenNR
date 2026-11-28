#include "bink_yuv_interpolation.h"
#include "bink_yuv_setup.h"

#include <cstdint>
#include <cstring>
#include <intrin.h>

// The shared driver selects a separate scratch-row interpolator in these modes.
// Providers receive the already adjusted rectangle for the unmasked route.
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
