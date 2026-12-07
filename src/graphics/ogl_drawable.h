#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_framebuffer.h"

namespace nr::graphics {
struct OglDrawableStorage { std::uint8_t bytes[0x28]; };
NR_ASSERT_LAYOUT_32((sizeof(OglDrawableStorage) == 0x28), "");
NR_ASSERT_LAYOUT_32((sizeof(PIXELFORMATDESCRIPTOR) == 40), "");

extern const void* const ogl_drawable_table_100656fc[1];
OglDrawableStorage* __fastcall construct_ogl_drawable_10006690(OglDrawableStorage*, void*, HWND, std::int32_t, std::uint8_t, std::uint8_t);
void __fastcall destroy_ogl_drawable_10006830(OglDrawableStorage*);
std::int32_t __fastcall rebind_ogl_drawable_10006860(OglDrawableStorage*, void*, HWND);
void __fastcall register_ogl_drawable_100069c0(OglRendererStorage*, void*, OglDrawableStorage*);
OglDrawableStorage* __fastcall create_default_ogl_drawable_10006ad0(OglRendererStorage*, void*, HWND);
OglDrawableStorage* __fastcall create_ogl_drawable_10006b70(OglRendererStorage*, void*, HWND, std::int32_t, std::uint8_t, std::uint8_t);
void __fastcall remove_ogl_drawable_10006c00(OglRendererStorage*, void*, OglDrawableStorage*);
void __fastcall release_ogl_alpha_texture_10007030(OglRendererStorage*);
void __fastcall release_ogl_noise_texture_100138a0(OglRendererStorage*);
void __fastcall release_ogl_white_texture_10013af0(OglRendererStorage*);

// Actual first-context providers.
void __fastcall initialize_ogl_alpha_texture_10006f80(OglRendererStorage*);
void __fastcall initialize_ogl_noise_texture_10013760(OglRendererStorage*);
void __fastcall initialize_ogl_white_texture_100138c0(OglRendererStorage*);
void __fastcall initialize_ogl_draw_state_100133b0(OglRendererStorage*);
void __fastcall probe_ogl_capabilities_1000aa40(void*);
}
