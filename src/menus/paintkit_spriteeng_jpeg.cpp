#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <setjmp.h>

#pragma pack(push, 4)
extern "C" {
#include <jpeglib.h>
#include <jerror.h>
}
#pragma pack(pop)

namespace nr2003::paintkit::spriteeng {
namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

NR_ASSERT_LAYOUT_32((JPEG_LIB_VERSION == 61 && sizeof(jpeg_decompress_struct) == 0x1c8), "");
NR_ASSERT_LAYOUT_32((offsetof(jpeg_decompress_struct, dct_method) == 0x44), "");

struct DecodeError : jpeg_error_mgr {
    jmp_buf jump;
};

struct Decode {
    jpeg_decompress_struct jpeg{};
    jpeg_source_mgr source{};
    DecodeError error{};
};

extern "C" void failJpeg(j_common_ptr jpeg) {
    longjmp(static_cast<DecodeError*>(jpeg->err)->jump, 1);
}

extern "C" void keepMemorySource(j_decompress_ptr) {}

extern "C" boolean endOfMemorySource(j_decompress_ptr jpeg) {
    ERREXIT(jpeg, JERR_INPUT_EOF);
    return FALSE;
}

extern "C" void skipJpegBytes(j_decompress_ptr jpeg, long bytes) {
    if (bytes <= 0) return;
    auto& source = *jpeg->src;
    if (static_cast<unsigned long>(bytes) > source.bytes_in_buffer)
        ERREXIT(jpeg, JERR_INPUT_EOF);
    source.next_input_byte += bytes;
    source.bytes_in_buffer -= static_cast<unsigned long>(bytes);
}

bool readJpeg(Decode& state, const Byte* source, Word bytes, Word width, Word height, Word* output, bool alpha) {
    // 0x1000D2E0: decode directly from the bitmap's JPEG range.
    auto& jpeg = state.jpeg;
    jpeg.err = jpeg_std_error(&state.error);
    state.error.error_exit = failJpeg;
    if (setjmp(state.error.jump)) return false;
    jpeg_create_decompress(&jpeg);
    state.source = {source, bytes, keepMemorySource, endOfMemorySource, skipJpegBytes,
                    jpeg_resync_to_restart, keepMemorySource};
    jpeg.src = &state.source;
    if (jpeg_read_header(&jpeg, TRUE) != JPEG_HEADER_OK ||
        jpeg.image_width != width || jpeg.image_height != height) return false;
    jpeg.dct_method = JDCT_ISLOW;
    jpeg.dither_mode = JDITHER_NONE;
    if (!jpeg_start_decompress(&jpeg) || (jpeg.output_components != 1 && jpeg.output_components != 3)) return false;

    if (alpha) { // 0x10001360 -> 0x1000D1E0 / 0x1000D290
        const bool grayscale = jpeg.output_components == 1;
        auto row = jpeg.mem->alloc_sarray(reinterpret_cast<j_common_ptr>(&jpeg), JPOOL_IMAGE,
                                          width * jpeg.output_components, 1);
        for (Word y = 0; y < height; ++y) {
            if (jpeg_read_scanlines(&jpeg, row, 1) != 1) return false;
            const auto* samples = row[0];
            for (Word x = 0; x < width; ++x) {
                Word value;
                if (grayscale) value = samples[x];
                else {
                    const auto* rgb = samples + 3 * x;
                    value = (10u * rgb[0] + 18u * rgb[1] + 4u * rgb[2]) >> 5;
                }
                if (value < 8) value = 0;
                else if (value > 248) value = 255;
                *output = (*output & 0x00ffffff) | (value << 24);
                ++output;
            }
        }
        return jpeg_finish_decompress(&jpeg) == TRUE;
    }

    for (Word y = 0; y < height; ++y) {
        auto* row = output + y * width;
        auto* samples = reinterpret_cast<Byte*>(row);
        if (jpeg_read_scanlines(&jpeg, &samples, 1) != 1) return false;
        // 0x1000D250 / 0x1000D1A0: expand backwards so the samples can share the row buffer.
        for (Word x = width; x-- > 0;) {
            if (jpeg.output_components == 3) {
                const Byte* rgb = samples + 3 * x;
                row[x] = 0xff000000 | (static_cast<Word>(rgb[0]) << 16) |
                         (static_cast<Word>(rgb[1]) << 8) | rgb[2];
            } else {
                row[x] = 0xff000000 | (static_cast<Word>(samples[x]) * 0x010101);
            }
        }
    }
    return jpeg_finish_decompress(&jpeg) == TRUE;
}

} // namespace

bool unpackJpegBitmap(const std::uint8_t* source, std::uint32_t bytes, std::uint32_t width,
                      std::uint32_t height, std::uint32_t* output, bool alpha) {
    Decode state;
    const bool read = readJpeg(state, source, bytes, width, height, output, alpha);
    jpeg_destroy_decompress(&state.jpeg);
    return read;
}

} // namespace nr2003::paintkit::spriteeng
