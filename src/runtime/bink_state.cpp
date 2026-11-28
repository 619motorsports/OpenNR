#include "bink_state.h"
#include "bink_crt_heap.h"

#include <windows.h>
#include <ddraw.h>
#include <mmsystem.h>

#include <cstddef>
#include <cstring>
#include <intrin.h>

namespace bink {

std::uint32_t frame_rate_3003a030 = UINT32_MAX;
std::uint32_t frame_rate_divisor_30041a7c;
std::uint32_t io_size_3003a034 = UINT32_MAX;
std::uint32_t simulate_3003a038 = UINT32_MAX;
std::uint32_t sound_track_3003a03c = UINT32_MAX;
void* io_open_30041b94;
OpenSoundStream sound_stream_open_30041b8c;
std::uint32_t active_sound_streams_30041b90;

std::uint32_t screen_height_30041524;
std::uint32_t screen_width_30041528;
std::uint32_t overlay_key_3004152c;
void* primary_surface_3004163c;
std::uint32_t requested_width_30041640;
std::uint32_t requested_height_30041644;
std::uint32_t requested_depth_30041648;
std::uint32_t display_pixel_bytes_3004164c;

namespace {

char error_30041a80[256];
OpenSoundSystem sound_system_open_30041b88;
AllocateMemory memory_allocate_30041418;
ReleaseMemory memory_release_3004141c;
std::uint32_t cursor_width_30041678;
std::uint32_t cursor_height_30041630;
volatile std::uint32_t timer_needs_init_3003db88 = 1;
LARGE_INTEGER timer_start_30041c20;
LARGE_INTEGER timer_frequency_30041c28;

template<class T>
const T& field(const void* object, unsigned offset) {
    return *reinterpret_cast<const T*>(static_cast<const std::uint8_t*>(object) + offset);
}

template<class T>
T& field(void* object, unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(object) + offset);
}

LONG signed_word(std::uint32_t word) {
    return static_cast<LONG>(word);
}

std::uint32_t limit_position(std::uint32_t position, std::uint32_t span, std::uint32_t limit) {
    if (signed_word(position + span) > signed_word(limit)) {
        position = limit - span;
    }
    return signed_word(position) < 0 ? 0u : position;
}

using SoundSetting = void (__stdcall*)(void*, std::uint32_t);
void setSound(void* stream, unsigned offset, std::uint32_t value) {
    if (stream && field<std::uint32_t>(stream, 0x1ec) != UINT32_MAX) {
        if (const auto setter = field<SoundSetting>(stream, offset)) {
            setter(static_cast<std::uint8_t*>(stream) + 0x2a8, value);
        }
    }
}

using Word = std::uint32_t;
using Pixels = std::uint8_t*;

Pixels next_row(Pixels pixels, Word pitch) {
    return reinterpret_cast<Pixels>(reinterpret_cast<std::uintptr_t>(pixels) + pitch);
}

void fill_rows(Pixels& pixels, Word pitch, Word bytes, Word rows, int value) {
    for (; rows; --rows, pixels = next_row(pixels, pitch)) std::memset(pixels, value, bytes);
}

void fill_words(Pixels pixels, Word pitch, Word width, Word height, std::uint16_t word) {
    for (; height; --height, pixels = next_row(pixels, pitch)) {
        for (Word x = 0; x != width; ++x) std::memcpy(pixels + x * 2, &word, sizeof(word));
    }
}

} // namespace

// 300029D0, with a format table at 30002BB0. The color argument is unused.
void clear_buffer_pixels_300029d0(void* memory, Word format, Word pitch, Word width, Word height) {
    auto* pixels = static_cast<Pixels>(memory);
    switch (format & 15u) {
    case 0: case 1: case 3: case 9: case 10: case 11: case 12:
        fill_rows(pixels, pitch, width * display_pixel_bytes_3004164c, height, 0);
        break;
    case 13:
        fill_words(pixels, pitch, width, height, 0x8000);
        break;
    case 14:
        fill_words(pixels, pitch, width, height, 0x0080);
        break;
    case 15:
        fill_rows(pixels, pitch, width, height, 0x10);
        pitch >>= 1;
        width >>= 1;
        height >>= 1;
        fill_rows(pixels, pitch, width, height, 0x80);
        fill_rows(pixels, pitch, width, height, 0x80);
        break;
    }
}

// binkw32.dll 30001000, 30001020, 300010A0.
void __stdcall RADSetMemory(AllocateMemory allocate, ReleaseMemory release) {
    memory_allocate_30041418 = allocate;
    memory_release_3004141c = release;
}

// 3000B6A0. Cache the counter origin; use the multimedia clock if no frequency is available.
Word __stdcall RADTimerRead() {
    if (timer_needs_init_3003db88) {
        timer_needs_init_3003db88 = 0;
        if (!QueryPerformanceFrequency(&timer_frequency_30041c28)) {
            timer_frequency_30041c28.QuadPart = 0;
            return timeGetTime();
        }
        QueryPerformanceCounter(&timer_start_30041c20);
    }
    if (!timer_frequency_30041c28.QuadPart) return timeGetTime();

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    const auto elapsed = static_cast<std::uint64_t>(now.QuadPart) - timer_start_30041c20.QuadPart;
    return static_cast<Word>(elapsed * 1000 / static_cast<std::uint64_t>(timer_frequency_30041c28.QuadPart));
}

void* __stdcall allocate_30001020(std::uint32_t size) {
    constexpr auto padding = 64u;
    if (size == 0 || size > UINT32_MAX - padding) {
        return nullptr;
    }
    const auto bytes = size + padding;
    void* raw = nullptr;
    if (const auto allocate = memory_allocate_30041418) {
        raw = allocate(bytes);
        if (raw == reinterpret_cast<void*>(UINT32_MAX)) {
            return nullptr;
        }
    }
    const bool custom = raw != nullptr;
    if (!custom) {
        raw = allocate_crt(bytes);
        if (!raw) {
            return nullptr;
        }
    }

    const auto displacement = padding - (reinterpret_cast<std::uintptr_t>(raw) & 31u);
    auto* result = static_cast<std::uint8_t*>(raw) + displacement;
    result[-1] = static_cast<std::uint8_t>(displacement);
    result[-2] = custom ? 3 : 0;
    if (custom) {
        std::memcpy(result - 8, &memory_release_3004141c, sizeof(memory_release_3004141c));
    }
    return result;
}

void __stdcall free_300010a0(void* allocation) {
    if (!allocation) {
        return;
    }
    static_assert(sizeof(ReleaseMemory) == 4);
    const auto* result = static_cast<const std::uint8_t*>(allocation);
    auto* raw = const_cast<std::uint8_t*>(result) - result[-1];
    if (result[-2] == 3) {
        ReleaseMemory release;
        std::memcpy(&release, result - 8, sizeof(release));
        release(raw);
    } else {
        free_crt(raw);
    }
}

// binkw32.dll 30003990 and 30003960.
char* __stdcall BinkGetError() {
    return error_30041a80;
}

void __stdcall BinkSetError(const char* text) {
    std::size_t length = 0;
    while (length + 1 < sizeof(error_30041a80) && text[length] != '\0') {
        ++length;
    }
    std::memmove(error_30041a80, text, length);
    error_30041a80[length] = '\0';
}

// 300039F0, 30003A20, 30003A10, 30003A30, 30003A40.
void __stdcall BinkSetFrameRate(std::uint32_t rate, std::uint32_t divisor) {
    frame_rate_3003a030 = rate;
    frame_rate_divisor_30041a7c = divisor;
}

void __stdcall BinkSetIO(void* open) {
    io_open_30041b94 = open;
}

void __stdcall BinkSetIOSize(std::uint32_t size) {
    io_size_3003a034 = size;
}

void __stdcall BinkSetSimulate(std::uint32_t rate) {
    simulate_3003a038 = rate;
}

void __stdcall BinkSetSoundTrack(std::uint32_t track) {
    sound_track_3003a03c = track;
}

// 300039A0 keeps the last stream opener when a probe returns null.
std::uint32_t __stdcall BinkSetSoundSystem(OpenSoundSystem open, std::uint32_t parameter) {
    if (!open) {
        return 0;
    }
    if (const auto previous = sound_system_open_30041b88; previous != open) {
        if (previous && active_sound_streams_30041b90 != 0) {
            return 0;
        }
        sound_system_open_30041b88 = open;
    }
    if (const auto stream = open(parameter)) {
        sound_stream_open_30041b8c = stream;
    }
    return sound_stream_open_30041b8c != nullptr;
}

// 30005CC0. Frame numbers are one-based; this search skips the current frame with flag 0x80.
std::uint32_t __stdcall BinkGetKeyFrame(const void* stream, std::uint32_t frame, std::uint32_t flags) {
    if (!stream) {
        return 0;
    }
    const auto* offsets = field<const std::uint32_t*>(stream, 0x10c);
    const auto isKey = [offsets](std::uint32_t index) { return (offsets[index] & 1u) != 0; };
    if (!(flags & 0x80u) && isKey(frame - 1)) {
        return frame;
    }

    switch (flags & 0x7fu) {
    case 0:
        if (frame <= 2) {
            return frame - 1;
        }
        for (auto index = frame - 2; index != 0; --index) {
            if (isKey(index)) {
                return index + 1;
            }
        }
        return 1;
    case 1:
        for (auto index = frame, count = field<std::uint32_t>(stream, 8); index < count; ++index) {
            if (isKey(index)) {
                return index + 1;
            }
        }
        return 0;
    case 2: {
        const auto count = field<std::uint32_t>(stream, 8);
        auto previous = frame - 1;
        auto next = frame;
        while (previous || next < count) {
            if (previous && isKey(--previous)) {
                return previous + 1;
            }
            if (next < count && isKey(next++)) {
                return next;
            }
        }
        return 0;
    }
    default:
        return 0;
    }
}

// 30006BD0, 30006BF0, 30006C10. The caller supplies a valid track index.
std::uint32_t __stdcall BinkGetTrackType(const void* stream, std::uint32_t track) {
    return stream ? field<const std::uint32_t*>(stream, 0x1f4)[track] : 0;
}

std::uint32_t __stdcall BinkGetTrackMaxSize(const void* stream, std::uint32_t track) {
    return stream ? field<const std::uint32_t*>(stream, 0x1f0)[track] : 0;
}

std::uint32_t __stdcall BinkGetTrackID(const void* stream, std::uint32_t track) {
    return stream ? field<const std::uint32_t*>(stream, 0x1f8)[track] : 0;
}

// 30006B60, 30006B90, 30006E60.
void __stdcall BinkSetVolume(void* stream, std::uint32_t volume) {
    setSound(stream, 0x2b4, volume);
}

void __stdcall BinkSetPan(void* stream, std::uint32_t pan) {
    setSound(stream, 0x2b8, pan);
}

std::uint32_t __stdcall BinkSetVideoOnOff(void* stream, std::uint32_t enabled) {
    if (stream) {
        *reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(stream) + 0x234) = enabled;
    }
    return enabled;
}

// 30006E80. The driver decides the new state before the ring is changed.
Word __stdcall BinkSetSoundOnOff(void* stream, Word enabled) {
    using SetEnabled = Word (__stdcall*)(void*, Word);
    if (!stream || field<Word>(stream, 0x1ec) == UINT32_MAX) return 0;
    const auto set_enabled = field<SetEnabled>(stream, 0x2c0);
    if (!set_enabled) return 0;

    auto* bytes = static_cast<Pixels>(stream);
    const auto result = set_enabled(bytes + 0x2a8, enabled);
    if ((result != 0) == (field<Word>(stream, 0x230) != 0)) return result;

    auto* count = reinterpret_cast<volatile char*>(bytes + 0x2a0);
    _InterlockedExchangeAdd8(count, 1);
    while (field<volatile Word>(stream, 0x2a0) != 1) Sleep(0);

    if (!result) {
        auto* start = field<Pixels>(stream, 0x288);
        field<Pixels>(stream, 0x290) = start;
        field<Pixels>(stream, 0x294) = start;
        field<Word>(stream, 0x29c) = 0;
        field<Word>(stream, 0x230) = 0;
    } else {
        const auto frame = field<Word>(stream, 0x0c);
        if (frame != 1 && frame != field<Word>(stream, 0xec)) {
            const auto size = field<Word>(stream, 0x378);
            field<Word>(stream, 0x29c) = size;
            if (size) std::memset(field<Pixels>(stream, 0x288), 0, size);
            auto* start = field<Pixels>(stream, 0x288);
            field<Pixels>(stream, 0x290) = next_row(start, field<Word>(stream, 0x29c));
            field<Pixels>(stream, 0x294) = start;
        }
        field<Word>(stream, 0x230) = 1;
        field<Word>(stream, 0x210) = 0;
    }

    _InterlockedExchangeAdd8(count, -1);
    return result;
}

// binkw32.dll 300018B0.
std::uint32_t __stdcall BinkBufferSetResolution(std::uint32_t width, std::uint32_t height, std::uint32_t depth) {
    requested_width_30041640 = width;
    requested_height_30041644 = height;
    requested_depth_30041648 = depth;
    return width;
}

// binkw32.dll 300018D0. Only X is aligned to the display format.
void __stdcall BinkBufferCheckWinPos(void* buffer, std::uint32_t* x, std::uint32_t* y) {
    if (!buffer) {
        return;
    }
    if (x) {
        const auto origin = field<std::uint32_t>(buffer, 0x1c);
        auto position = *x + origin;
        if (field<std::uint32_t>(buffer, 0x80)) {
            position = limit_position(position, field<std::uint32_t>(buffer, 0), screen_width_30041528);
        }
        const auto bytes = display_pixel_bytes_3004164c;
        const auto alignment = bytes == 4 ? 2u : bytes == 3 ? 8u : 4u;
        position = (position + alignment - 1) & (0u - alignment);
        *x = position - origin;
    }
    if (y) {
        const auto origin = field<std::uint32_t>(buffer, 0x20);
        auto position = *y + origin;
        if (field<std::uint32_t>(buffer, 0x80)) {
            position = limit_position(position, field<std::uint32_t>(buffer, 4), screen_height_30041524);
        }
        *y = position - origin;
    }
}

// binkw32.dll 30001980. A failed coordinate query does not cancel the move.
std::uint32_t __stdcall BinkBufferSetOffset(void* buffer, std::uint32_t x, std::uint32_t y) {
    if (!buffer) {
        return 0;
    }
    POINT origin{};
    ClientToScreen(field<HWND>(buffer, 0x60), &origin);
    field<std::uint32_t>(buffer, 0x50) = static_cast<std::uint32_t>(origin.x) + x;
    field<std::uint32_t>(buffer, 0x58) = x;
    field<std::uint32_t>(buffer, 0x54) = static_cast<std::uint32_t>(origin.y) + y;
    field<std::uint32_t>(buffer, 0x5c) = y;
    field<std::uint32_t>(buffer, 0x10) |= 0x80000000u;
    update_buffer_overlay_30001a00(buffer, 0);
    return 1;
}

// binkw32.dll 30001A00. Clip both rectangles before changing visibility.
void update_buffer_overlay_30001a00(void* buffer, std::uint32_t visibility) {
    static_assert(sizeof(DDOVERLAYFX) == 0x38);
    static_assert(offsetof(DDOVERLAYFX, dckDestColorkey) == 0x20);
    if (!field<std::uint32_t>(buffer, 0x64)) {
        return;
    }
    if (IsWindowVisible(field<HWND>(buffer, 0x60))) {
        const auto x = field<std::uint32_t>(buffer, 0x50);
        const auto y = field<std::uint32_t>(buffer, 0x54);
        auto right = x + field<std::uint32_t>(buffer, 0x3c);
        auto bottom = y + field<std::uint32_t>(buffer, 0x40);
        auto source_right = field<std::uint32_t>(buffer, 0);
        auto source_bottom = field<std::uint32_t>(buffer, 4);
        const auto width = screen_width_30041528;
        const auto height = screen_height_30041524;
        if (signed_word(right) > signed_word(width)) {
            source_right += width - right;
            right = width;
        }
        if (signed_word(bottom) > signed_word(height)) {
            source_bottom += height - bottom;
            bottom = height;
        }
        RECT source{signed_word(x) < 0 ? signed_word(0u - x) : 0,
                    signed_word(y) < 0 ? signed_word(0u - y) : 0,
                    signed_word(source_right), signed_word(source_bottom)};
        RECT destination{signed_word(x) > 0 ? signed_word(x) : 0,
                         signed_word(y) > 0 ? signed_word(y) : 0,
                         signed_word(right), signed_word(bottom)};
        if (source.right >= source.left && source.bottom >= source.top &&
            destination.right >= destination.left && destination.bottom >= destination.top) {
            auto& visible = field<std::uint32_t>(buffer, 0x6c);
            if (visibility == 1 || visibility == 2) {
                visible = visibility - 1;
            }
            DDOVERLAYFX effects;
            effects.dwSize = sizeof(effects);
            effects.dckDestColorkey = {overlay_key_3004152c, overlay_key_3004152c};
            const DWORD flags = DDOVER_KEYDESTOVERRIDE | (visible ? DDOVER_SHOW : DDOVER_HIDE);
            field<IDirectDrawSurface*>(buffer, 0x48)->UpdateOverlay(
                &source, static_cast<IDirectDrawSurface*>(primary_surface_3004163c),
                &destination, flags, &effects);
            return;
        }
    }
    field<IDirectDrawSurface*>(buffer, 0x48)->UpdateOverlay(
        nullptr, static_cast<IDirectDrawSurface*>(primary_surface_3004163c), nullptr, DDOVER_HIDE, nullptr);
}

// binkw32.dll 300034E0. The original export always returns zero.
std::uint32_t __stdcall BinkBufferSetHWND(void*, void*) {
    return 0;
}

// 300017D0. Count every hide call so the caller can restore the cursor.
Word __stdcall BinkCheckCursor(void* window, Word x, Word y, Word width, Word height) {
    if (!cursor_width_30041678) {
        cursor_width_30041678 = GetSystemMetrics(SM_CXCURSOR);
        cursor_height_30041630 = GetSystemMetrics(SM_CYCURSOR);
    }
    POINT rectangle{signed_word(x), signed_word(y)};
    if (window) ClientToScreen(static_cast<HWND>(window), &rectangle);
    POINT cursor;
    GetCursorPos(&cursor);
    if (signed_word(cursor_width_30041678 + cursor.x) <= rectangle.x ||
        cursor.x >= signed_word(width + rectangle.x) ||
        signed_word(cursor_height_30041630 + cursor.y) <= rectangle.y ||
        cursor.y >= signed_word(height + rectangle.y)) return 0;

    Word calls = 0;
    do { ++calls; } while (ShowCursor(FALSE) >= 0);
    return calls;
}

// 30001880.
void __stdcall BinkRestoreCursor(Word calls) {
    for (; calls; --calls) ShowCursor(TRUE);
}

// 30002EA0. Recover and retry if the surface can be restored.
Word __stdcall BinkBufferLock(void* buffer) {
    if (!buffer) return 0;
    if (field<IDirectDrawSurface*>(buffer, 0x48)) {
        DDSURFACEDESC desc{};
        static_assert(sizeof(desc) == 0x6c);
        desc.dwSize = sizeof(desc);
        if (field<Word>(buffer, 0x70)) {
            field<Word>(buffer, 0x74) = BinkCheckCursor(nullptr, field<Word>(buffer, 0x50),
                field<Word>(buffer, 0x54), field<Word>(buffer, 0), field<Word>(buffer, 4));
        }
        while (field<IDirectDrawSurface*>(buffer, 0x48)->Lock(nullptr, &desc, DDLOCK_WAIT, nullptr) != DD_OK) {
            field<Word>(buffer, 0x10) |= 0x80000000u;
            if (field<IDirectDrawSurface*>(buffer, 0x48)->Restore() != DD_OK) {
                if (field<Word>(buffer, 0x70)) BinkRestoreCursor(field<Word>(buffer, 0x74));
                return 0;
            }
        }
        field<void*>(buffer, 0x78) = desc.lpSurface;
        auto data = reinterpret_cast<std::uintptr_t>(desc.lpSurface);
        if (!field<Word>(buffer, 0x64) && !field<Word>(buffer, 0x68)) {
            data += field<Word>(buffer, 0x50) * display_pixel_bytes_3004164c;
            data += field<Word>(buffer, 0x54) * static_cast<Word>(desc.lPitch);
        }
        field<Pixels>(buffer, 0x14) = reinterpret_cast<Pixels>(data);
        field<Word>(buffer, 0x18) = static_cast<Word>(desc.lPitch);
    } else if (field<Word>(buffer, 0x8c)) {
        auto* const data = field<Pixels>(buffer, 0x90);
        const auto pitch = field<Word>(buffer, 0x94);
        field<Pixels>(buffer, 0x14) = data;
        field<Word>(buffer, 0x18) = pitch;
    }
    return 1;
}

// 30002FE0. Unlock uses the base pointer, not the clipped drawing pointer.
Word __stdcall BinkBufferUnlock(void* buffer) {
    if (!buffer) return 0;
    if (auto* surface = field<IDirectDrawSurface*>(buffer, 0x48)) {
        surface->Unlock(field<void*>(buffer, 0x78));
        if (field<Word>(buffer, 0x70)) BinkRestoreCursor(field<Word>(buffer, 0x74));
        field<Pixels>(buffer, 0x14) = nullptr;
        field<Word>(buffer, 0x18) = 0;
        update_buffer_overlay_30001a00(buffer, 2);
    } else if (field<Word>(buffer, 0x8c)) {
        field<Pixels>(buffer, 0x14) = nullptr;
        field<Word>(buffer, 0x18) = 0;
    }
    field<Word>(buffer, 0x10) &= 0x7fffffffu;
    return 1;
}

// 30003680.
Word __stdcall BinkBufferClear(void* buffer, Word) {
    if (!BinkBufferLock(buffer)) return 0;
    clear_buffer_pixels_300029d0(field<Pixels>(buffer, 0x14), field<Word>(buffer, 0x10),
        field<Word>(buffer, 0x18), field<Word>(buffer, 0), field<Word>(buffer, 4));
    BinkBufferUnlock(buffer);
    return 1;
}

// binkw32.dll 300036D0. The format fields are used even if GetPixelFormat fails.
std::int32_t __stdcall BinkDDSurfaceType(IDirectDrawSurface* surface) {
    if (!surface) {
        return -1;
    }

    DDPIXELFORMAT format{};
    static_assert(sizeof(format) == 0x20);
    format.dwSize = sizeof(format);
    surface->GetPixelFormat(&format);
    switch (format.dwFourCC) {
    case MAKEFOURCC('U', 'Y', 'V', 'Y'):
        return 14;
    case MAKEFOURCC('Y', 'V', '1', '2'):
        return 15;
    case MAKEFOURCC('Y', 'U', 'Y', '2'):
        return 13;
    }

    const auto red = format.dwRBitMask;
    const auto alpha = format.dwRGBAlphaBitMask;
    switch (format.dwRGBBitCount) {
    case 8:
        return 0;
    case 24:
        return red == 0xff0000 ? 1 : 2;
    case 32:
        return (alpha == 0 ? 3 : 5) + (red != 0xff0000);
    }

    const auto green = format.dwGBitMask;
    const auto blue = format.dwBBitMask;
    if (red == 0xf800 && green == 0x07e0 && blue == 0x001f) {
        return 10;
    }
    if (red == 0x7c00 && green == 0x03e0 && blue == 0x001f) {
        return alpha == 0x8000 ? 8 : 9;
    }
    if (red == 0xfc00) {
        if (green == 0x03e0 && blue == 0x001f) {
            return 11;
        }
        if (green == 0x03f0 && blue == 0x000f) {
            return 12;
        }
    }
    if (red == 0x0f00 && green == 0x00f0 && blue == 0x000f && alpha == 0xf000) {
        return 7;
    }
    return -1;
}

} // namespace bink
