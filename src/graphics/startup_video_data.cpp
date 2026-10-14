#include "startup_video.h"

namespace nr2003::graphics {

std::int32_t startup_video_x_00986cdc = 0;
std::int32_t startup_video_y_00986ce0 = 0;
StartupBinkMovie* startup_video_movie_00986ce8 = nullptr;
StartupBinkBuffer* startup_video_buffer_00986cec = nullptr;
WNDPROC startup_video_previous_proc_00986cf0 = nullptr;
std::int32_t startup_video_stop_00986cf4 = 0;
std::int32_t startup_video_pending_00986cf8 = 0;
std::int32_t startup_video_compensation_00986cfc = 0;
std::int32_t startup_video_frequency_ready_00986d00 = 0;
std::uint32_t startup_video_frequency_00748408[2] = {1000, 0};
std::uint16_t startup_video_home_separator_00748410 = 0x005c;
std::uint16_t startup_video_cd_separator_00748412 = 0x005c;

}
