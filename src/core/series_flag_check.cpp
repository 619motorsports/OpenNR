#include "series_flag.h"

#include <cassert>
#include <limits>

namespace nr2003 {
namespace core {

void check_series_classes() {
    SeriesRecord records[2]{};
    for (std::uint32_t mask = 0; mask < 64; ++mask) {
        records[1].allowed_classes = mask;
        for (std::int32_t car_class = 0; car_class < 5; ++car_class) {
            const bool expected = ((mask >> car_class) & 1) != 0;
            assert(allows_class_0056c150(car_class, 1, 0, 2, records) == expected);
            assert(allows_class_0056c150(car_class, -1, 1, 2, records) == expected);
            assert(allows_class_0056c150(car_class,
                       std::numeric_limits<std::int32_t>::min(), 1, 2, records) == expected);
            assert(!allows_class_0056c150(car_class, 0, 1, 2, records));
        }
        const std::int32_t expected_first = (mask & 2) ? 1 : (mask & 4) ? 2 :
                                            (mask & 8) ? 3 : (mask & 16) ? 4 : -1;
        assert(first_nonzero_class_004233c0(1, 2, records) == expected_first);
    }
    assert(!allows_class_0056c150(-1, 0, 0, 2, nullptr));
    assert(!allows_class_0056c150(5, 0, 0, 2, nullptr));
    assert(!allows_class_0056c150(0, 2, 0, 2, nullptr));
    assert(!allows_class_0056c150(0, -1, 2, 2, nullptr));
    assert(!allows_class_0056c150(0, 0, 0, 0, nullptr));
    assert(first_nonzero_class_004233c0(0, 0, nullptr) == -1);
    records[0].allowed_classes = 1;
    assert(allows_class_0056c150(0, -1, -1, 1, records + 1));
}

}
}
