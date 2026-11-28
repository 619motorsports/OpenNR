#include "ogl_unused_resource_create.h"

namespace nr::graphics {

char ogl_unused_resource_name_10071f80[] = "**unused**";

namespace {

struct Scratch {
    std::uint32_t external;
    std::uint32_t internal;
    std::uint32_t height;
    void* allocation;
    std::uint32_t width;
    char name[256];
};
static_assert(sizeof(Scratch) == 0x114);
static_assert(offsetof(Scratch, allocation) == 12);
static_assert(offsetof(Scratch, name) == 20);

// The native caller forwards the complete option word to the BYTE-taking provider.
__declspec(naked) std::uint32_t __cdecl map_format(std::uint32_t, std::uint32_t, std::uint32_t*, std::uint32_t*) {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call map_ogl_named_resource_format_1002efe0
        add esp, 16
        ret
    }
}

}

// rend_ogl.dll 1002EA00, 352 bytes. Keep the native adjacent output words and late incoming reads.
__declspec(noinline) std::uint32_t __cdecl create_ogl_unused_resource_1002ea00(std::int32_t, std::int32_t, void**, std::uint32_t) {
    void** output;
    std::uint32_t option;
    __asm {
        mov eax, dword ptr [ebp + 0x10]
        mov output, eax
    }
    *output = nullptr;
    __asm {
        mov eax, dword ptr [ebp + 0x14]
        mov option, eax
    }
    Scratch scratch;
    scratch.external = 0;
    scratch.internal = 0;
    scratch.width = 0;
    scratch.height = 0;
    if (map_format((static_cast<std::uint8_t>(option) != 0) + 6, option, &scratch.internal, &scratch.external) != 1) return 0;
    std::int32_t width;
    std::int32_t height;
    __asm {
        mov eax, dword ptr [ebp + 0x0c]
        mov height, eax
        mov eax, dword ptr [ebp + 0x08]
        mov width, eax
    }
    if (probe_ogl_named_resource_shape_1002ef00(width, height, scratch.internal, scratch.external,
            &scratch.width, &scratch.height) != 1) return 0;
    ogl_strncpy_10059c00(scratch.name, ogl_unused_resource_name_10071f80, 256);
    if (ogl_mem_allocate_10057d0e(&scratch.allocation, 0x11e) == 0) return 0;
    auto* object = ogl_frame_field<void*>(&scratch.allocation, 0);
    if (object == nullptr) return 0;
    ogl_frame_field<void*>(object, 0) = ogl_named_resource_table_10065550;
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066db0;
    ogl_frame_field<std::uint32_t>(object, 8) = 1;
    ogl_frame_field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    ogl_strncpy_10059c00(reinterpret_cast<char*>(object) + 12, scratch.name, 256);
    __asm {
        mov al, byte ptr [ebp + 0x14]
        mov byte ptr [option], al
    }
    ogl_frame_field<std::uint8_t>(object, 0x110) = static_cast<std::uint8_t>(option);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x111) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x115) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x119) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x11a) = 0;
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066d90;
    ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066d84;
    if (create_ogl_empty_resource_1002fe80(object, nullptr, width, height) == 1) {
        __asm {
            mov eax, dword ptr [ebp + 0x10]
            mov output, eax
        }
        *output = object;
        return 1;
    }
    using Release = void (__thiscall*)(void*);
    reinterpret_cast<Release>(ogl_frame_field<void*>(ogl_frame_field<void*>(object, 0), 4))(object);
    return 0;
}

// rend_ogl.dll 1002E9E0, 31 bytes. The receiver is unused and all four stack words retain their ABI.
std::uint32_t __fastcall create_ogl_unused_resource_interface_1002e9e0(void*, void*, std::int32_t width, std::int32_t height, void** output, std::uint32_t option) {
    return create_ogl_unused_resource_1002ea00(width, height, output, option);
}

// rend_ogl.dll 1002E9B0, 46 bytes. Read the output pointer after acquisition and its value after state initialization.
std::uint32_t __fastcall acquire_ogl_resource_interface_1002e9b0(OglRendererStorage* renderer, void*, void**, void*) {
    void* incoming;
    __asm {
        mov eax, dword ptr [ebp + 0x0c]
        mov incoming, eax
    }
    auto* resource = acquire_ogl_named_resource_1002eb90(incoming, 0);
    void** output;
    __asm {
        mov eax, dword ptr [ebp + 0x08]
        mov output, eax
    }
    *output = resource;
    initialize_ogl_draw_state_100133b0(renderer);
    return ogl_frame_field<void*>(output, 0) != nullptr;
}

}
