#include "renderer_texture_cache_startup.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e9110. See docs/graphics.md.
__declspec(naked) void __cdecl dispose_texture_cache_005e9110() {
    __asm {
        MOV AL,[texture_cache_dispose_guard_00f6e47c]
        PUSH EBX
        MOV BL,01h
        TEST BL,AL
        JNZ loc_005e919a
        PUSH ESI
        MOV ESI,dword ptr [texture_cache_state_00f6e468 + 0ch]
        PUSH EDI
        MOV CL,AL
        XOR EDI,EDI
        OR CL,BL
        CMP ESI,EDI
        MOV byte ptr [texture_cache_dispose_guard_00f6e47c],CL
        JZ loc_005e918c
        MOV EAX,dword ptr [ESI + 08h]
        CMP EAX,EDI
        JZ loc_005e9146
        PUSH EAX
        MOV ECX,offset texture_cache_state_00f6e468
        CALL dispose_texture_cache_nodes_005ea980
    loc_005e9146:
        MOV EAX,dword ptr [ESI + 0ch]
        MOV dword ptr [ESI + 08h],EDI
        CMP EAX,EDI
        JZ loc_005e915b
        PUSH EAX
        MOV ECX,offset texture_cache_state_00f6e468
        CALL dispose_texture_cache_nodes_005ea980
    loc_005e915b:
        MOV dword ptr [ESI + 0ch],EDI
        CALL texture_node_allocator_005e4990
        MOV AL,[texture_image_cache_guard_00fae600]
        TEST BL,AL
        JNZ loc_005e9183
        MOV DL,AL
        PUSH offset cleanup_texture_node_allocator_005e49c0
        OR DL,BL
        MOV byte ptr [texture_image_cache_guard_00fae600],DL
        CALL register_exit_006c4f40
        ADD ESP,04h
    loc_005e9183:
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e918c:
        MOV dword ptr [texture_cache_state_00f6e468 + 0ch],EDI
        MOV dword ptr [texture_cache_state_00f6e468],EDI
        POP EDI
        POP ESI
    loc_005e919a:
        POP EBX
        RET
    }
}

}

