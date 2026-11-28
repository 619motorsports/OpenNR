#include "renderer_clone_methods.h"
#include "core/crt_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::crt_message_exit_006c6708;

static const char renderer_object_name_text_00754eb4[] = "NodeDescriptor";
static const char renderer_node_base_name_text_007550c4[] = "PrimitiveGeometryDescriptor";
static const char renderer_node_name_text_00755108[] = "TriListDescriptor";
static const char renderer_clone_name_text_00755134[] = "GeometryDescriptor";

// Keep import and object reads live across cleanup callbacks.
#pragma optimize("", off)
// Main 005D8C20..005D8C47, 40 bytes. Capture the payload before publishing the table.
__declspec(noinline) void __fastcall dispose_renderer_object_005d8c20(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    const auto payload = words[0x08 / 4];
    words[0] = reinterpret_cast<std::uint32_t>(renderer_object_table_006f85f4);
    if (payload != 0) _memFree(reinterpret_cast<void*>(payload));
    words[0x08 / 4] = 0;
    words[0] = reinterpret_cast<std::uint32_t>(persistent_object_table_006e97e4);
}

// Main 005DE210..005DE233, 36 bytes. Release the captured next reference, then clear it.
__declspec(noinline) void __fastcall dispose_renderer_node_base_005de210(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    auto* const next = reinterpret_cast<PersistentObject*>(words[0x0c / 4]);
    words[0] = reinterpret_cast<std::uint32_t>(renderer_node_base_table_006f8824);
    PersistentObject::release(next);
    words[0x0c / 4] = 0;
    dispose_renderer_object_005d8c20(object);
}

// Main 005DE620..005DE64E, 47 bytes. Clear coordinates before the count and base cleanup.
__declspec(noinline) void __fastcall dispose_renderer_node_005de620(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    const auto coordinates = words[0x14 / 4];
    words[0] = reinterpret_cast<std::uint32_t>(renderer_node_table_006f8878);
    if (coordinates != 0) _memFree(reinterpret_cast<void*>(coordinates));
    words[0x14 / 4] = 0;
    words[0x10 / 4] = 0;
    dispose_renderer_node_base_005de210(object);
}

// Main 005DE940..005DE96D, 46 bytes. The second reference read follows the first release.
__declspec(noinline) void __fastcall dispose_renderer_clone_005de940(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    auto* const first = reinterpret_cast<PersistentObject*>(words[0x0c / 4]);
    words[0] = reinterpret_cast<std::uint32_t>(renderer_clone_table_006f88b0);
    PersistentObject::release(first);
    PersistentObject::release(reinterpret_cast<PersistentObject*>(words[0x10 / 4]));
    words[0x0c / 4] = 0;
    words[0x10 / 4] = 0;
    dispose_renderer_object_005d8c20(object);
}
#pragma optimize("", on)

// NR2003.exe 0x005e3b00. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_renderer_object_005e3b00(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_renderer_object_005d8c20
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e3b1c
        TEST ESI,ESI
        JZ loc_005e3b1c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e3b1c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e41f0. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_renderer_node_base_005e41f0(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_renderer_node_base_005de210
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e420c
        TEST ESI,ESI
        JZ loc_005e420c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e420c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e42b0. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_renderer_node_005e42b0(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_renderer_node_005de620
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e42cc
        TEST ESI,ESI
        JZ loc_005e42cc
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e42cc:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e4330. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_renderer_clone_005e4330(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_renderer_clone_005de940
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e434c
        TEST ESI,ESI
        JZ loc_005e434c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e434c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e3af0. See docs/graphics.md.
__declspec(naked) const char* __fastcall renderer_object_name_005e3af0(void*) {
    __asm {
        MOV EAX,offset renderer_object_name_text_00754eb4
        RET
    }
}

// NR2003.exe 0x005e41e0. See docs/graphics.md.
__declspec(naked) const char* __fastcall renderer_node_base_name_005e41e0(void*) {
    __asm {
        MOV EAX,offset renderer_node_base_name_text_007550c4
        RET
    }
}

// NR2003.exe 0x005e42a0. See docs/graphics.md.
__declspec(naked) const char* __fastcall renderer_node_name_005e42a0(void*) {
    __asm {
        MOV EAX,offset renderer_node_name_text_00755108
        RET
    }
}

// NR2003.exe 0x005e4320. See docs/graphics.md.
__declspec(naked) const char* __fastcall renderer_clone_name_005e4320(void*) {
    __asm {
        MOV EAX,offset renderer_clone_name_text_00755134
        RET
    }
}

// NR2003.exe 0x005e41d0. See docs/graphics.md.
__declspec(naked) void __fastcall renderer_node_base_visit_005e41d0(void*, void*, void*) {
    __asm {
        RET 04h
    }
}

// NR2003.exe 0x006c4ac0. See docs/graphics.md.
__declspec(naked) void __cdecl pure_call_006c4ac0() {
    __asm {
        PUSH 019h
        CALL crt_message_exit_006c6708
        POP ECX
        RET
    }
}

}
