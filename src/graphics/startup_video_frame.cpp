#include "startup_video.h"

namespace nr2003::graphics {

// NR2003.exe 004E8120..004E818F.
bool __cdecl draw_startup_video_frame_004e8120(StartupBinkMovie* movie, StartupBinkBuffer* buffer) {
    BinkDoFrame(movie);
    if (BinkBufferLock(buffer)) {
        BinkCopyToBuffer(movie,
            reinterpret_cast<void*>(startup_video_word(buffer, 0x14)),
            static_cast<std::int32_t>(startup_video_word(buffer, 0x18)),
            startup_video_word(buffer, 4), 0, 0, startup_video_word(buffer, 0x10));
        BinkBufferUnlock(buffer);
    }
    const auto rectangles = BinkGetRects(movie, startup_video_word(buffer, 0x10));
    BinkBufferBlit(buffer, reinterpret_cast<const char*>(movie) + 0x34, rectangles);
    if (startup_video_word(movie, 0x0C) == startup_video_word(movie, 8)) return false;
    BinkNextFrame(movie);
    return true;
}

}
