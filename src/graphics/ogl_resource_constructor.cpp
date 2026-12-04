#include "ogl_resource_constructor.h"
#include "ogl_compiled_state.h"

namespace nr::graphics {

std::uint32_t __stdcall ogl_constant_word_10055320(std::uint32_t);

// Loader-zero guards and tags used at 10050662 and 10057960.
std::uint8_t ogl_resource_guard_1017fd50[1];
std::uint8_t ogl_resource_guard_1017fd51[1];
std::uint8_t ogl_resource_guard_1017ad15[1];
alignas(16) std::uint8_t ogl_resource_shared_1017fd60[0x10];
alignas(16) std::uint8_t ogl_resource_shared_1017fd70[0x0d];
alignas(16) std::uint8_t ogl_resource_shared_1017ad20[0x0e];

// 100672B0..10067393. Only slot 9 has a default implementation.
#define OGL_RESOURCE_PURE reinterpret_cast<const void*>(ogl_purecall_1005954c)
const void* const ogl_resource_table_100672b0[57]{
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, reinterpret_cast<const void*>(ogl_constant_word_10055320),
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
    OGL_RESOURCE_PURE, OGL_RESOURCE_PURE, OGL_RESOURCE_PURE,
};
#undef OGL_RESOURCE_PURE

// rend_ogl.dll 10050410, 1072 bytes. Its caller allocates exactly 2C081 bytes.
void* __fastcall construct_ogl_resource_10050410(void* object) {
    auto bytes = static_cast<std::uint8_t*>(object);
    ogl_frame_field<const void*>(object, 0) = ogl_resource_table_100672b0;
    ogl_frame_field<std::uint32_t>(object, 8) = 1;
    ogl_frame_field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    ogl_frame_field<std::uint32_t>(object, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x10) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x14) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x18) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x1C) = 0x3E800000;
    ogl_frame_field<std::uint32_t>(object, 0x20) = 0x451C4000;
    ogl_frame_field<std::uint32_t>(object, 0x24) = 0x3A83126F;
    ogl_frame_field<std::uint32_t>(object, 0x28) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2C) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x30) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x34) = 0;
    construct_ogl_resource_array_100059b0(bytes + 0x1028, 8, 0x3FC, construct_ogl_resource_pair_10055310);
    construct_ogl_resource_color_10055330(bytes + 0x3008, nullptr, 0xE0, 0xE0, 0xF0, 0);
    construct_ogl_resource_color_10055330(bytes + 0x300C, nullptr, 0x60, 0x60, 0x70, 0);
    construct_ogl_resource_color_10055330(bytes + 0x3010, nullptr, 0xD0, 0xB0, 0x90, 0);
    ogl_frame_field<std::uint8_t>(object, 0x3014) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x3015) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x3019) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x301D) = 0;
    for (std::uint32_t offset = 0x309D; offset != 0x30B9; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    construct_ogl_resource_chain_10055350(bytes + 0x30B9);
    for (std::uint32_t offset = 0x3021; offset != 0x305D; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    for (std::uint32_t offset = 0x305D; offset != 0x309D; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x200CD) = 0;
    for (std::uint32_t index = 0; index != 128; ++index)
        construct_ogl_resource_slot_10055370(bytes + 0x200D1 + index * 0x174);
    ogl_frame_field<std::uint32_t>(object, 0x2BED1) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BED5) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BED9) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BEDD) = 0;
    initialize_ogl_resource_slot_pool_100553a0(bytes + 0x30CD);
    for (std::uint32_t index = 0; index != 0x1000; ++index)
        ogl_frame_field<std::uint32_t>(object, 0x1C0CD + index * 4) = 0;
    for (std::uint32_t index = 0; index != 0x1000; ++index) {
        ogl_frame_field<std::uint32_t>(object, 0x130CD + index * 8) = (index & 1) ? 0 : 0x3F800000;
        ogl_frame_field<std::uint32_t>(object, 0x130D1 + index * 8) = 0x3F000000;
    }
    ogl_frame_field<std::uint32_t>(object, 0x2BEE1) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BEE5) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BEE9) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BEED) = 0;
    initialize_ogl_texture_node_10006410(bytes + 0x2BEF1);
    ogl_frame_field<void*>(object, 0x2BEF5) = bytes + 0x2BEF1;
    ogl_frame_field<std::uint32_t>(object, 0x2BF01) = 0;
    initialize_ogl_texture_node_10006410(bytes + 0x2BF05);
    ogl_frame_field<void*>(object, 0x2BF09) = bytes + 0x2BF05;
    ogl_frame_field<std::uint32_t>(object, 0x2BF15) = 0;
    initialize_ogl_texture_node_10006410(bytes + 0x2BF19);
    ogl_frame_field<void*>(object, 0x2BF1D) = bytes + 0x2BF19;
    ogl_frame_field<std::uint32_t>(object, 0x2BF29) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BF2D) = 4;
    ogl_frame_field<std::uint32_t>(object, 0x2BF31) = 4;
    if (!ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(bytes + 0x2BF35), 0x10))
        ogl_frame_field<void*>(object, 0x2BF35) = nullptr;
    ogl_frame_field<std::uint32_t>(object, 0x2BF39) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BF3D) = 4;
    ogl_frame_field<std::uint32_t>(object, 0x2BF41) = 4;
    if (!ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(bytes + 0x2BF45), 0x10))
        ogl_frame_field<void*>(object, 0x2BF45) = nullptr;
    const auto first_guard = ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017fd50, 0);
    auto node = bytes + 0x2BF56;
    ogl_frame_field<std::uint8_t>(object, 0x2BF49) = 0;
    ogl_frame_field<void*>(node, 0) = node;
    ogl_frame_field<void*>(node, 4) = node;
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    if (!(first_guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017fd50, 0) = static_cast<std::uint8_t>(first_guard | 1);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    const auto second_guard = ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017fd51, 0);
    ogl_frame_field<void*>(node, 0xC) = ogl_resource_shared_1017fd60;
    node = bytes + 0x2BF66;
    ogl_frame_field<void*>(node, 0) = node;
    ogl_frame_field<void*>(node, 4) = node;
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    if (!(second_guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017fd51, 0) = static_cast<std::uint8_t>(second_guard | 1);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    const auto third_guard = ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017fd51, 0);
    ogl_frame_field<void*>(node, 0xC) = ogl_resource_shared_1017fd70;
    node = bytes + 0x2BF76;
    ogl_frame_field<void*>(node, 0) = node;
    ogl_frame_field<void*>(node, 4) = node;
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    if (!(third_guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_resource_guard_1017fd51, 0) = static_cast<std::uint8_t>(third_guard | 1);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    ogl_frame_field<void*>(node, 0xC) = ogl_resource_shared_1017fd70;
    node = bytes + 0x2BF86;
    ogl_frame_field<void*>(node, 0) = node;
    ogl_frame_field<void*>(node, 4) = node;
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    ogl_frame_field<void*>(node, 0xC) = get_ogl_resource_shared_state_10057960();
    node = bytes + 0x2BF96;
    ogl_frame_field<void*>(node, 0) = node;
    ogl_frame_field<void*>(node, 4) = node;
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    ogl_frame_field<void*>(node, 0xC) = get_ogl_resource_shared_state_10057960();
    ogl_frame_field<std::uint32_t>(object, 0x2BFA6) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BFAA) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BFAE) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BFB2) = 0;
    construct_ogl_resource_chain_10055350(bytes + 0x2BFB6);
    construct_ogl_resource_chain_10055350(bytes + 0x2BFCA);
    construct_ogl_resource_chain_10055350(bytes + 0x2BFDE);
    construct_ogl_resource_chain_10055350(bytes + 0x2BFF2);
    construct_ogl_resource_chain_10055350(bytes + 0x2C006);
    construct_ogl_resource_chain_10055350(bytes + 0x2C01A);
    construct_ogl_resource_chain_10055350(bytes + 0x2C02E);
    auto renderer = static_cast<OglRendererStorage*>(ogl_renderer_interface_10079e64);
    for (std::uint32_t offset = 0x2C042; offset != 0x2C062; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2C06A) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x2C07A) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2C07B) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x2C07F) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x2C080) = 0;
    ogl_frame_field<const OglScenePrimaryTable*>(object, 0) = &ogl_resource_table_100671c0;
    ogl_frame_field<const OglSceneAlternateTable*>(object, 4) = &ogl_resource_table_100671b0;
    ogl_frame_field<std::uint32_t>(object, 0x2BF52) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BF4E) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2BF4A) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2C06E) = 0x3F800000;
    ogl_frame_field<std::uint32_t>(object, 0x2C072) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2C076) = 0;
    acquire_ogl_renderer_pbuffer_10014bfe(renderer);
    auto current_renderer = ogl_renderer_interface_10079e64;
    auto table = ogl_frame_field<void**>(current_renderer, 0);
    using CreateView = std::uint32_t (__thiscall*)(void*, void**);
    reinterpret_cast<CreateView>(table[0x85])(current_renderer, reinterpret_cast<void**>(bytes + 0xC));
    return object;
}
}
