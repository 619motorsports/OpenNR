#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 10026CC0, 106 bytes. Cache each GL pointer at its native sampling point.
void __fastcall bind_ogl_plain_vertices_10026cc0(void* object) {
    auto volatile enable = &glEnableClientState;
    enable(0x8074);
    const auto size = ogl_frame_field<std::uint32_t>(object, 0x30);
    const auto values = ogl_frame_field<void*>(object, 0x34);
    glVertexPointer(size, GL_FLOAT, size * 4u, values);
    const auto present = ogl_frame_field<void*>(object, 0x3C);
    auto volatile disable = &glDisableClientState;
    if (present) {
        enable(0x8075);
        const auto normals = ogl_frame_field<void*>(object, 0x3C);
        glNormalPointer(GL_FLOAT, 12, normals);
    } else disable(0x8075);
    disable(0x8076);
}
namespace {
inline void bind_coordinate_texture(void* appearances, std::uint32_t index) {
    auto* texture = ogl_frame_field<void*>(appearances, index * 4u);
    const auto name_index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<GLuint>(ogl_material_draw_view_1016d9d0, name_index * 4u));
}
inline void bind_coordinate_array(void* object, std::uint32_t index) {
    const auto size = ogl_frame_field<std::uint32_t>(object, index * 8u + 0x49);
    const auto values = ogl_frame_field<void*>(object, index * 8u + 0x45);
    glTexCoordPointer(size, GL_FLOAT, size * 4u, values);
    glEnableClientState(0x8078);
}
inline void select_coordinate_client(std::uint32_t unit) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
        if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + unit);
    }
}
}
// rend_ogl.dll 100271D0, 430 bytes. Publish the count in the original first public home.
__declspec(noinline) void __fastcall bind_ogl_plain_coordinates_100271d0(
    void* object, void*, void* volatile coordinate_word, void* volatile appearances) {
    auto* coordinates = coordinate_word;
    const auto capacity = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    const auto count = ogl_frame_field<std::uint32_t>(coordinates, 4);
    coordinate_word = reinterpret_cast<void*>(static_cast<std::uintptr_t>(count));
    glDisableClientState(0x8076);
    if (capacity > 1) {
        for (auto unit = count - 1u; static_cast<std::int32_t>(unit) >= 0; --unit) {
            select_coordinate_client(unit);
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
                if (active) {
                    const auto first = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = unit;
                    active(first + unit);
                }
            }
            const auto index = ogl_frame_field<std::uint32_t>(coordinates, 0xC + unit * 4u);
            bind_coordinate_texture(appearances, index);
            if (index == 6) build_ogl_sphere_coordinates_10026d30(object);
            else bind_coordinate_array(object, index);
        }
        const auto cleanup_count = static_cast<std::int32_t>(count) > 0
            ? static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(coordinate_word)) : count;
        for (auto unit = cleanup_count; static_cast<std::int32_t>(unit) < capacity; ++unit) {
            select_coordinate_client(unit);
            glDisableClientState(0x8078);
        }
        select_coordinate_client(0);
    } else if (static_cast<std::int32_t>(count) > 0) {
        const auto index = ogl_frame_field<std::uint32_t>(coordinates, 0xC);
        bind_coordinate_texture(appearances, index);
        if (index == 6) build_ogl_sphere_coordinates_10026d30(object);
        else bind_coordinate_array(object, index);
    }
}
// BEGIN SELECTED NATIVE FRAMES
// rend_ogl.dll 10027380, 5 bytes. A true tail preserves the incoming rectangle home.
__declspec(naked) void __fastcall capture_ogl_plain_coordinates_10027380(void*, void*, void*) {
    __asm {
        jmp build_ogl_depth_coordinates_10026f20
    }
}
// END SELECTED NATIVE FRAMES
// BEGIN SPHERE ARITHMETIC KERNEL
namespace {
inline void sphere_vertex(const void* point, const void* normal, const void* origin, const void* matrix, void* output) {
    std::uint32_t temporary[2];
    std::uint32_t reflected[3];
    std::uint32_t transformed[3];
    __asm {
        mov edi, point
        mov esi, normal
        mov eax, origin
        mov ebx, output
        fld dword ptr [edi]
        fsub dword ptr [eax]
        fld dword ptr [edi + 04h]
        fsub dword ptr [eax + 04h]
        fld dword ptr [edi + 08h]
        fsub dword ptr [eax + 08h]
        mov ecx, 0be7ffffdh
        fst dword ptr reflected[08h]
        fmul dword ptr reflected[08h]
        fld st(1)
        fmul st(0), st(2)
        faddp st(1), st(0)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fadd dword ptr [ogl_material_draw_view_1006667c]
        fstp dword ptr temporary[04h]
        mov eax, dword ptr temporary[04h]
        fld dword ptr temporary[04h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        sub ecx, eax
        shr ecx, 1
        mov dword ptr temporary, ecx
        fld dword ptr temporary
        fmul dword ptr temporary
        fmul st(0), st(1)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul dword ptr temporary
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul st(0), st(1)
        fstp dword ptr temporary
        fstp st(0)
        fstp st(0)
        fld dword ptr temporary
        fmul st(0), st(2)
        fstp dword ptr reflected
        fld dword ptr temporary
        fmul st(0), st(1)
        fstp st(2)
        fstp st(0)
        fld dword ptr temporary
        fmul dword ptr reflected[08h]
        fld dword ptr reflected
        fmul dword ptr [esi]
        fld st(2)
        fmul dword ptr [esi + 04h]
        faddp st(1), st(0)
        fld st(1)
        fmul dword ptr [esi + 08h]
        faddp st(1), st(0)
        fmul dword ptr [ogl_material_draw_view_10066678]
        fld st(0)
        fmul dword ptr [esi]
        fadd dword ptr reflected
        fstp dword ptr reflected
        fld st(0)
        fmul dword ptr [esi + 04h]
        fadd st(0), st(3)
        fstp dword ptr reflected[04h]
        fmul dword ptr [esi + 08h]
        fadd st(0), st(1)
        fstp dword ptr reflected[08h]
        fstp st(0)
        fstp st(0)
        lea edx, reflected
        mov eax, matrix
        push edx
        lea ecx, transformed
        push eax
        push ecx
        call transform_ogl_vector_10058100
        fld dword ptr transformed[08h]
        fadd dword ptr [ogl_depth_atlas_view_10066674]
        add esp, 0ch
        add ebx, 08h
        add esi, 0ch
        add edi, 0ch
        fdivr dword ptr [ogl_upload_one_100653d0]
        fld dword ptr transformed[08h]
        fadd dword ptr [ogl_upload_one_100653d0]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fld dword ptr transformed
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [ebx - 08h]
        fld dword ptr transformed[04h]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [ebx - 04h]
        fstp st(0)
        fstp st(0)
    }
}
}
// rend_ogl.dll 10026D30, 491 bytes. Keep the original bit seed and both x87 refinement steps.
void __fastcall build_ogl_sphere_coordinates_10026d30(void* object) {
    auto* frame = ogl_frame_field<void*>(ogl_frustum_plane_manager_1017a914, 0x1804);
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    auto* table = ogl_frame_field<const std::uint8_t*>(view, 0);
    const auto read = *reinterpret_cast<const void* (__thiscall* const volatile*)(void*)>(table + 0x10);
    const auto rotation = read(view);
    std::uint32_t matrix[9];
    std::uint32_t extra[9];
    multiply_ogl_matrices3_10057f30(matrix, rotation, frame);
    auto* renderer = ogl_renderer_interface_10079e64;
    __asm {
        mov eax, renderer
        fld dword ptr [eax + 10h]
        push 0
        push 0
        push ecx
        fstp dword ptr [esp]
        lea edx, extra
        push edx
        call set_ogl_resource_rotation_10058300
        add esp, 10h
    }
    multiply_ogl_matrices3_10057f30(matrix, extra, matrix);
    std::uint32_t origin[3];
    read_ogl_atlas_origin_1004b530(ogl_frustum_plane_manager_1017a914, nullptr, origin);
    auto* normals = static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x3C));
    auto* points = static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x34));
    auto count = ogl_frame_field<std::uint32_t>(object, 0x2C);
    auto* output = ogl_depth_atlas_view_100dc3d8;
    while (count) {
        sphere_vertex(points, normals, origin, matrix, output);
        points += 12;
        normals += 12;
        output += 8;
        --count;
    }
    glTexCoordPointer(2, GL_FLOAT, 8, ogl_depth_atlas_view_100dc3d8);
    glEnableClientState(0x8078);
}
// END SPHERE ARITHMETIC KERNEL
// BEGIN DEPTH ARITHMETIC KERNEL
// rend_ogl.dll 10026F20, 589 bytes. Preserve unsigned qword conversions and native color arithmetic.
void __fastcall build_ogl_depth_coordinates_10026f20(void* object, void*, void* rectangle) {
    std::uint32_t workspace[32];
    transform_ogl_atlas_point_1004b580(ogl_frustum_plane_manager_1017a914, nullptr, workspace + 11, static_cast<std::uint8_t*>(rectangle) + 0x28);
    transform_ogl_atlas_matrix_1004b5d0(ogl_frustum_plane_manager_1017a914, nullptr, workspace + 23, static_cast<std::uint8_t*>(rectangle) + 0x34);
    std::uint32_t count;
    std::uint8_t* points;
    __asm {
        mov edi, object
        mov esi, rectangle
        mov eax, dword ptr [ogl_renderer_interface_10079e64]
        mov ecx, dword ptr [edi + 02ch]
        mov edx, dword ptr [eax + 06dah]
        mov ebx, dword ptr [eax + 06deh]
        mov dword ptr workspace[024h], edx
        mov edx, dword ptr [esi + 0ch]
        xor eax, eax
        dec edx
        mov dword ptr workspace[028h], eax
        fild qword ptr workspace[024h]
        mov dword ptr workspace[024h], edx
        mov dword ptr workspace[028h], eax
        fild qword ptr workspace[024h]
        mov edx, dword ptr [esi + 010h]
        mov dword ptr workspace[024h], ebx
        mov dword ptr workspace[028h], eax
        dec edx
        fdiv st(0), st(1)
        mov ebx, offset ogl_depth_atlas_view_1012cfe0
        cmp ecx, eax
        mov dword ptr workspace[08h], ebx
        fstp dword ptr workspace[014h]
        fild qword ptr workspace[024h]
        mov dword ptr workspace[024h], edx
        mov dword ptr workspace[028h], eax
        fild qword ptr workspace[024h]
        mov edx, dword ptr [esi + 04h]
        mov dword ptr workspace[028h], eax
        mov dword ptr workspace[024h], edx
        mov edx, dword ptr [esi + 08h]
        fdiv st(0), st(1)
        fstp dword ptr workspace
        fild qword ptr workspace[024h]
        mov dword ptr workspace[024h], edx
        mov dword ptr workspace[028h], eax
        mov edx, dword ptr [edi + 03ch]
        mov edi, dword ptr [edi + 034h]
        fdiv st(0), st(2)
        mov dword ptr workspace[04h], edx
        fstp dword ptr workspace[018h]
        fild qword ptr workspace[024h]
        fdiv st(0), st(1)
        fadd dword ptr workspace
        fstp dword ptr workspace[020h]
        fstp st(0)
        fstp st(0)
        fld dword ptr workspace
        fchs
        fstp dword ptr workspace
        fld dword ptr [ogl_upload_one_100653d0]
        fdiv dword ptr [esi + 014h]
        fstp dword ptr workspace[010h]
        fld dword ptr [ogl_upload_one_100653d0]
        fdiv dword ptr [esi + 018h]
        fstp dword ptr workspace[01ch]
        mov count, ecx
        mov points, edi
    }
    auto* normals = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(workspace[1]));
    auto* output = ogl_depth_atlas_view_1012cfe0;
    auto* colors = ogl_depth_atlas_view_1011cd58;
    while (count) {
        workspace[1] = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(normals));
        workspace[2] = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(output));
        auto* color_component = colors + 2;
        __asm {
            mov edi, points
            mov ebx, output
            mov esi, color_component
        fld dword ptr [edi]
        fsub dword ptr workspace[02ch]
        lea eax, workspace[038h]
        lea ecx, workspace[05ch]
        push eax
        lea edx, workspace[050h]
        push ecx
        push edx
        fstp dword ptr workspace[038h]
        fld dword ptr [edi + 04h]
        fsub dword ptr workspace[030h]
        fstp dword ptr workspace[03ch]
        fld dword ptr [edi + 08h]
        fsub dword ptr workspace[034h]
        fstp dword ptr workspace[040h]
        call transform_ogl_transposed_vector_100581a0
        fld dword ptr workspace[054h]
        fmul dword ptr workspace[010h]
        mov eax, dword ptr workspace[04h]
        lea ecx, workspace[05ch]
        push eax
        lea edx, workspace[044h]
        fsubr dword ptr [ogl_region_offset_scale_10065558]
        push ecx
        push edx
        fmul dword ptr workspace[014h]
        fadd dword ptr workspace[018h]
        fstp dword ptr [ebx]
        fld dword ptr workspace[058h]
        fmul dword ptr workspace[01ch]
        fsubr dword ptr [ogl_region_offset_scale_10065558]
        fmul dword ptr workspace
        fadd dword ptr workspace[020h]
        fstp dword ptr [ebx + 04h]
        call transform_ogl_transposed_vector_100581a0
        fld dword ptr workspace[044h]
        fsub dword ptr [ogl_depth_atlas_view_10065f14]
        mov ebx, dword ptr workspace[044h]
        add esp, 018h
        shr ebx, 01fh
        neg bl
        fstp dword ptr workspace[024h]
        mov eax, dword ptr workspace[024h]
        fld dword ptr workspace[044h]
        fmul dword ptr [ogl_depth_atlas_view_10066680]
        shr eax, 01fh
        neg al
        and eax, 0ffh
        fsubr dword ptr [ogl_upload_one_100653d0]
        mov dword ptr workspace[024h], eax
        fimul dword ptr workspace[024h]
        call truncate_ogl_x87_10059614
        or al, bl
        mov ebx, dword ptr workspace[08h]
        mov byte ptr [esi - 02h], al
        mov byte ptr [esi - 01h], al
        mov byte ptr [esi], al
        }
        colors[3] = 0xFF;
        points += 12;
        normals += 12;
        output += 8;
        colors += 4;
        --count;
    }
    glTexCoordPointer(2, GL_FLOAT, 8, ogl_depth_atlas_view_1012cfe0);
    auto volatile enable = &glEnableClientState;
    enable(0x8078);
    glColorPointer(4, GL_UNSIGNED_BYTE, 4, ogl_depth_atlas_view_1011cd58);
    enable(0x8076);
}
// END DEPTH ARITHMETIC KERNEL
}
