#include "renderer_texture_image_lifetime.h"
#include "menus/bff_tree.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005ea8c0. See docs/graphics.md.
__declspec(naked) void* __fastcall texture_image_cache_erase_005ea8c0(void*, void*, void*, ResourceNodeBase*) {
    __asm {
        PUSH EBX
        PUSH EDI
        MOV EDI,ECX
        XOR EBX,EBX
        CMP dword ptr [EDI],EBX
        JZ loc_005ea965
        PUSH EBP
        PUSH ESI
        MOV ESI,dword ptr [ESP + 018h]
        MOV ECX,dword ptr [ESI + 0ch]
        CMP ECX,EBX
        JZ loc_005ea8e2
        CALL bff_minimum_004712e0
        JMP loc_005ea8f4
    loc_005ea8e2:
        MOV EAX,dword ptr [ESI + 04h]
        CMP ESI,dword ptr [EAX + 0ch]
        JNZ loc_005ea8f4
    loc_005ea8ea:
        MOV ECX,EAX
        MOV EAX,dword ptr [EAX + 04h]
        CMP ECX,dword ptr [EAX + 0ch]
        JZ loc_005ea8ea
    loc_005ea8f4:
        MOV EDX,dword ptr [EDI]
        PUSH ESI
        DEC EDX
        LEA ECX,[EDI + 04h]
        MOV EBP,EAX
        MOV dword ptr [EDI],EDX
        CALL ResourceNodeBase::remove_005cfe04
        MOV dword ptr [ESI + 08h],EBX
        MOV dword ptr [ESI + 0ch],EBX
        MOV dword ptr [ESI + 04h],EBX
        MOV AL,[texture_image_cache_guard_00fae600]
        MOV BL,01h
        TEST BL,AL
        JNZ loc_005ea94f
        MOV DL,AL
        PUSH offset cleanup_texture_node_allocator_005e49c0
        OR DL,BL
        MOV byte ptr [texture_image_cache_guard_00fae600],DL
        CALL register_exit_006c4f40
        MOV AL,[texture_image_cache_guard_00fae600]
        ADD ESP,04h
        TEST BL,AL
        JNZ loc_005ea94f
        MOV DL,AL
        PUSH offset cleanup_texture_node_allocator_005e49c0
        OR DL,BL
        MOV byte ptr [texture_image_cache_guard_00fae600],DL
        CALL register_exit_006c4f40
        ADD ESP,04h
    loc_005ea94f:
        PUSH ESI
        CALL _memFree
        MOV EAX,dword ptr [ESP + 018h]
        ADD ESP,04h
        MOV dword ptr [EAX],EBP
        POP ESI
        POP EBP
        POP EDI
        POP EBX
        RET 08h
    loc_005ea965:
        MOV EAX,dword ptr [ESP + 0ch]
        ADD EDI,04h
        MOV dword ptr [EAX],EDI
        POP EDI
        POP EBX
        RET 08h
    }
}

}

