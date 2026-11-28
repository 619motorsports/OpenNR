#include "paintkit_spriteeng_leases.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>

namespace nr2003::paintkit::spriteeng {

bool unpackJpegBitmap(const std::uint8_t* source, std::uint32_t bytes, std::uint32_t width,
                      std::uint32_t height, std::uint32_t* output, bool alpha);

std::uint8_t* decodeLegacyBitmap(const std::uint8_t* source, std::uint32_t bytes,
                                std::uint32_t width, std::uint32_t height,
                                std::uint32_t& format, std::uint32_t& outputBytes);

namespace {

using Word = std::uint32_t;
using Int = std::int32_t;
using Byte = std::uint8_t;
using play50::Dispatch;
using sprstuff::PixelReply;

constexpr Word classMask = 0x7f;
constexpr Word directClass = 0x21;
constexpr Word packedClass = 0x25;
constexpr Word indexedDirectClass = 0x31;
constexpr Word indexedPackedClass = 0x35;
constexpr Word jpegDirectClass = 0x41;
constexpr Word jpegAlphaClass = 0x42;
constexpr Word jpegPackedClass = 0x43;
constexpr Word compressed = 0x80;
constexpr Word direct = 1;
constexpr Word packed = 2;
constexpr Word cachedOnly = 0x10000;
constexpr Word temporary = 0x20000;
constexpr Word backingId = 0xffffffff;
constexpr Word displayId = 0xfffffffe;
constexpr Word surfaceFlags = 0x200001;
constexpr Word bitmapType = 0x50414d42; // BMAP
constexpr Word maxAllocation = std::numeric_limits<Word>::max() - 16;

void freeAligned(Byte* pixels) { // 0x10002EA0
    void* base;
    std::memcpy(&base, pixels - sizeof(base), sizeof(base));
    std::free(base);
}

Word readWord(const Byte* bytes) {
    Word value;
    std::memcpy(&value, bytes, sizeof value);
    return value;
}

Word alphaMode(Word flags) {
    switch (flags & 0xc000) {
        case 0x0000: return 1;
        case 0x8000: return 2;
        default: return 0;
    }
}

struct PackedRun {
    Word tag, count, pixel;
    const Byte* literals;
};

struct PackedBitmap {
    const Byte* directory;
    const Byte* commands{};
    Word commandBytes{};

    bool open(Word bytes, Word height) {
        if (!directory || bytes < sizeof(Word)) return false;
        const Word rowCount = readWord(directory);
        if (rowCount < height || rowCount >= bytes / sizeof(Word)) return false;
        const Word directoryBytes = (rowCount + 1) * sizeof(Word);
        commands = directory + directoryBytes;
        commandBytes = bytes - directoryBytes;
        return true;
    }

    template<typename Visit>
    bool readRow(Word y, Word width, Word limit, Visit visit) const {
        const Word offset = readWord(directory + (y + 1) * sizeof(Word));
        if (offset > commandBytes) return false;
        const Byte* cursor = commands + offset;
        Word available = commandBytes - offset;
        Word x = 0;
        while (x < limit) {
            if (available < 2 * sizeof(Word)) return false;
            PackedRun run{readWord(cursor), 1, 0, nullptr};
            const Word word = readWord(cursor + sizeof(Word));
            cursor += 2 * sizeof(Word);
            available -= 2 * sizeof(Word);
            if (run.tag >= 7) {
                if (run.tag > 9) return false;
                run.pixel = word;
            } else {
                run.count = word;
                if (run.count > width - x) return false;
                if (run.tag < 3) {
                    if (available < sizeof(Word)) return false;
                    run.pixel = readWord(cursor);
                    cursor += sizeof(Word);
                    available -= sizeof(Word);
                } else if (run.tag > 3) {
                    if (run.count > available / sizeof(Word)) return false;
                    run.literals = cursor;
                    cursor += run.count * sizeof(Word);
                    available -= run.count * sizeof(Word);
                }
            }
            visit(run, x);
            x += run.count;
        }
        return true;
    }
};

bool decodePacked(const Byte* source, Word bytes, Word width, Word height, Word* output) {
    // 0x100026B0 -> 0x100033B0.
    if (height == 0) return true;
    PackedBitmap bitmap{source};
    if (!bitmap.open(bytes, height)) return false;
    for (Word y = 0; y < height; ++y) {
        if (!bitmap.readRow(y, width, width, [&](const PackedRun& run, Word x) {
                if (run.literals) std::memcpy(output + x, run.literals, run.count * sizeof(Word));
                else std::fill_n(output + x, run.count, run.pixel);
            })) return false;
        output += width;
    }
    return true;
}

void writeWord(Byte* bytes, Word value) { std::memcpy(bytes, &value, sizeof value); }

Word blendRgb(Word old, Word color, Word alpha) {
    const Word weight = alpha + (alpha >> 7);
    const Word rest = 256 - weight;
    constexpr Word blueRed = 0x00ff00ff, green = 0x0000ff00;
    const Word rb = ((color & blueRed) * weight + (old & blueRed) * rest) >> 8;
    const Word g = ((color & green) * weight + (old & green) * rest) >> 8;
    return (old & 0xff000000) | (rb & blueRed) | (g & green);
}

void composite(Byte* output, Word color) {
    const Word alpha = color >> 24;
    if (alpha == 0xff) writeWord(output, color);
    else if (alpha) writeWord(output, blendRgb(readWord(output), color, alpha));
}

void drawDirectRow(Byte* output, const Byte* source, Word width, Word mode) { // 0x100010E0
    if (mode == 2) {
        std::memcpy(output, source, width * sizeof(Word));
        return;
    }
    if (mode == 1) {
        for (Word x = 0; x < width; ++x) {
            const Word color = readWord(source + x * sizeof(Word));
            if ((color >> 24) == 0xff) writeWord(output + x * sizeof(Word), color);
        }
    } else {
        for (Word x = 0; x < width; ++x)
            composite(output + x * sizeof(Word), readWord(source + x * sizeof(Word)));
    }
}

bool drawPackedRow(const PackedBitmap& bitmap, Word y, Word width, Word first, Word last,
                   Byte* output) { // 0x100026D0
    return bitmap.readRow(y, width, last, [&](const PackedRun& run, Word x) {
        const Word start = (std::max)(first, x);
        const Word end = (std::min)(last, x + run.count);
        if (start >= end || run.tag == 0 || run.tag == 3 || run.tag == 4 || run.tag == 7) return;
        Byte* destination = output + (start - first) * sizeof(Word);
        const Word count = end - start;
        switch (run.tag) {
            case 1: case 8:
                for (Word i = 0; i < count; ++i) writeWord(destination + i * sizeof(Word), run.pixel);
                break;
            case 2:
                for (Word i = 0; i < count; ++i) {
                    Byte* target = destination + i * sizeof(Word);
                    writeWord(target, blendRgb(readWord(target), run.pixel, run.pixel >> 24));
                }
                break;
            case 5:
                std::memcpy(destination, run.literals + (start - x) * sizeof(Word), count * sizeof(Word));
                break;
            case 6:
                for (Word i = 0; i < count; ++i)
                    composite(destination + i * sizeof(Word), readWord(run.literals + (start - x + i) * sizeof(Word)));
                break;
            case 9:
                composite(destination, run.pixel);
                break;
        }
    });
}

struct SampleAxis {
    Word start, step;
};

SampleAxis sampleAxis(Word input, std::uint64_t output, std::uint64_t skip) {
    // 0x10008E6B..10008EF2: truncate the 16.16 step and the first pixel center separately.
    const auto units = static_cast<std::uint64_t>(input) << 16;
    return {static_cast<Word>((2 * skip + 1) * (units >> 1) / output),
            static_cast<Word>(units / output)};
}

template<Word Mode>
void drawScaledPixel(Byte* output, Word color) {
    if constexpr (Mode == 2) writeWord(output, color | 0xff000000);
    else if constexpr (Mode == 1) {
        if (color >> 24 == 0xff) writeWord(output, color);
    } else {
        composite(output, color);
    }
}

template<Word Mode>
bool drawScaledRows(const SpriteView& record, const PackedBitmap* packed, Byte* output,
                    Word pitch, Word width, Word height, SampleAxis x, SampleAxis y) {
    const Word last = ((x.start + (width - 1) * x.step) >> 16) + 1;
    Word row = y.start;
    for (Word j = 0; j < height; ++j, row += y.step) {
        if (packed) {
            // 0x10008F4B: sample the packed row without allocating its expanded copy.
            Word column = x.start, i = 0;
            if (!packed->readRow(row >> 16, record.width, last, [&](const PackedRun& run, Word start) {
                    const Word end = start + run.count;
                    while (i < width && (column >> 16) < end) {
                        const Word color = run.literals
                            ? readWord(run.literals + ((column >> 16) - start) * sizeof(Word)) : run.pixel;
                        drawScaledPixel<Mode>(output + i * sizeof(Word), color);
                        column += x.step;
                        ++i;
                    }
                })) return false;
        } else {
            // 0x10009170: direct rows use the same fixed-point coordinates.
            const Byte* source = record.pixels + (row >> 16) * record.width * sizeof(Word);
            Word column = x.start;
            for (Word i = 0; i < width; ++i, column += x.step)
                drawScaledPixel<Mode>(output + i * sizeof(Word), readWord(source + (column >> 16) * sizeof(Word)));
        }
        if (j + 1 != height) output += pitch;
    }
    return true;
}

bool drawScaledBitmap(const SpriteView& record, Word bytes, Byte* output, Word pitch, Word width, Word height,
                      std::uint64_t dx, std::uint64_t dy) {
    if (record.width == 0 || record.height == 0 || record.width > 32767 || record.height > 32767) return false;
    const auto destWidth = static_cast<std::uint64_t>(static_cast<std::int64_t>(record.right) - record.left);
    const auto destHeight = static_cast<std::uint64_t>(static_cast<std::int64_t>(record.bottom) - record.top);
    if (dx >= destWidth || dy >= destHeight) return false;
    const auto x = sampleAxis(record.width, destWidth, dx);
    const auto y = sampleAxis(record.height, destHeight, dy);
    if (static_cast<std::uint64_t>(x.start) + (width - 1) * std::uint64_t{x.step} >= (std::uint64_t{record.width} << 16) ||
        static_cast<std::uint64_t>(y.start) + (height - 1) * std::uint64_t{y.step} >= (std::uint64_t{record.height} << 16))
        return false;
    PackedBitmap bitmap{record.pixels};
    const PackedBitmap* rows = nullptr;
    if ((record.format & classMask) == packedClass) {
        if (!bitmap.open(bytes, record.height)) return false;
        rows = &bitmap;
    } else if (record.height * record.width * sizeof(Word) > bytes) {
        return false;
    }
    switch (alphaMode(record.format)) {
        case 1: return drawScaledRows<1>(record, rows, output, pitch, width, height, x, y);
        case 2: return drawScaledRows<2>(record, rows, output, pitch, width, height, x, y);
        default: return drawScaledRows<0>(record, rows, output, pitch, width, height, x, y);
    }
}

struct FreePixels {
    void operator()(Byte* pixels) const { freeAligned(pixels); }
};

using PixelAllocation = std::unique_ptr<Byte, FreePixels>;

class BitmapLz {
public:
    BitmapLz(const Byte* source, Word bytes) : cursor_(source), end_(source + bytes) {}

    bool unpack(Byte* output, Word bytes, Word& written) { // 0x100034F0
        written = 0;
        while (cursor_ != end_) {
            Word literal;
            if (!bit(literal)) return false;
            if (literal) {
                if (cursor_ == end_ || written == bytes) return false;
                output[written++] = *cursor_++;
                continue;
            }

            Word wide, count, distance;
            if (!bit(wide)) return false;
            if (wide) {
                if (end_ - cursor_ < 2) return false;
                const Word low = *cursor_++;
                const Word high = *cursor_++;
                distance = 1 + (low | ((high & 0xf8) << 5));
                count = high & 7;
                if (count) {
                    count += 2;
                } else {
                    if (cursor_ == end_) return false;
                    count = *cursor_++;
                    if (count == 0) return true;
                }
            } else {
                Word high, low;
                if (!bit(high) || !bit(low) || cursor_ == end_) return false;
                count = 2 + (high << 1) + low;
                distance = 1 + *cursor_++;
            }
            if (distance > written || count > bytes - written) return false;
            while (count--) {
                output[written] = output[written - distance];
                ++written;
            }
        }
        return false;
    }

private:
    bool bit(Word& value) {
        if (remaining_ == 0) {
            if (end_ - cursor_ < 2) return false;
            flags_ = cursor_[0] | (static_cast<Word>(cursor_[1]) << 8);
            cursor_ += 2;
            remaining_ = 16;
        }
        --remaining_;
        value = flags_ & 1;
        flags_ >>= 1;
        return true;
    }

    const Byte* cursor_;
    const Byte* end_;
    Word flags_ = 0;
    unsigned remaining_ = 0;
};

struct IndexedPixels {
    const Byte* palette;
    const Byte* data;
    const Byte* end;
    Word colors;

    bool color(Byte index, Word& output) const {
        if (index >= colors) return false;
        output = readWord(palette + index * sizeof(Word));
        return true;
    }
};

bool decodeIndexedDirect(const IndexedPixels& source, Word count, Word* output) { // 0x100022D0
    if (count > static_cast<Word>(source.end - source.data)) return false;
    for (Word i = 0; i < count; ++i)
        if (!source.color(source.data[i], output[i])) return false;
    return true;
}

bool decodeIndexedPacked(const IndexedPixels& source, Word width, Word height,
                         Word* output, Word& bytes) { // 0x10002310
    const Word directoryBytes = (height + 1) * sizeof(Word);
    if (directoryBytes > static_cast<Word>(source.end - source.data) ||
        readWord(source.data) != height) return false;
    const Byte* const commands = source.data + directoryBytes;
    const Byte* cursor = commands;
    Word* const start = output;
    *output++ = height;
    for (Word y = 0; y < height; ++y) {
        const Word offset = readWord(source.data + (y + 1) * sizeof(Word));
        if (offset >= static_cast<Word>(source.end - commands)) return false;
        *output++ = offset * sizeof(Word);
    }

    for (Word y = 0; y < height; ++y) {
        if (static_cast<Word>(cursor - commands) * sizeof(Word) != start[y + 1]) return false;
        Word remaining = width;
        while (remaining) {
            if (source.end - cursor < 2) return false;
            const Word tag = *cursor++;
            *output++ = tag;
            if (tag >= 7) {
                if (tag > 9 || !source.color(*cursor++, *output++)) return false;
                --remaining;
            } else {
                const Word count = *cursor++;
                if (count > remaining) return false;
                *output++ = count;
                remaining -= count;
                const Word colors = tag < 3 ? 1 : tag == 3 ? 0 : count;
                if (colors > static_cast<Word>(source.end - cursor)) return false;
                for (Word i = 0; i < colors; ++i)
                    if (!source.color(*cursor++, *output++)) return false;
            }
        }
    }
    if (cursor != source.end) return false;
    bytes = static_cast<Word>(output - start) * sizeof(Word);
    return true;
}

struct JpegAlphaRun {
    Word tag, count, alpha;
    const Byte* samples;
};

template<typename Visit>
bool readJpegAlphaRow(const Byte* cursor, const Byte* end, Word width, Visit visit) {
    Word x = 0;
    while (x < width) {
        if (end - cursor < 2) return false;
        const Word tag = *cursor++;
        const Byte value = *cursor++;
        if (tag > 9) return false;
        JpegAlphaRun run{tag, tag >= 7 ? 1u : static_cast<Word>(value), 0, nullptr};
        if (run.count > width - x) return false;
        if (tag < 3) {
            if (cursor == end) return false;
            run.tag += 4;
            run.alpha = tag == 0 ? 0u : tag == 1 ? 255u : *cursor;
            ++cursor;
        } else if (tag == 3) {
            run.tag = 4;
        } else if (tag < 7) {
            if (run.count > static_cast<Word>(end - cursor)) return false;
            if (tag == 6) run.samples = cursor;
            else if (tag == 5) run.alpha = 255u;
            cursor += run.count;
        } else {
            run.alpha = tag == 7 ? 0u : tag == 8 ? 255u : value;
        }
        visit(run);
        x += run.count;
    }
    return true;
}

PixelAllocation packJpegAlpha(const Byte* source, Word bytes, Word width, Word height,
                              const Word* colors, Word& outputBytes) { // 0x10001410 / 0x10001530
    PackedBitmap bitmap{source};
    if (!bitmap.open(bytes, height)) return {};
    const Byte* const end = bitmap.commands + bitmap.commandBytes;
    std::uint64_t words = height + 1;
    const auto rowOffset = [&](Word y) { return readWord(source + (y + 1) * sizeof(Word)); };
    for (Word y = 0; y < height; ++y) {
        const auto offset = rowOffset(y);
        if (offset > bitmap.commandBytes ||
            !readJpegAlphaRow(bitmap.commands + offset, end, width, [&](const JpegAlphaRun& run) {
                words += (run.tag >= 7 ? 1u : 2u) + run.count;
            })) return {};
    }
    if (words > maxAllocation / sizeof(Word)) return {};
    outputBytes = static_cast<Word>(words) * sizeof(Word);
    PixelAllocation pixels(allocateSpritePixels(outputBytes));
    if (!pixels) return {};
    auto* const directory = reinterpret_cast<Word*>(pixels.get());
    Word* const commands = directory + height + 1;
    Word* output = commands;
    *directory = height;
    for (Word y = 0; y < height; ++y) {
        directory[y + 1] = static_cast<Word>(output - commands) * sizeof(Word);
        if (!readJpegAlphaRow(bitmap.commands + rowOffset(y), end, width, [&](const JpegAlphaRun& run) {
                *output++ = run.tag;
                if (run.tag < 7) *output++ = run.count;
                for (Word i = 0; i < run.count; ++i) {
                    const Word alpha = run.samples ? run.samples[i] : run.alpha;
                    *output++ = (*colors++ & 0x00ffffff) | (alpha << 24);
                }
            })) return {};
    }
    return pixels;
}

PixelAllocation loadJpegBitmap(const Byte* source, Word& bytes, Word width, Word height,
                               Word directBytes, Word kind) { // 0x100089C9 / 0x100089FB / 0x10008A2A
    constexpr Word jpegLengthOffset = 0x14;
    if (bytes < jpegLengthOffset + sizeof(Word)) return {};
    const Word offset = readWord(source);
    if (offset < jpegLengthOffset || offset > bytes - sizeof(Word)) return {};
    const Word jpegBytes = readWord(source + jpegLengthOffset);
    const Word remaining = bytes - sizeof(Word) - offset;
    if (jpegBytes > remaining) return {};
    const Byte* const jpeg = source + sizeof(Word) + offset;
    const Byte* const tail = jpeg + jpegBytes;
    const Word tailBytes = remaining - jpegBytes;
    Word alphaBytes = 0;
    if (kind == jpegAlphaClass) {
        if (offset < 0x20 || bytes < 0x24) return {};
        alphaBytes = readWord(source + 0x20);
        if (alphaBytes > tailBytes) return {};
    }
    PixelAllocation pixels(allocateSpritePixels(directBytes));
    auto* colors = reinterpret_cast<Word*>(pixels.get());
    if (!colors || !unpackJpegBitmap(jpeg, jpegBytes, width, height, colors, false)) return {};
    if (kind == jpegPackedClass) return packJpegAlpha(tail, tailBytes, width, height, colors, bytes);
    if (kind == jpegAlphaClass && !unpackJpegBitmap(tail, alphaBytes, width, height, colors, true)) return {};
    bytes = directBytes;
    return pixels;
}

PixelAllocation loadBitmap(const Byte* source, Word extent, Word& bytes, Word& width,
                           Word& height, Word& format, Word request, Word* streamBytes = nullptr) { // 0x10007F60
    constexpr Word headerBytes = 10;
    if (extent < headerBytes) return {};
    std::uint16_t flags;
    std::int16_t w, h;
    std::memcpy(&flags, source, 2);
    std::memcpy(&h, source + 2, 2);
    std::memcpy(&w, source + 4, 2);
    if (w < 1 || h < 1) return {};
    width = static_cast<Word>(w);
    height = static_cast<Word>(h);
    const Word kind = flags & classMask;
    const bool indexed = kind == indexedDirectClass || kind == indexedPackedClass;
    const bool jpeg = kind == jpegDirectClass || kind == jpegAlphaClass || kind == jpegPackedClass;
    const bool legacy = kind != directClass && kind != packedClass && !indexed && !jpeg;
    const bool packed16 = kind >= 0x15 && kind <= 0x17;
    const bool legacy16 = packed16 || (kind >= 0x11 && kind <= 0x13);
    const bool isPacked = kind == packedClass || kind == indexedPackedClass || kind == jpegPackedClass || packed16;
    if (!(request & (isPacked ? direct | packed : direct))) return {};
    format = (flags & ~(classMask | compressed)) | (isPacked ? packedClass : directClass);

    bytes = readWord(source + 6);
    if (bytes > extent - headerBytes) return {};
    source += headerBytes;
    const Word directBytes = width * height * sizeof(Word);
    if (jpeg) return loadJpegBitmap(source, bytes, width, height, directBytes, kind);
    PixelAllocation unpacked;
    if ((flags & compressed) && (!legacy || legacy16)) {
        if (bytes < sizeof(Word)) return {};
        const Word packedBytes = bytes - sizeof(Word);
        bytes = readWord(source);
        source += sizeof(Word);
        if (!legacy && !indexed && (isPacked ? bytes < sizeof(Word) : bytes != directBytes)) return {};
        unpacked.reset(allocateSpritePixels(bytes));
        if (!unpacked || !expandBitmapLz(source, packedBytes, unpacked.get(), bytes)) return {};
        source = unpacked.get();
    }
    if (legacy) {
        format = flags;
        const Word encodedBytes = bytes;
        if (packed16 && encodedBytes > maxAllocation / 2) return {};
        PixelAllocation pixels(decodeLegacyBitmap(source, encodedBytes, width, height, format, bytes));
        if (pixels && packed16 && streamBytes) *streamBytes = encodedBytes * 2;
        return pixels;
    }
    if (!indexed) {
        if (isPacked ? bytes < sizeof(Word) : bytes != directBytes) return {};
        if (unpacked) return unpacked;
        PixelAllocation pixels(allocateSpritePixels(bytes));
        if (pixels) std::memcpy(pixels.get(), source, bytes);
        return pixels;
    }

    if (bytes < sizeof(Word)) return {};
    const Word colors = readWord(source);
    if (colors > bytes / sizeof(Word) - 1) return {};
    const IndexedPixels indexedPixels{
        source + sizeof(Word), source + (colors + 1) * sizeof(Word), source + bytes, colors};
    if (isPacked && bytes > maxAllocation / sizeof(Word)) return {};
    PixelAllocation pixels(allocateSpritePixels(isPacked ? bytes * sizeof(Word) : directBytes));
    if (!pixels) return {};
    auto* words = reinterpret_cast<Word*>(pixels.get());
    if (isPacked) {
        if (!decodeIndexedPacked(indexedPixels, width, height, words, bytes)) return {};
    } else {
        bytes = directBytes;
        if (!decodeIndexedDirect(indexedPixels, width * height, words)) return {};
    }
    return pixels;
}

PixelAllocation expandPacked(const Byte* source, Word bytes, Word width, Word height, Word& size) {
    const auto words = (static_cast<std::uint64_t>(height) + 2) * width;
    if (words > (maxAllocation - 8) / sizeof(Word)) return {};
    size = static_cast<Word>(words) * sizeof(Word) + 8;
    PixelAllocation pixels(allocateSpritePixels(size));
    if (pixels && !decodePacked(source, bytes, width, height, reinterpret_cast<Word*>(pixels.get())))
        pixels.reset();
    return pixels;
}

Word pixelAlphaClass(Word pixel) {
    const Word alpha = pixel >> 24;
    return alpha == 0 ? 0 : alpha == 0xff ? 1 : 2;
}

template<bool Write>
struct PackedOutput {
    Word* words;
    std::size_t used;

    void put(Word word) {
        if constexpr (Write) words[used] = word;
        ++used;
    }

    void literals(Word tag, const Word* pixels, Word count) {
        if (count == 0) return;
        if (count == 1) {
            put(7 + pixelAlphaClass(*pixels));
            put(*pixels);
        } else {
            put(tag);
            put(count);
            if constexpr (Write) std::memcpy(words + used, pixels, count * sizeof(Word));
            used += count;
        }
    }
};

template<bool Write>
void encodeLiterals(PackedOutput<Write>& output, const Word* first, const Word* end) {
    // A mixed command opens only for a group of at least two literals.
    const Word* mixed = nullptr;
    for (const Word* firstAlpha = first; firstAlpha != end;) {
        const Word alpha = pixelAlphaClass(*firstAlpha);
        const Word* lastAlpha = firstAlpha + 1;
        while (lastAlpha != end && pixelAlphaClass(*lastAlpha) == alpha) ++lastAlpha;
        const auto count = static_cast<Word>(lastAlpha - firstAlpha);
        if (alpha != 2 && count >= 3) {
            if (mixed) output.literals(6, mixed, static_cast<Word>(firstAlpha - mixed));
            output.literals(4 + alpha, firstAlpha, count);
            mixed = nullptr;
        } else if (!mixed) {
            if (count == 1) output.literals(6, firstAlpha, 1);
            else mixed = firstAlpha;
        }
        firstAlpha = lastAlpha;
    }
    if (mixed) output.literals(6, mixed, static_cast<Word>(end - mixed));
}

template<bool Write>
std::size_t encodePacked(const Word* pixels, Word width, Word height, Word* destination) {
    // 0x100025A0 -> 0x10003030. Preserve the encoder's run splits and alpha tags.
    const std::size_t directory = std::size_t{height} + 1;
    PackedOutput<Write> output{destination, directory};
    if constexpr (Write) destination[0] = height;
    for (Word y = 0; y < height; ++y) {
        if constexpr (Write) destination[y + 1] = static_cast<Word>((output.used - directory) * sizeof(Word));
        const Word* literal = pixels;
        const Word* rowEnd = pixels + width;
        while (pixels != rowEnd) {
            const Word pixel = *pixels;
            const Word* runEnd = pixels + 1;
            while (runEnd != rowEnd && *runEnd == pixel) ++runEnd;
            const auto count = static_cast<Word>(runEnd - pixels);
            if (count >= 3) {
                encodeLiterals(output, literal, pixels);
                output.put(pixel ? pixelAlphaClass(pixel) : 3);
                output.put(count);
                if (pixel) output.put(pixel);
                literal = runEnd;
            }
            pixels = runEnd;
        }
        encodeLiterals(output, literal, rowEnd);
    }
    return output.used;
}

bool packRecord(SpriteLeaseRecord& record) { // 0x1000B5D0
    const auto pixelCount = static_cast<std::uint64_t>(record.width) * record.height;
    if (pixelCount > record.storageBytes() / sizeof(Word) ||
        record.height >= maxAllocation / sizeof(Word)) return false;
    const auto* source = reinterpret_cast<const Word*>(record.storage());
    const auto words = encodePacked<false>(source, record.width, record.height, nullptr);
    if (words > (maxAllocation - 8) / sizeof(Word)) return false;
    const Word size = static_cast<Word>(words) * sizeof(Word);
    auto* pixels = allocateSpritePixels(size + 8);
    if (!pixels) return false;
    encodePacked<true>(source, record.width, record.height, reinterpret_cast<Word*>(pixels));
    record.adoptStorage(pixels, size);
    record.format = (record.format & ~classMask) | packedClass;
    return true;
}

bool unpackRecord(SpriteLeaseRecord& record) { // 0x1000B6D0
    Word size;
    auto pixels = expandPacked(record.storage(), record.storageBytes(), record.width, record.height, size);
    if (!pixels) return false;
    record.adoptStorage(pixels.release(), size);
    record.format = (record.format & ~classMask) | directClass;
    return true;
}

bool notifyConversion(SpriteLeaseState& state, Word id, Word encoding) {
    if (!state.notifyBitmapChanges || !state.dispatch) return false;
    struct {
        play50::Packet header;
        Word sprite, isPacked;
    } packet{{0x14, 0x895f, 2}, id & 0xffff, encoding};
    state.dispatch->vtable->send(state.dispatch, &packet.header);
    return true;
}

Word sendNoArguments(Dispatch& dispatch, Word event) {
    play50::Packet packet{0x0c, event, 0};
    return dispatch.vtable->send(&dispatch, &packet);
}

SpriteLeaseRecord* findRecord(SpriteLeaseState& state, Word id, Word selector) {
    return static_cast<SpriteLeaseRecord*>(findView(state.first, id, selector));
}

struct BitmapResource {
    BitmapResource(Dispatch& dispatch, Word id, bool releaseMissing = false)
        : dispatch(dispatch), id(id), data(dispatch.vtable->borrow(&dispatch, id, bitmapType)),
          releaseMissing(releaseMissing) {}
    ~BitmapResource() {
        if (data || releaseMissing) dispatch.vtable->release(&dispatch, id, bitmapType);
    }

    Dispatch& dispatch;
    Word id;
    const std::byte* data;
    bool releaseMissing;
};

void acquireUncached(SpriteLeaseState& state, const BitmapAcquirePacket& packet, Word& result) {
    if (!state.dispatch) return;
    auto& dispatch = *state.dispatch;
    PixelAllocation pixels;
    Word bytes, width, height, format;
    {
        const BitmapResource resource(dispatch, packet.id);
        if (!resource.data) return;
        if (state.notifyBitmapChanges) {
            struct {
                play50::Packet header;
                Word sprite;
            } message{{0x10, 0x8960, 1}, packet.id};
            dispatch.vtable->send(&dispatch, &message.header);
        }
        // Keep the original BMAP borrow alive through decoding.
        const Word resourceSize = dispatch.vtable->resourceSize(&dispatch, packet.id, bitmapType);
        pixels = loadBitmap(reinterpret_cast<const Byte*>(resource.data), resourceSize,
                            bytes, width, height, format, packet.request);
        if (!pixels) return;
    }
    Word encoding = (format & classMask) == packedClass ? packed : direct;
    if (encoding == packed && !(packet.request & packed)) {
        Word expandedBytes;
        pixels = expandPacked(pixels.get(), bytes, width, height, expandedBytes);
        if (!pixels) return;
        encoding = direct;
    }
    *packet.reply = {1, {pixels.release(), width, height, width * 4, (alphaMode(format) << 20) | temporary | encoding}};
    result = 1;
}

} // namespace

bool expandBitmapLz(const Byte* source, Word packedBytes, Byte* output, Word expandedBytes) {
    Word produced;
    return expandBitmapLzBounded(source, packedBytes, output, expandedBytes, produced) && produced == expandedBytes;
}

bool expandBitmapLzBounded(const Byte* source, Word packedBytes, Byte* output, Word capacity, Word& produced) {
    return BitmapLz(source, packedBytes).unpack(output, capacity, produced);
}

std::uint8_t* allocateSpritePixels(Word bytes) { // 0x10002E80
    if (bytes > maxAllocation) return nullptr;
    auto* base = static_cast<Byte*>(std::malloc(bytes + 16));
    if (!base) return nullptr;
    auto* aligned = reinterpret_cast<Byte*>((reinterpret_cast<std::uintptr_t>(base + 16)) & ~std::uintptr_t{7});
    std::memcpy(aligned - sizeof(base), &base, sizeof(base));
    return aligned;
}

SpriteLeaseRecord::~SpriteLeaseRecord() {
    if (storage_) freeAligned(storage_);
}

void SpriteLeaseRecord::adoptStorage(Byte* allocation, Word bytes) {
    if (storage_ && storage_ != allocation) freeAligned(storage_);
    storage_ = allocation;
    storageBytes_ = bytes;
    streamBytes = bytes;
    pixels = allocation;
}

SpriteLeaseRecord* loadSpriteRecord(Dispatch& dispatch, Word id, Word selector,
                                   std::uint16_t depth) { // 0x10006788 -> 0x10007AC0
    PixelAllocation pixels;
    Word bytes, width, height, format;
    Word streamBytes = 0;
    {
        const BitmapResource resource(dispatch, id);
        if (!resource.data) return nullptr;
        const Word size = dispatch.vtable->resourceSize(&dispatch, id, bitmapType);
        pixels = loadBitmap(reinterpret_cast<const Byte*>(resource.data), size,
                            bytes, width, height, format, direct | packed, &streamBytes);
        if (!pixels) return nullptr;
    }
    auto* record = new SpriteLeaseRecord;
    record->id = id;
    record->selector = selector;
    record->depth = depth;
    record->width = width;
    record->height = height;
    record->right = static_cast<Int>(width);
    record->bottom = static_cast<Int>(height);
    record->lastDrawn = {0, 0, record->right, record->bottom};
    record->format = format;
    record->scalePercent = 100.0;
    record->dirty = true;
    record->adoptStorage(pixels.release(), bytes);
    if (streamBytes) record->streamBytes = streamBytes;
    return record;
}

bool validSpritePackedStorage(const Byte* pixels, Word bytes, Word width, Word height) {
    if (!height) return true;
    PackedBitmap bitmap{pixels};
    if (!bitmap.open(bytes, height)) return false;
    for (Word y = 0; y < height; ++y)
        if (!bitmap.readRow(y, width, width, [](const PackedRun&, Word) {})) return false;
    return true;
}

void acquireBitmap(SpriteLeaseState& state, const BitmapAcquirePacket& packet, Word& result) { // 0x10004CB6
    result = 0;
    const Word id = packet.id;
    const Word request = packet.request;
    if (id == 0 || id == backingId || id == displayId) {
        if (!(request & direct)) return;
        if (id == displayId) {
            if (!state.dispatch) return;
            packet.reply->status = 1;
            auto* pixels = reinterpret_cast<Byte*>(sendNoArguments(*state.dispatch, 0xc3b8));
            packet.reply->view = {pixels, state.displayWidth, state.displayHeight, state.displayPitch, surfaceFlags};
        } else {
            *packet.reply = {1, {state.backingPixels, state.backingWidth, state.backingHeight,
                                 state.backingWidth * 4, surfaceFlags}};
        }
        result = 1;
        return;
    }
    auto* record = findRecord(state, id, packet.selector);
    if (!record) {
        if (!(request & cachedOnly)) acquireUncached(state, packet, result);
        return;
    }

    const Word kind = record->format & classMask;
    Word encoding;
    bool expand = false;
    if (kind == packedClass && (request & packed)) {
        encoding = packed;
    } else if ((request & direct) && (kind == directClass || (kind == packedClass && record->leaseCount == 0))) {
        encoding = direct;
        expand = kind == packedClass && record->storage();
    } else {
        return;
    }
    const Word previousSaved = record->savedFormat;
    if (record->leaseCount++ == 0) record->savedFormat = record->format;
    if (expand) {
        if (!unpackRecord(*record)) {
            --record->leaseCount;
            record->savedFormat = previousSaved;
            return;
        }
        notifyConversion(state, record->id, 0);
    }
    *packet.reply = {1, {record->storage(), record->width, record->height, record->width * 4,
                         (alphaMode(record->format) << 20) | encoding}};
    result = 1;
}

void releaseBitmap(SpriteLeaseState& state, const BitmapReleasePacket& packet, Word& result) { // 0x1000530E
    result = 0;
    const Word id = packet.id;
    if (id == backingId || id == displayId) {
        if (id == displayId) {
            if (!state.dispatch) return;
            sendNoArguments(*state.dispatch, 0xc3b9);
            result = 1;
        }
        if (packet.update) {
            state.pendingDisplayDamage.push_back({0, 0, static_cast<Int>(state.displayWidth),
                                                  static_cast<Int>(state.displayHeight)});
        }
        return;
    }
    auto* record = findRecord(state, id, packet.selector);
    if (!record) return;
    // Native decrements only when the signed count is positive.
    if (record->leaseCount && record->leaseCount < 0x80000000u) --record->leaseCount;
    if (record->leaseCount == 0 && record->storage()) {
        const Word current = record->format & classMask;
        const Word saved = record->savedFormat & classMask;
        bool notified = false;
        if (saved == packedClass && current == directClass && packRecord(*record)) {
            notified = notifyConversion(state, record->id, 1);
        } else if (saved == directClass && current == packedClass && unpackRecord(*record)) {
            notified = notifyConversion(state, record->id, 0);
        }
        if (notified && id && packet.update) record = findRecord(state, id, packet.selector);
    }
    if (id && packet.update && record) {
        record->dirty = true;
        record->pendingDamage.clear();
    }
    result = 1;
}

void freeBitmap(const BitmapFreePacket& packet) { // 0x10005A0C; no result write
    freeAligned(packet.pixels);
}

bool queryBitmapSize(SpriteLeaseState& state, Word id, Int* width, Int* height) { // 0x100045D7
    if (width) *width = 0;
    if (height) *height = 0;
    if (const auto* record = findView(state.first, id, 0)) {
        if (width) *width = static_cast<Int>(record->width);
        if (height) *height = static_cast<Int>(record->height);
        return true;
    }
    if (!state.dispatch) return false;
    auto& dispatch = *state.dispatch;
    const BitmapResource resource(dispatch, id);
    if (!resource.data) return false;
    if (!width && !height) return true;
    if (dispatch.vtable->resourceSize(&dispatch, id, bitmapType) < 6) return false;
    std::int16_t extent;
    if (width) {
        std::memcpy(&extent, resource.data + 4, sizeof extent);
        *width = extent;
    }
    if (height) {
        std::memcpy(&extent, resource.data + 2, sizeof extent);
        *height = extent;
    }
    return true;
}

Word queryBitmapAlphaMode(const SpriteLeaseState& state, Word id, Word selector) { // 0x100058C3
    if (id == backingId || id == displayId) return 2;
    const auto* record = findView(state.first, id, selector);
    return record ? alphaMode(record->format) : 0;
}

void requestBitmapStorage(SpriteLeaseState& state, Word id, Word selector,
                          bool usePacked) { // 0x100056DB / 0x1000574A
    auto* record = findRecord(state, id, selector);
    if (!record) return;
    const Word packedBit = packedClass ^ directClass;
    if (static_cast<Int>(record->leaseCount) > 0) {
        if (usePacked) record->savedFormat |= packedBit;
        else record->savedFormat &= ~packedBit;
        return;
    }
    if (!record->storage()) return;
    const auto kind = record->format & classMask;
    if (usePacked && kind == directClass && packRecord(*record)) notifyConversion(state, id, 1);
    else if (!usePacked && kind == packedClass && unpackRecord(*record)) notifyConversion(state, id, 0);
}

void expandSpriteStorage(SpriteLeaseState& state, SpriteLeaseRecord& record) {
    if (record.storage() && (record.format & classMask) == packedClass && unpackRecord(record))
        notifyConversion(state, record.id, 0);
}

void packSpriteStorage(SpriteLeaseState& state, SpriteLeaseRecord& record) {
    if (record.storage() && (record.format & classMask) == directClass && packRecord(record))
        notifyConversion(state, record.id, 1);
}

void markSpriteDirty(SpriteLeaseState& state, Word id, Word selector) { // 0x100044E1
    if (id) {
        if (auto* record = findRecord(state, id, selector)) {
            record->dirty = true;
            record->pendingDamage.clear();
        }
    }
}

void changeSpriteDisplayMode(SpriteLeaseState& state, Word mode) { // 0x100057B9
    if (!state.dispatch) return;
    auto& dispatch = *state.dispatch;
    struct {
        play50::Packet header;
        Word mode, reserved;
    } packet{{0x14, 0xc3c3, 2}, mode, 0};
    dispatch.vtable->send(&dispatch, &packet.header);
    state.pendingDisplayDamage.push_back({0, 0, static_cast<Int>(state.displayWidth),
                                          static_cast<Int>(state.displayHeight)});
}

namespace {

bool renderSpriteBitmap(const SpriteView& record, Word bytes, SpriteSurface32 surface,
                        BitmapDamage clip, SpritePosition phase) { // 0x10008DE0
    const Word kind = record.format & classMask;
    if ((kind != directClass && kind != packedClass) || !record.pixels || !surface.pixels ||
        surface.width > surface.pitch / sizeof(Word)) return false;
    using Edge = std::int64_t;
    const Edge left = (std::max<Edge>)({record.left, surface.origin.x, clip.left});
    const Edge top = (std::max<Edge>)({record.top, surface.origin.y, clip.top});
    const bool scaled = record.scalePercent != 100.0;
    const Edge spriteRight = scaled ? record.right : (std::min<Edge>)(record.right, Edge{record.left} + record.width);
    const Edge spriteBottom = scaled ? record.bottom : (std::min<Edge>)(record.bottom, Edge{record.top} + record.height);
    const Edge right = (std::min<Edge>)({spriteRight, clip.right, Edge{surface.origin.x} + surface.width});
    const Edge bottom = (std::min<Edge>)({spriteBottom, clip.bottom, Edge{surface.origin.y} + surface.height});
    if (right <= left || bottom <= top) return true;

    const Edge column = left - record.left + phase.x;
    const Edge sourceRow = top - record.top + phase.y;
    if (column < 0 || sourceRow < 0) return false;
    const Word width = static_cast<Word>(right - left);
    const Word height = static_cast<Word>(bottom - top);
    Byte* output = surface.pixels + static_cast<Word>(top - surface.origin.y) * surface.pitch +
                   static_cast<Word>(left - surface.origin.x) * sizeof(Word);
    if (scaled)
        return drawScaledBitmap(record, bytes, output, surface.pitch, width, height, column, sourceRow);
    const Word first = static_cast<Word>(column);
    const Word last = first + width;
    Word row = static_cast<Word>(sourceRow);
    if (kind == directClass) {
        const auto stride = static_cast<std::uint64_t>(record.width) * sizeof(Word);
        const auto start = (std::uint64_t{row} * stride) + std::uint64_t{first} * sizeof(Word);
        if (start + (height - 1) * stride + std::uint64_t{width} * sizeof(Word) > bytes) return false;
        const Byte* input = record.pixels + static_cast<std::size_t>(start);
        const Word mode = alphaMode(record.format);
        for (Edge y = top; y < bottom; ++y) {
            drawDirectRow(output, input, last - first, mode);
            if (y + 1 != bottom) {
                input += static_cast<std::size_t>(stride);
                output += surface.pitch;
            }
        }
    } else {
        PackedBitmap bitmap{record.pixels};
        if (column + width > record.width || sourceRow + height > record.height ||
            !bitmap.open(bytes, record.height)) return false;
        for (Edge y = top; y < bottom; ++y, ++row) {
            if (!drawPackedRow(bitmap, row, record.width, first, last, output)) return false;
            if (y + 1 != bottom) output += surface.pitch;
        }
    }
    return true;
}

SpriteLeaseRecord* firstSpriteId(SpriteLeaseState& state, Word id) {
    auto* record = state.first;
    while (record && record->id != id) record = static_cast<SpriteLeaseRecord*>(record->next);
    return record;
}

struct DisplayPixels {
    Dispatch& dispatch;
    bool active;
    ~DisplayPixels() {
        if (active) sendNoArguments(dispatch, 0xc3b9);
    }
};

} // namespace

bool drawSpriteBitmap(const SpriteLeaseRecord& record, SpriteSurface32 surface, BitmapDamage clip) {
    return renderSpriteBitmap(record, record.storageBytes(), surface, clip, {});
}

void blitSpriteRegion(SpriteLeaseState& state, Word destination, Word source,
                      SpritePosition position, float percent) { // 0x100097D0
    if (!state.dispatch) return;
    auto& dispatch = *state.dispatch;
    const BitmapResource resource(dispatch, source, true);
    const auto lowSource = static_cast<std::uint16_t>(source);
    DisplayPixels display{dispatch, lowSource == 0xfffe};
    SpriteView view{};
    view.format = 0x4021;
    SpriteLeaseRecord* cached = nullptr;
    PixelAllocation loaded;
    Word bytes = 0;
    if (lowSource == 0xffff) {
        view.pixels = state.backingPixels;
        view.width = state.backingWidth;
        view.height = state.backingHeight;
    } else if (display.active) {
        view.pixels = reinterpret_cast<const Byte*>(sendNoArguments(dispatch, 0xc3b8));
        view.width = state.displayPitch / 4;
        view.height = state.displayHeight;
    } else if ((cached = firstSpriteId(state, source))) {
        view.pixels = cached->pixels;
        view.width = cached->width;
        view.height = cached->height;
        bytes = cached->storageBytes();
    } else if (resource.data) {
        const Word extent = dispatch.vtable->resourceSize(&dispatch, source, bitmapType);
        loaded = loadBitmap(reinterpret_cast<const Byte*>(resource.data), extent, bytes,
                            view.width, view.height, view.format, direct | packed);
        view.pixels = loaded.get();
    }
    if (!view.pixels || !view.width || !view.height || !(percent > 0) || !std::isfinite(percent)) return;
    if (lowSource == 0xffff || display.active) {
        const auto extent = std::uint64_t{view.width} * view.height;
        if (extent > maxAllocation / 4) return;
        bytes = static_cast<Word>(extent * 4);
    }
    if ((view.format & classMask) == directClass && std::uint64_t{view.width} * view.height > bytes / 4)
        return;

    const auto span = [percent](Word full) {
        return 1.0 + std::floor((static_cast<double>(full) - 0.1) * percent * 0.01);
    };
    const double right = position.x + span(view.width);
    const double bottom = position.y + span(view.height);
    const double clippedRight = display.active ? position.x + span(state.displayWidth) : right;
    constexpr Int maxCoordinate = (std::numeric_limits<Int>::max)();
    if (right > maxCoordinate || bottom > maxCoordinate || clippedRight > maxCoordinate) return;
    view.left = position.x;
    view.top = position.y;
    view.right = static_cast<Int>(right);
    view.bottom = static_cast<Int>(bottom);
    view.scalePercent = percent;

    SpriteSurface32 surface{};
    if (static_cast<std::uint16_t>(destination) == 0xffff) {
        surface = {state.backingPixels, state.backingWidth, state.backingHeight, state.backingWidth * 4, {}};
    } else {
        if (static_cast<std::uint16_t>(destination) == 0xfffe) return;
        auto* target = firstSpriteId(state, destination);
        if (!target) return;
        expandSpriteStorage(state, *target);
        if ((target->format & classMask) != directClass ||
            std::uint64_t{target->width} * target->height > target->storageBytes() / 4 ||
            (target == cached && target->pixels != view.pixels)) return;
        surface = {target->storage(), target->width, target->height, target->width * 4, {}};
    }
    renderSpriteBitmap(view, bytes, surface,
                       {view.left, view.top, static_cast<Int>(clippedRight), view.bottom},
                       state.displayOrigin);
}

} // namespace nr2003::paintkit::spriteeng
