#include "startup_video.h"
#include "../core/crt_c_initializers.h"
#include "../core/crt_formatted_output.h"

namespace nr2003::graphics {

// NR2003.exe 004E8190..004E8268.
std::int32_t __cdecl pace_startup_video_004e8190(std::int32_t microseconds) {
    if (!startup_video_frequency_ready_00986d00) {
        startup_video_frequency_ready_00986d00 = 1;
        QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER*>(startup_video_frequency_00748408));
    }
    startup_video_pending_00986cf8 = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(startup_video_pending_00986cf8) + microseconds);
    const auto adjusted = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(startup_video_pending_00986cf8) - startup_video_compensation_00986cfc);
    if (adjusted <= 1000) return adjusted;

    startup_video_pending_00986cf8 = adjusted;
    LARGE_INTEGER before, after;
    QueryPerformanceCounter(&before);
    Sleep(startup_video_pending_00986cf8 / 1000);
    QueryPerformanceCounter(&after);
    const auto elapsed = static_cast<std::uint64_t>(after.QuadPart) - static_cast<std::uint64_t>(before.QuadPart);
    const auto scaled = nr2003::core::crt_multiply_006c69f0(elapsed, 1000000);
    const auto frequency = static_cast<std::uint64_t>(startup_video_frequency_00748408[0]) |
        (static_cast<std::uint64_t>(startup_video_frequency_00748408[1]) << 32);
    const auto measured = nr2003::core::crt_unsigned_divide64_006c6980(scaled, frequency);
    startup_video_compensation_00986cfc = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(measured) - startup_video_pending_00986cf8);
    const auto milliseconds = startup_video_pending_00986cf8 / 1000;
    startup_video_pending_00986cf8 %= 1000;
    return milliseconds;
}

}
