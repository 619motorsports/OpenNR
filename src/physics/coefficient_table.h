#pragma once

#include <cstddef>
#include <cstdint>

namespace nr::physics {

#pragma pack(push, 4)
struct CoefficientRecord {
    std::int32_t file_id;
    const char* section;
    const char* key;
    const char* description;
    float value;
    std::uint32_t word_14;
};
#pragma pack(pop)

static_assert(sizeof(CoefficientRecord) == 0x18);
static_assert(offsetof(CoefficientRecord, section) == 4);
static_assert(offsetof(CoefficientRecord, key) == 8);
static_assert(offsetof(CoefficientRecord, description) == 0x0C);
static_assert(offsetof(CoefficientRecord, value) == 0x10);

extern CoefficientRecord coefficient_records_0074aa70[144];
void check_coefficient_table();

}

namespace nr2003::server {
extern nr::physics::CoefficientRecord coefficient_records_00749ad8[144];
}
