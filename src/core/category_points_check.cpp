#include "series_selection.h"

#include <cassert>
#include <limits>

namespace nr2003::core {

void check_category_points() {
    CategoryState state{category_table_006f6d8c, 0};
    for (std::int32_t value = 0; value < 4; ++value) {
        assert(state.set_category_005995a0(value) == 1);
        assert(state.category == value);
        assert(state.points_00599630(value, 0, 0, 0) == 175);
        assert(state.points_00599630(value, 49, 1, 1) == 23);
        assert(state.points_00599630(value, 0, 256, 256) == 180);
        assert(state.points_00599630(value, 0, 0, 257) == 180);
        assert(state.points_00599630(value, -1, 1, 1) == 0);
        assert(state.points_00599630(value, 50, 1, 1) == 0);
        assert(state.value_005995e0(value) == 43);
        assert(state.current_points_00599610(0, 1, 1) == 185);
        assert(state.current_value_005995d0() == 43);
    }
    assert(state.set_category_005995a0(-1) == 0);
    assert(state.set_category_005995a0(4) == 0);
    assert(state.category == 3);
    assert(state.points_00599630(-1, 0, 1, 1) == 0);
    assert(state.points_00599630(4, 0, 1, 1) == 0);
    assert(state.value_005995e0(-1) == -1);
    const std::int32_t saved = category_points_00750e58[0][0];
    category_points_00750e58[0][0] = std::numeric_limits<std::int32_t>::max();
    assert(state.points_00599630(0, 0, 1, 0) == std::numeric_limits<std::int32_t>::min() + 4);
    category_points_00750e58[0][0] = saved;
}

}
