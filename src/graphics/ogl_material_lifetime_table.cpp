#include "ogl_material_lifetime.h"
#include "ogl_compiled_state.h"
namespace nr::graphics {
const char* __cdecl ogl_compiled_name_1002dd10();

// 1002E7D0. The deleting destructor reads the caller's flag word.
void* __fastcall delete_ogl_material_shader_1002e7d0(void* shader, void* edx, std::uint32_t flags) {
    auto* material = static_cast<std::uint8_t*>(shader) - 0x2c;
    [[clang::musttail]] return delete_ogl_material_1002dd90(material, edx, flags);
}

#pragma section(".rdata", read)
// rend_ogl.dll 10066730..1006673B; the next installed interface starts at 1006673C.
__declspec(allocate(".rdata")) void* ogl_material_aux_table_10066730[3] = {
    reinterpret_cast<void*>(retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(delete_ogl_material_aux_1002dd60)
};

// 1006673C..10066753: texture view at material + 0x34.
__declspec(allocate(".rdata")) void* ogl_material_property_table_1006673c[6] = {
    reinterpret_cast<void*>(&set_ogl_material_texture_10028e70),
    reinterpret_cast<void*>(&get_ogl_material_texture_10028ec0),
    reinterpret_cast<void*>(&set_ogl_material_filtered_texture_10028ef0),
    reinterpret_cast<void*>(&get_ogl_material_filtered_texture_10028f60),
    reinterpret_cast<void*>(&set_ogl_material_secondary_texture_10028f90),
    reinterpret_cast<void*>(&get_ogl_material_secondary_texture_10028fe0)
};

// 10066754..10066757: shader deletion interface at material + 0x2C.
__declspec(allocate(".rdata")) void* ogl_material_shader_table_10066754[1] = {
    reinterpret_cast<void*>(&delete_ogl_material_shader_1002e7d0)
};

// 10066758..1006675F: reference-count interface at material + 0x08.
__declspec(allocate(".rdata")) void* ogl_material_link_table_10066758[2] = {
    reinterpret_cast<void*>(&add_reference_ogl_archive_10023040),
    reinterpret_cast<void*>(&release_ogl_archive_10023050)
};

// 10066760..100667A3: primary compiled appearance interface.
__declspec(allocate(".rdata")) void* ogl_material_table_10066760[17] = {
    reinterpret_cast<void*>(&ogl_compiled_name_1002dd10),
    reinterpret_cast<void*>(&delete_ogl_material_1002dd90),
    reinterpret_cast<void*>(&ogl_material_identity_10016c10),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_default_false_10005b00),
    reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
    reinterpret_cast<void*>(&ogl_default_true_10005a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&update_ogl_material_texture_or_passes_1002b250),
    reinterpret_cast<void*>(&ogl_empty_three_words_10005bd0),
    reinterpret_cast<void*>(&ogl_empty_two_words_10005c80),
    reinterpret_cast<void*>(&notify_ogl_material_textures_1002dd20),
    reinterpret_cast<void*>(&notify_ogl_material_textures_1002dd40),
    reinterpret_cast<void*>(&ogl_default_true_10005a30),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30)
};

// 100667A4..100667BB: base texture view. The word at 100667BC is not a pointer.
__declspec(allocate(".rdata")) void* ogl_material_property_base_table_100667a4[6] = {
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c)
};
}
