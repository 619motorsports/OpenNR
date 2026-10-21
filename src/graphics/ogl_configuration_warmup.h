#pragma once
#include "ogl_benchmark_progress.h"
namespace nr::graphics {
extern const float ogl_warmup_step_100661a4;
void __fastcall configure_ogl_window_100147f4(void*, void*, std::uint32_t volatile, HWND volatile,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t volatile, std::uint32_t volatile);
void __fastcall warm_ogl_renderer_textures_1001485a(void*);
void __fastcall warm_ogl_cached_textures_1001c380(void*);
}
