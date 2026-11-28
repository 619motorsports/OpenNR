#pragma once

#include <cstdint>

struct IDirectDraw;
struct IDirectDrawSurface;

namespace bink {

using OpenSoundStream = std::uint32_t (__stdcall*)(void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, void*);
using OpenSoundSystem = OpenSoundStream (__stdcall*)(std::uint32_t);
using AllocateMemory = void* (__stdcall*)(std::uint32_t);
using ReleaseMemory = void (__stdcall*)(void*);

extern std::uint32_t frame_rate_3003a030;
extern std::uint32_t frame_rate_divisor_30041a7c;
extern std::uint32_t io_size_3003a034;
extern std::uint32_t simulate_3003a038;
extern std::uint32_t sound_track_3003a03c;
extern void* io_open_30041b94;
extern OpenSoundStream sound_stream_open_30041b8c;
extern std::uint32_t active_sound_streams_30041b90;

extern std::uint32_t direct_draw_refs_30041634;
extern IDirectDraw* direct_draw_30041638;
extern std::uint32_t desktop_depth_30041650;
extern std::uint32_t overlay_scale_caps_3004165c;
extern std::uint32_t offscreen_scale_caps_30041660;

extern std::uint32_t screen_height_30041524;
extern std::uint32_t screen_width_30041528;
extern std::uint32_t overlay_key_3004152c;
extern void* primary_surface_3004163c;
extern std::uint32_t requested_width_30041640;
extern std::uint32_t requested_height_30041644;
extern std::uint32_t requested_depth_30041648;
extern std::uint32_t display_pixel_bytes_3004164c;

void __stdcall RADSetMemory(AllocateMemory allocate, ReleaseMemory release);
std::uint32_t __stdcall RADTimerRead();
void* __stdcall allocate_30001020(std::uint32_t size);
void __stdcall free_300010a0(void* allocation);
char* __stdcall BinkGetError();
void __stdcall BinkSetError(const char* text);
void __stdcall BinkSetFrameRate(std::uint32_t rate, std::uint32_t divisor);
void __stdcall BinkSetIO(void* open);
void __stdcall BinkSetIOSize(std::uint32_t size);
void __stdcall BinkSetSimulate(std::uint32_t rate);
void __stdcall BinkSetSoundTrack(std::uint32_t track);
std::uint32_t __stdcall BinkSetSoundSystem(OpenSoundSystem open, std::uint32_t parameter);
std::uint32_t __stdcall BinkGetKeyFrame(const void* stream, std::uint32_t frame, std::uint32_t flags);
std::uint32_t __stdcall BinkGetTrackType(const void* stream, std::uint32_t track);
std::uint32_t __stdcall BinkGetTrackMaxSize(const void* stream, std::uint32_t track);
std::uint32_t __stdcall BinkGetTrackID(const void* stream, std::uint32_t track);
void* __stdcall BinkOpenTrack(void* stream, std::uint32_t track);
void __stdcall BinkCloseTrack(void* track);
std::uint32_t __stdcall BinkGetTrackData(void* track, void* destination);
void* __stdcall BinkLogoAddress();
void __stdcall BinkSetVolume(void* stream, std::uint32_t volume);
void __stdcall BinkSetPan(void* stream, std::uint32_t pan);
std::uint32_t __stdcall BinkSetVideoOnOff(void* stream, std::uint32_t enabled);
std::uint32_t __stdcall BinkSetSoundOnOff(void* stream, std::uint32_t enabled);

void* __stdcall BinkBufferOpen(void* window, std::uint32_t width, std::uint32_t height, std::uint32_t flags);
void __stdcall BinkBufferClose(void* buffer);
std::uint32_t __stdcall BinkBufferSetResolution(std::uint32_t width, std::uint32_t height, std::uint32_t depth);
void __stdcall BinkBufferCheckWinPos(void* buffer, std::uint32_t* x, std::uint32_t* y);
std::uint32_t __stdcall BinkBufferSetOffset(void* buffer, std::uint32_t x, std::uint32_t y);
std::uint32_t __stdcall BinkBufferSetHWND(void* buffer, void* window);
std::uint32_t __stdcall BinkCheckCursor(void* window, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height);
void __stdcall BinkRestoreCursor(std::uint32_t calls);
std::uint32_t __stdcall BinkBufferLock(void* buffer);
std::uint32_t __stdcall BinkBufferUnlock(void* buffer);
std::uint32_t __stdcall BinkBufferClear(void* buffer, std::uint32_t ignored_color);
std::int32_t __stdcall BinkDDSurfaceType(IDirectDrawSurface* surface);
std::uint32_t __stdcall BinkBufferSetDirectDraw(IDirectDraw*, IDirectDrawSurface*);
std::uint32_t __stdcall BinkIsSoftwareCursor(IDirectDrawSurface*, void* cursor);
void __stdcall BinkBufferBlit(void* buffer, const void* rectangles, std::uint32_t count);
std::uint32_t __stdcall BinkBufferSetScale(void* buffer, std::uint32_t width, std::uint32_t height);
char* __stdcall BinkBufferGetDescription(const void* buffer);
char* __stdcall BinkBufferGetError();
void refresh_direct_draw_30001200();
void update_buffer_overlay_30001a00(void* buffer, std::uint32_t visibility);

} // namespace bink
