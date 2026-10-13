#include "pit_lane_query.h"

#include <cstring>
#include <initializer_list>

namespace nr::physics {
namespace {

using Entry = float* (__thiscall*)(PitLaneSegment*, std::int32_t);
using Capacity = std::int32_t (__thiscall*)(PitLaneSegment*);
using Action = void (__thiscall*)(PitLaneSegment*);

float* entry(PitLaneSegment* segment, std::int32_t index) {
    return reinterpret_cast<Entry>(segment->table[0])(segment, index);
}

std::int32_t capacity(PitLaneSegment* segment) {
    return reinterpret_cast<Capacity>(segment->table[3])(segment);
}

void store_word(void* object, std::uint32_t offset, std::uint32_t value) {
    std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, sizeof(value));
}

bool above_missing_value(const float* value) {
    static const double missing_006ed748 = -500.0;
    std::uint16_t status;
    __asm {
        mov eax, value
        fld dword ptr [eax]
        fcomp qword ptr [missing_006ed748]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4100) == 0;
}

}

// NR2003.exe 0x00535C40 through 0x00535C7B.
void __thiscall PitLaneSegment::clear_entries_00535c40() {
    count = 0;
    for (std::int32_t index = 0; index < capacity(this); ++index) {
        store_word(entry(this, index), 0, 0xC3FA0000);
        store_word(entry(this, index), 4, 0xC3FA0000);
    }
}

// NR2003.exe 0x00535C80 through 0x00535CC9.
void __thiscall PitLaneSegment::populate_count_00535c80() {
    count = 0;
    std::int32_t index = count;
    while (index < capacity(this)) {
        if (!above_missing_value(entry(this, index))) {
            break;
        }
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1U);
        count = index;
    }
    reinterpret_cast<Action>(table[2])(this);
}

// NR2003.exe 0x00535D00 through 0x00535D05.
std::int32_t __thiscall PitLaneSegment::capacity_00535d00() {
    return 50;
}

// NR2003.exe 0x00535D10 through 0x00535D78.
void __thiscall PitLaneSegment::reset_00535d10() {
    clear_entries_00535c40();
    for (const auto offset : {0x364U, 0x368U, 0x370U, 0x374U, 0x37CU, 0x380U, 0x388U, 0x38CU}) {
        store_word(this, offset, 0xC3FA0000);
    }
    unknown_08[0] = 0;
    unknown_08[1] = 0;
    unknown_08[2] = 0;
    store_word(this, 0x0B, 0xC3FA0000);
    store_word(this, 0x0F, 0xC3FA0000);
    store_word(this, 0x13, 0);
    store_word(this, 0x17, 0);
    store_word(this, 0x1B, 0xC3FA0000);
    store_word(this, 0x1F, 0xC3FA0000);
    store_word(this, 0x23, 0xC3FA0000);
    store_word(this, 0x27, 0xC3FA0000);
    store_word(this, 0x2B, 0xBF800000);
}

// NR2003.exe 0x00535D80 through 0x00535D9C.
float* __thiscall PitLaneSegment::entry_00535d80(std::int32_t index) {
    if (index == 0x7FFFFFFF) {
        return special_entry_00536010();
    }
    const auto offset = static_cast<std::uint32_t>(index) * 12U + 0x44U;
    return reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(this) + offset);
}

// NR2003.exe 0x00535DA0 through 0x00535DAD.
float __thiscall PitLaneSegment::distance_00535da0(std::int32_t index) {
    const auto offset = static_cast<std::uint32_t>(index) * 4U + 0x29CU;
    return *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(this) + offset);
}

// NR2003.exe 0x00536010 through 0x00536016.
float* __thiscall PitLaneSegment::special_entry_00536010() {
    return reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(this) + 0x364);
}

// NR2003.exe 0x005360C0 through 0x005360F4.
void __thiscall PitLaneMap::reset_005360c0() {
    value_00 = 0;
    value_04 = 0;
    for (auto& segment : segments) {
        reinterpret_cast<Action>(segment.table[4])(&segment);
    }
    selected = 0;
}

// NR2003.exe 0x00536100 through 0x0053615F.
void __thiscall PitLaneMap::populate_00536100() {
    for (auto& segment : segments) {
        segment.populate_count_00535c80();
    }
    value_00 = 0;
    value_04 = 0;
    do {
        auto& segment = segments[value_00];
        if (segment.count_00535c30() <= 0) {
            return;
        }
        value_04 = static_cast<std::int32_t>(static_cast<std::uint32_t>(value_04) +
                                            static_cast<std::uint32_t>(segment.count_00535c30()));
        ++value_00;
    } while (value_00 < 2);
}

// NR2003.exe 0x00536260 through 0x00536276.
PitLaneSegment* __thiscall PitLaneMap::segment_00536260(std::int32_t index) {
    const auto offset = static_cast<std::uint32_t>(index) * 0x394U + 0x0CU;
    return reinterpret_cast<PitLaneSegment*>(reinterpret_cast<std::uint8_t*>(this) + offset);
}

}
