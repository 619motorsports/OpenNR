#include "ogl_perspective_projection.h"
#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
volatile std::uint32_t& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
void invalidate(void* object) {
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0xc1) = 0;
}
}
// rend_ogl.dll 10004D80..10004D93. Capture the original word before invalidation.
std::uint32_t __fastcall set_ogl_perspective_fov_10004d80(void* object, void*, volatile std::uint32_t value) {
    const auto captured = value;
    invalidate(object);
    field(object, 0xea) = captured;
    return captured;
}
// rend_ogl.dll 10004E30..10004E43.
std::uint32_t __fastcall set_ogl_perspective_aspect_10004e30(void* object, void*, volatile std::uint32_t value) {
    const auto captured = value;
    invalidate(object);
    field(object, 0xee) = captured;
    return captured;
}
// rend_ogl.dll 10004E50..10004E6D. Both public words precede invalidation.
std::uint32_t __fastcall set_ogl_perspective_range_10004e50(void* object, void*, volatile std::uint32_t near_value, volatile std::uint32_t far_value) {
    const auto first = near_value;
    const auto second = far_value;
    invalidate(object);
    field(object, 0xf2) = first;
    field(object, 0xf6) = second;
    return first;
}
// rend_ogl.dll 10005A10..10005A2D. Invalidation follows both offset stores.
std::uint32_t __fastcall set_ogl_perspective_offsets_10005a10(void* object, void*, volatile std::uint32_t x, volatile std::uint32_t y) {
    const auto first = x;
    const auto second = y;
    field(object, 0xda) = first;
    field(object, 0xde) = second;
    invalidate(object);
    return first;
}
}
