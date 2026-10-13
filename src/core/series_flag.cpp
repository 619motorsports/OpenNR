#include "series_flag.h"

namespace nr2003 {
namespace core {

bool allows_class_0056c150(std::int32_t car_class, std::int32_t index,
                         std::int32_t selected, std::int32_t count,
                         const SeriesRecord* records) {
    if (index < 0) {
        index = selected;
    }
    if (index >= count || car_class < 0 || car_class >= 5) {
        return false;
    }
    return (records[index].allowed_classes & (std::uint32_t{1} << car_class)) != 0;
}

std::int32_t first_nonzero_class_004233c0(std::int32_t selected,
                                        std::int32_t count,
                                        const SeriesRecord* records) {
    for (std::int32_t car_class = 1; car_class < 5; ++car_class) {
        if (allows_class_0056c150(car_class, -1, selected, count, records)) {
            return car_class;
        }
    }
    return -1;
}

}
}
