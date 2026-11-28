#include "rendserv_renderer_state.h"
#include "rendserv_viewport_draw.h"
#include "../runtime/rts_timestamp_import.h"

#include <cstdio>
#include <cstring>

namespace nr::graphics {

RendservFrameHistory rendserv_frame_history_100423d8;

// 1000FE20 leaves the cycle counters untouched.
extern "C" void __cdecl rendserv_frame_history_init_1000fa20() {
    auto& history = rendserv_frame_history_100423d8;
    history.frames_per_second = 0.0f;
    history.seconds = 0.0f;
    history.index = -1;
    history.last_milliseconds = 0;
    history.full = false;
    std::memset(history.durations, 0, sizeof history.durations);
}

void RendservFrameHistory::advance(std::uint32_t milliseconds, std::uint64_t cycles) { // 0x1000FE60
    long double elapsed = 0;
    std::uint64_t cycle_delta = 0;
    if (index == -1) {
        index = 0;
    } else {
        elapsed = static_cast<long double>(milliseconds - last_milliseconds) * 0.001f;
        cycle_delta = cycles - last_cycles;
    }
    last_milliseconds = milliseconds;
    last_cycles = cycles;

    seconds = static_cast<float>(static_cast<long double>(seconds) - durations[index]);
    cycle_sum -= cycle_durations[index];
    seconds = static_cast<float>(elapsed + seconds);
    cycle_sum += cycle_delta;
    cycle_durations[index] = cycle_delta;
    durations[index] = static_cast<float>(elapsed);
    if (++index == 120) {
        full = true;
        index = 0;
    }
    frames_per_second = full && seconds > 0.000001f ? static_cast<float>(120.0L / seconds) : 0.0f;
    if (full) cycles_per_frame = cycle_sum / 120u;
}

namespace {

std::uint32_t milliseconds_1000fe60() {
    LARGE_INTEGER counter, frequency;
    if (QueryPerformanceCounter(&counter) && QueryPerformanceFrequency(&frequency)) {
        return static_cast<std::uint32_t>((static_cast<std::uint64_t>(counter.QuadPart) * 1000u) /
                                          static_cast<std::uint64_t>(frequency.QuadPart));
    }
    return GetTickCount();
}

void draw_frame_counter(int y, const char* name, float value) {
    char text[32];
    std::snprintf(text, sizeof(text), name, static_cast<double>(value));
    using DrawText = void (__thiscall*)(RendservRenderer*, int, int, const char*, std::uint32_t, std::uint32_t);
    auto* const active = rendserv_active_renderer_10042244;
    const auto draw = reinterpret_cast<DrawText>(const_cast<void*>(active->table[35]));
    draw(active, 5, y, text, 0xffff0000, 0);
}

} // namespace

extern "C" void __fastcall rendserv_present_10006240(RendservRenderer* renderer, void*, std::uint32_t,
                                                      std::uint32_t) {
    const auto time = milliseconds_1000fe60();
    rendserv_frame_history_100423d8.advance(time, ::rdtsc());
    rendserv_active_renderer_10042244->word_68a6 = 0x3f800000;
    if (!renderer->selection) return;
    if (rendserv_device_10042370.options.show_frame_counters) {
        draw_frame_counter(5, "fps: %.1f", rendserv_frame_history_100423d8.frames_per_second);
        const auto word = rendserv_active_renderer_10042244->word_68a6;
        float lod;
        std::memcpy(&lod, &word, sizeof(lod));
        draw_frame_counter(15, "lod: %.2f", lod);
    }
    auto* const surface = static_cast<GdiSelection*>(renderer->selection)->surface;
    if (surface) rendserv_gdi_surface_present_10007190(surface, nullptr, 0, 0, surface->width, surface->height);
    // The final native branch calls 0x10006390, which only returns.
}

} // namespace nr::graphics
