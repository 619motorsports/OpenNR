#include "paintkit_vectorgfx_draw.h"

#include "paintkit_play50_dispatch.h"
#include "paintkit_vectorgfx_raster.h"
#include "../core/x87_trig.h"

#include <algorithm>
#include <cstring>
#include <limits>
#include <utility>

namespace nr2003::paintkit::vectorgfx {
namespace {

using Byte = std::byte;
using Int = std::int32_t;
constexpr Word vector_asset = 0x58464756; // VFGX
constexpr Word vector_file = 0x31544356;  // VCT1
constexpr Word vector_header = 0x52444856; // VHDR
constexpr Word thumbnail = 0x424d4854;   // THMB
constexpr Word records_chunk = 0x53434552; // RECS
constexpr long double fixed_unit = 1.0L / 65536;

struct AssetBounds {
    Word left, top, right, bottom;
    Word width() const noexcept { return right - left; }
    Word height() const noexcept { return bottom - top; }
};

struct Replay {
    AssetBounds bounds;
    Int count;
    std::vector<Byte> commands;
};

template<class T = Word>
T read(const Byte* bytes) noexcept {
    T value;
    std::memcpy(&value, bytes, sizeof value);
    return value;
}

const Byte* readAssetHeader(const Byte* bytes, AssetBounds& bounds) noexcept {
    // 10003500 / 10004A60: tag and fixed offsets, not a chunk-length walk.
    if (!bytes || read(bytes) != vector_file || read(bytes + 8) != vector_header) return nullptr;
    bounds = {read(bytes + 0x10), read(bytes + 0x14), read(bytes + 0x18), read(bytes + 0x1c)};
    return bytes + 0x28;
}

const Byte* nextCommand(const Byte* command) noexcept {
    return command + 4 + 4 * read<std::uint16_t>(command + 2);
}

bool loadReplay(const Byte* bytes, Replay& replay) {
    const auto* chunk = readAssetHeader(bytes, replay.bounds);
    if (!chunk) return false;
    if (read(chunk) == thumbnail) chunk += read(chunk + 4);
    if (read(chunk) != records_chunk) return false;
    replay.count = read<Int>(chunk + 8);
    const auto* first = chunk + 12;
    auto* end = first;
    for (Int i = 0; i < replay.count; ++i) {
        if (read<std::uint16_t>(end) == 0) return false;
        end = nextCommand(end);
    }
    // Copy commands before releasing the host borrow. Replay never reads the thumbnail.
    replay.commands.assign(first, end);
    return true;
}

float roundFloat(long double n) noexcept {
    float value;
    core::binding_store_float(&value, n);
    return value;
}

Int truncPoint(float value) noexcept {
    // 1000CB58 chops to a signed 64-bit integer and returns its low word.
    constexpr long double limit = 9223372036854775808.0L;
    if (!(value >= -limit && value < limit)) return 0; // x87 integer indefinite, low word
    return static_cast<Int>(static_cast<Word>(static_cast<std::int64_t>(value)));
}

long double minCorner(long double a, long double b) noexcept {
    // The native test accepts x87 less-than or unordered for this selection.
    return !(a >= b) ? a : b;
}

long double maxCorner(long double a, long double b) noexcept {
    return a > b ? a : b;
}

struct AxisBounds {
    long double min, max;
};

AxisBounds cornerBounds(long double base, float along_x, float along_y, float diagonal) noexcept {
    return {minCorner(minCorner(base, along_x), minCorner(diagonal, along_y)),
            maxCorner(maxCorner(base, along_x), maxCorner(diagonal, along_y))};
}

void normalizeBounds(PolylineAffine& matrix, Word width, Word height, bool from_asset) noexcept {
    // 10001545 / 100019B7. Preserve the float stores within the corner expressions.
    const auto dx = static_cast<long double>(static_cast<Int>(width - 1));
    const auto dy = static_cast<long double>(static_cast<Int>(height - 1));
    const auto tx = static_cast<long double>(matrix.tx);
    const auto ty = static_cast<long double>(matrix.ty);
    const auto x0 = -(tx * matrix.xx + static_cast<long double>(matrix.xy) * ty);
    const auto y0 = from_asset
        ? -(tx * matrix.yx + ty * matrix.yy)
        : -(ty * matrix.yy + static_cast<long double>(matrix.yx) * tx);
    const auto dx_x = dx * matrix.xx;
    const auto dx_y = dx * matrix.yx;
    const auto dy_x = dy * matrix.xy;
    const auto dy_y = dy * matrix.yy;
    const auto x = cornerBounds(x0, roundFloat(dx_x + x0), roundFloat(roundFloat(dy_x) + x0),
                                roundFloat((dy_x + roundFloat(dx_x)) + x0));
    const auto y = cornerBounds(y0, roundFloat(dx_y + y0), roundFloat(roundFloat(dy_y) + y0),
                                roundFloat((dy_y + dx_y) + y0));
    core::binding_store_float(&matrix.xx, (roundFloat(x.max) - x.min) + 1);
    core::binding_store_float(&matrix.xy, (y.max - y.min) + 1);
    core::binding_store_float(&matrix.yx, x.min + tx);
    core::binding_store_float(&matrix.yy, y.min + ty);
    core::binding_store_float(&matrix.tx, x0 - x.min);
    core::binding_store_float(&matrix.ty, y0 - y.min);
}

void transformSource(VectorRecord& record, const PolylineAffine& matrix) noexcept {
    // 10007500. The generated geometry does not change here.
    for (const auto& shape : record.source) shape->transform(matrix);
}

AssetBounds stagedDrawBounds(VectorDrawState& draw, const VectorRecords& records) noexcept {
    draw.min_x = draw.min_y = std::numeric_limits<Int>::max();
    draw.max_x = draw.max_y = -std::numeric_limits<Int>::max();
    for (const auto& record : records.records) {
        for (const auto& shape : record->source) {
            const auto count = shape->pointCount();
            for (std::size_t i = 0; i < count; ++i) {
                const auto& p = shape->pointAt(i);
                if (!(static_cast<long double>(draw.max_x) >= p.x)) draw.max_x = truncPoint(p.x);
                if (static_cast<long double>(draw.min_x) > p.x) draw.min_x = truncPoint(p.x);
                if (!(static_cast<long double>(draw.max_y) >= p.y)) draw.max_y = truncPoint(p.y);
                if (static_cast<long double>(draw.min_y) > p.y) draw.min_y = truncPoint(p.y);
            }
        }
    }
    return {static_cast<Word>(draw.min_x), static_cast<Word>(draw.min_y),
            static_cast<Word>(draw.max_x), static_cast<Word>(draw.max_y)};
}

void queryBounds(play50::Dispatch* const& host, VectorDrawState& draw, const VectorRecords& records,
                 const Word* words) {
    const auto id = words[0];
    AssetBounds bounds;
    if (id) {
        const auto* bytes = host->vtable->borrow(host, id, vector_asset);
        if (!bytes) return;
        const bool valid = readAssetHeader(bytes, bounds) != nullptr;
        if (valid) {
            *reinterpret_cast<Word*>(words[1]) = bounds.width();
            *reinterpret_cast<Word*>(words[2]) = bounds.height();
            if (auto* matrix = reinterpret_cast<PolylineAffine*>(words[3]))
                normalizeBounds(*matrix, bounds.width(), bounds.height(), true);
        }
        // Unlike the parser routes, this query releases even on a bad tag.
        host->vtable->release(host, words[0], vector_asset);
    } else {
        bounds = stagedDrawBounds(draw, records);
        *reinterpret_cast<Word*>(words[1]) = bounds.width();
        *reinterpret_cast<Word*>(words[2]) = bounds.height();
        if (auto* matrix = reinterpret_cast<PolylineAffine*>(words[3]))
            normalizeBounds(*matrix, bounds.width(), bounds.height(), false);
    }
}

Word clipStart(Word position) noexcept {
    const Word opposite = 0u - position;
    return static_cast<Int>(opposite) >= 0 ? opposite : 0;
}

void copyThumbnail(const VectorDrawState& draw, const Word* pixels, Word width, Word height,
                   const sprstuff::PixelView& view) {
    // 10004932. Initial row uses the returned pitch. Later rows advance by returned width * 4.
    const auto first_x = clipStart(draw.x), first_y = clipStart(draw.y);
    const auto columns = static_cast<Int>(std::min(width, view.width - draw.x) - first_x);
    const auto rows = static_cast<Int>(std::min(height, view.height - draw.y) - first_y);
    if (columns <= 0 || rows <= 0) return;
    auto* source = pixels + (first_y * width + first_x);
    auto* target = view.pixels + ((draw.y + first_y) * view.pitch + (draw.x + first_x) * sizeof(Word));
    for (Int row = 0; row < rows; ++row) {
        std::memcpy(target, source, static_cast<std::size_t>(columns) * sizeof(Word));
        if (row != rows - 1) {
            source += width;
            target += view.width * sizeof(Word);
        }
    }
}

bool drawThumbnail(play50::Dispatch* const& host, const VectorDrawState& draw, Word bitmap, Word asset) {
    // 100046C0 releases any header it recognizes before it requests a destination.
    AssetBounds unused;
    const auto* bytes = host->vtable->borrow(host, asset, vector_asset);
    const auto* chunk = readAssetHeader(bytes, unused);
    if (!chunk) return false;
    if (read(chunk) != thumbnail) {
        host->vtable->release(host, asset, vector_asset);
        return false;
    }
    const Word width = read(chunk + 8), height = read(chunk + 12);
    const auto count = width * height;
    std::unique_ptr<Word[]> pixels(new Word[count]);
    std::memcpy(pixels.get(), chunk + 16, count * sizeof(Word));
    host->vtable->release(host, asset, vector_asset);
    if (!host) return false;
    const VectorBitmapLease lease(*host, bitmap);
    if (!lease.view.pixels) return false;
    copyThumbnail(draw, pixels.get(), width, height, lease.view);
    return true;
}

PolylineAffine scaledToDraw(const VectorDrawState& draw, const AssetBounds& bounds) noexcept {
    // 10006A18. Take the smaller magnitude but retain each axis's original sign.
    const auto sx = roundFloat(static_cast<long double>(static_cast<Int>(draw.width)) /
                               static_cast<Int>(bounds.width()));
    const auto sy = static_cast<long double>(static_cast<Int>(draw.height)) /
                    static_cast<Int>(bounds.height());
    const auto abs_x = __builtin_fabsf(sx);
    const auto abs_y = __builtin_fabsl(sy);
    const bool scale_x = abs_x > abs_y;
    const auto x = scale_x ? (sx >= 0 ? abs_y : -abs_y) : sx;
    const auto y = scale_x ? sy : (sy >= 0 ? abs_x : -abs_x);
    return {roundFloat(x), 0.0f, 0.0f, roundFloat(y),
            roundFloat(static_cast<Int>(draw.x)), roundFloat(static_cast<Int>(draw.y))};
}

PolylinePoint replayPoint(const Byte* packed, Int dx, Int dy) noexcept {
    const auto x = static_cast<Int>(read<std::int16_t>(packed)) + dx;
    const auto y = static_cast<Int>(read<std::int16_t>(packed + 2)) + dy;
    return {static_cast<float>(x), static_cast<float>(y)};
}

void stageReplayPath(PolylineGeometry& geometry, VectorStyleState& style, const Byte* data,
                     unsigned count, bool prepend, Int dx, Int dy) {
    const auto total = count + static_cast<unsigned>(prepend);
    PolylinePoint pair[2];
    std::unique_ptr<PolylinePoint[]> buffer;
    if (total > 2) buffer.reset(new PolylinePoint[total]);
    auto* points = buffer ? buffer.get() : pair;
    if (prepend) *points++ = {style.offset_x, style.offset_y};
    for (unsigned i = 0; i < count; ++i) {
        const auto point = replayPoint(data + 4 * i, dx, dy);
        style.offset_x = point.x;
        style.offset_y = point.y;
        *points++ = point;
    }
    geometry.append(buffer ? PolylineShape::takePoints(std::move(buffer), total)
                           : PolylineShape::copyPoints(pair, total));
}

void replacePalette(std::vector<Word>& colors, const Byte* rgb, unsigned count) {
    colors.resize(count + 1);
    std::memcpy(colors.data() + 1, rgb, count * sizeof(Word));
}

void replayAsset(const Replay& replay, const PolylineAffine* matrix, const VectorDrawState& draw,
                 VectorStyleState& style, PolylineGeometry& geometry, VectorRecords& records) {
    // 100069C0 commands normalize each packed point by the signed low half of -VHDR origin.
    const Int dx = static_cast<std::int16_t>(0u - replay.bounds.left);
    const Int dy = static_cast<std::int16_t>(0u - replay.bounds.top);
    PolylineAffine scaled;
    if (!matrix) {
        scaled = scaledToDraw(draw, replay.bounds);
        matrix = &scaled;
    }
    auto* command = replay.commands.data();
    for (Int i = 0; i < replay.count; ++i, command = nextCommand(command)) {
        const auto opcode = read<std::uint16_t>(command);
        const auto count = read<std::uint16_t>(command + 2);
        const auto* data = command + 4;
        switch (opcode) {
            case 1: style.secondary_colors[0] = read(data); break;
            case 2: style.primary_colors[0] = read(data); break;
            case 3: { // Closed segments, then a record with the default render flags and threshold.
                geometry.clearAndResetOffset(style);
                auto first = replayPoint(data, dx, dy);
                auto last = first;
                for (unsigned j = 1; j < count; ++j) {
                    const PolylinePoint pair[2]{last, replayPoint(data + 4 * j, dx, dy)};
                    geometry.append(PolylineShape::copyPoints(pair, 2));
                    last = pair[1];
                }
                const PolylinePoint pair[2]{last, first};
                geometry.append(PolylineShape::copyPoints(pair, 2));
                transformSource(*records.append(style, geometry, 1, 1.0f), *matrix);
                break;
            }
            case 6: geometry.clearAndResetOffset(style); break;
            case 7: { // Six unsigned 16.16 words, applied to the staged shapes only.
                const PolylineAffine affine{
                    roundFloat(read(data) * fixed_unit), roundFloat(read(data + 4) * fixed_unit),
                    roundFloat(read(data + 8) * fixed_unit), roundFloat(read(data + 12) * fixed_unit),
                    roundFloat(read(data + 16) * fixed_unit), roundFloat(read(data + 20) * fixed_unit)};
                for (auto* node = geometry.first(); node != geometry.sentinel(); node = node->next())
                    node->shape()->transform(affine);
                break;
            }
            case 8:
                if (count == 1) {
                    const auto point = replayPoint(data, dx, dy);
                    style.offset_x = point.x;
                    style.offset_y = point.y;
                }
                break;
            case 9: stageReplayPath(geometry, style, data, count, true, dx, dy); break;
            case 10:
                geometry.clearAndResetOffset(style);
                stageReplayPath(geometry, style, data, count, false, dx, dy);
                break;
            case 12: {
                const auto threshold = roundFloat(read(data + 4) * fixed_unit);
                transformSource(*records.append(style, geometry, read(data) | 1u, threshold), *matrix);
                break;
            }
            case 13: replacePalette(style.primary_colors, data, count); break;
            case 14: replacePalette(style.secondary_colors, data, count); break;
            default: break;
        }
    }
}

void setViewport(VectorDrawState& draw, const Word* words) noexcept {
    draw.x = words[0];
    draw.y = words[1];
    draw.width = words[2];
    draw.height = words[3];
}

void resetDrawInputs(VectorStyleState& style, PolylineGeometry& geometry, VectorRecords& records) {
    records.clearAndResetStyle(style);
    geometry.clearAndResetOffset(style);
}

} // namespace

bool receiveVectorDraw(play50::Subscriber& receiver, play50::Dispatch* const& host,
                       VectorDrawState& draw, VectorStyleState& style, PolylineGeometry& geometry,
                       VectorRecords& records, VectorRaster& raster, const play50::Packet& packet,
                       Word& result) {
    if (packet.size < sizeof packet) return false;
    const auto* words = reinterpret_cast<const Word*>(&packet + 1);
    const auto count = (packet.size - sizeof packet) / sizeof(Word);
    switch (packet.id) {
        case 0x9dd0: { // 10001041
            if (count < 8) return true;
            setViewport(draw, words + 2);
            if (!words[1]) {
                if (const auto* matrix = reinterpret_cast<const PolylineAffine*>(words[7]))
                    for (const auto& record : records.records) transformSource(*record, *matrix);
                raster(receiver, host, draw, records, words[0], true);
            } else {
                if (!words[0]) return true;
                if ((words[6] & 8) && drawThumbnail(host, draw, words[0], words[1])) return true;
                Replay replay;
                const auto* bytes = host->vtable->borrow(host, words[1], vector_asset);
                if (!loadReplay(bytes, replay)) return true;
                host->vtable->release(host, words[1], vector_asset);
                resetDrawInputs(style, geometry, records);
                replayAsset(replay, reinterpret_cast<const PolylineAffine*>(words[7]), draw, style,
                            geometry, records);
                raster(receiver, host, draw, records, words[0], (words[6] & 16) != 0);
                resetDrawInputs(style, geometry, records);
            }
            result = 1;
            return true;
        }
        case 0x9dd1: // 1000145F
            if (count >= 4) queryBounds(host, draw, records, words);
            return true;
        case 0x9de1: { // 10002360
            if (count < 6 || !words[0]) return true;
            Replay replay;
            const auto* bytes = host->vtable->borrow(host, words[0], vector_asset);
            if (!loadReplay(bytes, replay)) return true;
            host->vtable->release(host, words[0], vector_asset);
            setViewport(draw, words + 1);
            geometry.clearAndResetOffset(style);
            replayAsset(replay, reinterpret_cast<const PolylineAffine*>(words[5]), draw, style,
                        geometry, records);
            geometry.clearAndResetOffset(style);
            result = 1;
            return true;
        }
        default: return false;
    }
}

} // namespace nr2003::paintkit::vectorgfx
