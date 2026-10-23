#include "ogl_material_factory.h"
namespace nr::graphics {
// rend_ogl.dll 1002DCA0, 111 bytes; keep the native store order.
void* __fastcall construct_ogl_material_1002dca0(void* object, void*) {
    auto* words = static_cast<volatile std::uint32_t*>(object);
    words[1] = 1;
    words[2] = reinterpret_cast<std::uint32_t>(ogl_pool_table_1006597c);
    for (unsigned i = 3; i != 10; ++i) words[i] = 0;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x28) = 0;
    words[12] = 3;
    words[11] = reinterpret_cast<std::uint32_t>(ogl_pool_table_10065ef4);
    words[13] = reinterpret_cast<std::uint32_t>(ogl_material_property_base_table_100667a4);
    words[23] = 0;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x60) = 0;
    words[0] = reinterpret_cast<std::uint32_t>(ogl_material_table_10066760);
    words[2] = reinterpret_cast<std::uint32_t>(ogl_material_link_table_10066758);
    words[11] = reinterpret_cast<std::uint32_t>(ogl_material_shader_table_10066754);
    words[13] = reinterpret_cast<std::uint32_t>(ogl_material_property_table_1006673c);
    for (unsigned i = 14; i != 23; ++i) words[i] = 0;
    return object;
}
// rend_ogl.dll 1002E7A0, 41 bytes; no storage extent is inferred here.
void* __cdecl get_ogl_material_allocator_1002e7a0() {
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(ogl_material_allocator_guard_1018ef99);
    const auto captured = guard;
    if (!(captured & 1)) {
        guard = captured | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_material_allocator_1018ef80;
}
}
