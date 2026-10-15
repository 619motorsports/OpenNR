#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

static const char ogl_cup_texture_tag_100720fc[] = ".cup.car";

// rend_ogl.dll 0x100341e0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall bind_ogl_texture_100341e0(void*, void*, void**, void*, std::uint32_t) {
    __asm {
        SUB ESP,01ch
        PUSH EBP
        PUSH ESI
        PUSH EDI
        MOV EDI,ECX
        LEA ECX,[ESP + 014h]
        MOV dword ptr [ESP + 010h],EDI
        CALL initialize_ogl_texture_key_100369d0
        MOV EBP,dword ptr [ESP + 030h]
        LEA ECX,[ESP + 014h]
        PUSH EBP
        CALL set_ogl_texture_image_key_100369e0
        CMP EAX,01h
        JNZ loc_10034413
        MOV EAX,[ogl_texture_cache_1016f9f4]
        TEST EAX,EAX
        JZ loc_1003424d
        MOV EAX,[ogl_texture_cache_root_1016fa00]
        LEA ECX,[ESP + 01ch]
        ADD EAX,018h
        PUSH EAX
        LEA EAX,[ESP + 018h]
        PUSH EAX
        CALL copy_ogl_texture_record_10037100
        LEA ECX,[ESP + 030h]
        PUSH EAX
        PUSH ECX
        MOV ECX,offset ogl_texture_cache_1016f9f4
        CALL find_ogl_texture_cache_10036d90
        MOV EDX,dword ptr [EAX]
        LEA ECX,[ESP + 01ch]
        MOV dword ptr [ESP + 0ch],EDX
        CALL dispose_ogl_texture_key_10036aa0
        JMP loc_1003425c
    loc_1003424d:
        LEA EAX,[ESP + 0ch]
        MOV ECX,offset ogl_texture_cache_1016f9f4
        PUSH EAX
        CALL end_ogl_texture_cache_10006140
    loc_1003425c:
        LEA ECX,[ESP + 030h]
        PUSH ECX
        MOV ECX,offset ogl_texture_cache_1016f9f4
        CALL end_ogl_texture_cache_10006140
        MOV EAX,dword ptr [EAX]
        MOV ECX,dword ptr [ESP + 0ch]
        CMP ECX,EAX
        JZ loc_100342ef
        MOV EAX,dword ptr [ECX + 018h]
        TEST EAX,EAX
        JZ loc_10034281
        LEA ECX,[EAX + 034h]
        JMP loc_10034283
    loc_10034281:
        XOR ECX,ECX
    loc_10034283:
        MOV EDX,dword ptr [ESP + 02ch]
        MOV EAX,dword ptr [ECX]
        MOV dword ptr [EDX],ECX
        CALL dword ptr [EAX]
        MOV AL,byte ptr [ESP + 034h]
        TEST AL,AL
        JZ loc_100342e8
        MOV ECX,dword ptr [ESP + 0ch]
        MOV EAX,dword ptr [ECX + 018h]
        MOV CL,byte ptr [EAX + 087h]
        TEST CL,CL
        JNZ loc_100342e8
        MOV byte ptr [EAX + 087h],01h
        MOV EDX,dword ptr [ESP + 0ch]
        MOV EAX,dword ptr [EDX + 018h]
        MOV byte ptr [EAX + 086h],01h
        MOV ECX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [ECX + 018h]
        MOV EAX,dword ptr [ECX + 078h]
        TEST EAX,EAX
        JG loc_100342e8
        PUSH 01h
        PUSH EBP
        CALL update_ogl_texture_100347e0
        CMP EAX,01h
        JNZ loc_100342e8
        MOV EDX,dword ptr [ogl_renderer_interface_10079e64]
        MOV AL,byte ptr [EDX + 04fh]
        TEST AL,AL
        JNZ loc_100342e8
        CALL process_ogl_textures_10035f80
    loc_100342e8:
        MOV ECX,EDI
        JMP loc_100343d9
    loc_100342ef:
        LEA EAX,[ESP + 030h]
        PUSH 0bdh
        PUSH EAX
        CALL ogl_mem_allocate_10057d0e
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_10034402
        MOV ECX,dword ptr [ESP + 030h]
        TEST ECX,ECX
        JZ loc_10034402
        CALL initialize_ogl_texture_object_10036cd0
        MOV ESI,EAX
        TEST ESI,ESI
        JZ loc_10034402
        MOV ECX,dword ptr [ESP + 034h]
        PUSH ECX
        PUSH EBP
        MOV ECX,ESI
        CALL populate_ogl_texture_10034610
        CMP EAX,01h
        JNZ loc_10034402
        LEA EDX,[ESP + 014h]
        LEA ECX,[ESP + 01ch]
        PUSH EDX
        CALL copy_ogl_texture_key_10036c70
        LEA EAX,[ESP + 01ch]
        LEA ECX,[ESP + 034h]
        PUSH EAX
        PUSH ECX
        MOV ECX,offset ogl_texture_cache_1016f9f4
        MOV dword ptr [ESP + 02ch],ESI
        CALL insert_ogl_texture_cache_10036df0
        MOV EDI,dword ptr [EAX]
        LEA ECX,[ESP + 01ch]
        CALL dispose_ogl_texture_key_10036aa0
        CMP EDI,offset ogl_texture_cache_sentinel_1016f9f8
        MOV dword ptr [ESP + 0ch],EDI
        JZ loc_100343f5
        MOV EAX,dword ptr [EBP + 08h]
        PUSH offset ogl_cup_texture_tag_100720fc
        PUSH EAX
        CALL find_ogl_substring_10059d00
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_100343bb
        LEA EDX,[ESP + 014h]
        LEA ECX,[ESP + 01ch]
        PUSH EDX
        CALL copy_ogl_texture_key_10036c70
        LEA EAX,[ESP + 01ch]
        LEA ECX,[ESP + 034h]
        PUSH EAX
        PUSH ECX
        MOV ECX,offset ogl_cup_texture_cache_1016fa08
        MOV dword ptr [ESP + 02ch],ESI
        CALL insert_ogl_texture_cache_10036df0
        LEA ECX,[ESP + 01ch]
        CALL dispose_ogl_texture_key_10036aa0
    loc_100343bb:
        MOV EAX,[ogl_renderer_interface_10079e64]
        MOV EDX,dword ptr [ESP + 02ch]
        ADD ESI,034h
        MOV CL,byte ptr [EAX + 04fh]
        MOV dword ptr [EDX],ESI
        TEST CL,CL
        JNZ loc_100343d5
        CALL process_ogl_textures_10035f80
    loc_100343d5:
        MOV ECX,dword ptr [ESP + 010h]
    loc_100343d9:
        CALL initialize_ogl_draw_state_100133b0
        LEA ECX,[ESP + 014h]
        CALL dispose_ogl_texture_key_10036aa0
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBP
        ADD ESP,01ch
        RET 0ch
    loc_100343f5:
        PUSH ESI
        CALL release_ogl_object_100060a0
        MOV EDI,dword ptr [ESP + 014h]
        ADD ESP,04h
    loc_10034402:
        MOV ECX,dword ptr [ESP + 02ch]
        MOV dword ptr [ECX],00h
        MOV ECX,EDI
        CALL initialize_ogl_draw_state_100133b0
    loc_10034413:
        LEA ECX,[ESP + 014h]
        CALL dispose_ogl_texture_key_10036aa0
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBP
        ADD ESP,01ch
        RET 0ch
    }
}

}
