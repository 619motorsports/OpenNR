#pragma once

#include <cstddef>
#include <cstdint>

namespace nr2003 {
namespace core {

struct SeriesRecord {
    std::uint8_t unknown[0x68];
    std::uint32_t allowed_classes;
};

static_assert(sizeof(SeriesRecord) == 0x6C, "Series record size");
static_assert(offsetof(SeriesRecord, allowed_classes) == 0x68, "Class mask offset");

bool allows_class_0056c150(std::int32_t car_class, std::int32_t index,
                         std::int32_t selected, std::int32_t count,
                         const SeriesRecord* records);
std::int32_t first_nonzero_class_004233c0(std::int32_t selected,
                                        std::int32_t count,
                                        const SeriesRecord* records);
void check_series_classes();

}
}
