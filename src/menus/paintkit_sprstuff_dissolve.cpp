#include "../platform/msvc_alias.h"
#include "paintkit_sprstuff_modes.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <limits>
#include <vector>

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr Word suppressDamage = 0x100000;
constexpr Word allChannels = 0xffffffff;
constexpr double coverageScale = 1.0 / 255.0;

struct DamagePacket {
    play50::Packet header{0x24, 0x8948, 6};
    Word id, selector;
    Int left, top, right, bottom;
};
NR_ASSERT_LAYOUT_32((sizeof(DamagePacket) == 0x24), "");

void notifyDamage(const ModeRasterWork& work, Int left, Int top, Int right, Int bottom) {
    if ((work.channels & suppressDamage) || !work.host) return;
    DamagePacket packet{{0x24, 0x8948, 6}, work.target_id, 0, left, top, right, bottom};
    work.host->vtable->send(work.host, &packet.header);
}

Word pixelMask(Word channels) {
    return (channels & 0xf000 ? 0x00ff0000u : 0) |
           (channels & 0x0f00 ? 0x0000ff00u : 0) |
           (channels & 0x00f0 ? 0x000000ffu : 0) |
           (channels & 0x000f ? 0xff000000u : 0);
}

void copyRect(const ModeRasterWork& work, bool fromSecond, Word mask,
              Int left, Int top, Int right, Int bottom) {
    if (!mask || left >= right || top >= bottom) return;
    const Word* source = fromSecond ? work.second : work.first;
    const Int sourceStride = fromSecond ? work.second_stride : work.first_stride;
    for (Int y = top; y < bottom; ++y) {
        const Word* src = source + y * sourceStride + left;
        Word* dst = work.target + y * work.target_stride + left;
        const Int count = right - left;
        if (mask == allChannels) {
            // Native copies forward even when the sprite areas overlap.
            for (Int i = 0; i < count; ++i) dst[i] = src[i];
        } else {
            for (Int i = 0; i < count; ++i) dst[i] = (dst[i] & ~mask) | (src[i] & mask);
        }
    }
}

void copyWhole(ModeRasterWork& work, bool fromSecond, Word mask) {
    copyRect(work, fromSecond, mask, 0, 0, work.width, work.height);
    work.target_alpha = fromSecond ? work.second_alpha : work.first_alpha;
    notifyDamage(work, 0, 0, work.width, work.height);
}

// 10002200, 10002210, 1003874a and 10038757. The stock DLL uses its own CRT state.
struct DissolveRandom {
    Word state;

    Int index(float lastIndex, Int extent) {
        state = state * 0x343fdu + 0x269ec3u;
        constexpr float unit = 1.0f / 32767.0f;
        const Int sample = static_cast<Int>(((state >> 16) & 0x7fffu) * static_cast<double>(unit) *
                                            lastIndex + 0.5);
        // A very large extent can round up in the native float conversion.
        return std::min(sample, extent - 1);
    }
};

Int coverageCount(Int cells, Int strength) {
    // The integer multiply wraps to a signed dword before the floating-point conversion.
    const Int product = static_cast<Int>(static_cast<Word>(cells) * static_cast<Word>(strength));
    return static_cast<Int>((product + 0.0001) * coverageScale);
}

// 1000281f–10002ac4. Pick a prefix shared by both strength settings.
std::vector<Byte> selectCells(Int columns, Int rows, Int cells, Int lower, Int upper, Word seed) {
    std::vector<Byte> mask(cells);
    DissolveRandom random{seed};
    const Int direct = static_cast<Int>(std::min(static_cast<double>(upper), cells * 0.8));
    const auto marker = [lower](Int ordinal) -> Byte { return ordinal < lower ? 1 : 2; };
    const float lastX = static_cast<float>(columns - 1);
    const float lastY = static_cast<float>(rows - 1);
    for (Int ordinal = 0; ordinal < direct; ++ordinal) {
        Int x = random.index(lastX, columns);
        Int y = random.index(lastY, rows);
        Int step = 3;
        while (mask[y * columns + x]) {
            // Start with a stride of three columns. After a wrap, scan every column.
            if (x < columns - step) {
                x += step;
            } else {
                x = 0;
                if (++y == rows) {
                    y = 0;
                    step = 1;
                }
            }
        }
        mask[y * columns + x] = marker(ordinal);
    }
    if (direct >= upper) return mask;

    // Store the original row-major list. Keeping its positions fixed preserves random index ties.
    std::vector<Int> remaining;
    remaining.reserve(cells - direct);
    for (Int i = 0; i < cells; ++i) {
        if (!mask[i]) remaining.push_back(i);
    }
    const Int count = static_cast<Int>(remaining.size());
    const float last = static_cast<float>(count - 1);
    for (Int ordinal = direct; ordinal < upper; ++ordinal) {
        Int i = random.index(last, count);
        while (mask[remaining[i]]) {
            if (++i == count) i = 0;
        }
        mask[remaining[i]] = marker(ordinal);
    }
    return mask;
}

} // namespace

// 10002230, called for raster mode 0x12 by 10004537.
void dissolveRaster(ModeRasterWork& work) {
    const Int previous = work.data ? static_cast<Int>(work.data[0]) : 0;
    if (!work.data) notifyDamage(work, 0, 0, work.width, work.height);

    const Int block = static_cast<Int>(work.options);
    if (!block) return;
    const Int strength = static_cast<Int>(work.strength);
    if (!strength) {
        copyWhole(work, false, allChannels);
        return;
    }
    const Word mask = pixelMask(work.channels);
    if (strength == 255 && mask == allChannels) {
        copyWhole(work, true, allChannels);
        return;
    }
    if (block < 0 || work.width < 0 || work.height < 0) return;

    // Retain an already lower destination alpha mode; otherwise use the higher source mode.
    if (work.target_alpha >= std::min(work.first_alpha, work.second_alpha)) {
        work.target_alpha = std::max(work.first_alpha, work.second_alpha);
    }

    const Int columns = static_cast<Int>(static_cast<double>(work.width) / block + 0.9999);
    const Int rows = static_cast<Int>(static_cast<double>(work.height) / block + 0.9999);
    if (columns && rows > std::numeric_limits<Int>::max() / columns) return;
    const Int cells = columns * rows;
    const Int current = coverageCount(cells, std::min(strength, 255));
    if (current >= cells) {
        copyWhole(work, true, mask);
        return;
    }

    const Int prior = previous > 0 ? std::min(cells, coverageCount(cells, std::min(previous, 255))) : 0;
    const auto selections = selectCells(columns, rows, cells, std::min(current, prior),
                                        std::max(current, prior), work.data ? work.data[1] : 0);
    for (Int row = 0; row < rows; ++row) {
        const Int top = row * block;
        // The native bottom is inclusive and uses (row + 1) * block, unlike the right edge.
        const Int bottom = top + std::min(block, work.height - top - 1) + 1;
        const Byte* markers = selections.data() + row * columns;
        for (Int start = 0; start < columns;) {
            const Byte marker = markers[start];
            Int end = start + 1;
            while (end < columns && markers[end] == marker) ++end;
            if (previous <= 0 || marker == 2) {
                const Int left = start * block;
                const Int right = static_cast<Int>(std::min<std::int64_t>(work.width, std::int64_t{end} * block));
                const bool fromSecond = previous <= 0 ? marker != 0 : current >= prior;
                copyRect(work, fromSecond, mask, left, top, right, bottom);
                if (previous > 0) notifyDamage(work, left, top, right, bottom);
            }
            start = end;
        }
    }
}

} // namespace nr2003::paintkit::sprstuff
