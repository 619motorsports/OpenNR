#include "startup_video.h"

#include <cassert>
#include <limits>

namespace nr2003::graphics {

void check_startup_video_pace() {
    const auto ready = startup_video_frequency_ready_00986d00;
    const auto pending = startup_video_pending_00986cf8;
    const auto compensation = startup_video_compensation_00986cfc;
    startup_video_frequency_ready_00986d00 = 1;
    startup_video_pending_00986cf8 = 0;
    startup_video_compensation_00986cfc = 0;
    assert(pace_startup_video_004e8190(500) == 500);
    assert(pace_startup_video_004e8190(500) == 1000);
    assert(startup_video_pending_00986cf8 == 1000);
    startup_video_compensation_00986cfc = 250;
    assert(pace_startup_video_004e8190(0) == 750);
    assert(startup_video_pending_00986cf8 == 1000);
    startup_video_pending_00986cf8 = (std::numeric_limits<std::int32_t>::max)();
    startup_video_compensation_00986cfc = 0;
    assert(pace_startup_video_004e8190(1) == (std::numeric_limits<std::int32_t>::min)());
    assert(startup_video_pending_00986cf8 == (std::numeric_limits<std::int32_t>::min)());
    startup_video_frequency_ready_00986d00 = ready;
    startup_video_pending_00986cf8 = pending;
    startup_video_compensation_00986cfc = compensation;
}

}
