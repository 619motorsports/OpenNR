#include "../platform/msvc_alias.h"
#include "paintkit_sprstuff_images.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <memory>
#include <new>
#include <setjmp.h>

#pragma pack(push, 4)
extern "C" {
#include <jpeglib.h>
#include <jerror.h>
}
#pragma pack(pop)

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr Word maxFileBytes = 0x7fffffff;
constexpr Word bmpBase = 1000;
constexpr Word tgaBase = 2000;
constexpr Word grayscaleJpeg = 0xbc0;
constexpr Word colorJpeg = 0xbd0;
constexpr Word tgaHeaderBytes = 18;
constexpr char tgaSignature[] = "TRUEVISION-XFILE.";
NR_ASSERT_LAYOUT_32((sizeof(tgaSignature) == 18), "");

struct Bytes {
    const Byte* data;
    Word count;

    bool has(Word offset, Word length) const { return offset <= count && length <= count - offset; }
};

Word load16(const Byte* p) { return p[0] | (static_cast<Word>(p[1]) << 8); }
Word load32(const Byte* p) {
    Word value;
    std::memcpy(&value, p, sizeof(value));
    return value;
}
void store16(Byte* p, Word value) {
    p[0] = static_cast<Byte>(value);
    p[1] = static_cast<Byte>(value >> 8);
}
void store32(Byte* p, Word value) { std::memcpy(p, &value, sizeof(value)); }

Word transfer(Host& host, Word command, Word name, const void* data, Word bytes) {
    struct {
        play50::Packet header;
        Word name, offset;
        const void* data;
        Word count;
    } packet{{0x1c, command, 4}, name, 0, data, bytes};
    NR_ASSERT_LAYOUT_32((sizeof(packet) == 0x1c), "");
    return host.vtable->send(&host, &packet.header);
}

struct Image {
    Word tag = 0;
    Word width = 0;
    Word height = 0;
};

bool bitmapTag(Word tag) { return tag > bmpBase && tag <= bmpBase + 32; }
bool targaTag(Word tag) { return tag > tgaBase && tag <= tgaBase + 32; }

// 100011D0, 10001220 and 100013D0: the palette occupies complete words before bfOffBits.
Image probeBmp(Bytes file) {
    const auto* p = file.data;
    if (!file.has(0, 18) || load16(p) != 0x4d42) return {};
    const Word dib = load32(p + 14);
    if ((dib != 40 && dib != 108) || !file.has(14, dib)) return {};
    const Word paletteStart = 14 + dib;
    const Word pixelOffset = load32(p + 10);
    if (pixelOffset < paletteStart || !file.has(paletteStart, (pixelOffset - paletteStart) & ~3u)) return {};
    const Int height = static_cast<Int>(load32(p + 22));
    const Word bits = load16(p + 28);
    switch (bits) {
    case 1: case 4: case 8: case 16: case 24: case 32:
        return {bmpBase + bits, load32(p + 18), height < 0 ? 0u - static_cast<Word>(height) : static_cast<Word>(height)};
    default:
        return {};
    }
}

bool decodeBmp(Bytes file, const Image& image, Byte* output) {
    const auto* p = file.data;
    const Word bits = image.tag - bmpBase;
    // The native BI_RLE8 entry (100017A0) returns failure. Other compression modes fail too.
    if (load32(p + 30) != 0) return false;
    const Word paletteStart = 14 + load32(p + 14);
    const Word colors = (load32(p + 10) - paletteStart) / 4;
    const Word start = paletteStart + colors * 4;
    const auto rowBits = static_cast<std::uint64_t>(image.width) * bits;
    const auto stride = (rowBits / 8 + 3) & ~std::uint64_t{3};
    if (stride < (rowBits + 7) / 8 || stride * image.height > file.count - start) return false;
    const bool bottomUp = static_cast<Int>(load32(p + 22)) >= 0;
    for (Word y = 0; y < image.height; ++y) {
        const auto* row = p + start + (bottomUp ? image.height - y - 1 : y) * static_cast<Word>(stride);
        if (bits == 32) {
            const Word rowBytes = image.width * 4;
            std::memcpy(output, row, rowBytes);
            output += rowBytes;
            continue;
        }
        for (Word x = 0; x < image.width; ++x, output += 4) {
            if (bits == 24) {
                std::memcpy(output, row + x * 3, 3);
                output[3] = 255;
            } else if (bits == 16) {
                const Word value = load16(row + x * 2);
                for (Word c = 0; c < 3; ++c) output[c] = static_cast<Byte>(((value >> (c * 5)) & 31) * 255 / 31);
                output[3] = 0;
            } else {
                const Word perByte = 8 / bits;
                const Word index = (row[x / perByte] >> (8 - bits * (x % perByte + 1))) & ((1u << bits) - 1);
                if (colors && index >= colors) return false;
                store32(output, colors ? load32(p + paletteStart + index * 4) | 0xff000000 : 0);
            }
        }
    }
    return true;
}

// 10023930 checks the header only, even when the image data is missing.
Image probeTga(Bytes file) {
    const auto* p = file.data;
    if (!file.has(0, tgaHeaderBytes) || (p[2] & 0xf4) || load16(p + 3) + load16(p + 5) > 256) return {};
    const Byte depth = p[7];
    if (depth != 0 && depth != 15 && depth != 16 && depth != 24 && depth != 32) return {};
    const Byte bits = p[16];
    if (bits != 8 && bits != 16 && bits != 24 && bits != 32) return {};
    return {tgaBase + bits, load16(p + 12), load16(p + 14)};
}

void readTgaDeveloperData(Bytes file, Word* data) {
    if (!data) return;
    const auto* p = file.data;
    const Word footer = file.count >= 26 ? file.count - 26 : 0;
    if (file.count >= 26 && std::memcmp(p + footer + 8, tgaSignature, sizeof(tgaSignature)) == 0) {
        const Word directory = load32(p + footer + 4);
        if (directory && file.has(directory, 2) && static_cast<std::int16_t>(load16(p + directory)) > 0 &&
            file.has(directory + 2, 10)) {
            // Native uses only the first tag, and reads its data in place of using the stored offset.
            if (load16(p + directory + 2) == 0x414d) {
                const Word payload = directory + 12;
                const Word bytes = load32(p + directory + 8);
                if (file.has(payload, bytes)) {
                    const Word capacity = (*data << 2);
                    const Word copied = static_cast<Int>(capacity) < 0 ? 0 : (std::min)(capacity, bytes);
                    std::memcpy(data + 1, p + payload, copied);
                    *data = (bytes + 3) / 4;
                }
            }
            return;
        }
    }
    *data = 0;
}

bool decodeTga(Bytes file, const Image& image, Byte* output) {
    const auto* p = file.data;
    Word cursor = tgaHeaderBytes + p[0];
    const Word count = load16(p + 5);
    const Word mapBytes = (p[7] + 7u) / 8;
    if (!file.has(cursor, count * mapBytes)) return false;
    const Word bytesPerPixel = (image.tag - tgaBase) / 8;
    Word palette[256];
    if (bytesPerPixel == 1) {
        if ((p[2] & 3) == 3) {
            for (Word i = 0; i < 256; ++i) palette[i] = 0xff000000 | (i * 0x010101);
        } else {
            std::fill_n(palette, 256, 0xff000000u);
            const Word first = load16(p + 3);
            for (Word i = 0; i < count && mapBytes; ++i) {
                const auto* entry = p + cursor + i * mapBytes;
                if (mapBytes == 2) {
                    const Word color = load16(entry);
                    palette[first + i] = 0xff000000 | ((color & 0x7c00) << 6) | ((color & 0x3e0) << 3) | (color & 31);
                } else {
                    palette[first + i] = entry[0] | (static_cast<Word>(entry[1]) << 8) |
                        (static_cast<Word>(entry[2]) << 16) | (static_cast<Word>(mapBytes == 4 ? entry[3] : 255) << 24);
                }
            }
        }
    }
    cursor += count * mapBytes;

    const Word pixelCount = image.width * image.height;
    const bool rle = (p[2] & 8) != 0;
    const bool topDown = (p[17] & 0x20) != 0;
    const bool rightToLeft = (p[17] & 0x10) != 0;
    Word pending = 0;
    bool repeat = false;
    const Byte* sample = nullptr;
    if (!rle && !file.has(cursor, pixelCount * bytesPerPixel)) return false;
    for (Word y = 0; y < image.height; ++y) {
        Byte* row = output + (topDown ? y : image.height - y - 1) * image.width * 4;
        if (!rle && !rightToLeft && bytesPerPixel == 4) {
            const Word bytes = image.width * 4;
            std::memcpy(row, p + cursor, bytes);
            cursor += bytes;
            continue;
        }
        for (Word x = 0; x < image.width; ++x) {
            if (rle && !pending) {
                if (!file.has(cursor, 1)) return false;
                const Byte run = p[cursor++];
                pending = (run & 127) + 1;
                repeat = (run & 128) != 0;
                if (repeat) {
                    if (!file.has(cursor, bytesPerPixel)) return false;
                    sample = p + cursor;
                    cursor += bytesPerPixel;
                }
            }
            if (!repeat) {
                if (rle && !file.has(cursor, bytesPerPixel)) return false;
                sample = p + cursor;
                cursor += bytesPerPixel;
            }
            if (rle) --pending;
            auto* pixel = row + (rightToLeft ? image.width - x - 1 : x) * 4;
            switch (bytesPerPixel) {
            case 1: store32(pixel, palette[*sample]); break;
            case 2: {
                const Word value = load16(sample);
                store32(pixel, 0xff000000 | ((value & 0x7c00) << 9) | ((value & 0x3e0) << 6) | ((value & 31) << 3));
                break;
            }
            case 3:
                std::memcpy(pixel, sample, 3);
                pixel[3] = 255;
                break;
            case 4: std::memcpy(pixel, sample, 4); break;
            }
        }
    }
    return true;
}

// Native IJG 6a (61). Pack to the same layout as the private IJG objects.
NR_ASSERT_LAYOUT_32((JPEG_LIB_VERSION == 61 && sizeof(jpeg_compress_struct) == 0x168 &&
              sizeof(jpeg_decompress_struct) == 0x1c8), "");
NR_ASSERT_LAYOUT_32((offsetof(jpeg_compress_struct, dct_method) == 0xbc &&
              offsetof(jpeg_decompress_struct, dct_method) == 0x44), "");

struct ImageJpegError : jpeg_error_mgr { jmp_buf jump; };

extern "C" void failImageJpeg(j_common_ptr jpeg) {
    longjmp(static_cast<ImageJpegError*>(jpeg->err)->jump, 1);
}
extern "C" void muteImageJpeg(j_common_ptr) {}

void initJpegError(jpeg_error_mgr*& err, ImageJpegError& state) {
    err = jpeg_std_error(&state);
    state.error_exit = failImageJpeg;
    state.output_message = muteImageJpeg;
}

extern "C" void keepImageJpegSource(j_decompress_ptr) {}

extern "C" boolean refillImageJpeg(j_decompress_ptr jpeg) {
    // 10025800 supplies an EOI marker and warns after the source is exhausted.
    static constexpr Byte end[] = {0xff, JPEG_EOI};
    if (!jpeg->src->next_input_byte) ERREXIT(jpeg, JERR_INPUT_EMPTY);
    WARNMS(jpeg, JWRN_JPEG_EOF);
    jpeg->src->next_input_byte = end;
    jpeg->src->bytes_in_buffer = sizeof(end);
    return TRUE;
}

extern "C" void skipImageJpeg(j_decompress_ptr jpeg, long bytes) {
    if (bytes <= 0) return;
    auto& src = *jpeg->src;
    auto remaining = static_cast<unsigned long>(bytes);
    if (remaining > src.bytes_in_buffer) {
        remaining -= static_cast<unsigned long>(src.bytes_in_buffer);
        refillImageJpeg(jpeg);
        remaining = ((remaining - 1) % 2) + 1;
    }
    src.next_input_byte += remaining;
    src.bytes_in_buffer -= remaining;
}

// The routines with setjmp do not own objects that need destruction.
#pragma warning(push)
#pragma warning(disable: 4611)
bool decodeJpeg(jpeg_decompress_struct& jpeg, ImageJpegError& error, Bytes file, Image& image, Byte* output) {
    initJpegError(jpeg.err, error);
    if (setjmp(error.jump)) return false;
    jpeg_create_decompress(&jpeg);
    jpeg_source_mgr source{file.count ? file.data : nullptr, file.count, keepImageJpegSource, refillImageJpeg,
                           skipImageJpeg, jpeg_resync_to_restart, keepImageJpegSource};
    jpeg.src = &source;
    if (jpeg_read_header(&jpeg, TRUE) != JPEG_HEADER_OK) return false;
    const Image header{jpeg.num_components <= 2 ? grayscaleJpeg : colorJpeg, jpeg.image_width, jpeg.image_height};
    if (!output) {
        image = header;
        return true;
    }
    jpeg.dct_method = JDCT_FLOAT;
    jpeg.dither_mode = JDITHER_NONE;
    const bool gray = header.tag == grayscaleJpeg;
    if (header.width != image.width || header.height != image.height || !jpeg_start_decompress(&jpeg) ||
        jpeg.output_components < (gray ? 1 : 3)) return false;
    const Word width = header.width;
    const auto wide = jpeg.output_components > 4
        ? jpeg.mem->alloc_sarray(reinterpret_cast<j_common_ptr>(&jpeg), JPOOL_IMAGE, width * jpeg.output_components, 1)
        : nullptr;
    for (Word y = 0; y < header.height; ++y, output += width * 4) {
        auto* samples = wide ? wide[0] : output;
        if (jpeg_read_scanlines(&jpeg, &samples, 1) != 1) return false;
        // Native reads one or three samples per pixel, irrespective of IJG's component count.
        // Expand backwards so the samples can share the destination row.
        for (Word x = width; x-- > 0;) {
            if (gray) {
                store32(output + x * 4, 0xff000000 | (static_cast<Word>(samples[x]) * 0x010101));
            } else {
                const auto* rgb = samples + x * 3;
                store32(output + x * 4, 0xff000000 | (static_cast<Word>(rgb[0]) << 16) |
                                         (static_cast<Word>(rgb[1]) << 8) | rgb[2]);
            }
        }
    }
    return jpeg_finish_decompress(&jpeg) == TRUE;
}

bool readJpeg(Bytes file, Image& image, Byte* output) { // 10025A60
    jpeg_decompress_struct jpeg{};
    ImageJpegError error{};
    const bool success = decodeJpeg(jpeg, error, file, image, output);
    jpeg_destroy_decompress(&jpeg);
    return success;
}

extern "C" void keepImageJpegDestination(j_compress_ptr) {}

extern "C" boolean fullImageJpegDestination(j_compress_ptr jpeg) {
    ERREXIT(jpeg, JERR_BUFFER_SIZE);
    return FALSE;
}

Word encodeJpeg(jpeg_compress_struct& jpeg, ImageJpegError& error, const PixelView& view, Byte* output,
                Word capacity, Int quality) {
    initJpegError(jpeg.err, error);
    if (setjmp(error.jump)) return 0;
    jpeg_create_compress(&jpeg);
    // An extra byte lets an output of exactly the native capacity finish.
    jpeg_destination_mgr destination{output, capacity + 1, keepImageJpegDestination,
                                     fullImageJpegDestination, keepImageJpegDestination};
    jpeg.dest = &destination;
    jpeg.image_width = view.width;
    jpeg.image_height = view.height;
    jpeg.input_components = 3;
    jpeg.in_color_space = JCS_RGB;
    jpeg_set_defaults(&jpeg);
    jpeg.arith_code = FALSE;
    jpeg.dct_method = JDCT_FLOAT;
    jpeg_set_quality(&jpeg, quality, TRUE);
    jpeg_start_compress(&jpeg, TRUE);
    auto row = jpeg.mem->alloc_sarray(reinterpret_cast<j_common_ptr>(&jpeg), JPOOL_IMAGE, view.width * 3, 1);
    while (jpeg.next_scanline < jpeg.image_height) {
        const auto* pixel = view.pixels + jpeg.next_scanline * view.width * 4;
        auto* sample = row[0];
        for (Word x = 0; x < view.width; ++x, pixel += 4, sample += 3) {
            sample[0] = pixel[2];
            sample[1] = pixel[1];
            sample[2] = pixel[0];
        }
        if (jpeg_write_scanlines(&jpeg, row, 1) != 1) return 0;
    }
    jpeg_finish_compress(&jpeg);
    return capacity + 1 - static_cast<Word>(destination.free_in_buffer);
}
#pragma warning(pop)

Word writeJpeg(const PixelView& view, Byte* output, Word capacity, Int quality) { // 10025440
    jpeg_compress_struct jpeg{};
    ImageJpegError error{};
    const Word result = encodeJpeg(jpeg, error, view, output, capacity, quality);
    jpeg_destroy_compress(&jpeg);
    return result;
}

Image probe(Bytes file) { // 10010C40
    Image image;
    if (readJpeg(file, image, nullptr)) return image;
    image = probeTga(file);
    return image.tag ? image : probeBmp(file);
}

bool validSpriteSize(Word width, Word height) {
    return width <= maxFileBytes / 4 && height <= maxFileBytes / 4 &&
           std::uint64_t{width} * height <= maxFileBytes / 4;
}

void writeRaster(const PixelView& view, Byte* output, Word mode, Word stride, Word payloadBytes,
                 Word total, const Word* developerData) {
    const bool bmp = mode == 1;
    const Word bits = mode == 3 ? 32 : 24;
    const Word header = bmp ? 54 : tgaHeaderBytes;
    std::memset(output, 0, header);
    if (bmp) {
        store16(output, 0x4d42);
        store32(output + 2, total);
        store32(output + 10, header);
        store32(output + 14, 40);
        store32(output + 18, view.width);
        store32(output + 22, view.height);
        store16(output + 26, 1);
        store16(output + 28, bits);
        store32(output + 34, stride * view.height);
    } else {
        output[2] = 2;
        store16(output + 12, view.width);
        store16(output + 14, view.height);
        output[16] = static_cast<Byte>(bits);
    }
    auto* row = output + header;
    for (Word y = view.height; y-- > 0; row += stride) {
        const auto* pixel = view.pixels + y * view.width * 4;
        if (bits == 32) {
            std::memcpy(row, pixel, stride);
        } else {
            auto* sample = row;
            for (Word x = 0; x < view.width; ++x, pixel += 4, sample += 3) std::memcpy(sample, pixel, 3);
            if (bmp) std::memset(sample, 0, stride - view.width * 3);
        }
    }
    if (payloadBytes) {
        store16(row, 1);
        store16(row + 2, 0x414d);
        const Word directory = static_cast<Word>(row - output);
        store32(row + 4, directory + 12);
        store32(row + 8, payloadBytes);
        std::memcpy(row + 12, developerData + 1, payloadBytes);
        auto* footer = row + 12 + payloadBytes;
        store32(footer, 0);
        store32(footer + 4, directory);
        std::memcpy(footer + 8, tgaSignature, sizeof(tgaSignature));
    }
}

Word readResult(Word* format, Word* error, Word tag, Word status) {
    // Failure handler stores the error first, then the format. Success already stored the format.
    if (error) *error = status;
    if (status && format) *format = tag;
    return status == 0;
}

} // namespace

Word probeImage(const Byte* data, Word bytes, Word* width, Word* height) {
    if (!data || !bytes) return 0;
    const Image image = probe({data, bytes});
    if (image.tag) {
        if (width) *width = image.width;
        if (height) *height = image.height;
    }
    return image.tag;
}

Word writeImage(Host* host, Word name, Word id, Word mode, Int quality, const Word* developerData) { // 100049B0
    if (!host || !name || !mode) return 0;
    PixelLease lease(host);
    if (!lease.borrow(id, 0, 1)) return 0;
    const auto& view = lease.view;
    if (!validSpriteSize(view.width, view.height) || mode > 4) return 0;
    if (mode == 4) {
        quality = quality < 1 ? 75 : (std::min)(quality, 99);
        const Word product = view.width * view.height * 4 * static_cast<Word>((std::max)(quality, 10));
        const Int estimate = static_cast<Int>(product) / 100;
        const Word capacity = static_cast<Word>((std::max)(estimate < 0 ? -estimate : estimate, 0x10000));
        std::unique_ptr<Byte[]> output(new (std::nothrow) Byte[capacity + 1]);
        if (!output) return 0;
        const Word bytes = writeJpeg(view, output.get(), capacity, quality);
        return bytes && transfer(*host, 0x91c9, name, output.get(), bytes) == bytes;
    }

    const bool bmp = mode == 1;
    if (!bmp && (view.width > 0xffff || view.height > 0xffff)) return 0;
    const Word rowBytes = view.width * (mode == 3 ? 4 : 3);
    const Word stride = bmp ? (rowBytes + 3) & ~3u : rowBytes;
    const auto payload = !bmp && developerData && static_cast<Int>(*developerData) > 0
        ? std::uint64_t{*developerData} * 4 : 0;
    const auto length = (bmp ? 54u : tgaHeaderBytes) + std::uint64_t{stride} * view.height +
                        (payload ? payload + 38 : 0);
    if (length > maxFileBytes) return 0;
    const Word bytes = static_cast<Word>(length);
    std::unique_ptr<Byte[]> output(new (std::nothrow) Byte[bytes]);
    if (!output) return 0;
    writeRaster(view, output.get(), mode, stride, static_cast<Word>(payload), bytes, developerData);
    return transfer(*host, 0x91c9, name, output.get(), bytes) == bytes;
}

Word readImage(Host* host, Word name, Word id, Word* format, Word* error, Word* developerData) try { // 100110B0
    if (!host) return readResult(format, error, 0, 3);
    struct {
        play50::Packet header;
        Word name;
    } sizePacket{{0x10, 0x91c1, 1}, name};
    const Word bytes = host->vtable->send(host, &sizePacket.header);
    if (!bytes || bytes > maxFileBytes) return readResult(format, error, 0, 3);
    std::unique_ptr<Byte[]> buffer(new (std::nothrow) Byte[bytes]);
    if (!buffer) return readResult(format, error, 0, 4);
    if (transfer(*host, 0x91ca, name, buffer.get(), bytes) != bytes) return readResult(format, error, 0, 3);
    const Bytes file{buffer.get(), bytes};
    Image image = probe(file);
    if (!image.tag) return readResult(format, error, 0, 2);
    if (format) *format = image.tag;
    if (!id) return readResult(format, error, image.tag, 0);
    if (!validSpriteSize(image.width, image.height)) return readResult(format, error, image.tag, 7);

    struct {
        play50::Packet header;
        Word id, width, height, red, green, blue, alpha;
    } create{{0x28, 0x894e, 7}, id, image.width, image.height, 0, 0, 0, 0};
    NR_ASSERT_LAYOUT_32((sizeof(create) == 0x28), "");
    if (!host->vtable->send(host, &create.header)) return readResult(format, error, image.tag, 7);
    PixelLease lease(host);
    if (!lease.borrow(id, 0, 0x10001) || lease.view.width != image.width || lease.view.height != image.height) {
        lease.release();
        return readResult(format, error, image.tag, 7);
    }
    struct {
        play50::Packet header;
        Word id, selector, mode;
    } alpha{{0x18, 0x895c, 3}, id, 0, image.tag == bmpBase + 32 || image.tag == tgaBase + 32 ? 0u : 2u};
    NR_ASSERT_LAYOUT_32((sizeof(alpha) == 0x18), "");
    host->vtable->send(host, &alpha.header);

    Word status = 0;
    if (bitmapTag(image.tag)) {
        if (!decodeBmp(file, image, lease.view.pixels)) status = 5;
    } else if (targaTag(image.tag)) {
        if (!decodeTga(file, image, lease.view.pixels)) status = 1;
        else readTgaDeveloperData(file, developerData);
    } else if (!readJpeg(file, image, lease.view.pixels)) {
        status = 1;
    }
    lease.release();
    return readResult(format, error, image.tag, status);
} catch (...) {
    return readResult(format, error, 0, 6);
}

} // namespace nr2003::paintkit::sprstuff
