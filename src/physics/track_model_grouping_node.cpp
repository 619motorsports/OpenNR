#include "track_model_grouping_node.h"
#include "rts_persistent_fields.h"
#include "graphics/renderer_shape.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
void* __fastcall construct_grouping_node_005d8da0(void* object) {
    auto* original = object;
    nr2003::menus::initialize_child_node_005d8d80(original);
    word(original) = address(grouping_node_table_006f8624);
    for (std::uint32_t offset = 12; offset != 60; offset += 4) word(original, offset) = 0;
    return original;
}
void __fastcall dispose_grouping_node_005d8dc0(void* object) {
    word(object) = address(grouping_node_table_006f8624);
    nr2003::menus::dispose_child_node_005d8d90(object);
}
// Native callers also retain upper EAX; a C++ bool return can clear those bits.
__declspec(naked) bool __fastcall copy_grouping_node_data_005d8dd0(void*, void*, void*, void*) {
    __asm {
        mov eax, [esp+8]
        push esi
        push edi
        mov edi, [esp+0Ch]
        push eax
        push edi
        mov esi, ecx
        call nr2003::menus::copy_renderer_object_data_005d8cf0
        test al, al
        jz copied
        add esi, 0Ch
        add edi, 0Ch
        mov ecx, 0Ch
        rep movsd
    copied:
        pop edi
        pop esi
        ret 8
    }
}
const char* __fastcall grouping_node_class_005e3b70(void*) {
    return grouping_node_name_00754ed8;
}
void* __fastcall delete_grouping_node_005e3b80(void* object, void*, std::uint32_t volatile flags) {
    auto* original = object;
    dispose_grouping_node_005d8dc0(original);
    const auto low_flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags);
    if ((low_flags & 1u) != 0 && original != nullptr) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
