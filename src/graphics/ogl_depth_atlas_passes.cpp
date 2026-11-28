#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 100459F0, 11 bytes.
void __cdecl reset_ogl_atlas_queue_100459f0() {
    ogl_frame_field<void*>(ogl_depth_atlas_view_1017a758, 0) = nullptr;
}
// rend_ogl.dll 10045A00, 53 bytes. Retain the original head across list stores.
void __cdecl clear_ogl_atlas_queue_10045a00() {
    auto* head = ogl_frame_field<void*>(ogl_depth_atlas_view_1017a758, 0);
    while (head) {
        auto* item = ogl_frame_field<void*>(head, 0x44);
        while (item) {
            auto* next = ogl_frame_field<void*>(item, 0x20);
            ogl_frame_field<void*>(item, 0x20) = nullptr;
            item = next;
        }
        ogl_frame_field<void*>(head, 0x44) = nullptr;
        ogl_frame_field<void*>(head, 0x48) = nullptr;
        head = ogl_frame_field<void*>(head, 0x4C);
    }
    ogl_frame_field<void*>(ogl_depth_atlas_view_1017a758, 0) = nullptr;
}
// rend_ogl.dll 10055270, 19 bytes.
void* __fastcall rightmost_ogl_atlas_node_10055270(void* node) {
    for (;;) {
        auto* next = ogl_frame_field<void*>(node, 0xC);
        if (!next) return node;
        node = next;
    }
}
// rend_ogl.dll 10048E80, 82 bytes. Load the next texture only after drawing its chain.
std::uint8_t __cdecl draw_ogl_atlas_textures_10048e80(std::uint32_t pass) {
    auto* texture = ogl_frame_field<void*>(ogl_depth_atlas_view_1017a758, 0);
    std::uint8_t result = 0;
    ogl_frame_field<std::uint32_t>(ogl_material_draw_view_1017a748, 0) = 0;
    while (texture) {
        const auto index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
        const auto name = ogl_texture_names_1016d9d0[index];
        glBindTexture(GL_TEXTURE_2D, name);
        auto* chain = ogl_frame_field<void*>(texture, 0x44);
        const auto current = draw_ogl_atlas_texture_chain_10048ee0(chain, pass);
        texture = ogl_frame_field<void*>(texture, 0x4C);
        result |= current;
    }
    return result;
}
// rend_ogl.dll 1004F890, 83 bytes.
std::uint8_t __fastcall draw_ogl_atlas_list_1004f890(void* resource) {
    auto* node = ogl_frame_field<void*>(resource, 0x2BF6A);
    auto* sentinel = static_cast<std::uint8_t*>(resource) + 0x2BF66;
    std::uint8_t result = 0;
    while (node != sentinel) {
        auto* instance = ogl_frame_field<void*>(node, 8);
        const auto timer = ogl_frame_field<const double*>(instance, 0x44);
        update_ogl_instance_scalars_1001e330(instance, nullptr, timer);
        auto* compiled = ogl_frame_field<void*>(instance, 0x30);
        auto* table = ogl_frame_field<const std::uint8_t*>(compiled, 0);
        const auto draw = *reinterpret_cast<std::uint8_t (__thiscall* const volatile*)(void*)>(table + 0x14);
        const auto current = draw(compiled);
        reset_ogl_instance_scalars_1001e3c0(instance);
        node = ogl_frame_field<void*>(node, 4);
        result |= current;
    }
    return result;
}
// rend_ogl.dll 1004F8F0, 137 bytes. Find the successor before the instance callback.
std::uint8_t __fastcall draw_ogl_atlas_tree_1004f8f0(void* resource, void*, void* excluded) {
    auto* sentinel = static_cast<std::uint8_t*>(resource) + 0x2BF05;
    auto* node = ogl_frame_field<void*>(resource, 0x2BF0D);
    if (node) {
        while (auto* left = ogl_frame_field<void*>(node, 8)) node = left;
    } else node = sentinel;
    std::uint8_t result = 0;
    while (node != sentinel) {
        auto* current = node;
        auto* child = ogl_frame_field<void*>(node, 0xC);
        if (child) {
            while (auto* left = ogl_frame_field<void*>(child, 8)) child = left;
            node = child;
        } else {
            auto* parent = ogl_frame_field<void*>(node, 4);
            while (node == ogl_frame_field<void*>(parent, 0xC)) {
                node = parent;
                parent = ogl_frame_field<void*>(parent, 4);
            }
            node = parent;
        }
        auto* instance = ogl_frame_field<void*>(current, 0x10);
        if (instance != excluded) result |= static_cast<std::uint8_t>(draw_ogl_instance_100224b0(instance));
    }
    return result;
}
namespace {
template<class Method> Method atlas_method(void* object, std::size_t slot) {
    auto* table = ogl_frame_field<const std::uint8_t*>(object, 0);
    return *reinterpret_cast<Method const volatile*>(table + slot);
}
inline void set_atlas_lights() {
    auto volatile light = &glLightfv;
    light(0x4000, 0x1200, reinterpret_cast<const GLfloat*>(ogl_stored_ambient_1017a82c));
    light(0x4000, 0x1201, reinterpret_cast<const GLfloat*>(ogl_stored_diffuse_1017a804));
    light(0x4000, 0x1202, reinterpret_cast<const GLfloat*>(ogl_stored_diffuse_1017a804));
}
inline void draw_atlas_model(void* instance, std::uint8_t pass) {
    update_ogl_instance_scalars_1001e330(instance, nullptr, ogl_frame_field<const double*>(instance, 0x44));
    auto* compiled = ogl_frame_field<void*>(instance, 0x30);
    atlas_method<void (__thiscall*)(void*)>(compiled, pass ? 0x10 : 0xC)(compiled);
    reset_ogl_instance_scalars_1001e3c0(instance);
}
inline void finish_atlas_models() {
    if (ogl_frame_field<std::uint8_t>(ogl_lighting_inputs_10072430, 0x11)) {
        apply_ogl_stored_lighting_1004c900();
        ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10071aa0, 0) = 0xFFFFFFFF;
        ogl_frame_field<std::uint32_t>(ogl_configuration_masks_1016d960, 8) = 0;
    }
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 0;
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
}
inline void select_atlas_client(std::uint32_t offset) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
        if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + offset);
    }
}
inline std::uint8_t draw_atlas_pass(std::uint32_t pass) {
    set_ogl_atlas_projection_10049ee0(1);
    reset_ogl_material_arrays_1004a3f0();
    const auto result = draw_ogl_atlas_textures_10048e80(pass);
    set_ogl_atlas_projection_10049ee0(0);
    select_atlas_client(1);
    auto volatile disable = &glDisableClientState;
    disable(0x8076);
    disable(0x8074);
    select_atlas_client(0);
    disable(0x8076);
    return result;
}
}
// rend_ogl.dll 1004FA20, 121 bytes.
std::uint8_t __cdecl draw_ogl_atlas_pass1_1004fa20() { return draw_atlas_pass(1); }
// rend_ogl.dll 1004FAA0, 121 bytes.
std::uint8_t __cdecl draw_ogl_atlas_pass2_1004faa0() { return draw_atlas_pass(2); }
// rend_ogl.dll 1004C990, 305 bytes, RET8. Publish the leftmost stopping node in S+4.
__declspec(noinline) void __stdcall draw_ogl_atlas_ordered_tree_1004c990(void* volatile tree_word, volatile std::uint32_t mode) {
    auto* tree = tree_word;
    ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10071aa0, 0) = 0xFFFFFFFF;
    auto* root = ogl_frame_field<void*>(tree, 0xC);
    ogl_frame_field<std::uint32_t>(ogl_configuration_masks_1016d960, 8) = 0;
    auto* sentinel = static_cast<std::uint8_t*>(tree) + 4;
    auto* first = root ? leftmost_ogl_node_10011cc0(root) : sentinel;
    tree_word = first;
    if (first == sentinel) return;
    set_atlas_lights();
    root = ogl_frame_field<void*>(tree, 0xC);
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 1;
    auto* node = root ? rightmost_ogl_atlas_node_10055270(root) : sentinel;
    for (;;) {
        const auto pass = static_cast<std::uint8_t>(mode);
        auto* instance = ogl_frame_field<void*>(node, 0x10);
        draw_atlas_model(instance, pass);
        if (node == tree_word) break;
        auto* child = ogl_frame_field<void*>(node, 8);
        if (child) node = rightmost_ogl_atlas_node_10055270(child);
        else {
            auto* parent = ogl_frame_field<void*>(node, 4);
            while (node == ogl_frame_field<void*>(parent, 8)) {
                node = parent;
                parent = ogl_frame_field<void*>(parent, 4);
            }
            node = parent;
        }
    }
    finish_atlas_models();
}
// rend_ogl.dll 1004CAD0, 375 bytes. Keep all six original view words for restoration.
__declspec(noinline) void __fastcall draw_ogl_atlas_far_list_1004cad0(void* resource, void*, volatile std::uint32_t mode) {
    auto* node = ogl_frame_field<void*>(resource, 0x2C04A);
    if (!node) return;
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    auto* parameters = atlas_method<const volatile std::uint32_t* (__thiscall*)(void*)>(view, 0x34)(view);
    std::uint32_t saved[6];
    for (std::size_t i = 0; i != 6; ++i) saved[i] = parameters[i];
    std::uint32_t far_word;
    __asm {
        fld dword ptr saved[4]
        fmul dword ptr ogl_depth_atlas_view_100671ac
        fstp dword ptr far_word
    }
    const auto near_word = saved[0];
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)>(view, 0x30)(view, near_word, far_word, saved[2], saved[3], saved[4], saved[5]);
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*)>(view, 0x38)(view);
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*, std::uint32_t, std::uint32_t)>(view, 0x44)(view, near_word, far_word);
    set_atlas_lights();
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 1;
    do {
        const auto pass = static_cast<std::uint8_t>(mode);
        auto* instance = ogl_frame_field<void*>(node, 0);
        draw_atlas_model(instance, pass);
        node = ogl_frame_field<void*>(node, 4);
    } while (node);
    finish_atlas_models();
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)>(view, 0x30)(view, near_word, saved[1], saved[2], saved[3], saved[4], saved[5]);
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*)>(view, 0x38)(view);
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*)>(view, 0x48)(view);
}
// rend_ogl.dll 10049EE0, 71 bytes. Publish the divisor before the actual camera getter.
__declspec(noinline) void __cdecl set_ogl_atlas_projection_10049ee0(volatile std::uint32_t divisor_word) {
    auto* renderer = ogl_renderer_interface_10079e64;
    ogl_frame_field<std::uint8_t>(ogl_material_draw_view_10072414, 0) = static_cast<std::uint8_t>(divisor_word);
    const auto divisor = ogl_frame_field<std::uint32_t>(renderer, 0x6B);
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    divisor_word = divisor;
    auto* table = ogl_frame_field<const std::uint8_t*>(view, 0);
    const auto getter = *reinterpret_cast<float (__thiscall* const volatile*)(void*)>(table + 0x1C);
    __asm {
        mov ecx, view
        call getter
        fdiv dword ptr divisor_word
        mov ecx, ogl_renderer_interface_10079e64
        fstp dword ptr ogl_depth_atlas_view_1007240c
        fld dword ptr [ecx + 6Bh]
        fdivr dword ptr ogl_region_offset_scale_10065558
        fadd dword ptr ogl_region_offset_scale_10065558
        fstp dword ptr ogl_depth_atlas_view_10072410
    }
}
// rend_ogl.dll 1004F980, 75 bytes. The sample array occupies the original incoming word.
__declspec(noinline) void __fastcall collect_ogl_atlas_samples1_1004f980(void* resource, void*, void* volatile instance_word) {
    auto* instance = instance_word;
    if (!instance) return;
    auto* selector = ogl_frame_field<void*>(resource, 0x10);
    if (!selector) return;
    instance_word = nullptr;
    const auto count = select_ogl_instance_samples_100220f0(instance, nullptr, selector, 2, 2, const_cast<void**>(&instance_word));
    reset_ogl_atlas_queue_100459f0();
    for (std::uint32_t i = 0; static_cast<std::int32_t>(i) < static_cast<std::int32_t>(count); ++i) {
        auto* samples = instance_word;
        collect_ogl_atlas_item1_1004a100(ogl_frame_field<void*>(samples, i * 4u), nullptr, 1);
    }
}
// rend_ogl.dll 1004F9D0, 75 bytes. Reload the published sample array after each item callback.
__declspec(noinline) void __fastcall collect_ogl_atlas_samples2_1004f9d0(void* resource, void*, void* volatile instance_word) {
    auto* instance = instance_word;
    if (!instance) return;
    auto* selector = ogl_frame_field<void*>(resource, 0x10);
    if (!selector) return;
    instance_word = nullptr;
    const auto count = select_ogl_instance_samples_100220f0(instance, nullptr, selector, 2, 2, const_cast<void**>(&instance_word));
    reset_ogl_atlas_queue_100459f0();
    for (std::uint32_t i = 0; static_cast<std::int32_t>(i) < static_cast<std::int32_t>(count); ++i) {
        auto* samples = instance_word;
        collect_ogl_atlas_item2_1004a260(ogl_frame_field<void*>(samples, i * 4u), nullptr, 2);
    }
}
// rend_ogl.dll 1004FB20, 186 bytes. The native dimensions convert from unsigned qwords.
void __cdecl fill_ogl_atlas_capture_1004fb20() {
    auto* renderer = ogl_renderer_interface_10079e64;
    auto volatile matrix_mode = &glMatrixMode;
    const auto width = ogl_frame_field<std::uint32_t>(renderer, 0x6DA);
    const auto height = ogl_frame_field<std::uint32_t>(renderer, 0x6DE);
    matrix_mode(GL_PROJECTION);
    auto volatile identity = &glLoadIdentity;
    identity();
    matrix_mode(GL_MODELVIEW);
    identity();
    const std::uint64_t wide_height = height;
    const std::uint64_t wide_width = width;
    __asm {
        push 0
        push 0
        sub esp, 10h
        fild qword ptr wide_height
        fstp qword ptr [esp + 8]
        fild qword ptr wide_width
        fstp qword ptr [esp]
        push 0
        push 0
        call ortho_ogl_100594f0
    }
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    disable_ogl_lighting_1004c7d0();
    renderer = ogl_renderer_interface_10079e64;
    const std::uint8_t color[4] = {0x87, 0x87, 0x87, 0xFF};
    auto* table = ogl_frame_field<const std::uint8_t*>(renderer, 0);
    const auto fill = *reinterpret_cast<void (__thiscall* const volatile*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, const void*)>(table + 0x84);
    fill(renderer, 0, 0, width, height, color);
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    table = ogl_frame_field<const std::uint8_t*>(view, 0);
    const auto update = *reinterpret_cast<void (__thiscall* const volatile*)(void*)>(table + 0xC);
    update(view);
}
namespace {
inline std::uint32_t compare_sample_time(const volatile std::uintptr_t* time, const void* limit) {
    std::uint32_t status;
    __asm {
        mov ecx, time
        mov edx, limit
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        mov status, eax
    }
    return status;
}
}
// rend_ogl.dll 10045A40, 245 bytes. Keep the reciprocal live on x87 through the complete queue walk.
__declspec(noinline) void __fastcall collect_ogl_atlas_queue_10045a40(
    void* object, void*, void* volatile records_word, volatile std::uint32_t count_word, volatile std::uint32_t mask_word) {
    const auto initial_count = count_word;
    if (!initial_count) return;
    const auto capacity = ogl_frame_field<std::int32_t>(object, 0x8C);
    if (capacity > 1) {
        __asm {
            fild dword ptr capacity
            fdivr dword ptr ogl_upload_one_100653d0
        }
    } else {
        __asm fld dword ptr ogl_upload_one_100653d0
    }
    if (static_cast<std::int32_t>(initial_count) > 0) {
        std::uint32_t index = 0;
        do {
            auto* record = ogl_frame_field<void*>(records_word, index * 4u);
            auto* geometry = ogl_frame_field<void*>(record, 0);
            auto* material = ogl_frame_field<void*>(geometry, 0x5C);
            const auto pass_count = ogl_frame_field<std::int32_t>(material, 0x1C);
            bool found = false;
            std::uint32_t texture_slot = 2;
            for (std::uint32_t i = 0; static_cast<std::int32_t>(i) < pass_count; ++i) {
                auto* pass = static_cast<std::uint8_t*>(material) + 0x24 + i * 28u;
                if ((ogl_frame_field<std::uint32_t>(pass, 0) & mask_word)
                    && ogl_frame_field<std::int32_t>(pass, 4) < 2) {
                    texture_slot = ogl_frame_field<std::uint32_t>(pass, 0xC);
                    found = true;
                    break;
                }
            }
            __asm {
                mov eax, record
                fst dword ptr [eax + 18h]
            }
            ogl_frame_field<std::int32_t>(record, 0x10) = capacity;
            ogl_frame_field<std::uint32_t>(record, 0x1C) = 0;
            ogl_frame_field<std::uint8_t>(record, 0xF) = 0;
            ogl_frame_field<std::uint32_t>(record, 0x14) = 0;
            if (found) {
                auto* texture = ogl_frame_field<void*>(geometry, 0x38 + texture_slot * 4u);
                if (!(ogl_frame_field<std::uint8_t>(texture, 0xBC) & 2)) {
                    if (!ogl_frame_field<void*>(texture, 0x44)) {
                        auto* previous = ogl_frame_field<void*>(ogl_depth_atlas_view_1017a758, 0);
                        ogl_frame_field<void*>(texture, 0x44) = record;
                        ogl_frame_field<void*>(texture, 0x4C) = previous;
                        ogl_frame_field<void*>(ogl_depth_atlas_view_1017a758, 0) = texture;
                    } else {
                        auto* last = ogl_frame_field<void*>(texture, 0x48);
                        ogl_frame_field<void*>(last, 0x20) = record;
                    }
                    ogl_frame_field<void*>(texture, 0x48) = record;
                }
            }
            ++index;
            if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(count_word)) break;
        } while (true);
    }
    __asm fstp st(0)
}
// rend_ogl.dll 1004CD30, 272 bytes, RET8. Capture each admitted instance through its actual table.
#pragma optimize("", off)
__declspec(noinline) void __stdcall capture_ogl_atlas_tree_1004cd30(void* tree, volatile std::uint32_t flush) {
    auto* root = ogl_frame_field<void*>(tree, 0xC);
    auto* sentinel = static_cast<std::uint8_t*>(tree) + 4;
    auto* first = root ? leftmost_ogl_node_10011cc0(root) : sentinel;
    if (first == sentinel) return;
    auto* node = root ? rightmost_ogl_atlas_node_10055270(root) : sentinel;
    set_atlas_lights();
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 1;
    for (;;) {
        auto* instance = ogl_frame_field<void*>(node, 0x10);
        auto* record = static_cast<std::uint8_t*>(instance) + 0x478;
        if (ogl_frame_field<std::uint8_t>(instance, 0x4D0)) {
            ogl_frame_field<std::uint8_t>(record, 0x59) = 0;
            atlas_method<void (__thiscall*)(void*, void*)>(instance, 0x40)(instance, record);
            auto* renderer = ogl_renderer_interface_10079e64;
            atlas_method<void (__thiscall*)(void*, std::uint32_t)>(renderer, 0x158)(renderer, 0);
        }
        if (node == first) break;
        auto* child = ogl_frame_field<void*>(node, 8);
        if (child) node = rightmost_ogl_atlas_node_10055270(child);
        else {
            auto* parent = ogl_frame_field<void*>(node, 4);
            while (node == ogl_frame_field<void*>(parent, 8)) {
                node = parent;
                parent = ogl_frame_field<void*>(parent, 4);
            }
            node = parent;
        }
    }
    if (static_cast<std::uint8_t>(flush)) {
        apply_ogl_stored_lighting_1004c900();
        ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10071aa0, 0) = 0xFFFFFFFF;
        ogl_frame_field<std::uint32_t>(ogl_configuration_masks_1016d960, 8) = 0;
    }
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 0;
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
}
#pragma optimize("", on)
// rend_ogl.dll 1004D150, 207 bytes. Keep the original record while reloading the current instance.
__declspec(noinline) void __fastcall capture_ogl_atlas_current_1004d150(void* resource, void*, volatile std::uint32_t flush) {
    auto* record = static_cast<std::uint8_t*>(ogl_frame_field<void*>(resource, 0x14)) + 0x478;
    if (!ogl_frame_field<std::uint8_t>(record, 0x58)) return;
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*, std::uint32_t, std::uint32_t)>(view, 0x44)(view, 0x3E19999A, 0x40A00000);
    ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10071aa0, 0) = 0xFFFFFFFF;
    ogl_frame_field<std::uint32_t>(ogl_configuration_masks_1016d960, 8) = 0;
    set_atlas_lights();
    auto* instance = ogl_frame_field<void*>(resource, 0x14);
    ogl_frame_field<std::uint8_t>(record, 0x59) = 1;
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 1;
    atlas_method<void (__thiscall*)(void*, void*)>(instance, 0x40)(instance, record);
    if (static_cast<std::uint8_t>(flush)) {
        apply_ogl_stored_lighting_1004c900();
        ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10071aa0, 0) = 0xFFFFFFFF;
        ogl_frame_field<std::uint32_t>(ogl_configuration_masks_1016d960, 8) = 0;
    }
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 0;
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    atlas_method<void (__thiscall*)(void*)>(view, 0x48)(view);
}
// rend_ogl.dll 100425E0, 274 bytes. Keep time in the original first public word.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall select_ogl_atlas_samples_100425e0(
    void* selector, void*, volatile std::uintptr_t state_word,
    volatile std::uint32_t before, volatile std::uint32_t after,
    void* volatile index_word, void** volatile output_word) {
    auto* state = reinterpret_cast<void*>(state_word);
    const auto count = ogl_frame_field<std::uint32_t>(selector, 0x1C);
    const auto last = count - 1u;
    if (!state) return 0;
    auto* output = output_word;
    if (!output) return 0;
    const auto time = ogl_frame_field<std::uint32_t>(state, 0x38);
    auto* index_input = index_word;
    *output = ogl_depth_atlas_view_1016fa5c;
    state_word = time;
    auto index = ogl_frame_field<std::uint32_t>(index_input, 0) & 0x7FFF;
    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(count)) index = 0;
    auto* row = static_cast<std::uint8_t*>(ogl_frame_field<void*>(selector, 0x30)) + index * 0x4D0u;
    auto status = compare_sample_time(&state_word, row + 4);
    if ((status & 0x500) == 0x100) {
        while (static_cast<std::int32_t>(index) > 0) {
            status = compare_sample_time(&state_word, row - 0x4CC);
            row -= 0x4D0;
            --index;
            if ((status & 0x500) != 0x100) break;
        }
    }
    if (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(last)) {
        auto* limit = row + 0x4D4;
        do {
            status = compare_sample_time(&state_word, limit);
            if (status & 0x100) break;
            limit += 0x4D0;
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(last));
    }
    auto* records = ogl_frame_field<void*>(selector, 0x18);
    const auto chosen = index;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1016fa5c, 0) = ogl_frame_field<std::uint32_t>(records, index * 4u);
    std::uint32_t used = 1;
    auto following = after;
    while (following && used < 8) {
        index = static_cast<std::int32_t>(index) < static_cast<std::int32_t>(last) ? index + 1u : 0;
        ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1016fa5c, used * 4u) = ogl_frame_field<std::uint32_t>(records, index * 4u);
        ++used;
        --following;
    }
    auto preceding = before;
    index = chosen;
    while (preceding && used < 8) {
        index = index ? index - 1u : last;
        ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1016fa5c, used * 4u) = ogl_frame_field<std::uint32_t>(records, index * 4u);
        ++used;
        --preceding;
    }
    ogl_frame_field<std::uint32_t>(index_word, 0) = chosen;
    return used;
}
#pragma optimize("", on)
// BEGIN DETAIL MATH DRAFTS
namespace {
// Native A118..A21D: float stores and each unordered branch remain explicit.
__forceinline std::int32_t atlas_detail_math(void* object) {
    std::uint32_t distance_word, blend_word;
    std::int32_t result, minimum;
    __asm {
        mov esi, object
            fld	dword ptr [esi + 01b9h]
            fsub	dword ptr [esi + 070h]
            fmul	dword ptr ogl_depth_atlas_view_1007240c
            fst	dword ptr distance_word
            fcomp	dword ptr ogl_image_zero_10065820
            fnstsw	ax
            test	ah, 05h
            jp detail_1004a140
            fld	dword ptr ogl_image_zero_10065820
            jmp detail_1004a185
        detail_1004a140:
            mov	ecx, dword ptr ogl_material_draw_view_1017a90c
            mov	eax, dword ptr [ecx]
            call	dword ptr [eax + 040h]
            fld	dword ptr ogl_depth_atlas_view_10067118
            fcomp	st(1)
            fnstsw	ax
            test	ah, 05h
            jp detail_1004a168
            mov	ecx, dword ptr ogl_depth_atlas_view_10067118
            fstp	st(0)
            mov	dword ptr blend_word, ecx
            jmp detail_1004a16c
        detail_1004a168:
            fstp	dword ptr blend_word
        detail_1004a16c:
            fld	dword ptr distance_word
            fld	dword ptr blend_word
            fmul	qword ptr ogl_depth_atlas_view_10067110
            fadd	qword ptr ogl_depth_atlas_view_10067108
            call ogl_x87_power_10059640
        detail_1004a185:
            fadd	dword ptr [esi + 078h]
            fmul	dword ptr [esi + 074h]
            fild	dword ptr [esi + 07ch]
            fmul	dword ptr ogl_depth_atlas_view_10072410
            fstp	dword ptr blend_word
            fld	dword ptr ogl_upload_one_100653d0
            fcomp	dword ptr blend_word
            fnstsw	ax
            and	eax, 04100h
            jne detail_1004a1cc
            fld	dword ptr ogl_upload_one_100653d0
        detail_1004a1b1:
            fstp	dword ptr blend_word
        detail_1004a1b5:
            fcom	dword ptr ogl_image_zero_10065820
            fnstsw	ax
            test	ah, 05h
            jp detail_1004a1ed
            fstp	st(0)
            fld	dword ptr ogl_image_zero_10065820
            jmp detail_1004a204
        detail_1004a1cc:
            fld	dword ptr blend_word
            fld	dword ptr ogl_depth_atlas_view_10067104
            fcomp	dword ptr blend_word
            fnstsw	ax
            test	ah, 05h
            jp detail_1004a1b1
            fstp	st(0)
            mov	dword ptr blend_word, 042780000h
            jmp detail_1004a1b5
        detail_1004a1ed:
            fcom	dword ptr ogl_upload_one_100653d0
            fnstsw	ax
            and	eax, 04100h
            jne detail_1004a204
            fstp	st(0)
            fld	dword ptr ogl_upload_one_100653d0
        detail_1004a204:
            fld	dword ptr ogl_upload_one_100653d0
            fsub	st, st(1)
            fmul	dword ptr blend_word
            fadd	st, st(1)
            fadd	dword ptr ogl_depth_atlas_view_10067100
            call truncate_ogl_x87_10059614
        mov result, eax
        mov ecx, object
        mov eax, dword ptr [ecx + 80h]
        mov minimum, eax
        fstp st(0)
    }
    return result < minimum ? minimum : result;
}
}
// rend_ogl.dll 1004A100, 349 bytes. Reload the second queue after the first call.
__declspec(noinline) void __fastcall collect_ogl_atlas_item1_1004a100(
    void* object, void*, volatile std::uint32_t mode) {
    auto detail = ogl_frame_field<std::int32_t>(object, 0x80);
    const auto maximum = ogl_frame_field<std::int32_t>(object, 0x7C);
    if (maximum > detail) detail = atlas_detail_math(object);
    const auto saved_mode = mode;
    const auto count = ogl_frame_field<std::uint32_t>(object, 0x24);
    ogl_frame_field<std::int32_t>(object, 0x8C) = detail;
    const auto records = ogl_frame_field<void*>(object, 0x28);
    collect_ogl_atlas_queue_10045a40(object, nullptr, records, count, saved_mode);
    const auto next_count = ogl_frame_field<std::uint32_t>(object, 0x2C);
    const auto next_records = ogl_frame_field<void*>(object, 0x30);
    collect_ogl_atlas_queue_10045a40(object, nullptr, next_records, next_count, saved_mode);
}
// rend_ogl.dll 1004A260, 331 bytes.
__declspec(noinline) void __fastcall collect_ogl_atlas_item2_1004a260(
    void* object, void*, volatile std::uint32_t mode) {
    auto detail = ogl_frame_field<std::int32_t>(object, 0x80);
    const auto maximum = ogl_frame_field<std::int32_t>(object, 0x7C);
    if (maximum > detail) detail = atlas_detail_math(object);
    const auto saved_mode = mode;
    const auto records = ogl_frame_field<void*>(object, 0x20);
    ogl_frame_field<std::int32_t>(object, 0x8C) = detail;
    const auto count = ogl_frame_field<std::uint32_t>(object, 0x1C);
    collect_ogl_atlas_queue_10045a40(object, nullptr, records, count, saved_mode);
}
namespace {
inline void atlas_negative_direction(void* instance, std::uint32_t* direction) {
    __asm {
        mov ecx, instance
        mov edx, direction
        fld dword ptr [ecx + 34h]
        fchs
        fstp dword ptr [edx]
        fld dword ptr [ecx + 38h]
        fchs
        fstp dword ptr [edx + 4]
        fld dword ptr [ecx + 3Ch]
        fchs
        fstp dword ptr [edx + 8]
    }
}
inline void atlas_restore_light_cache() {
    apply_ogl_stored_lighting_1004c900();
    ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10071aa0, 0) = 0xFFFFFFFF;
    ogl_frame_field<std::uint32_t>(ogl_configuration_masks_1016d960, 8) = 0;
}
inline void* atlas_next_node(void* node) {
    auto* child = ogl_frame_field<void*>(node, 0xC);
    if (child) {
        auto* next = ogl_frame_field<void*>(child, 8);
        while (next) { child = next; next = ogl_frame_field<void*>(child, 8); }
        return child;
    }
    auto* parent = ogl_frame_field<void*>(node, 4);
    while (node == ogl_frame_field<void*>(parent, 0xC)) {
        node = parent;
        parent = ogl_frame_field<void*>(parent, 4);
    }
    return parent;
}
}
// rend_ogl.dll 1004D220, 534 bytes, RET16. Keep the initial record across callbacks.
__declspec(noinline) void __fastcall allocate_ogl_current_atlas_tile_1004d220(
    void* resource, void*, volatile std::uint32_t use_direction,
    void* volatile direction, void* volatile column_word, void* volatile row_word) {
    auto* renderer = ogl_renderer_interface_10079e64;
    const auto tile = ogl_frame_field<std::uint32_t>(renderer, 0x6E2);
    const auto columns = ogl_frame_field<std::uint32_t>(renderer, 0x6DA) / tile;
    auto* record = static_cast<std::uint8_t*>(ogl_frame_field<void*>(resource, 0x14)) + 0x478;
    ogl_frame_field<std::uint8_t>(record, 0x58) = 0;
    const auto rows = ogl_frame_field<std::uint32_t>(renderer, 0x6DE) / tile;
    auto* initial_row = static_cast<volatile std::uint32_t*>(row_word);
    if (*initial_row >= rows) return;
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    atlas_method<void (__thiscall*)(void*, std::uint32_t, std::uint32_t)>(view, 0x44)(view, 0x3E4CCCCD, 0x47EA6000);
    renderer = ogl_renderer_interface_10079e64;
    ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10071aa0, 0) = 0xFFFFFFFF;
    ogl_frame_field<std::uint32_t>(ogl_configuration_masks_1016d960, 8) = 0;
    const auto mode = ogl_frame_field<std::uint32_t>(renderer, 0x6C9);
    const bool first_pass = mode == 1 && (ogl_frame_field<std::uint8_t>(renderer, 0x6CD) & 4);
    const bool second_pass = mode == 2;
    std::uint32_t vector[3];
    if (static_cast<std::uint8_t>(use_direction)) {
        auto* input = static_cast<const volatile std::uint32_t*>(direction);
        const auto first = input[0];
        const auto second = input[1];
        const auto third = input[2];
        vector[0] = first; vector[1] = second; vector[2] = third;
    } else {
        atlas_negative_direction(ogl_frame_field<void*>(resource, 0x14), vector);
    }
    build_ogl_atlas_basis_1004cc50(record, vector);
    set_atlas_lights();
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 1;
    if (first_pass) collect_ogl_atlas_samples1_1004f980(resource, nullptr, ogl_frame_field<void*>(resource, 0x14));
    else if (second_pass) collect_ogl_atlas_samples2_1004f9d0(resource, nullptr, ogl_frame_field<void*>(resource, 0x14));
    auto* column = static_cast<volatile std::uint32_t*>(column_word);
    auto* row = static_cast<volatile std::uint32_t*>(row_word);
    const auto x = *column * tile;
    const auto y = *row * tile;
    ogl_frame_field<std::uint32_t>(record, 4) = x;
    auto* instance = ogl_frame_field<void*>(resource, 0x14);
    ogl_frame_field<std::uint32_t>(record, 8) = y;
    renderer = ogl_renderer_interface_10079e64;
    ogl_frame_field<std::uint32_t>(record, 0xC) = tile;
    ogl_frame_field<std::uint32_t>(record, 0x10) = tile;
    if (capture_ogl_depth_record_10014e9b(renderer, nullptr, instance, resource, record)) {
        const auto next = *column + 1;
        ogl_frame_field<std::uint8_t>(record, 0x58) = 1;
        *column = next;
        if (next == columns) {
            row = static_cast<volatile std::uint32_t*>(row_word);
            *column = 0;
            ++*row;
        }
    }
    if (first_pass || second_pass) clear_ogl_atlas_queue_10045a00();
    if (static_cast<std::uint8_t>(use_direction)) atlas_restore_light_cache();
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 0;
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    atlas_method<void (__thiscall*)(void*)>(view, 0x48)(view);
}
// rend_ogl.dll 1004CE40, 777 bytes, RET20. The native copy publishes 88 bytes and two trailing bytes.
__declspec(noinline) void __fastcall allocate_ogl_tree_atlas_tiles_1004ce40(
    void* resource, void*, void* tree, volatile std::uint32_t use_direction,
    void* volatile direction, void* volatile column_word, void* volatile row_word) {
    auto* root = ogl_frame_field<void*>(tree, 0xC);
    auto* sentinel = static_cast<std::uint8_t*>(tree) + 4;
    auto* node = root ? leftmost_ogl_node_10011cc0(root) : sentinel;
    if (node == sentinel) return;
    std::uint32_t vector[3];
    std::uint32_t work[23];
    if (static_cast<std::uint8_t>(use_direction)) {
        auto* input = static_cast<const volatile std::uint32_t*>(direction);
        const auto first = input[0]; const auto second = input[1]; const auto third = input[2];
        vector[0] = first; vector[1] = second; vector[2] = third;
        build_ogl_atlas_basis_1004cc50(work, vector);
    }
    set_atlas_lights();
    auto* renderer = ogl_renderer_interface_10079e64;
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 1;
    const auto mode = ogl_frame_field<std::uint32_t>(renderer, 0x6C9);
    const bool first_pass = mode == 1 && (ogl_frame_field<std::uint8_t>(renderer, 0x6CD) & 4);
    const auto tile = ogl_frame_field<std::uint32_t>(renderer, 0x6E2);
    const auto columns = ogl_frame_field<std::uint32_t>(renderer, 0x6DA) / tile;
    const auto rows = ogl_frame_field<std::uint32_t>(renderer, 0x6DE) / tile;
    const bool second_pass = mode == 2;
    auto* row = static_cast<volatile std::uint32_t*>(row_word);
    while (*row < rows && node != sentinel) {
        auto* instance = ogl_frame_field<void*>(node, 0x10);
        if (ogl_frame_field<std::uint8_t>(instance, 0x4D2)) {
            auto* record = static_cast<std::uint8_t*>(instance) + 0x478;
            ogl_frame_field<std::uint8_t>(record, 0x58) = 0;
            if (!static_cast<std::uint8_t>(use_direction)) {
                atlas_negative_direction(instance, vector);
                build_ogl_atlas_basis_1004cc50(work, vector);
            }
            if (first_pass) collect_ogl_atlas_samples1_1004f980(resource, nullptr, instance);
            else if (second_pass) collect_ogl_atlas_samples2_1004f9d0(resource, nullptr, instance);
            auto* column = static_cast<volatile std::uint32_t*>(column_word);
            row = static_cast<volatile std::uint32_t*>(row_word);
            ogl_frame_field<std::uint32_t>(work, 0xC) = tile;
            ogl_frame_field<std::uint32_t>(work, 0x10) = tile;
            const auto x = *column * tile;
            ogl_frame_field<std::uint32_t>(work, 4) = x;
            const auto y = *row * tile;
            ogl_frame_field<std::uint32_t>(work, 8) = y;
            renderer = ogl_renderer_interface_10079e64;
            if (capture_ogl_depth_record_10014e9b(renderer, nullptr, instance, resource, work)) {
                for (unsigned i=0;i!=22;++i)
                    ogl_frame_field<std::uint32_t>(record, i*4) = ogl_frame_field<std::uint32_t>(work, i*4);
                ogl_frame_field<std::uint16_t>(record, 88) = ogl_frame_field<std::uint16_t>(work, 88);
                column = static_cast<volatile std::uint32_t*>(column_word);
                ogl_frame_field<std::uint8_t>(record, 0x58) = 1;
            }
            *column = *column + 1;
            if (*column == columns) {
                row = static_cast<volatile std::uint32_t*>(row_word);
                *column = 0;
                ++*row;
            }
            if (first_pass || second_pass) clear_ogl_atlas_queue_10045a00();
            renderer = ogl_renderer_interface_10079e64;
            atlas_method<void (__thiscall*)(void*, std::uint32_t)>(renderer, 0x158)(renderer, 0);
        }
        node = atlas_next_node(node);
        row = static_cast<volatile std::uint32_t*>(row_word);
    }
    if (static_cast<std::uint8_t>(use_direction)) atlas_restore_light_cache();
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1017a91c, 0) = 0;
    ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a920, 0) = 0;
    while (node != sentinel) {
        ogl_frame_field<std::uint8_t>(ogl_frame_field<void*>(node, 0x10), 0x4D0) = 0;
        node = atlas_next_node(node);
    }
}
namespace {
inline void atlas_pair_coordinates(void* coefficients, void* fourth, std::uint32_t index) {
    auto* times = ogl_material_draw_view_10179e48 + 0x600 + index * 4u;
    auto* output = ogl_material_draw_view_10179e48 + index * 8u;
    std::uint32_t c, d;
    __asm {
        mov ecx, coefficients
        mov edx, fourth
        fld dword ptr [ecx]
        fld dword ptr [ecx + 4]
        fld dword ptr [ecx + 8]
        fstp dword ptr c
        fld dword ptr [edx]
        fstp dword ptr d
        mov ecx, times
        mov edx, output
        fld st(0)
        fmul dword ptr [ecx]
        fadd st, st(2)
        fstp dword ptr [edx]
        fld dword ptr d
        fmul dword ptr [ecx]
        fadd dword ptr c
        fstp dword ptr [edx + 4]
        fmul dword ptr [ecx + 8]
        fadd st, st(1)
        fstp dword ptr [edx + 10h]
        fstp st(0)
        fld dword ptr d
        fmul dword ptr [ecx + 8]
        fadd dword ptr c
        fstp dword ptr [edx + 14h]
    }
}
inline void atlas_strip_coordinates(void* coefficients, void* fourth,
                                    std::uint32_t index, std::int32_t count) {
    std::uint32_t a, b, c, d;
    __asm {
        mov ecx, coefficients
        mov edx, fourth
        fld dword ptr [ecx]
        fstp dword ptr a
        fld dword ptr [ecx + 4]
        fstp dword ptr b
        fld dword ptr [ecx + 8]
        fstp dword ptr c
        fld dword ptr [edx]
        fstp dword ptr d
    }
    auto* times = ogl_material_draw_view_10179e48 + 0x600 + index * 4u;
    auto* output = ogl_material_draw_view_10179e48 + index * 8u;
    for (std::int32_t remaining=count; remaining>0; --remaining) {
        __asm {
            mov ecx, times
            mov edx, output
            fld dword ptr b
            fmul dword ptr [ecx]
            fadd dword ptr a
            fstp dword ptr [edx]
            fld dword ptr d
            fmul dword ptr [ecx]
            fadd dword ptr c
            fstp dword ptr [edx + 4]
        }
        times += 8;
        output += 16;
    }
}
}
// rend_ogl.dll 10048EE0, 979 bytes. Publish the next record in the first public home.
__declspec(noinline) std::uint8_t __cdecl draw_ogl_atlas_texture_chain_10048ee0(
    void* volatile cursor, volatile std::uint32_t mode_word) {
    std::uint8_t drew = 0;
    auto mode = mode_word;
    if (mode == 2 && !ogl_frame_field<std::uint8_t>(ogl_configuration_10079ed0, 0x29)) return 0;
    auto* record = static_cast<std::uint8_t*>(cursor);
    while (record) {
        auto* texture = ogl_frame_field<void*>(record, 0);
        auto* material = ogl_frame_field<void*>(texture, 0x5C);
        const auto rows = ogl_frame_field<std::int32_t>(material, 0x1C);
        void* row = nullptr;
        std::int32_t row_index = 0;
        if (rows > 0) {
            auto* candidate = static_cast<std::uint8_t*>(material) + 0x24;
            do {
                row = candidate;
                if (ogl_frame_field<std::uint32_t>(row, 0) == mode) break;
                ++row_index;
                candidate += 0x1C;
            } while (row_index < rows);
        }
        if (row_index != rows) {
            const auto requested = ogl_frame_field<std::uint32_t>(record, 0x10);
            const auto flag = ogl_frame_field<std::uint8_t>(record, 0xC);
            auto* previous = ogl_frame_field<void*>(record, 8);
            auto* next = ogl_frame_field<void*>(record, 4);
            std::int32_t samples = static_cast<std::int32_t>(requested + 1);
            const bool reverse = flag || !ogl_frame_field<std::uint8_t>(ogl_material_draw_view_10072414, 0);
            std::uint32_t next_index;
            if (samples == 2) {
                if (previous != ogl_frame_field<void*>(ogl_material_draw_view_1017a748, 0)) {
                    const auto build = atlas_method<void (__thiscall*)(void*, void*, void*)>(previous, 8);
                    ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10072408, 0) = 32;
                    build(previous, ogl_material_draw_view_1016fac0 + 0x200, ogl_material_draw_view_10179e48 + 0x680);
                }
                const auto current = ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10072408, 0);
                next_index = reverse ? current-1 : current+1;
                atlas_method<void (__thiscall*)(void*, void*, void*)>(next, 8)(next,
                    ogl_material_draw_view_1016fac0 + next_index*16u,
                    ogl_material_draw_view_10179e48 + 0x600 + next_index*4u);
            } else {
                if (previous != ogl_frame_field<void*>(ogl_material_draw_view_1017a748, 0)) {
                    const auto step = ogl_frame_field<std::uint32_t>(record, 0x18);
                    const auto build = atlas_method<std::uint32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t, void*, void*)>(previous, 0);
                    ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10072408, 0) = 32;
                    build(previous, requested, step, ogl_material_draw_view_1016fac0 + 0x200, ogl_material_draw_view_10179e48 + 0x680);
                }
                const auto current = ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10072408, 0);
                next_index = reverse ? current-1 : current+1;
                const auto step = ogl_frame_field<std::uint32_t>(record, 0x18);
                const auto build = atlas_method<std::uint32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t, void*, void*)>(next, 0);
                const auto count = ogl_frame_field<std::uint32_t>(record, 0x10);
                samples = static_cast<std::int32_t>(build(next, count, step,
                    ogl_material_draw_view_1016fac0 + next_index*16u,
                    ogl_material_draw_view_10179e48 + 0x600 + next_index*4u));
            }
            const auto coefficient = ogl_frame_field<std::uint32_t>(row, 0xC);
            const auto current_index = ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10072408, 0);
            auto* before = static_cast<std::uint8_t*>(previous) + coefficient*32u + 0xC4;
            auto* after = static_cast<std::uint8_t*>(next) + coefficient*32u + 0xD4;
            if (static_cast<std::int32_t>(requested + 1) == 2) {
                atlas_pair_coordinates(before, before+12, current_index);
                atlas_pair_coordinates(after, static_cast<std::uint8_t*>(next) + (coefficient+7u)*32u, next_index);
            } else {
                atlas_strip_coordinates(before, before+12, current_index, samples);
                atlas_strip_coordinates(after, static_cast<std::uint8_t*>(next) + (coefficient+7u)*32u, next_index, samples);
            }
            const auto first = reverse ? next_index : current_index;
            const auto elements = static_cast<std::uint32_t>(samples)*2u;
            record = static_cast<std::uint8_t*>(cursor);
            const auto visible = test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr, record+0x38);
            if ((ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_1017a770, 0) | static_cast<std::uint8_t>(visible)) && static_cast<std::int32_t>(elements)>2) {
                drew = 1;
                glBegin(GL_TRIANGLE_STRIP);
                const auto end = first + elements;
                for (auto i=first; static_cast<std::int32_t>(i)<static_cast<std::int32_t>(end); ++i) {
                    decltype(&glArrayElement) element;
                    __asm { mov eax, glArrayElement
                            mov element, eax }
                    element(i);
                }
                glEnd();
            }
            record = static_cast<std::uint8_t*>(cursor);
            mode = mode_word;
            ogl_frame_field<std::uint32_t>(ogl_material_draw_view_10072408, 0) = next_index;
            ogl_frame_field<void*>(ogl_material_draw_view_1017a748, 0) = next;
        }
        cursor = ogl_frame_field<void*>(record, 0x20);
        record = static_cast<std::uint8_t*>(cursor);
    }
    return drew;
}
}
