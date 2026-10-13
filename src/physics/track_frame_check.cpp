#include "track_frame.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_track_frame_data() {
    const auto saved_flag = track_refresh_flag_00bcf730;
    std::uint32_t saved_length;
    std::memcpy(&saved_length, &track_length_value_00bad918, sizeof(saved_length));
    track_refresh_flag_00bcf730 = 0;
    assert(track_refresh_enabled_0050f7e0() == 0);
    track_refresh_flag_00bcf730 = 0x80;
    assert(track_refresh_enabled_0050f7e0() == 0x80);
    track_length_value_00bad918 = 1725.25F;
    assert(track_length_00516e1a() == 1725.25F);
    track_length_value_00bad918 = -3.5F;
    assert(track_length_00516e1a() == -3.5F);
    track_refresh_flag_00bcf730 = saved_flag;
    std::memcpy(&track_length_value_00bad918, &saved_length, sizeof(saved_length));
}

}
