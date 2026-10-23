#include "track_model_texture_coordinates.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using namespace nr2003::menus;

// Native Main spans and ordered calls: docs/physics.md.
void* __cdecl create_model_texture_coordinates_005d8150() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x74)) == 0 || !allocation) return nullptr;
    auto* object = construct_model_texture_coordinates_005db030(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_texture_coordinates_005db030(void* object) {
    auto* original = object;
    initialize_renderer_object_005d8c00(original);
    initialize_vertex_channels_005da080(add(original, 0xc));
    word(original, 0xc) = address(texture_coordinate_channels_table_006f8758);
    word(original, 0x70) = 0;
    word(original) = address(texture_coordinates_table_006f8740);
    return original;
}
void __fastcall dispose_model_texture_coordinates_005db060(void* object) {
    auto* original = object;
    word(original) = address(texture_coordinates_table_006f8740);
    word(original, 0x70) = 0;
    word(original, 0xc) = address(texture_coordinate_channels_table_006f8758);
    dispose_vertex_channels_005da0e0(add(original, 0xc));
    dispose_renderer_object_005d8c20(original);
}
std::uint32_t __fastcall copy_model_texture_coordinates_005db090(void* object, void*, void* destination, void* context) {
    auto* original = object;
    auto* target = destination;
    auto* captured_context = context;
    std::uint32_t raw;
    __asm {
        push captured_context
        push target
        mov ecx, original
        call copy_renderer_object_data_005d8cf0
        mov raw, eax
    }
    if (static_cast<std::uint8_t>(raw)) {
        word(target, 0x70) = word(original, 0x70);
        // The destination store can alias the source count.
        const auto count = word(original, 0x70);
        auto* channels = add(original, 0xc);
        auto* target_channels = add(target, 0xc);
        __asm {
            push count
            push captured_context
            push target_channels
            mov ecx, channels
            call copy_vertex_channels_005da2c0
            mov raw, eax
        }
    }
    return raw;
}
void* __fastcall clone_model_texture_coordinates_005db0d0(void* object, void*, void* context) {
    auto* original = object;
    auto* captured_context = context;
    using Lookup = void*(__thiscall*)(void*, void*);
    auto lookup = reinterpret_cast<Lookup>(word(pointer(word(captured_context)), 0xc));
    if (auto* existing = lookup(captured_context, original)) return existing;
    auto* clone = create_model_texture_coordinates_005d8150();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_texture_coordinates_005db090(original, nullptr, clone, captured_context))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Publish = void(__thiscall*)(void*, void*, void*);
    auto publish = reinterpret_cast<Publish>(word(pointer(word(captured_context)), 8));
    publish(captured_context, original, clone);
    return clone;
}
const char* __fastcall model_texture_coordinates_class_005e3e50(void*) { return texture_coordinates_class_00754fbc; }
__declspec(noinline) void* __fastcall delete_model_texture_coordinates_005e3e60(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_texture_coordinates_005db060(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
// This native adjustor must retain the caller's deletion flag home.
__declspec(naked) void* __fastcall delete_texture_coordinate_channels_005e4a40(void*, void*, std::uint32_t) {
    __asm { sub ecx, 0ch
        jmp delete_model_texture_coordinates_005e3e60 }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
