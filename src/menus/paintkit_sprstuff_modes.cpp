#include "paintkit_sprstuff_modes.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <limits>

namespace nr2003::paintkit::sprstuff {
namespace {

template<class... Args>
Word send(Host* host, Word id, Args... args) {
    struct {
        play50::Packet header;
        Word words[sizeof...(Args)];
    } packet{{12 + 4 * sizeof...(Args), id, sizeof...(Args)}, {static_cast<Word>(args)...}};
    return host->vtable->send(host, &packet.header);
}

void damage(const ModeRasterWork& work) {
    if ((work.channels & 0x100000u) == 0)
        send(work.host, 0x8948, work.target_id, 0, 0, 0, work.width, work.height);
}

Word selectedChannels(Word flags) noexcept {
    return ((flags & 0x000fu) ? 0xff000000u : 0) | ((flags & 0x00f0u) ? 0x000000ffu : 0) |
           ((flags & 0x0f00u) ? 0x0000ff00u : 0) | ((flags & 0xf000u) ? 0x00ff0000u : 0);
}

Word blend(Word first, Word second, Word mask, Word weight) noexcept {
    Word mixed = 0;
    for (unsigned shift = 0; shift < 32; shift += 8) {
        const Word a = (first >> shift) & 0xffu;
        if (!(mask & (0xffu << shift))) continue;
        const Word b = (second >> shift) & 0xffu;
        mixed |= (((a * 256 + (b - a) * weight) >> 8) & 0xffu) << shift;
    }
    return (mixed & mask) | (first & ~mask);
}

void copyRows(ModeRasterWork& work, const Word* source, Int stride) noexcept {
    for (Int y = 0; y < work.height; ++y) {
        const Word* in = source + y * stride;
        Word* out = work.target + y * work.target_stride;
        for (Int x = 0; x < work.width; ++x) out[x] = in[x];
    }
}

// 10001DC0 blends the first sprite toward a constant RGBA color.
void blendColor(ModeRasterWork& work) {
    if (work.strength == 0) {
        copyRows(work, work.first, work.first_stride);
        work.target_alpha = std::min(work.first_alpha, work.target_alpha);
    } else {
        const Word* c = work.data;
        const Word color = c ? ((c[3] & 0xffu) << 24) | ((c[0] & 0xffu) << 16) |
                                 ((c[1] & 0xffu) << 8) | (c[2] & 0xffu) : 0;
        const Word mask = selectedChannels(work.channels);
        const Int alpha_mode = (color >> 24) == 0 ? 1 : ((color >> 24) == 255 ? 2 : 0);
        if (work.strength == 255 && mask == 0xffffffffu) {
            for (Int y = 0; y < work.height; ++y)
                std::fill_n(work.target + y * work.target_stride, work.width, color);
            work.target_alpha = std::min(alpha_mode, work.target_alpha);
        } else {
            const Word weight = work.strength + (work.strength >> 7);
            work.target_alpha = std::min(work.first_alpha, work.target_alpha);
            if ((mask & 0xff000000u) && (work.first_alpha != 2 || alpha_mode != 2)) work.target_alpha = 0;
            for (Int y = 0; y < work.height; ++y) {
                const Word* in = work.first + y * work.first_stride;
                Word* out = work.target + y * work.target_stride;
                for (Int x = 0; x < work.width; ++x) out[x] = blend(in[x], color, mask, weight);
            }
        }
    }
    damage(work);
}

// 100036F0 blends corresponding pixels from the two sprites.
void blendSprites(ModeRasterWork& work) {
    damage(work);
    if (work.strength == 0) {
        copyRows(work, work.first, work.first_stride);
        work.target_alpha = work.first_alpha;
        return;
    }
    const Word mask = selectedChannels(work.channels);
    if (work.strength == 255 && mask == 0xffffffffu) {
        copyRows(work, work.second, work.second_stride);
        work.target_alpha = work.second_alpha;
        return;
    }
    if ((mask & 0xff000000u) && (work.first_alpha != 2 || work.second_alpha != 2)) work.target_alpha = 0;
    const Word weight = work.strength + (work.strength >> 7);
    for (Int y = 0; y < work.height; ++y) {
        const Word* a = work.first + y * work.first_stride;
        const Word* b = work.second + y * work.second_stride;
        Word* out = work.target + y * work.target_stride;
        for (Int x = 0; x < work.width; ++x) out[x] = blend(a[x], b[x], mask, weight);
    }
}

// 10003A30 writes a normalized square filter at the center of each window.
void filterSprite(ModeRasterWork& work) {
    if (work.first_stride != work.target_stride) return;
    const Int side = static_cast<Int>(work.options);
    if (!work.data || side <= 0 || side > work.width || side > work.height) return;
    Word total = 0;
    const auto count = static_cast<std::size_t>(side) * side;
    for (std::size_t i = 0; i < count; ++i) total += work.data[i];
    const Int divisor = static_cast<Int>(total);
    if (divisor == 0) return;
    const Int pivot = side / 2;
    for (Int y = 0; y < work.height - side; ++y) {
        Word* out = work.target + (y + pivot) * work.target_stride + pivot;
        for (Int x = 0; x < work.width - side; ++x) {
            Word total_bgra[4]{};
            const Word* weight = work.data;
            for (Int i = 0; i < side; ++i) {
                const Word* in = work.first + (y + i) * work.first_stride + x;
                for (Int j = 0; j < side; ++j) {
                    const Word pixel = in[j], w = *weight++;
                    for (unsigned k = 0; k < 4; ++k) total_bgra[k] += ((pixel >> (8 * k)) & 0xffu) * w;
                }
            }
            Word pixel = 0;
            for (unsigned k = 0; k < 4; ++k) {
                const auto value = static_cast<std::int64_t>(static_cast<Int>(total_bgra[k])) / divisor;
                pixel |= static_cast<Word>(std::clamp<std::int64_t>(value, 0, 255)) << (8 * k);
            }
            out[x] = pixel;
        }
    }
    damage(work);
}

bool clipAxis(Int& a, Int& b, Int& count, Word limit_a, Word limit_b) noexcept {
    const auto left = std::max<std::int64_t>(0, std::max(-static_cast<std::int64_t>(a), -static_cast<std::int64_t>(b)));
    const auto right = std::min<std::int64_t>(count, std::min(static_cast<std::int64_t>(limit_a) - a,
                                                            static_cast<std::int64_t>(limit_b) - b));
    if (right < left || a + left > (std::numeric_limits<Int>::max)() ||
        b + left > (std::numeric_limits<Int>::max)()) return false;
    count = static_cast<Int>(right - left);
    a = static_cast<Int>(a + left);
    b = static_cast<Int>(b + left);
    return true;
}

} // namespace

// 10003D30 acquires both sources, creates or crops the target, then reacquires it for drawing.
void rasterMode(Host* const& host, const Word* words) {
    const Word first_id = words[0], second_id = words[1] ? words[1] : first_id, target_id = words[2];
    if (!host || !first_id || static_cast<Int>(target_id) <= 0) return;
    const Word mode = words[10] ? words[10] : 0x11;
    auto* const original_host = host;
    PixelLease first(original_host), second(original_host), target(original_host);
    first.borrow(first_id, 0, 1);
    second.borrow(second_id, 0, 1);
    const bool has_target = target.borrow(target_id, 0, 0x10003);
    if (!first.view.pixels || !second.view.pixels) return;
    Int ax = static_cast<Int>(words[3]), ay = static_cast<Int>(words[4]);
    Int bx = static_cast<Int>(words[5]), by = static_cast<Int>(words[6]);
    Int width = static_cast<Int>(words[7]), height = static_cast<Int>(words[8]);
    if (!clipAxis(ax, bx, width, first.view.width, second.view.width) ||
        !clipAxis(ay, by, height, first.view.height, second.view.height)) return;
    if (has_target) {
        target.release();
        send(host, 0x8955, target_id, 0, 0, width, height);
    } else {
        send(host, 0x894e, target_id, width, height, 0, 0, 0, 255);
        send(host, 0x895c, target_id, 0, 2);
    }
    if (!target.borrow(target_id, 0, 0x10001) || width == 0 || height == 0) return;
    const auto first_alpha = static_cast<Int>(send(host, 0x895b, first_id, 0));
    const auto second_alpha = static_cast<Int>(send(host, 0x895b, second_id, 0));
    const auto target_alpha = static_cast<Int>(send(host, 0x895b, target_id, 0));
    if (static_cast<Word>(width) > target.view.width || static_cast<Word>(height) > target.view.height) return;
    ModeRasterWork work{host,
                        reinterpret_cast<const Word*>(first.view.pixels) + ay * first.view.width + ax,
                        reinterpret_cast<const Word*>(second.view.pixels) + by * second.view.width + bx,
                        reinterpret_cast<Word*>(target.view.pixels),
                        static_cast<Int>(first.view.width), static_cast<Int>(second.view.width),
                        static_cast<Int>(target.view.width), width, height, target_id,
                        words[9], words[11], words[12], reinterpret_cast<const Word*>(words[13]),
                        first_alpha, second_alpha, target_alpha};
    switch (mode) {
        case 0x11: blendColor(work); break;
        case 0x12: dissolveRaster(work); break;
        case 0x13: blendSprites(work); break;
        case 0x15: filterSprite(work); break;
    }
    send(host, 0x895c, target_id, 0, work.target_alpha);
}

} // namespace nr2003::paintkit::sprstuff
