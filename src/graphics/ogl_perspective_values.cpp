#include "ogl_perspective_view.h"
#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
volatile std::uint32_t& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}
// rend_ogl.dll 10004AD0..10004AF4. The height read follows both x stores.
std::uint32_t __fastcall set_ogl_perspective_rectangle_10004ad0(void* object, void*, volatile std::uint32_t x, volatile std::uint32_t y, volatile std::uint32_t width, volatile std::uint32_t height) {
    const auto left = x;
    const auto top = y;
    const auto extent = width;
    field(object, 0x10) = left;
    field(object, 0x18) = left + extent;
    const auto last = height;
    field(object, 0x14) = top;
    field(object, 0x1c) = top + last;
    return last;
}
// rend_ogl.dll 10058A70..10058AA8. Ordered raw DWORD stores retain NaN-free identity bits.
void* __fastcall initialize_ogl_perspective_matrix_10058a70(void* matrix) {
    field(matrix, 0) = 0x3f800000;
    field(matrix, 4) = 0;
    field(matrix, 8) = 0;
    field(matrix, 12) = 0;
    field(matrix, 16) = 0;
    field(matrix, 20) = 0x3f800000;
    field(matrix, 24) = 0;
    field(matrix, 28) = 0;
    field(matrix, 32) = 0;
    field(matrix, 36) = 0;
    field(matrix, 40) = 0x3f800000;
    field(matrix, 44) = 0;
    field(matrix, 48) = 0;
    field(matrix, 52) = 0;
    field(matrix, 56) = 0;
    field(matrix, 60) = 0x3f800000;
    return matrix;
}
}
