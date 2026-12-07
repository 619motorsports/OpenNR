#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {
namespace {

using Word = std::uint32_t;
using Index = std::uint16_t;
using Byte = std::uint8_t;
constexpr Word ring_mask = 0xfff;

#pragma pack(push, 1)
struct Bounds {
    volatile Word lower[3], upper[3];
    volatile Byte initialized;
};

struct Link {
    Link* volatile older;
    Link* volatile newer;
};

struct Record {
    Link link;
    Bounds bounds;
    std::byte unused_21[3];
    volatile Word bucket;
    std::byte unused_28[4];
    volatile Word expired, count;
    volatile Index indices[80];
};

struct Sample {
    volatile Word x, y, z;
    std::byte unused_0c[12];
};

struct Scratch {
    Record* volatile owners[0x1000];
    Sample samples[0x1000];
    volatile Byte tags[0x1000];
    std::byte unused_1d000[4];
    Record records[128];
    Record* volatile buckets[256];
    Link active;
    Record* volatile free_head;
    volatile Word cursor;
};

// Word fields are copied as bits, including signed zeros and NaN payloads.
struct Point {
    volatile Word x, y, z;
};

struct Submission {
    Point points[4];
    volatile Byte tags[4], bucket;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(Bounds) == 0x19 && sizeof(Link) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(Record) == 0xd4 && offsetof(Record, bounds) == 8 &&
              offsetof(Record, bucket) == 0x24 && offsetof(Record, expired) == 0x2c &&
              offsetof(Record, count) == 0x30 && offsetof(Record, indices) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(Sample) == 0x18 && sizeof(Scratch) == 0x23e14 &&
              offsetof(Scratch, samples) == 0x4000 && offsetof(Scratch, tags) == 0x1c000 &&
              offsetof(Scratch, records) == 0x1d004 && offsetof(Scratch, buckets) == 0x23a04 &&
              offsetof(Scratch, active) == 0x23e04 && offsetof(Scratch, free_head) == 0x23e0c &&
              offsetof(Scratch, cursor) == 0x23e10), "");
NR_ASSERT_LAYOUT_32((sizeof(Point) == 0xc && offsetof(Submission, tags) == 0x30 &&
              offsetof(Submission, bucket) == 0x34), "");

volatile Word aging_ticks_10042bd0;

// 10013510 and 10017690 both use ordered x87 FCOMP, not FUCOMP.
std::uint16_t compare(const volatile Word& left, const volatile Word& right) {
    const Word lw = left;
    const Word rw = right;
    float a, b;
    std::memcpy(&a, &lw, sizeof(a));
    std::memcpy(&b, &rw, sizeof(b));
    if (a > b) return 0x0000u;
    if (a < b) return 0x0100u;
    if (a == b) return 0x4000u;
    return 0x4500u;
}

void include_component(Word value, volatile Word& lower, volatile Word& upper) {
    if ((compare(value, upper) & 0x4100) == 0) upper = value;
    if ((compare(value, lower) & 0x0500) == 0x0100) lower = value;
}

void include_point(Bounds& bounds, Word x, Word y, Word z) {
    if (!bounds.initialized) {
        bounds.initialized = 1;
        bounds.upper[0] = x;
        bounds.lower[0] = x;
        bounds.upper[1] = y;
        bounds.lower[1] = y;
        bounds.upper[2] = z;
        bounds.lower[2] = z;
        return;
    }
    include_component(x, bounds.lower[0], bounds.upper[0]);
    include_component(y, bounds.lower[1], bounds.upper[1]);
    include_component(z, bounds.lower[2], bounds.upper[2]);
}

void include_point(Bounds& bounds, const Point& point) {
    const Word z = point.z, y = point.y, x = point.x;
    include_point(bounds, x, y, z);
}

// A count-relative read can land before +0x34 (the hit test reads count-1).
volatile Index& index_at(Record& record, Word index) {
    const Word offset = 0x34u + 2u * index;
    return *reinterpret_cast<volatile Index*>(reinterpret_cast<std::uintptr_t>(&record) + offset);
}

// 10017A80, including 10017A20. An older record can have a newer bucket owner.
void evict(Scratch& scratch, Record& record) {
    const Word end = record.count;
    for (Word i = record.expired; i < end; ++i) scratch.owners[index_at(record, i)] = nullptr;
    auto& bucket = scratch.buckets[record.bucket];
    if (bucket == &record) bucket = nullptr;

    record.link.newer->older = record.link.older;
    record.link.older->newer = record.link.newer;
    auto* const free = scratch.free_head;
    scratch.free_head = &record;
    record.expired = 0;
    record.count = 0;
    record.bounds.initialized = 0;
    record.link.older = reinterpret_cast<Link*>(free);
    record.link.newer = nullptr;
}

// 10017AE0 (positive counts 2 and 4), including 10017A50.
Word reserve_samples(Scratch& scratch, unsigned count) {
    const Word start = scratch.cursor;
    for (unsigned i = 0; i < count; ++i) {
        const Word cursor = scratch.cursor;
        if (cursor >= 0x1000) {
            const Word index = cursor & ring_mask;
            if (auto* const owner = scratch.owners[index]) {
                scratch.owners[index] = nullptr;
                owner->expired = owner->expired + 1;
                if (owner->count - owner->expired < 4) evict(scratch, *owner);
            }
            const Word ticks = aging_ticks_10042bd0 + 1;
            aging_ticks_10042bd0 = ticks;
            if ((ticks & 15) == 0) {
                const Word first = scratch.cursor + 1;
                for (Word j = 0; j < 0x100; ++j) {
                    auto& tag = scratch.tags[(first + j) & ring_mask];
                    const Byte value = tag;
                    tag = value >= 0x10 ? static_cast<Byte>(value - 0x10) : 0;
                }
            }
        }
        scratch.cursor = scratch.cursor + 1;
    }
    return start & ring_mask;
}

void copy_point(Sample& sample, const Point& point) {
    sample.x = point.x;
    sample.y = point.y;
    sample.z = point.z;
}

void append_middle(Scratch& scratch, Record& record, Word index, const Submission& input, unsigned point) {
    const Byte tag = input.tags[point];
    index_at(record, record.count) = static_cast<Index>(index);
    const Word count = record.count + 1;
    scratch.owners[index] = &record;
    record.count = count;
    scratch.tags[index] = tag;
    copy_point(scratch.samples[index], input.points[point]);
}

bool equal_position_word(const volatile Word& left, const volatile Word& right) {
    return (compare(left, right) & 0x4400) == 0x4000;
}

// 10017690. A hit does not move the record in the active list unless reservation evicts it.
bool extend_record(Scratch& scratch, Record& record, const Submission& input) {
    const Word count = record.count;
    if (count + 2u > 80u) return false;
    const auto& last = scratch.samples[index_at(record, count - 1u)];
    if (!equal_position_word(last.x, input.points[1].x) ||
        !equal_position_word(last.y, input.points[1].y)) return false;

    const Word index = reserve_samples(scratch, 2);
    // Reservation can evict the hit itself. Native code still uses this record.
    append_middle(scratch, record, index, input, 3);
    const Word next = (index + 1) & ring_mask;
    const Byte tag = input.tags[2];
    scratch.owners[next] = &record;
    scratch.tags[next] = tag;
    index_at(record, record.count) = static_cast<Index>(next);
    const Word grown = record.count + 1;
    copy_point(scratch.samples[next], input.points[2]);
    record.count = grown;
    include_point(record.bounds, input.points[3]);
    include_point(record.bounds, input.points[2]);
    return true;
}

// 100177C0. A new record receives the four samples in winding order.
void fill_record(Scratch& scratch, Record& record, const Submission& input) {
    const Word index = reserve_samples(scratch, 4);
    index_at(record, record.count) = static_cast<Index>(index);
    record.count = record.count + 1;
    const Byte first_tag = input.tags[0];
    scratch.owners[index] = &record;
    scratch.tags[index] = first_tag;
    copy_point(scratch.samples[index], input.points[0]);
    append_middle(scratch, record, (index + 1) & ring_mask, input, 1);
    append_middle(scratch, record, (index + 2) & ring_mask, input, 3);

    const Word last = (index + 3) & ring_mask;
    const Byte last_tag = input.tags[2];
    const Word count = record.count;
    scratch.owners[last] = &record;
    index_at(record, count) = static_cast<Index>(last);
    const Word grown = record.count + 1;
    scratch.tags[last] = last_tag;
    auto& sample = scratch.samples[last];
    sample.x = input.points[2].x;
    const Word y = input.points[2].y;
    record.count = grown;
    sample.y = y;
    const Word z = input.points[2].z;
    const Word first_z = input.points[0].z;
    sample.z = z;
    const Word first_y = input.points[0].y, first_x = input.points[0].x;
    include_point(record.bounds, first_x, first_y, first_z);
    for (unsigned i = 1; i < 4; ++i) include_point(record.bounds, input.points[i]);
}

// 10017970. Do not change ownership, counts, the cursor, or list order.
void replace_tail(Scratch& scratch, Record& record, const Submission& input) {
    const Word count = record.count;
    for (unsigned i = 0; i < 2; ++i) {
        const unsigned point = 3 - i;
        const Byte tag = input.tags[point];
        const Word x = input.points[point].x;
        const Word index = index_at(record, count - 2u + i);
        scratch.tags[index] = tag;
        auto& sample = scratch.samples[index];
        sample.x = x;
        sample.y = input.points[point].y;
        sample.z = input.points[point].z;
    }
    include_point(record.bounds, input.points[3]);
    include_point(record.bounds, input.points[2]);
}

Scratch& scratch_at(void* scene) {
    return *reinterpret_cast<Scratch*>(static_cast<std::byte*>(scene) + 0x24);
}

} // namespace

// 10026EA0 -> 10017610. The only boolean result is internal to 10017690.
extern "C" void __fastcall rendserv_scene_submit_scratch_10026ea0(void* scene, void*, const void* submission) {
    auto& scratch = scratch_at(scene);
    const auto& input = *static_cast<const Submission*>(submission);
    if (auto* const record = scratch.buckets[input.bucket]) {
        if (extend_record(scratch, *record, input)) return;
    }
    if (!scratch.free_head) evict(scratch, *reinterpret_cast<Record*>(scratch.active.newer));

    auto& record = *scratch.free_head;
    auto* const next_free = reinterpret_cast<Record*>(record.link.older);
    record.link.newer = &scratch.active;
    scratch.free_head = next_free;
    auto* const older = scratch.active.older;
    scratch.active.older = &record.link;
    const Byte bucket = input.bucket;
    record.link.older = older;
    older->newer = &record.link;
    record.bucket = bucket;
    scratch.buckets[bucket] = &record;
    fill_record(scratch, record, input);
}

// 10026EB0 -> 10017950. A missing bucket leaves the scratch block alone.
extern "C" void __fastcall rendserv_scene_update_scratch_10026eb0(void* scene, void*, const void* submission) {
    auto& scratch = scratch_at(scene);
    const auto& input = *static_cast<const Submission*>(submission);
    if (auto* const record = scratch.buckets[input.bucket]) replace_tail(scratch, *record, input);
}

} // namespace nr::graphics
