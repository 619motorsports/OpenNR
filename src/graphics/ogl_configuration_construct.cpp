#include "ogl_configuration_construct.h"

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1001A670..1001A6F8. Preserve store widths/order and untouched gaps.
void* __fastcall construct_ogl_configuration_1001a670(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 640;
    ogl_frame_field<std::uint32_t>(object, 8) = 480;
    ogl_frame_field<std::uint32_t>(object, 0xC) = 16;
    ogl_frame_field<std::uint32_t>(object, 0x10) = 0x2601;
    ogl_frame_field<std::uint32_t>(object, 0x14) = 0x2703;
    ogl_frame_field<std::uint32_t>(object, 0x18) = 0x3F800000;
    ogl_frame_field<std::uint32_t>(object, 0x1C) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x20) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x21) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x22) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x23) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x24) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x25) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x27) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x29) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x2E) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x2F) = 1;
    ogl_frame_field<std::uint32_t>(object, 0x30) = 1;
    ogl_frame_field<std::uint32_t>(object, 0x38) = 1;
    auto* counter = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 0x44);
    ogl_frame_field<std::uint8_t>(object, 0x26) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x2A) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x34) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x3C) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x3D) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x3E) = 0;
    ogl_frame_field<void*>(object, 0x40) = counter;
    ogl_frame_field<std::uint32_t>(counter, 0) = 0x400000;
    ogl_frame_field<std::uint32_t>(object, 0x48) = 0x400000;
    ogl_frame_field<const std::uint32_t*>(object, 0) = ogl_configuration_table_10066158;
    return object;
}

// rend_ogl.dll 1001CF40..1001CF5F. Capture the low flag byte before the table store.
void* __fastcall delete_ogl_configuration_1001cf40(void* object, void*, std::uint32_t volatile flags) {
    const auto requested = static_cast<std::uint8_t>(flags);
    void* volatile owner = object;
    ogl_frame_field<const std::uint32_t*>(owner, 0) = ogl_configuration_table_10066158;
    if (requested & 1) ogl_mem_free_10057d08(owner);
    return owner;
}

// rend_ogl.dll 1001A320..1001A329. Preserve the registration result after construction.
std::int32_t __cdecl initialize_ogl_configuration_1001a320() {
    construct_ogl_global_configuration_1001a330();
    return register_ogl_configuration_exit_1001a340();
}

// rend_ogl.dll 1001A330..1001A339.
void* __cdecl construct_ogl_global_configuration_1001a330() {
    return construct_ogl_configuration_1001a670(ogl_configuration_10079ed0);
}

// rend_ogl.dll 1001A340..1001A34B.
std::int32_t __cdecl register_ogl_configuration_exit_1001a340() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_global_configuration_1001a350);
}

// rend_ogl.dll 1001A350..1001A35A. No other configuration field is cleared.
void __cdecl destroy_ogl_global_configuration_1001a350() {
    ogl_frame_field<const std::uint32_t*>(ogl_configuration_10079ed0, 0) = ogl_configuration_table_10066158;
}
}
#pragma optimize("", on)
