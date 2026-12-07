#pragma once
#include "../platform/msvc_alias.h"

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

NR_ASSERT_LAYOUT_32((sizeof(CoefficientRecord) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(CoefficientRecord, section) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(CoefficientRecord, key) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(CoefficientRecord, description) == 0x0C), "");
NR_ASSERT_LAYOUT_32((offsetof(CoefficientRecord, value) == 0x10), "");

extern CoefficientRecord coefficient_records_0074aa70[144];
void check_coefficient_table();

}

namespace nr2003::server {
extern nr::physics::CoefficientRecord coefficient_records_00749ad8[144];
}
