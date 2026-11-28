#include "paintkit_spriteeng_leases.h"

#include <algorithm>
#include <limits>
#include <memory>
#include <new>

namespace nr2003::paintkit::spriteeng {
namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
constexpr Word maxPixelBytes = (std::numeric_limits<Word>::max)() - 16;
constexpr Word classMask = 0x7f;

struct FreePixels {
    void operator()(Byte* data) const {
        BitmapFreePacket packet;
        packet.pixels = data;
        freeBitmap(packet);
    }
};
using Pixels = std::unique_ptr<Byte, FreePixels>;

Word read16(const Byte* data) {
    return Word{data[0]} | (Word{data[1]} << 8);
}

Word read32(const Byte* data) {
    return read16(data) | (read16(data + 2) << 16);
}

bool expandNibbles(const Byte* data, Word bytes, Byte* indices, Word pixels) {
    if (bytes < 16) return false;
    const Byte* cursor = data + 16;
    const Byte* const end = data + bytes;
    Word written = 0;
    while (cursor != end) {
        const Byte token = *cursor++;
        const Word low = token & 15;
        const Word high = token >> 4;
        if (high == 15) {
            if (cursor == end) return false;
            const Word count = 3 + *cursor++;
            if (count > pixels - written) return false;
            std::fill_n(indices + written, count, data[low]);
            written += count;
        } else {
            if (pixels - written < 2) return false;
            indices[written++] = data[high];
            indices[written++] = data[low];
        }
    }
    return written == pixels;
}

bool expandBackReferences(const Byte* data, Word bytes, Byte* indices, Word pixels) {
    const Byte* const end = data + bytes;
    Word written = 0;
    while (data != end) {
        const Byte value = *data++;
        if (value != 0xff) {
            if (written == pixels) return false;
            indices[written++] = value;
            continue;
        }
        if (end - data < 2) return false;
        const Word length = *data++;
        const Word distanceBytes = (length & 0x80) ? 2 : 1;
        if (static_cast<Word>(end - data) < distanceBytes) return false;
        const Word distance = 1 + (distanceBytes == 2 ? read16(data) : data[0]);
        data += distanceBytes;
        const Word count = 4 + (length & 0x7f);
        if (distance > written || count > pixels - written) return false;
        for (Word i = 0; i < count; ++i, ++written)
            indices[written] = indices[written - distance];
    }
    return written == pixels;
}

Word indexedColor(Byte index, const Word* palette) {
    return palette ? palette[index] : Word{index} << 24;
}

bool decodeLookupRows(const Byte* data, Word bytes, Word width, Word height,
                      const Word* palette, Word* output) {
    if (bytes < 3) return false;
    const Word lookupBytes = data[0];
    if (lookupBytes > bytes - 3) return false;
    const Byte* const lookup = data + 1;
    const Byte* lengths = lookup + lookupBytes + 2;
    const Word directoryBytes = read16(lengths - 2);
    if (height > directoryBytes / 2 || directoryBytes > bytes - lookupBytes - 3)
        return false;
    const Byte* row = lengths + directoryBytes;
    const Byte* const end = data + bytes;
    for (Word y = height; y != 0; --y) {
        Word* const destination = output + (y - 1) * width;
        const Word rowBytes = read16(lengths);
        lengths += 2;
        if (rowBytes > static_cast<Word>(end - row)) return false;
        const Byte* cursor = row;
        row += rowBytes;
        Word x = 0;
        while (x < width) {
            if (cursor == end) return false;
            const Word token = *cursor++;
            Word count = 1;
            if (token & 0x80) {
                if (cursor == end) return false;
                count = *cursor++;
                if (!count) count = width - x;
            }
            const Word visible = (std::min)(count, width - x);
            if (token == 0xff) {
                if (count > static_cast<Word>(end - cursor)) return false;
                for (Word i = 0; i < visible; ++i)
                    destination[x + i] = indexedColor(cursor[i], palette);
                cursor += count;
            } else {
                const Word index = token & 0x7f;
                if (index >= lookupBytes) return false;
                std::fill_n(destination + x, visible, indexedColor(lookup[index], palette));
            }
            x += visible;
        }
    }
    return true;
}

bool decodeIndices(const Byte* data, Word bytes, Word kind, Word flags,
                   Word width, Word height, Byte* pixels) {
    const Word count = width * height;
    auto* output = reinterpret_cast<Word*>(pixels);
    const bool alphaOnly = (kind == 0 || kind == 4) && (flags & 0x3000) == 0x2000;
    const Word* const palette = alphaOnly ? nullptr : spritePaletteColors();
    switch (kind) {
        case 0: case 6:
            if (bytes < count) return false;
            for (Word y = height; y != 0; --y) {
                const Byte* row = data + (y - 1) * width;
                for (Word x = 0; x < width; ++x) *output++ = indexedColor(row[x], palette);
            }
            return true;
        case 1: case 3: case 5: {
            // Stage the indices in the last quarter of the final allocation.
            // Forward expansion never overwrites an index before reading it.
            Byte* const indices = pixels + 3 * count;
            const bool expanded = kind == 1 ? expandNibbles(data, bytes, indices, count) :
                                  kind == 3 ? expandBackReferences(data, bytes, indices, count) :
                                              expandBitmapLz(data, bytes, indices, count);
            if (!expanded) return false;
            for (Word y = 0; y < height / 2; ++y)
                std::swap_ranges(indices + y * width, indices + (y + 1) * width,
                                 indices + (height - 1 - y) * width);
            for (Word i = 0; i < count; ++i) output[i] = palette[indices[i]];
            return true;
        }
        case 4: {
            // The native loader skips the prefix without using its value.
            if (bytes < 4) return false;
            const Word capacity = count + 4;
            std::unique_ptr<Byte[]> commands(new (std::nothrow) Byte[capacity]);
            Word expandedBytes;
            return commands &&
                   expandBitmapLzBounded(data + 4, bytes - 4, commands.get(), capacity, expandedBytes) &&
                   decodeLookupRows(commands.get(), expandedBytes, width, height, palette, output);
        }
        default:
            std::fill_n(output, count, palette[0]);
            return true;
    }
}

Word color16(Word color, Word kind) {
    if (kind == 0x11) { // A1R5G5B5
        return ((color & 0x8000) ? 0xff000000 : 0) | ((color & 0x7c00) << 9) |
               ((color & 0x03e0) << 6) | ((color & 0x001f) << 3);
    }
    if (kind == 0x12) { // A4R4G4B4
        const Word alpha = color & 0xf000;
        return (alpha ? (alpha << 16) | 0x0f000000 : 0) | ((color & 0x0f00) << 12) |
               ((color & 0x00f0) << 8) | ((color & 0x000f) << 4);
    }
    // R5G6B5
    return 0xff000000 | ((color & 0xf800) << 8) | ((color & 0x07e0) << 5) |
           ((color & 0x001f) << 3);
}

Word packedColor16(Word color, Word kind, Word tag) {
    Word pixel = color16(color, kind);
    if (kind == 0x13) return pixel;
    const Word alphaKind = tag >= 7 ? tag - 7 : tag >= 4 ? tag - 4 : tag;
    if (alphaKind == 0) return pixel & 0x00ffffff;
    if (alphaKind == 1) return pixel | 0xff000000;
    // Unlike the direct converter, packed A4R4G4B4 repeats the alpha nibble.
    return kind == 0x12 ? (pixel & 0xf0ffffff) | ((color & 0xf000) << 12) : pixel;
}

Word packedColorCount(Word tag, Word count) {
    return tag < 3 || tag >= 7 ? 1 : tag == 3 ? 0 : count;
}

bool validPackedRow(const Word* cursor, const Word* end, Word width) {
    while (width) {
        if (end - cursor < 2) return false;
        const Word tag = *cursor++;
        if (tag > 9) return false;
        const Word count = tag < 7 ? *cursor++ : 1;
        const Word colors = packedColorCount(tag, count);
        if (count > width || colors > static_cast<Word>(end - cursor)) return false;
        cursor += colors;
        width -= count;
    }
    return true;
}

Pixels decodePacked16(const Byte* data, Word bytes, Word width, Word height,
                      Word kind, Word& written) {
    if (bytes < 4 || read32(data) != height || height > bytes / 4 - 1) return {};
    const Word directoryBytes = (height + 1) * 4;
    if (directoryBytes > maxPixelBytes) return {};
    const Byte* const commands = data + directoryBytes;
    const Word commandBytes = (bytes - directoryBytes) & ~Word{1};
    if (commandBytes > (maxPixelBytes - directoryBytes) / 2) return {};
    const Word extent = directoryBytes + commandBytes * 2;
    Pixels pixels(allocateSpritePixels(extent));
    if (!pixels) return {};
    auto* output = reinterpret_cast<Word*>(pixels.get());
    *output++ = height;
    for (Word y = 0; y < height; ++y) {
        const Word offset = read32(data + (y + 1) * 4);
        if (offset >= commandBytes || offset % 2) return {};
        *output++ = offset * 2;
    }
    Word* const wideCommands = output;
    for (Word cursor = 0; cursor < commandBytes;) {
        if (commandBytes - cursor < 4) return {};
        const Word tag = read16(commands + cursor);
        if (tag > 9) return {};
        *output++ = tag;
        cursor += 2;
        Word count = 1;
        if (tag < 7) {
            count = read16(commands + cursor);
            *output++ = count;
            cursor += 2;
        }
        const Word colors = packedColorCount(tag, count);
        if (colors > (commandBytes - cursor) / 2) return {};
        for (Word i = 0; i < colors; ++i, cursor += 2)
            *output++ = packedColor16(read16(commands + cursor), kind, tag);
    }
    for (Word y = 0; y < height; ++y)
        if (!validPackedRow(wideCommands + reinterpret_cast<const Word*>(pixels.get())[y + 1] / 4,
                            output, width)) return {};
    written = extent;
    return pixels;
}

} // namespace

std::uint8_t* decodeLegacyBitmap(const Byte* data, Word inputBytes, Word width, Word height,
                                Word& format, Word& outputBytes) { // 0x10007FEB..0x10008A7B
    if (!width || !height || width > maxPixelBytes / sizeof(Word) / height || (!data && inputBytes))
        return nullptr;
    const Word kind = format & classMask;
    Word written;
    Pixels pixels;
    if (kind >= 0x15 && kind <= 0x17) {
        if (!data) return nullptr;
        pixels = decodePacked16(data, inputBytes, width, height, kind - 4, written);
        if (!pixels) return nullptr;
        format = (format & ~(classMask | 0x80u)) | 0x25;
    } else {
        switch (kind) {
            case 0x21: case 0x25: case 0x31: case 0x35: case 0x41: case 0x42: case 0x43:
                return nullptr;
        }
        const Word count = width * height;
        written = count * sizeof(Word);
        if (kind >= 0x11 && kind <= 0x13 && inputBytes / 2 < count) return nullptr;
        if ((kind == 1 || kind == 3 || kind == 4 || kind == 5) && !inputBytes) return nullptr;
        pixels.reset(allocateSpritePixels(written));
        if (!pixels) return nullptr;
        if (kind >= 0x11 && kind <= 0x13) {
            auto* output = reinterpret_cast<Word*>(pixels.get());
            for (Word i = 0; i < count; ++i)
                output[i] = color16(read16(data + 2 * i), kind);
            format &= ~0x80u;
        } else if (!decodeIndices(data, inputBytes, kind, format, width, height, pixels.get())) {
            return nullptr;
        }
        format = (format & ~classMask) | 0x21;
    }
    outputBytes = written;
    return pixels.release();
}

} // namespace nr2003::paintkit::spriteeng
