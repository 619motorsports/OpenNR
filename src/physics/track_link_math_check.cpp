#include "track_links.h"

#include <cassert>

namespace nr::physics {

void check_track_link_math() {
    std::uint16_t control_before{};
    std::uint16_t control_after{};
    float live_value{};
    __asm {
        FNSTCW control_before
        FLD1
    }

    float vector[3] = {0.0F, 0.0F, 0.0F};
    normalize_track_vector_005f6a70(vector);
    assert(vector[0] == 1.0F && vector[1] == 0.0F && vector[2] == 0.0F);
    vector[0] = 3.0F;
    vector[1] = 4.0F;
    normalize_track_vector_005f6a70(vector);
    assert(vector[0] == 0.6F && vector[1] == 0.8F && vector[2] == 0.0F);

    assert(track_segments_intersect_005124ea(0, 0, 1, 0, 0.5F, -0.5F, 0, 1) == 1);
    assert(track_segments_intersect_005124ea(0, 0, 1, 0, 0.5F, 2, 0, 1) == 0);
    assert(track_segments_intersect_005124ea(0, 0, 1, 0, 0, 1, 1, 0) == 0);
    assert(track_segments_intersect_005124ea(0, 0, 1, 0, 1, -0.5F, 0, 1) == 1);
    assert(track_segments_intersect_005124ea(0, 0, 1, 0, 1.5F, -0.5F, 0, 1) == 0);
    assert(track_segments_intersect_005124ea(0, 0, 1, 0, 0, -0.5F, 0, 1) == 1);

    float x = 17.0F;
    float y = 19.0F;
    assert(track_line_intersection_00512d7a(0, 0, 1, 0, 0, 1, 1, 0, &x, &y) == 0);
    assert(x == 17.0F && y == 19.0F);
    assert(track_line_intersection_00512d7a(0, 0, 1, 0, 0.5F, -0.5F, 0, 1, &x, &y) == 1);
    assert(x == 0.5F && y == 0.0F);
    assert(track_line_intersection_00512d7a(0, 0, 1, 0, 1.5F, -0.5F, 0, 1, &x, &y) == 1);
    assert(x == 1.5F && y == 0.0F);

    __asm {
        FSTP live_value
        FNSTCW control_after
    }
    assert(live_value == 1.0F && control_after == control_before);
}

}

