#include "ogl_capability_startup.h"

namespace nr::graphics {
// rend_ogl.dll 10075D60..10075DE3, before the next independent word.
alignas(void*) std::uint8_t ogl_capabilities_10075d60[0x84]{};

namespace {
// 1000B370: the scalar delete flag controls whether this record is freed.
void* __fastcall delete_ogl_capabilities_1000b370(void* object, void*, std::uint8_t flags) {
    ogl_frame_field<const void*>(object, 0) = ogl_capability_table_100657d8;
    if ((flags & 1u) != 0) ogl_mem_free_10057d08(object);
    return object;
}
}

OglCapabilityDelete const ogl_capability_table_100657d8[1] = {delete_ogl_capabilities_1000b370};

// rend_ogl.dll 1000A920
std::int32_t __cdecl initialize_ogl_capabilities_1000a920() {
    reset_ogl_capabilities_1000a930();
    return register_ogl_capabilities_exit_1000aa20();
}

// rend_ogl.dll 1000A930, 235 bytes. The native stores leave gaps untouched.
std::uint32_t __cdecl reset_ogl_capabilities_1000a930() {
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x2B) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x2F) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x33) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x37) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x3B) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x47) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x4B) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x4F) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x53) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x57) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x5B) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x5F) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x63) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x67) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x68) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x69) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x6A) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x12) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x13) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x14) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x21) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x22) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x23) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 8) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x7F) = 0;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x83) = 0;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = 0;
    ogl_frame_field<const void*>(ogl_capabilities_10075d60, 0) = ogl_capability_table_100657d8;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x19) = 1;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x1D) = 1;
    ogl_frame_field<decltype(&ogl_empty_two_words_10005c80)>(ogl_capabilities_10075d60, 0x6B) = ogl_empty_two_words_10005c80;
    ogl_frame_field<decltype(&ogl_shared_exit_callback_10057a30)>(ogl_capabilities_10075d60, 0x6F) = ogl_shared_exit_callback_10057a30;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x10) = 1;
    ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x11) = 1;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x7B) = 0x3F800000;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x15) = 0x2900;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x3F) = 0xFFFFFFFF;
    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x43) = 0xFFFFFFFF;
    return 0xFFFFFFFF;
}

// rend_ogl.dll 1000AA20, 12 bytes.
std::int32_t __cdecl register_ogl_capabilities_exit_1000aa20() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_capabilities_1000aa30);
}

// rend_ogl.dll 1000AA30
void __cdecl destroy_ogl_capabilities_1000aa30() {
    ogl_frame_field<const void*>(ogl_capabilities_10075d60, 0) = ogl_capability_table_100657d8;
}

} // namespace nr::graphics
