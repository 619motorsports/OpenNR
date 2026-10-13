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

// NR2003.exe 0x005d8c20. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_renderer_object_005d8c20(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 08h]
        MOV dword ptr [ESI],offset renderer_object_table_006f85f4
        TEST EAX,EAX
        JZ loc_005d8c39
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005d8c39:
        MOV dword ptr [ESI + 08h],00h
        MOV dword ptr [ESI],offset persistent_object_table_006e97e4
        POP ESI
        RET
    }
}

// NR2003.exe 0x005de210. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_renderer_node_base_005de210(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 0ch]
        MOV dword ptr [ESI],offset renderer_node_base_table_006f8824
        PUSH EAX
        CALL PersistentObject::release
        ADD ESP,04h
        MOV dword ptr [ESI + 0ch],00h
        MOV ECX,ESI
        POP ESI
        JMP dispose_renderer_object_005d8c20
    }
}

// NR2003.exe 0x005de620. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_renderer_node_005de620(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 014h]
        MOV dword ptr [ESI],offset renderer_node_table_006f8878
        TEST EAX,EAX
        JZ loc_005de639
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005de639:
        MOV dword ptr [ESI + 014h],00h
        MOV dword ptr [ESI + 010h],00h
        MOV ECX,ESI
        POP ESI
        JMP dispose_renderer_node_base_005de210
    }
}

// NR2003.exe 0x005de940. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_renderer_clone_005de940(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 0ch]
        MOV dword ptr [ESI],offset renderer_clone_table_006f88b0
        PUSH EAX
        CALL PersistentObject::release
        MOV ECX,dword ptr [ESI + 010h]
        PUSH ECX
        CALL PersistentObject::release
        ADD ESP,08h
        XOR EAX,EAX
        MOV dword ptr [ESI + 0ch],EAX
        MOV dword ptr [ESI + 010h],EAX
        MOV ECX,ESI
        POP ESI
        JMP dispose_renderer_object_005d8c20
    }
}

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
