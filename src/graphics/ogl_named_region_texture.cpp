#include "ogl_named_region_texture.h"

namespace nr::graphics {
namespace {

void write_region_coordinates(void* node, std::uint32_t texture, void* columns, void* rows,
    std::uint32_t left, std::uint32_t top, std::uint32_t y, std::uint32_t width, std::uint32_t height, void* temporary) {
    std::uint32_t horizontal;
    __asm {
        mov edx, columns
        fild dword ptr [edx]
        mov ecx, node
        mov eax, texture
        mov dword ptr [ecx + 32], eax
        mov eax, dword ptr [ecx]
        fdivr dword ptr [ogl_upload_one_100653d0]
        mov ebx, eax
        sub ebx, left
        mov horizontal, ebx
        mov edi, y
        mov ebx, edi
        sub ebx, top
        mov edx, temporary
        mov dword ptr [edx], ebx
        mov esi, width
        sub esi, left
        add esi, eax
        mov eax, height
        sub eax, top
        add eax, edi
        mov edx, rows
        fild dword ptr [edx]
        fdivr dword ptr [ogl_upload_one_100653d0]
        fild horizontal
        fmul st(0), st(2)
        fstp dword ptr [ecx + 16]
        mov edx, temporary
        fild dword ptr [edx]
        mov dword ptr [edx], esi
        fmul st(0), st(1)
        fstp dword ptr [ecx + 24]
        fild dword ptr [edx]
        mov dword ptr [edx], eax
        fmul st(0), st(2)
        fstp dword ptr [ecx + 20]
        fild dword ptr [edx]
        fmul st(0), st(1)
        fstp dword ptr [ecx + 28]
        fstp st(0)
        fstp st(0)
    }
}

}

// rend_ogl.dll 10030B90, 461 bytes. Retain the native texture slot and captured region count.
std::uint32_t __fastcall build_ogl_region_texture_10030b90(void* object, void*, void* description,
    void* rectangle, GLint internal, GLenum external) {
    auto* area = *reinterpret_cast<void* volatile*>(&rectangle);
    const auto captured_internal = *reinterpret_cast<volatile GLint*>(&internal);
    const auto height = ogl_frame_field<std::int32_t>(area, 12);
    std::uint32_t columns = 0;
    std::uint32_t rows = 0;
    const auto captured_external = *reinterpret_cast<volatile GLenum*>(&external);
    const auto width = ogl_frame_field<std::int32_t>(area, 8);
    if (probe_ogl_named_resource_shape_1002ef00(width, height, captured_internal, captured_external, &columns, &rows) != 1) return 0;
    const auto build_height = ogl_frame_field<std::int32_t>(area, 12);
    const auto build_width = ogl_frame_field<std::int32_t>(area, 8);
    const auto build_y = ogl_frame_field<std::int32_t>(area, 4);
    const auto build_x = ogl_frame_field<std::int32_t>(area, 0);
    auto* source = *reinterpret_cast<void* volatile*>(&description);
    const auto texture = build_ogl_named_texture_1002f040(object, nullptr, source, build_x, build_y,
        build_width, build_height, captured_internal, captured_external, &columns, &rows, 0);
    if (texture == 0) return 0;
    const auto slot = ogl_frame_field<std::uint32_t>(object, 0x115);
    if (static_cast<std::int32_t>(slot) >= 64) return 0;
    auto* table = ogl_frame_field<void*>(object, 0x119);
    ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(table) + slot * 4u), 0) = texture;
    const auto next_slot = ogl_frame_field<std::uint32_t>(object, 0x115) + 1u;
    auto count = ogl_frame_field<std::uint32_t>(object, 0x10c);
    ogl_frame_field<std::uint32_t>(object, 0x115) = next_slot;
    if (static_cast<std::int32_t>(count) <= 0) return 1;
    auto cursor = reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + 24u;
    *reinterpret_cast<volatile std::uintptr_t*>(&description) = cursor;
    do {
        auto* node = ogl_frame_field<void*>(reinterpret_cast<void*>(cursor), 0);
        if (node != nullptr) {
            auto left = ogl_frame_field<std::uint32_t>(area, 0);
            *reinterpret_cast<volatile std::uint32_t*>(&external) = left;
            do {
                const auto x = ogl_frame_field<std::uint32_t>(node, 0);
                if (static_cast<std::int32_t>(x) >= static_cast<std::int32_t>(left)) {
                    const auto y = ogl_frame_field<std::uint32_t>(node, 4);
                    const auto top = ogl_frame_field<std::uint32_t>(area, 4);
                    *reinterpret_cast<volatile std::uint32_t*>(&internal) = top;
                    if (static_cast<std::int32_t>(y) >= static_cast<std::int32_t>(top)) {
                        const auto node_width = ogl_frame_field<std::uint32_t>(node, 8);
                        const auto area_width = ogl_frame_field<std::uint32_t>(area, 8);
                        if (static_cast<std::int32_t>(x + node_width) <= static_cast<std::int32_t>(area_width + left)) {
                            const auto node_height = ogl_frame_field<std::uint32_t>(node, 12);
                            const auto area_height = ogl_frame_field<std::uint32_t>(area, 12);
                            const auto saved_top = *reinterpret_cast<volatile std::uint32_t*>(&internal);
                            const auto saved_left = *reinterpret_cast<volatile std::uint32_t*>(&external);
                            left = saved_left;
                            if (static_cast<std::int32_t>(node_height + y) <= static_cast<std::int32_t>(area_height + saved_top))
                                write_region_coordinates(node, texture, &columns, &rows, saved_left, saved_top, y,
                                    node_width, node_height, &internal);
                            area = *reinterpret_cast<void* volatile*>(&rectangle);
                        }
                    }
                }
                node = ogl_frame_field<void*>(node, 0x24);
            } while (node != nullptr);
            cursor = *reinterpret_cast<volatile std::uintptr_t*>(&description);
        }
        cursor += 28u;
        --count;
        *reinterpret_cast<volatile std::uintptr_t*>(&description) = cursor;
    } while (count != 0);
    return 1;
}

}
