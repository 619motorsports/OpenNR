#include "ogl_heap_selector.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

static_assert(sizeof(OSVERSIONINFOA) == 0x94);

const char ogl_global_heap_prefix_10067670[23] = "__GLOBAL_HEAP_SELECTED";
const char ogl_heap_environment_10067688[21] = "__MSVCRT_HEAP_SELECT";

// rend_ogl.dll 0x1005f2db. See docs/graphics.md.
__declspec(naked) int __cdecl select_ogl_heap_mode_1005f2db() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,0122ch
        CALL probe_ogl_stack_10059d80
        LEA EAX,[EBP - 098h]
        PUSH EBX
        PUSH EAX
        MOV dword ptr [EBP - 098h],094h
        CALL dword ptr [GetVersionExA]
        TEST EAX,EAX
        JZ loc_1005f31e
        CMP dword ptr [EBP - 088h],02h
        JNZ loc_1005f31e
        CMP dword ptr [EBP - 094h],05h
        JC loc_1005f31e
        PUSH 01h
        POP EAX
        JMP loc_1005f420
    loc_1005f31e:
        LEA EAX,[EBP - 0122ch]
        PUSH 01090h
        PUSH EAX
        PUSH offset ogl_heap_environment_10067688
        CALL dword ptr [GetEnvironmentVariableA]
        TEST EAX,EAX
        JZ loc_1005f40d
        XOR EBX,EBX
        LEA ECX,[EBP - 0122ch]
        CMP byte ptr [EBP - 0122ch],BL
        JZ loc_1005f360
    loc_1005f34d:
        MOV AL,byte ptr [ECX]
        CMP AL,061h
        JL loc_1005f35b
        CMP AL,07ah
        JG loc_1005f35b
        SUB AL,020h
        MOV byte ptr [ECX],AL
    loc_1005f35b:
        INC ECX
        CMP byte ptr [ECX],BL
        JNZ loc_1005f34d
    loc_1005f360:
        LEA EAX,[EBP - 0122ch]
        PUSH 016h
        PUSH EAX
        PUSH offset ogl_global_heap_prefix_10067670
        CALL compare_ogl_selector_prefix_10059db0
        ADD ESP,0ch
        TEST EAX,EAX
        JNZ loc_1005f382
        LEA EAX,[EBP - 0122ch]
        JMP loc_1005f3cb
    loc_1005f382:
        LEA EAX,[EBP - 019ch]
        PUSH 0104h
        PUSH EAX
        PUSH EBX
        CALL dword ptr [GetModuleFileNameA]
        CMP byte ptr [EBP - 019ch],BL
        LEA ECX,[EBP - 019ch]
        JZ loc_1005f3b6
    loc_1005f3a3:
        MOV AL,byte ptr [ECX]
        CMP AL,061h
        JL loc_1005f3b1
        CMP AL,07ah
        JG loc_1005f3b1
        SUB AL,020h
        MOV byte ptr [ECX],AL
    loc_1005f3b1:
        INC ECX
        CMP byte ptr [ECX],BL
        JNZ loc_1005f3a3
    loc_1005f3b6:
        LEA EAX,[EBP - 019ch]
        PUSH EAX
        LEA EAX,[EBP - 0122ch]
        PUSH EAX
        CALL find_ogl_substring_10059d00
        POP ECX
        POP ECX
    loc_1005f3cb:
        CMP EAX,EBX
        JZ loc_1005f40d
        PUSH 02ch
        PUSH EAX
        CALL find_ogl_character_1005c640
        POP ECX
        CMP EAX,EBX
        POP ECX
        JZ loc_1005f40d
        INC EAX
        MOV ECX,EAX
        CMP byte ptr [EAX],BL
        JZ loc_1005f3f2
    loc_1005f3e4:
        CMP byte ptr [ECX],03bh
        JNZ loc_1005f3ed
        MOV byte ptr [ECX],BL
        JMP loc_1005f3ee
    loc_1005f3ed:
        INC ECX
    loc_1005f3ee:
        CMP byte ptr [ECX],BL
        JNZ loc_1005f3e4
    loc_1005f3f2:
        PUSH 0ah
        PUSH EBX
        PUSH EAX
        CALL parse_ogl_heap_integer_10062f8f
        ADD ESP,0ch
        CMP EAX,02h
        JZ loc_1005f420
        CMP EAX,03h
        JZ loc_1005f420
        CMP EAX,01h
        JZ loc_1005f420
    loc_1005f40d:
        LEA EAX,[EBP - 04h]
        PUSH EAX
        CALL read_ogl_linker_version_1005f2ae
        CMP byte ptr [EBP - 04h],06h
        POP ECX
        SBB EAX,EAX
        ADD EAX,03h
    loc_1005f420:
        POP EBX
        LEAVE
        _emit 0c3h
    }
}

}
