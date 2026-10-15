#include "ogl_named_resource_empty.h"

namespace nr::graphics {
namespace {

void write_empty_region(void* object, void* region, void* width, void* height, void* columns, void* rows) {
    __asm {
        mov eax, region
        mov ecx, width
        fild dword ptr [ecx]
        mov edx, columns
        fild dword ptr [edx]
        mov dword ptr [eax], 0
        mov dword ptr [eax + 8], 0
        mov ecx, object
        mov byte ptr [ecx + 0x119], 1
        fdivr dword ptr [ogl_upload_one_100653d0]
        fmul st(0), st(1)
        fstp dword ptr [eax + 4]
        mov ecx, height
        fild dword ptr [ecx]
        mov edx, rows
        fild dword ptr [edx]
        fdivr dword ptr [ogl_upload_one_100653d0]
        fmul st(0), st(1)
        fstp dword ptr [eax + 12]
        mov dword ptr [eax + 16], 0
        mov dword ptr [eax + 20], 0
        fxch st(1)
        fstp dword ptr [eax + 24]
        fstp dword ptr [eax + 28]
    }
}

}

// rend_ogl.dll 1002FE80, 251 bytes. Retain the native descriptor and x87 store sequence.
std::uint32_t __fastcall create_ogl_empty_resource_1002fe80(void* object, void*, std::int32_t width, std::int32_t height) {
    void* allocation;
    std::uint32_t internal;
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    if (map_ogl_named_resource_format_1002efe0((alpha != 0) + 6, alpha,
            reinterpret_cast<std::uint32_t*>(&allocation), &internal) != 1) return 0;
    ogl_frame_field<std::uint32_t>(object, 0x10c) = 1;
    std::uint32_t columns = 0;
    std::uint32_t rows = 0;
    const auto textures = build_ogl_named_texture_1002f040(object, nullptr, nullptr, 0, 0,
        *reinterpret_cast<volatile std::int32_t*>(&width), *reinterpret_cast<volatile std::int32_t*>(&height),
        static_cast<GLint>(reinterpret_cast<std::uintptr_t>(allocation)), internal, &columns, &rows, 0);
    const auto captured_rows = *reinterpret_cast<volatile std::uint32_t*>(&rows);
    ogl_frame_field<std::uint32_t>(object, 0x115) = textures;
    ogl_frame_field<std::uint32_t>(object, 0x11a) = captured_rows;
    if (textures == 0) return 0;
    const auto allocated = ogl_mem_allocate_10057d0e(&allocation, 32);
    const auto captured = ogl_frame_field<void*>(&allocation, 0);
    auto* region = allocated != 0 ? captured : nullptr;
    ogl_frame_field<void*>(object, 0x111) = region;
    if (region == nullptr) return 0;
    write_empty_region(object, region, &width, &height, &columns, &rows);
    return 1;
}

}
