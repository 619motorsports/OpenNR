#include "renderer_texture_cache_startup.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005ea980. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_texture_cache_nodes_005ea980(void*, void*, ResourceNodeBase*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        TEST ESI,ESI
        JZ loc_005eaa06
        MOV EAX,dword ptr [ESI + 08h]
        TEST EAX,EAX
        JZ loc_005ea999
        PUSH EAX
        CALL dispose_texture_cache_nodes_005ea980
    loc_005ea999:
        MOV EAX,dword ptr [ESI + 0ch]
        MOV dword ptr [ESI + 08h],00h
        TEST EAX,EAX
        JZ loc_005ea9af
        PUSH EAX
        MOV ECX,EBX
        CALL dispose_texture_cache_nodes_005ea980
    loc_005ea9af:
        MOV dword ptr [ESI + 0ch],00h
        MOV AL,[texture_image_cache_guard_00fae600]
        TEST AL,01h
        JNZ loc_005ea9f8
        MOV DL,AL
        PUSH offset cleanup_texture_node_allocator_005e49c0
        OR DL,01h
        MOV byte ptr [texture_image_cache_guard_00fae600],DL
        CALL register_exit_006c4f40
        MOV AL,[texture_image_cache_guard_00fae600]
        ADD ESP,04h
        TEST AL,01h
        JNZ loc_005ea9f8
        MOV DL,AL
        PUSH offset cleanup_texture_node_allocator_005e49c0
        OR DL,01h
        MOV byte ptr [texture_image_cache_guard_00fae600],DL
        CALL register_exit_006c4f40
        ADD ESP,04h
    loc_005ea9f8:
        PUSH ESI
        CALL _memFree
        MOV EAX,dword ptr [EBX]
        ADD ESP,04h
        DEC EAX
        MOV dword ptr [EBX],EAX
    loc_005eaa06:
        POP ESI
        POP EBX
        RET 04h
    }
}

}

