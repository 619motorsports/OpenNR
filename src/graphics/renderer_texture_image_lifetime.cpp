#include "renderer_texture_image_lifetime.h"
#include "core/task_thread.h"

using nr2003::core::copy_n_006c4b00;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x006f85d8; the next object table starts at 0x006f85dc.
void* texture_image_table_006f85d8[1] = {
    reinterpret_cast<void*>(&destroy_texture_image_005d5360),
};

// NR2003.exe 0x005d5360. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_texture_image_005d5360(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_texture_image_005e91a0
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005d537c
        TEST ESI,ESI
        JZ loc_005d537c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005d537c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e91a0. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_texture_image_005e91a0(void*) {
    __asm {
        SUB ESP,020ch
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 08h]
        MOV dword ptr [ESI],offset texture_image_table_006f85d8
        TEST EAX,EAX
        JZ loc_005e925e
        PUSH 0100h
        PUSH EAX
        LEA EAX,[ESP + 0118h]
        PUSH EAX
        CALL copy_n_006c4b00
        MOV EAX,[texture_cache_state_00f6e468]
        ADD ESP,0ch
        TEST EAX,EAX
        JZ loc_005e9224
        PUSH EDI
        MOV EDI,dword ptr [texture_cache_state_00f6e468 + 0ch]
        LEA ECX,[ESP + 0114h]
        PUSH 0100h
        LEA EDX,[ESP + 014h]
        PUSH ECX
        PUSH EDX
        CALL copy_n_006c4b00
        MOV EAX,dword ptr [EDI + 0110h]
        ADD ESP,0ch
        LEA ECX,[ESP + 010h]
        LEA EDX,[ESP + 0ch]
        PUSH ECX
        PUSH EDX
        MOV ECX,offset texture_cache_state_00f6e468
        MOV dword ptr [ESP + 0118h],EAX
        CALL texture_cache_find_005e45b0
        MOV EAX,dword ptr [EAX]
        POP EDI
        MOV dword ptr [ESP + 04h],EAX
        JMP loc_005e9237
    loc_005e9224:
        LEA EAX,[ESP + 04h]
        MOV ECX,offset texture_cache_state_00f6e468
        PUSH EAX
        CALL texture_image_cache_end_005ea8b0
        MOV EAX,dword ptr [ESP + 04h]
    loc_005e9237:
        CMP EAX,offset texture_cache_state_00f6e468 + 04h
        JZ loc_005e924e
        LEA ECX,[ESP + 08h]
        PUSH EAX
        PUSH ECX
        MOV ECX,offset texture_cache_state_00f6e468
        CALL texture_image_cache_erase_005ea8c0
    loc_005e924e:
        MOV EAX,dword ptr [ESI + 08h]
        TEST EAX,EAX
        JZ loc_005e925e
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e925e:
        MOV EAX,dword ptr [ESI + 010h]
        TEST EAX,EAX
        JZ loc_005e926e
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e926e:
        MOV EAX,dword ptr [ESI + 014h]
        TEST EAX,EAX
        JZ loc_005e927e
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e927e:
        MOV ECX,dword ptr [ESI + 018h]
        TEST ECX,ECX
        JZ loc_005e928a
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 04h]
    loc_005e928a:
        MOV ECX,ESI
        MOV dword ptr [ESI + 018h],00h
        CALL clear_texture_image_surfaces_005e92a0
        POP ESI
        ADD ESP,020ch
        RET
    }
}

}

