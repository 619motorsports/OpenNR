#include "track_model_morph_vertices.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
// The allocator receives the native output word at entry ESP-4.
__declspec(naked) void* __cdecl create_model_morph_vertices_005d82c0() {
    __asm {
        push ecx
        lea eax, [esp]
        push 90h
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz failed
        mov ecx, [esp]
        test ecx, ecx
        jz failed
        call construct_model_morph_vertices_005db120
        test eax, eax
        jz finished
        inc dword ptr [eax+4]
    finished:
        pop ecx
        ret
    failed:
        xor eax, eax
        pop ecx
        ret
    }
}
void* __fastcall construct_model_morph_vertices_005db120(void* object) {
    auto* original = object;
    nr2003::menus::initialize_vertex_list_005da000(original);
    word(original) = address(morph_vertices_table_006f875c);
    for (std::uint32_t offset = 0xc; offset != 0x90; offset += 4) word(original, offset) = 0;
    return original;
}
// Native frees every column's rows before freeing that group's column arrays.
void __fastcall dispose_model_morph_vertices_005db1b0(void* object) {
    auto* original = object;
    word(original) = address(morph_vertices_table_006f875c);
    for (std::uint32_t group = 0; group != 8; ++group) {
        const auto first = group == 0 ? 0x14u : group == 1 ? 0x24u : 0x30u + (group - 2u) * 0x10u;
        const auto end = first + (group == 1 ? 12u : 16u);
        for (auto offset = first; offset != end; offset += 4) {
            if (word(original, offset) && static_cast<std::int32_t>(word(original, 0x10)) > 0) {
                std::uint32_t index = 0;
                do {
                    auto* row = pointer(word(pointer(word(original, offset)), index * 4u));
                    if (row) ::_memFree(row);
                    ++index;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(original, 0x10)));
            }
        }
        for (auto offset = first; offset != end; offset += 4) {
            auto* column = pointer(word(original, offset));
            if (column) ::_memFree(column);
        }
    }
    for (std::uint32_t offset = 0xc; offset != 0x90; offset += 4) word(original, offset) = 0;
    nr2003::menus::dispose_vertex_list_005da070(original);
}
const char* __fastcall model_morph_vertices_class_005e3e90(void*) { return morph_vertices_class_00754fd4; }
__declspec(noinline) void* __fastcall delete_model_morph_vertices_005e3ea0(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_morph_vertices_005db1b0(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
