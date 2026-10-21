#include "ogl_session_resource.h"
#include "ogl_named_resource_destroy.h"

namespace nr::graphics {

// rend_ogl.dll 1000B480..1000B51B, concrete renderer slot A4.
std::uint32_t __fastcall create_ogl_session_resource_1000b480(void* renderer, void*, void** volatile output) {
    void* allocation = renderer;
    void* resource = nullptr;
    if (ogl_mem_allocate_10057d0e(&allocation, 0x40) != 0 && allocation != nullptr) {
        resource = allocation;
        ogl_frame_field<void*>(resource, 0) = ogl_named_resource_table_10065550;
        ogl_frame_field<std::uint32_t>(resource, 4) = 0;
        ogl_frame_field<std::uint32_t>(resource, 8) = 0;
        ogl_frame_field<std::uint32_t>(resource, 12) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x10) = 0x3f800000;
        ogl_frame_field<std::uint32_t>(resource, 0x14) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x18) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x1c) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x20) = 0x3f800000;
        ogl_frame_field<std::uint32_t>(resource, 0x24) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0x28) = 0xff;
        ogl_frame_field<std::uint8_t>(resource, 0x29) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0x2a) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0x2b) = 1;
        ogl_frame_field<std::uint32_t>(resource, 0x30) = 1;
        ogl_frame_field<void*>(resource, 0x2c) = ogl_named_resource_table_100656d8;
        ogl_frame_field<void*>(resource, 0) = ogl_session_resource_table_1006580c;
        ogl_frame_field<void*>(resource, 0x2c) = ogl_session_resource_table_10065800;
    }
    *output = resource;
    if (resource == nullptr) return 0;
    const auto serial = static_cast<volatile std::uint32_t&>(ogl_session_resource_serial_10079dc4);
    ogl_frame_field<std::uint32_t>(resource, 0x3c) = serial;
    static_cast<volatile std::uint32_t&>(ogl_session_resource_serial_10079dc4) = serial + 1u;
    return 1;
}

// rend_ogl.dll 1000CCC0..1000CCC7 and 1000CCD0..1000CCD7.
void __fastcall retain_ogl_session_resource_1000ccc0(void* resource) {
    retain_ogl_named_reference_10005f30(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 0x2cu));
}

std::uint32_t __fastcall release_ogl_session_resource_1000ccd0(void* resource) {
    return release_ogl_named_reference_10005f40(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 0x2cu));
}

// rend_ogl.dll 1000CCE0..1000CD0E, secondary-reference deleting method.
void* __fastcall delete_ogl_session_reference_1000cce0(void* reference, void*, volatile std::uint8_t flags) {
    const auto address = reinterpret_cast<std::uintptr_t>(reference) - 0x2cu;
    destroy_ogl_named_base_10005f60(address != 0 ? reference : nullptr);
    if ((flags & 1u) != 0 && address != 0) ogl_mem_free_10057d08(reinterpret_cast<void*>(address));
    return reinterpret_cast<void*>(address);
}

// rend_ogl.dll 1000D260..1000D267 and 1000D270..1000D277.
void __fastcall retain_ogl_session_reference_1000d260(void* reference) {
    retain_ogl_session_resource_1000ccc0(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 0x2cu));
}

std::uint32_t __fastcall release_ogl_session_reference_1000d270(void* reference) {
    return release_ogl_session_resource_1000ccd0(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 0x2cu));
}

}
