#include "paintkit_sprstuff_single.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <memory>

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr Word rgb = 0x00ffffff;
constexpr Word alpha = 0xff000000;

Word selected(Word flags) noexcept {
    return ((flags & 0xf000) ? 0xff0000u : 0) | ((flags & 0xf00) ? 0xff00u : 0) |
           ((flags & 0xf0) ? 0xffu : 0) | ((flags & 0xf) ? alpha : 0);
}

Word weight(Word byte) noexcept { return byte + (byte >> 7); }

Word mix(Word a, Word b, Word w) noexcept {
    if (w == 256) return b;
    if (w == 0) return a;
    constexpr Word lanes = 0x00ff00ff;
    const Word rb = (((a & lanes) * (256 - w) + (b & lanes) * w) >> 8) & lanes;
    const Word ag = (((a >> 8) & lanes) * (256 - w) + ((b >> 8) & lanes) * w) & (lanes << 8);
    return rb | ag;
}

Word merge(Word base, Word value, Word mask) noexcept { return (value & mask) | (base & ~mask); }

Int alphaClass(Word color) noexcept {
    const Word a = color >> 24;
    return a == 0 ? 1 : (a == 255 ? 2 : 0);
}

template<class... Args>
Word send(Host* host, Word id, Args... args) {
    struct {
        play50::Packet packet;
        Word words[sizeof...(Args)];
    } request{{12 + 4 * sizeof...(Args), id, sizeof...(Args)}, {static_cast<Word>(args)...}};
    return host->vtable->send(host, &request.packet);
}

struct Region {
    Word* target;
    const Word* mask;
    Int target_stride, mask_stride;
    Int width, height;
};

Word loadPacked(const Byte* bytes) noexcept {
    Word value;
    std::memcpy(&value, bytes, sizeof value);
    return value;
}

// 100053D0. Packed tags classify coverage; color always comes from the command.
void paintPacked(const Region& area, const PixelView& view, Int mask_x, Int mask_y,
                 Word color, Word channels) noexcept {
    if (!channels || area.width == 0 || area.height == 0) return;
    const Word write = ((channels & rgb) ? rgb : 0) | (channels & alpha);
    const auto row_count = loadPacked(view.pixels);
    const Byte* const commands = view.pixels + (static_cast<std::size_t>(row_count) + 1) * 4;
    const auto start = static_cast<Word>(mask_x);
    const auto end = start + static_cast<Word>(area.width);
    for (Int y = 0; y < area.height; ++y) {
        const auto row = static_cast<Word>(mask_y + y);
        if (row >= row_count) break;
        const Byte* cursor = commands + loadPacked(view.pixels + (row + 1) * 4);
        Word* const out = area.target + y * area.target_stride;
        Word x = 0;
        while (x < end) {
            const Word tag = loadPacked(cursor);
            cursor += 4;
            Word length = 1;
            if (tag < 7) {
                length = loadPacked(cursor);
                cursor += 4;
                if (length == 0 || length > view.width - x) break;
            }
            const Word left = std::max(x, start), right = std::min(x + length, end);
            if (left < right) {
                if (tag == 1 || tag == 5 || tag == 8) {
                    for (Word i = left; i < right; ++i) out[i - start] = merge(out[i - start], color, write);
                } else if (tag == 2 || tag == 6 || tag == 9) {
                    for (Word i = left; i < right; ++i) {
                        const auto coverage = loadPacked(cursor + (tag == 6 ? (i - x) * 4 : 0)) >> 24;
                        Word& pixel = out[i - start];
                        pixel = mix(pixel, merge(pixel, color, write), weight(coverage));
                    }
                }
            }
            if (tag < 3 || (tag >= 7 && tag <= 9)) cursor += 4;
            else if (tag >= 4 && tag <= 6) cursor += length * 4;
            x += length;
        }
    }
}

using Channels = std::array<Word, 4>;

void addPixel(Channels& sum, Word pixel) noexcept {
    for (unsigned k = 0; k < 4; ++k) sum[k] += (pixel >> (k * 8)) & 0xffu;
}

void advanceColumn(Channels& sum, Word old, Word next) noexcept {
    for (unsigned k = 0; k < 4; ++k) sum[k] += ((next >> (k * 8)) & 0xffu) - ((old >> (k * 8)) & 0xffu);
}

// 100107DF builds the padded snapshot before any pixel changes in 0xA/0xE/0xF.
void filterRegion(const Region& area, const PixelView& view, const SingleRaster& request, Word mask) {
    if (area.width == 0 || area.height == 0 || !mask) return;
    const auto stride = static_cast<std::size_t>(area.width) + 4;
    const auto rows = static_cast<std::size_t>(area.height) + 4;
    if (rows + 4 > (std::numeric_limits<std::size_t>::max)() / sizeof(Word) / stride) return;
    auto snapshot = std::unique_ptr<Word[]>(new Word[stride * rows]);
    auto columns = std::unique_ptr<Channels[]>(new Channels[stride]{});
    const bool interior = request.x >= 2 && request.y >= 2 &&
                          static_cast<Word>(request.x + area.width + 1) < view.width - 1 &&
                          static_cast<Word>(request.y + area.height + 1) < view.height - 1;
    const Word* const base = reinterpret_cast<const Word*>(view.pixels);
    for (std::size_t y = 0; y < rows; ++y) {
        const auto sy = static_cast<Int>(y) - 2;
        Word* const dst = snapshot.get() + y * stride;
        if (interior) {
            const Word* const src = base + (request.y + sy) * area.target_stride + request.x - 2;
            std::copy_n(src, stride, dst);
        } else {
            const Word* const src = area.target + std::clamp<Int>(sy, 0, area.height - 1) * area.target_stride;
            dst[0] = dst[1] = src[0];
            std::copy_n(src, area.width, dst + 2);
            dst[stride - 2] = dst[stride - 1] = src[area.width - 1];
        }
    }
    for (unsigned y = 0; y < 5; ++y)
        for (std::size_t x = 0; x < stride; ++x) addPixel(columns[x], snapshot[y * stride + x]);
    const Word amount = weight(static_cast<Word>(request.setting));
    for (Int y = 0; y < area.height; ++y) {
        Word* const out = area.target + y * area.target_stride;
        const Word* const source_mask = area.mask ? area.mask + y * area.mask_stride : nullptr;
        Channels sum{};
        for (unsigned x = 0; x < 5; ++x)
            for (unsigned k = 0; k < 4; ++k) sum[k] += columns[x][k];
        for (Int x = 0; x < area.width; ++x) {
            const Word before = out[x];
            Word filtered = 0;
            for (unsigned k = 0; k < 4; ++k) {
                const unsigned bit = k * 8;
                Word value = ((sum[k] + 12) * 0xa3du) >> 16;
                const Word prior = (before >> bit) & 0xffu;
                if (request.mode == 0xe) value = std::max(value, prior);
                if (request.mode == 0xf) value = std::min(value, prior);
                filtered |= value << bit;
            }
            Word after = merge(before, mix(before, filtered, amount), mask);
            if (source_mask) after = mix(before, after, weight(source_mask[x] >> 24));
            out[x] = after;
            if (x + 1 < area.width)
                for (unsigned k = 0; k < 4; ++k) sum[k] += columns[x + 5][k] - columns[x][k];
        }
        if (y + 1 < area.height) {
            const Word* const prev = snapshot.get() + y * stride;
            const Word* const next = prev + stride * 5;
            for (std::size_t x = 0; x < stride; ++x) advanceColumn(columns[x], prev[x], next[x]);
        }
    }
}

std::array<Byte, 256> toneTable(Word setting) noexcept {
    std::array<Byte, 256> lut;
    const Int brightness = static_cast<Int>(setting & 255);
    const Int contrast = static_cast<Int>((setting >> 8) & 255);
    for (Int i = 0; i < 256; ++i) {
        Int n = i;
        if (contrast < 100) n = ((i - 128) * contrast + 0x3232) / 100;
        else if (contrast > 100) n = ((200 - contrast) * i + (i < 128 ? 50 : -0x636a + contrast * 255)) / 100;
        n = std::clamp<Int>(n, 0, 255);
        if (brightness < 100) n = (n * brightness + 50) / 100;
        else if (brightness > 100) n = ((200 - brightness) * n - 0x636a + brightness * 255) / 100;
        lut[i] = static_cast<Byte>(std::clamp<Int>(n, 0, 255));
    }
    return lut;
}

// 10007C00 and 1000CA80 share the color arithmetic; the first also applies mask alpha.
void paintDirect(const Region& area, const PixelView& view, const SingleRaster& request,
                 Word color, Int mask_alpha, Int& target_alpha) {
    Word channels = selected(request.channels);
    const bool writes_alpha = (channels & alpha) != 0;
    const bool writes_rgb = (channels & rgb) != 0;
    const Word mode = request.mode;
    const Int setting = request.setting;
    switch (mode) {
        case 2:
            if (writes_alpha) {
                target_alpha = std::min(target_alpha, alphaClass(color));
                if (area.mask && mask_alpha == 0) target_alpha = 0;
            }
            if (setting == 0 && writes_rgb) channels |= rgb;
            break;
        case 3: case 4:
            if (writes_alpha && (area.mask || (color & alpha))) target_alpha = 0;
            break;
        case 7: case 0xa: case 0xe: case 0xf:
            if (writes_alpha) target_alpha = 0;
            break;
        case 8:
            if (writes_alpha) {
                if (area.mask) target_alpha = 0;
                else if (target_alpha == 2) target_alpha = 1;
            }
            break;
        case 9: channels &= rgb; break;
        case 0x10: channels = writes_rgb ? rgb : 0; break;
        default: return;
    }
    if (!channels) return;
    if (mode == 0xa || mode == 0xe || mode == 0xf) {
        if (!area.mask && writes_rgb) channels |= rgb;
        filterRegion(area, view, request, channels);
        return;
    }
    const auto amount = weight(static_cast<Word>(setting));
    const auto factor = static_cast<Word>(static_cast<Int>(static_cast<Word>(setting) << 8) / 100);
    std::array<Byte, 256> lut;
    if (mode == 0x10) lut = toneTable(static_cast<Word>(setting));
    for (Int y = 0; y < area.height; ++y) {
        Word* const out = area.target + y * area.target_stride;
        const Word* const opacity = area.mask ? area.mask + y * area.mask_stride : nullptr;
        for (Int x = 0; x < area.width; ++x) {
            Word cover = opacity ? opacity[x] >> 24 : 255;
            if (!cover) continue;
            const Word base = out[x];
            Word value = color;
            switch (mode) {
                case 2:
                    if (setting > 0 && (base >> 24) < static_cast<Word>(setting)) continue;
                    if (setting < 0 && (base >> 24) >= 0u - static_cast<Word>(setting)) continue;
                    if (setting == 0 && mask_alpha != 0) cover = 255;
                    break;
                case 3: case 4: case 7:
                    value = 0;
                    for (unsigned k = 0; k < 32; k += 8) {
                        if (!(channels & (0xffu << k))) continue;
                        const Word a = (base >> k) & 0xffu;
                        const Word b = (color >> k) & 0xffu;
                        const auto v = mode == 7 ? std::min((a * factor) >> 8, 255u) :
                                       mode == 3 ? std::min(a + b, 255u) : a - std::min(a, b);
                        value |= v << k;
                    }
                    break;
                case 8: value = mix(base, ~base, amount); break;
                case 9: {
                    const Word gray = ((base & 255) * 4 + ((base >> 8) & 255) * 18 + ((base >> 16) & 255) * 10) >> 5;
                    value = mix(base, gray * 0x10101u, amount);
                    break;
                }
                case 0x10:
                    value = (static_cast<Word>(lut[(base >> 16) & 255]) << 16) |
                            (static_cast<Word>(lut[(base >> 8) & 255]) << 8) | lut[base & 255];
                    break;
            }
            out[x] = mix(base, merge(base, value, channels), weight(cover));
        }
    }
}

bool clipAxis(Int& at, Int& mask_at, Int& count, Word limit, Word mask_limit) noexcept {
    const auto offset = std::max<std::int64_t>(0, std::max(-static_cast<std::int64_t>(at), -static_cast<std::int64_t>(mask_at)));
    const auto end = std::min<std::int64_t>(count, std::min(static_cast<std::int64_t>(limit) - at,
                                                          static_cast<std::int64_t>(mask_limit) - mask_at));
    if (end < offset || at + offset >= limit) return false;
    at = static_cast<Int>(at + offset);
    mask_at = static_cast<Int>(mask_at + offset);
    count = static_cast<Int>(end - offset);
    return true;
}

} // namespace

// 10010400 handles the three single-target packet shapes.
void rasterSingle(Host* const& host, SingleRaster request) {
    if (!host) return;
    PixelLease target(host), mask(host);
    if (!target.borrow(request.destination, 0, 0x10001)) return;
    if (!request.mode) request.mode = 2;
    if (request.x == 0 && request.y == 0 && request.width == 0 && request.height == 0) {
        request.width = static_cast<Int>(target.view.width);
        request.height = static_cast<Int>(target.view.height);
    }
    constexpr Word unclipped = 0x7fffffffu;
    if (!clipAxis(request.x, request.mask_x, request.width, target.view.width, unclipped) ||
        !clipAxis(request.y, request.mask_y, request.height, target.view.height, unclipped)) return;
    Int target_alpha = static_cast<Int>(send(host, 0x895b, request.destination, 0));
    Int mask_alpha = 0;
    if (request.mask) {
        mask_alpha = static_cast<Int>(send(host, 0x895b, request.mask, 0));
        if (mask_alpha != 2) {
            const Word flags = request.mode == 2 && request.setting == 0 ? 3 : 1;
            if (!mask.borrow(request.mask, 0, flags) ||
                !clipAxis(request.x, request.mask_x, request.width, target.view.width, mask.view.width) ||
                !clipAxis(request.y, request.mask_y, request.height, target.view.height, mask.view.height)) return;
        }
    }
    const auto target_stride = static_cast<Int>(target.view.width);
    const auto mask_stride = static_cast<Int>(mask.view.width);
    const bool packed = (mask.view.flags & 0xffffu) == 2;
    auto* const target_pixels = reinterpret_cast<Word*>(target.view.pixels) +
                                request.y * target_stride + request.x;
    const auto* const mask_pixels = mask.view.pixels && !packed
        ? reinterpret_cast<const Word*>(mask.view.pixels) + request.mask_y * mask_stride + request.mask_x : nullptr;
    const Region area{target_pixels, mask_pixels, target_stride, mask_stride, request.width, request.height};
    const Word color = ((request.red & 255) << 16) | ((request.green & 255) << 8) |
                       (request.blue & 255) | ((request.alpha & 255) << 24);
    if (packed) {
        const auto channels = selected(request.channels);
        if (channels & alpha) target_alpha = std::min({target_alpha, mask_alpha, alphaClass(color)});
        paintPacked(area, mask.view, request.mask_x, request.mask_y, color, channels);
    } else {
        paintDirect(area, target.view, request, color, mask_alpha, target_alpha);
    }
    if (!(request.channels & 0x100000u))
        send(host, 0x8948, request.destination, 0, request.x, request.y,
             request.x + request.width, request.y + request.height);
    send(host, 0x895c, request.destination, 0, target_alpha);
}

} // namespace nr2003::paintkit::sprstuff
