#pragma once
#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>

namespace nr::graphics {
#pragma pack(push, 1)
struct OglImmediateVertex { double x, y, z; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(OglImmediateVertex) == 24 && alignof(OglImmediateVertex) == 1), "");
NR_ASSERT_LAYOUT_32((offsetof(OglImmediateVertex, y) == 8 && offsetof(OglImmediateVertex, z) == 16), "");
extern const float ogl_color_scale_100659a0;

void __fastcall clear_ogl_buffers_10012bc0(void*, void*, std::uint8_t, const std::uint8_t*, float);
void __fastcall set_ogl_immediate_color_10012f60(void*, void*, const std::uint8_t*);
void __fastcall draw_ogl_lines3_10012f80(void*, void*, std::int32_t, const std::int32_t*, const OglImmediateVertex*);
void __fastcall draw_ogl_lines2_10013000(void*, void*, std::int32_t, const std::int32_t*, const OglImmediateVertex*);
void __fastcall draw_ogl_loop3_10013070(void*, void*, std::int32_t, const OglImmediateVertex*);
void __fastcall draw_ogl_loop2_100130e0(void*, void*, std::int32_t, const OglImmediateVertex*);
void __fastcall draw_ogl_strip2_10013140(void*, void*, std::int32_t, const OglImmediateVertex*);
void __fastcall begin_ogl_lines_100131a0(void*, void*, std::uint8_t, std::uint8_t);
void __cdecl end_ogl_lines_100131e0();
void __fastcall submit_ogl_vertices2_10013200(void*, void*, std::int32_t, const OglImmediateVertex*);
void __fastcall draw_ogl_textured_quads_10013240(void*, void*, std::int32_t, const std::int32_t*, const OglImmediateVertex*, const OglImmediateVertex*);
void __fastcall draw_ogl_integer_line_100132d0(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const std::uint8_t*);
void __fastcall fill_ogl_integer_rectangle_10013330(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const std::uint8_t*);
}
