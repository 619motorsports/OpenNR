#pragma once
#include <cstdint>

namespace nr::graphics {
struct OglRendererStorage;

void* __stdcall create_ogl_compiled_track_10013b20(void* scene, void* archive, void* context, void* previous);

// The unused second register argument keeps the native thiscall stack layout.
extern "C" long double __fastcall ogl_frame_10013b40(OglRendererStorage*, void*, const void* path,
    std::uint32_t start_bits, void* output);
extern "C" void __fastcall ogl_frame_10014344(OglRendererStorage*, void*, void* owner, void* resource);
extern "C" void __fastcall ogl_frame_1001438f(OglRendererStorage*, void*, void* pass);
extern "C" void __fastcall ogl_frame_1001436b(OglRendererStorage*, void*, void* pass);
extern "C" std::uint32_t __fastcall ogl_frame_10012e30(OglRendererStorage*, void*, const void* texture);
extern "C" void __fastcall ogl_frame_10014b6a(OglRendererStorage*, void*, std::uint32_t angle_bits);
extern "C" std::uint32_t __fastcall ogl_frame_10014bd4(OglRendererStorage*);
extern "C" std::uint8_t __fastcall ogl_frame_10014be9(OglRendererStorage*);
extern "C" void __fastcall ogl_frame_10015509(OglRendererStorage*, void*, std::uint32_t projection_bits);
}
