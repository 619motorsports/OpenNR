#include "ogl_material_resource.h"
#include <Windows.h>
#include <intrin.h>
#include <GL/gl.h>
namespace nr::graphics {
#pragma runtime_checks("", off)
#pragma optimize("", off)
// rend_ogl.dll 100296E0..10029757.
std::uint32_t __fastcall begin_ogl_material_list_100296e0(void* self, void*) {
    void* volatile allocated = self;
    const auto list = glGenLists(1);
    if (list == 0) return 0;
    if (ogl_mem_allocate_10057d0e(const_cast<void**>(&allocated), 24) == 0) return 0;
    auto* record = static_cast<volatile std::uint32_t*>(allocated);
    if (record == nullptr) return 0;
    auto* object = static_cast<volatile std::uint32_t*>(self);
    const auto auxiliary = object[0x5c / 4];
    record[1] = 1;
    record[2] = 0;
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(auxiliary + 0x1c);
    record[3] = 0;
    record[4] = 0;
    record[5] = list;
    record[0] = reinterpret_cast<std::uint32_t>(ogl_material_reference_table_100667c0);
    *reinterpret_cast<volatile std::uint32_t*>(auxiliary + count * 4 + 8) = reinterpret_cast<std::uint32_t>(record);
    glNewList(list, GL_COMPILE);
    return 1;
}
// rend_ogl.dll 10029760..1002983A.
std::uint32_t __fastcall begin_ogl_effect_material_list_10029760(void* self, void*) {
    void* volatile allocated = self;
    const auto list = glGenLists(1);
    if (list == 0) return 0;
    const auto capability = *reinterpret_cast<volatile std::uint32_t*>(ogl_capabilities_10075d60 + 0x7f);
    const bool nv = capability == 4 || capability == 5;
    if (!nv && capability != 6) return 0;
    if (ogl_mem_allocate_10057d0e(const_cast<void**>(&allocated), 28) == 0) return 0;
    auto* record = static_cast<volatile std::uint32_t*>(allocated);
    if (record == nullptr) return 0;
    record[1] = 1;
    record[2] = 0;
    record[3] = 0;
    record[4] = 0;
    record[5] = list;
    record[6] = 0x3f800000;
    record[0] = reinterpret_cast<std::uint32_t>(nv ? ogl_material_nv_reference_table_100667d4 : ogl_material_combiner_reference_table_100667e8);
    auto* object = static_cast<volatile std::uint32_t*>(self);
    const auto auxiliary = object[0x5c / 4];
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(auxiliary + 0x1c);
    *reinterpret_cast<volatile std::uint32_t*>(auxiliary + count * 4 + 8) = reinterpret_cast<std::uint32_t>(record);
    glNewList(list, GL_COMPILE);
    return 1;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// rend_ogl.dll 1002AC30..1002AC32. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall end_ogl_effect_material_1002ac30(void*, void*, std::uint32_t) {
    __asm {
        ret 04h
    }
}
// rend_ogl.dll 1002AC40..1002AC42. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall end_ogl_material_1002ac40(void*, void*, std::uint32_t) {
    __asm {
        ret 04h
    }
}
// rend_ogl.dll 1002DE60..1002DE98, 57 bytes. Read the caller flag after base destruction.
void* __fastcall delete_ogl_material_reference_1002de60(void* self, void*, std::uint32_t) {
    auto* const object = static_cast<volatile std::uint32_t*>(self);
    const auto list = object[0x14 / 4];
    object[0] = reinterpret_cast<std::uint32_t>(ogl_material_reference_table_100667c0);
    glDeleteLists(list, 1);
    object[0x14 / 4] = 0;
    destroy_ogl_named_base_10005f60(self);
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) ogl_mem_free_10057d08(self);
    return self;
}
}
