#pragma once

#include <cstdint>

namespace bink {

std::uint32_t __stdcall BinkDoFrame(void* stream);
std::uint32_t __stdcall BinkCopyToBuffer(void* stream, void* output, std::int32_t pitch,
    std::uint32_t height, std::uint32_t x, std::uint32_t y, std::uint32_t flags);
void __stdcall BinkGoto(void* stream, std::uint32_t frame, std::uint32_t flags);
void __stdcall BinkNextFrame(void* stream);
std::uint32_t __stdcall BinkWait(void* stream);
std::uint32_t __stdcall BinkPause(void* stream, std::uint32_t pause);
void __stdcall BinkGetSummary(void* stream, void* summary);
void __stdcall BinkGetRealtime(void* stream, void* realtime, std::uint32_t frames);
std::uint32_t __stdcall BinkGetRects(void* stream, std::uint32_t flags);
void __stdcall BinkService(void* stream);

// Shared with the movie open, seek, and decode paths.
void __cdecl select_movie_frame_30004650(void* stream, std::uint32_t frame);
std::uint32_t __cdecl pad_movie_sound_30004970(void* stream);
void __stdcall service_movie_sound_30004710(void* stream);
void __cdecl begin_movie_clock_30005710(void* stream);
void __cdecl finish_movie_blit_30005c90(void* stream, std::uint32_t now);
void __cdecl finish_movie_frame_300060d0(void* stream, std::uint32_t now);

} // namespace bink
