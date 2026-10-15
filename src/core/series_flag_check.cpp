#include "series_flag.h"

#include <cassert>
#include <cstring>
#include <limits>

namespace nr2003 {
namespace core {

void check_series_classes() {
    std::int32_t class_count = -1;
    std::int32_t* registry = car_classes_004279f0(&class_count);
    assert(class_count == 5);
    for (std::int32_t car_class = 0; car_class < 5; ++car_class) {
        assert(registry[car_class] == car_class);
        assert(known_car_class_00427a00(car_class));
    }
    assert(!known_car_class_00427a00(-1));
    assert(!known_car_class_00427a00(5));
    registry[4] = 7;
    assert(known_car_class_00427a00(7));
    assert(!known_car_class_00427a00(4));
    registry[4] = 4;
    const SeriesState saved_state = series_state;
    series_state = {};
    assert(std::strcmp(series_root_0056c020(), "series") == 0);
    assert(series_count_0056c030() == 0);
    assert(selected_series_0056c040() == 0);
    assert(series_given_name_0056c090(0) == &series_state.missing_given_name);
    assert(series_directory_0056c0c0(0) == &series_state.missing_directory);
    assert(series_category_name_0056c0f0(0) == &series_state.missing_category_name);
    assert(series_category_0056c120(0) == 0);
    assert(first_nonzero_class_004233c0() == -1);
    series_state.count = 2;
    series_state.selected = 1;
    series_state.records[1].category = 3;
    series_state.records[1].allowed_classes = 0x18;
    assert(series_count_0056c030() == 2);
    assert(selected_series_0056c040() == 1);
    assert(series_given_name_0056c090(-2) == series_state.records[1].given_name);
    assert(series_directory_0056c0c0(-1) == series_state.records[1].directory);
    assert(series_category_name_0056c0f0(-1) == series_state.records[1].category_name);
    series_given_name_0056c090(-1)[0] = 'N';
    series_directory_0056c0c0(-1)[0] = 'D';
    series_category_name_0056c0f0(-1)[0] = 'C';
    assert(series_state.records[1].given_name[0] == 'N');
    assert(series_state.records[1].directory[0] == 'D');
    assert(series_state.records[1].category_name[0] == 'C');
    assert(series_category_0056c120(-1) == 3);
    assert(series_category_0056c120(0) == 0);
    assert(series_given_name_0056c090(2) == &series_state.missing_given_name);
    assert(series_directory_0056c0c0(2) == &series_state.missing_directory);
    assert(series_category_name_0056c0f0(2) == &series_state.missing_category_name);
    assert(allows_class_0056c150(3, -1));
    assert(!allows_class_0056c150(2, -1));
    assert(first_nonzero_class_004233c0() == 3);
    series_state.records[1].allowed_classes = 0x10;
    assert(first_nonzero_class_004233c0() == 4);
    series_state = saved_state;
    SeriesRecord records[2]{};
    for (std::uint32_t mask = 0; mask < 64; ++mask) {
        records[1].allowed_classes = mask;
        for (std::int32_t car_class = 0; car_class < 5; ++car_class) {
            const bool expected = ((mask >> car_class) & 1) != 0;
            assert(allows_class_with_state(car_class, 1, 0, 2, records) == expected);
            assert(allows_class_with_state(car_class, -1, 1, 2, records) == expected);
            assert(allows_class_with_state(car_class,
                       std::numeric_limits<std::int32_t>::min(), 1, 2, records) == expected);
            assert(!allows_class_with_state(car_class, 0, 1, 2, records));
        }
        const std::int32_t expected_first = (mask & 2) ? 1 : (mask & 4) ? 2 :
                                            (mask & 8) ? 3 : (mask & 16) ? 4 : -1;
        assert(first_nonzero_class_with_state(1, 2, records) == expected_first);
    }
    assert(!allows_class_with_state(-1, 0, 0, 2, nullptr));
    assert(!allows_class_with_state(5, 0, 0, 2, nullptr));
    assert(!allows_class_with_state(0, 2, 0, 2, nullptr));
    assert(!allows_class_with_state(0, -1, 2, 2, nullptr));
    assert(!allows_class_with_state(0, 0, 0, 0, nullptr));
    assert(first_nonzero_class_with_state(0, 0, nullptr) == -1);
    records[0].allowed_classes = 1;
    assert(allows_class_with_state(0, -1, -1, 1, records + 1));
}

}
}
