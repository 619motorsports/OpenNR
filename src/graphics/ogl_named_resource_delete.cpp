#include "ogl_named_resource_destroy.h"

namespace nr::graphics {

// rend_ogl.dll 10031250, 38 bytes.
void* __fastcall delete_ogl_compact_reference_10031250(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_compact_reference_100302f0(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 100312F0, 38 bytes.
void* __fastcall delete_ogl_named_reference_100312f0(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_named_reference_1002fc10(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10031320, 38 bytes.
void* __fastcall delete_ogl_tiled_reference_10031320(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_tiled_reference_100306c0(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10031350, 38 bytes.
void* __fastcall delete_ogl_split_reference_10031350(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_split_reference_10031140(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 100313A0, 39 bytes. The release flag reload follows recursive destruction.
void* __fastcall delete_ogl_split_region_100313a0(void* region, void*, std::uint8_t flags) {
    auto* next = ogl_frame_field<void*>(region, 0x24);
    if (next != nullptr) delete_ogl_split_region_100313a0(next, nullptr, 1);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1u) != 0) ogl_mem_free_10057d08(region);
    return region;
}

}
