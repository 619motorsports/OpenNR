#pragma once
#include "ogl_benchmark_progress.h"
namespace nr::graphics {
extern const float ogl_warmup_step_100661a4;
// Native thiscall: ECX receiver, eight public DWORDs, RET 20h. EDX is unused input.
// Main 005D3249 calls table slot 38h. No complete table extent is implied.
std::uint32_t __fastcall configure_ogl_window_100147f4(void*, void*,
    std::uint32_t volatile mode_home, HWND volatile window_home,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t volatile window_message_home, std::uint32_t volatile option_home);
void __fastcall warm_ogl_renderer_textures_1001485a(void*);
void __fastcall warm_ogl_cached_textures_1001c380(void*);
}
