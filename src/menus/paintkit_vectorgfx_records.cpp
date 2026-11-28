#include "paintkit_vectorgfx_records.h"

#include "paintkit_vectorgfx_subdivision.h"
#include "../core/x87_trig.h"

#include <cstring>
#include <new>
#include <utility>

namespace nr2003::paintkit::vectorgfx {
namespace {

float real(Word bits) noexcept {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

float storeFloat(long double value) noexcept {
    float rounded;
    core::binding_store_float(&rounded, value);
    return rounded;
}

std::unique_ptr<PolylineShape> clone(const PolylineShape& shape) {
    return PolylineShape::copyPoints(&shape.pointAt(0), shape.pointCount());
}

// 10004340 edits the snapshotted palettes, not the staging palettes.
void replacePalette(std::vector<Word>& palette, std::int32_t count, const Word* colors) {
    palette.resize(static_cast<std::size_t>(count) + 1);
    for (auto i = count; i > 0; --i) palette[i] = colors[i - 1];
}

void editRecord(VectorRecord* record, VectorStyleState& style, const Word* words) {
    const Word mask = words[9];
    if (mask & 1) record->primary_colors[0] = words[1];
    if (mask & 2) record->secondary_colors[0] = words[2];

    const auto primary_count = static_cast<std::int32_t>(words[3]);
    if ((mask & 4) && primary_count > 0 && words[4]) {
        replacePalette(record->primary_colors, primary_count, reinterpret_cast<const Word*>(words[4]));
        style.primary_option = 1;
    }
    const auto secondary_count = static_cast<std::int32_t>(words[5]);
    if ((mask & 8) && secondary_count > 0 && words[6])
        replacePalette(record->secondary_colors, secondary_count, reinterpret_cast<const Word*>(words[6]));

    if (mask & 0x10) record->render_flags = words[7];
    if (mask & 0x20) std::memcpy(&record->squared_threshold, words + 8, sizeof(float));
}

// 1000C595 receives a binary64 argument and rounds it down under 0x173f.
double roundGrid(long double coordinate) noexcept {
    double argument;
    __asm__ volatile("fstpl %0" : "=m"(argument) : "t"(coordinate + 0.5L) : "st");

    static constexpr unsigned short floor_control = 0x173f;
    unsigned short saved;
    double rounded;
    __asm__ volatile("fwait; fnstcw %0; fldcw %3; fldl %2; frndint; fstpl %1; fldcw %0"
                     : "=&m"(saved), "=m"(rounded) : "m"(argument), "m"(floor_control) : "st");
    return rounded;
}

// 1000CB58 stores a truncated signed 64-bit integer and returns its low word in EAX.
std::int32_t truncateWord(long double value) noexcept {
    unsigned short saved;
    __asm__ volatile("fwait; fnstcw %0" : "=m"(saved));
    const auto chop = static_cast<unsigned short>(saved | 0x0c00);
    std::int64_t integer;
    __asm__ volatile("fldcw %3; fistpll %0; fldcw %2"
                     : "=m"(integer) : "t"(value), "m"(saved), "m"(chop) : "st");
    return static_cast<std::int32_t>(static_cast<Word>(integer));
}

// Report the x87 condition bits that the sampler tests after its compares with +0.
unsigned short compareZero(long double value) noexcept {
    constexpr float zero = 0;
    unsigned short status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status)
                     : "t"(value), "m"(zero) : "st");
    return status;
}

PolylinePoint roundPoint(const PolylinePoint& point) noexcept {
    return {storeFloat(roundGrid(point.x)), storeFloat(roundGrid(point.y))};
}

float gridLength(const PolylinePoint& first, const PolylinePoint& last) noexcept {
    const long double dx = static_cast<long double>(last.x) - first.x;
    const long double dy = static_cast<long double>(last.y) - first.y;
    long double length;
    __asm__ volatile("fsqrt" : "=t"(length) : "0"(dy * dy + dx * dx));
    return storeFloat(length);
}

void writeSample(const PolylinePoint& first, const PolylinePoint& last, float distance,
                 float length, std::int32_t& x, std::int32_t& y) noexcept {
    // 1000297F keeps the x calculation in x87. It stores y after subtraction,
    // multiplication and division before adding the endpoint.
    const long double dx = static_cast<long double>(first.x) - last.x;
    const float dy = storeFloat(static_cast<long double>(first.y) - last.y);
    const long double x_product = dx * distance;
    const float y_product = storeFloat(static_cast<long double>(dy) * distance);
    const long double x_ratio = x_product / length;
    const float y_ratio = storeFloat(static_cast<long double>(y_product) / length);
    x = truncateWord(roundGrid(x_ratio + last.x));
    y = truncateWord(roundGrid(static_cast<long double>(y_ratio) + last.y));
}

} // namespace

void VectorRecord::project() {
    for (const auto& shape : source) {
        const auto before = generated.size();
        appendSubdividedCurves(*shape, squared_threshold, generated);
        if (generated.size() == before) generated.push_back(clone(*shape));
    }
}

VectorRecord* VectorRecords::append(const VectorStyleState& style, const PolylineGeometry& staging,
                                    Word render_flags, float squared_threshold) {
    auto record = std::unique_ptr<VectorRecord>(new (std::nothrow) VectorRecord);
    auto* const result = record.get();
    if (record) {
        record->order = storeFloat(static_cast<std::int32_t>(next_order_++));
        record->primary_colors = style.primary_colors;
        record->secondary_colors = style.secondary_colors;
        record->source.reserve(staging.shapeCount());
        for (auto* node = staging.first(); node != staging.sentinel(); node = node->next())
            record->source.push_back(clone(*node->shape()));
        record->render_flags = render_flags;
        std::memcpy(&record->squared_threshold, &squared_threshold, sizeof(float));
    }
    // 1000217F appends a null cell when allocation fails, without incrementing the order.
    records.push_back(std::move(record));
    return result;
}

void VectorRecords::clearAndResetStyle(VectorStyleState& style) {
    records.clear();
    style.primary_colors.assign(1, 0xff000000u);
    style.secondary_colors.assign(1, 0xff000000u);
    next_order_ = 1;
    cursor_ = {};
}

bool VectorRecords::sample(const Word* words, Word& result) {
    auto* const phase = reinterpret_cast<float*>(words[1]);
    float accumulated = phase ? storeFloat(-static_cast<long double>(*phase)) : 0.0f;
    float length = 0;
    std::int32_t written = 0;
    bool resuming = words[2] != 0;

    if (!resuming) {
        // 10002556 clears every generated list before building any new edges.
        for (auto& record : records) record->generated.clear();
        for (auto& record : records) record->project();
        cursor_ = {0, 0, 0, true};
    } else if (!cursor_.active || cursor_.record >= records.size()) {
        // The native continuation dereferences a live generated edge immediately.
        return false;
    }

    const auto capacity = static_cast<std::int32_t>(words[3]);
    auto* const xs = reinterpret_cast<std::int32_t*>(words[4]);
    auto* const ys = reinterpret_cast<std::int32_t*>(words[5]);
    const auto step = real(words[0]);
    while (cursor_.record < records.size()) {
        const auto& shapes = records[cursor_.record]->generated;
        if (cursor_.shape >= shapes.size()) {
            if (resuming) return false;
            ++cursor_.record;
            cursor_.shape = 0;
            cursor_.point = 0;
            continue;
        }
        const auto& shape = *shapes[cursor_.shape];
        if (cursor_.point + 1 >= shape.pointCount()) {
            if (resuming) return false;
            ++cursor_.shape;
            cursor_.point = 0;
            continue;
        }

        // 10002550 resumes at the saved edge before the next capacity check.
        if (!resuming && written >= capacity) break;
        resuming = false;
        const auto first = roundPoint(shape.pointAt(cursor_.point));
        const auto last = roundPoint(shape.pointAt(cursor_.point + 1));
        length = gridLength(first, last);
        long double distance = static_cast<long double>(length) + accumulated;
        accumulated = storeFloat(distance);
        while ((compareZero(distance) & 0x4100u) == 0) {
            if (written >= capacity) goto finish;
            writeSample(first, last, accumulated, length, xs[written], ys[written]);
            ++written;
            distance = static_cast<long double>(accumulated) - step;
            accumulated = storeFloat(distance);
        }
        ++cursor_.point;
    }

finish:
    const bool exhausted = cursor_.record == records.size();
    result = exhausted ? 1u : 0u;
    if (exhausted) {
        for (auto& record : records) record->generated.clear();
        cursor_ = {};
    }
    if (auto* count = reinterpret_cast<std::int32_t*>(words[6])) *count = written;

    long double next_phase = static_cast<long double>(length) - accumulated;
    if (compareZero(accumulated) & 0x4100u) {
        const auto integer = truncateWord(accumulated);
        const Word bits = static_cast<Word>(integer);
        next_phase = static_cast<std::int32_t>(integer < 0 ? 0u - bits : bits);
        accumulated = storeFloat(static_cast<long double>(accumulated) + step);
    }
    if (auto* carry = reinterpret_cast<float*>(words[7])) *carry = accumulated;
    if (phase) core::binding_store_float(phase, next_phase);
    return true;
}

bool receiveVectorRecords(VectorRecords& state, VectorStyleState& style, const PolylineGeometry& staging,
                          const play50::Packet& packet, Word& result) {
    if (packet.size < sizeof packet) return false;
    const auto* words = reinterpret_cast<const Word*>(&packet + 1);
    const auto count = (packet.size - sizeof packet) / sizeof(Word);
    switch (packet.id) {
        case 0x9ddc: // 10002119
            if (count < 2) return false;
            state.append(style, staging, words[1], real(words[0]));
            return true;
        case 0x9ddd: // 100021A2
            if (count < 1) return false;
            if (auto* affine = reinterpret_cast<const PolylineAffine*>(words[0])) {
                for (auto* node = staging.first(); node != staging.sentinel(); node = node->next())
                    node->shape()->transform(*affine);
            }
            return true;
        case 0x9dde: // 100021ED
            state.clearAndResetStyle(style);
            return true;
        case 0x9ddf: // 100022CC
            result = static_cast<Word>(state.records.size());
            return true;
        case 0x9de0: // 100022D9
            if (count < 10) return false;
            if (words[0] > state.records.size()) return true;
            if (words[0] != 0) editRecord(state.records[words[0] - 1].get(), style, words);
            else for (auto& record : state.records) editRecord(record.get(), style, words);
            return true;
        case 0x9de3: // 100024C8
            if (count < 8) return false;
            return state.sample(words, result);
        default:
            return false;
    }
}

} // namespace nr2003::paintkit::vectorgfx
