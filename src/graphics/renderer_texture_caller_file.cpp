#include "renderer_texture_callers.h"
#include "core/series_profiles.h"

using nr2003::core::format_006c4f81;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char texture_file_position_format_00754660[] = "|%d";

// NR2003.exe 0x005d3bb0. See docs/graphics.md.
__declspec(naked) std::uint32_t __cdecl load_texture_file_005d3bb0(PapyFile*, void**, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 08h]
        SUB ESP,020h
        LEA ECX,[ESP + 04h]
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        XOR ESI,ESI
        PUSH 042h
        PUSH ECX
        MOV dword ptr [EAX],ESI
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d3c17
        MOV EAX,dword ptr [ESP + 014h]
        CMP EAX,ESI
        JZ loc_005d3c17
        MOV ECX,01h
        MOV dword ptr [EAX + 08h],ESI
        MOV dword ptr [EAX + 04h],ECX
        MOV dword ptr [EAX + 0ch],ESI
        MOV dword ptr [EAX + 010h],ESI
        MOV dword ptr [EAX + 014h],ESI
        MOV dword ptr [EAX + 018h],ESI
        MOV word ptr [EAX + 024h],CX
        MOV word ptr [EAX + 026h],CX
        MOV dword ptr [EAX + 028h],ESI
        MOV dword ptr [EAX + 030h],ESI
        MOV byte ptr [EAX + 034h],00h
        MOV dword ptr [EAX + 035h],ESI
        MOV dword ptr [EAX + 03dh],ESI
        MOV byte ptr [EAX + 041h],00h
        MOV dword ptr [EAX],offset texture_image_table_006f85d8
        MOV EBX,EAX
        JMP loc_005d3c19
    loc_005d3c17:
        XOR EBX,EBX
    loc_005d3c19:
        MOV EDI,dword ptr [ESP + 034h]
        PUSH EDI
        CALL fileGetCurrentPosition
        ADD ESP,04h
        CMP EAX,ESI
        MOV dword ptr [ESP + 01ch],EAX
        PUSH EDI
        JZ loc_005d3ce6
        CALL fileShortName
        MOV ESI,EAX
        OR ECX,0ffffffffh
        MOV EDI,ESI
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        ADD ECX,0fh
        LEA EDX,[ESP + 01ch]
        PUSH ECX
        PUSH EDX
        CALL _memAlloc
        MOV ECX,dword ptr [ESP + 024h]
        MOV EBP,EAX
        ADD ESP,0ch
        NEG EBP
        SBB EBP,EBP
        AND EBP,ECX
        TEST EBP,EBP
        JZ loc_005d3cc3
        MOV EDX,EBP
        MOV EAX,ESI
        SUB EDX,ESI
    loc_005d3c6c:
        MOV CL,byte ptr [EAX]
        MOV byte ptr [EDX + EAX*01h],CL
        INC EAX
        TEST CL,CL
        JNZ loc_005d3c6c
        MOV EAX,dword ptr [ESP + 01ch]
        LEA ECX,[ESP + 020h]
        PUSH EAX
        PUSH offset texture_file_position_format_00754660
        PUSH ECX
        CALL format_006c4f81
        LEA EDI,[ESP + 02ch]
        OR ECX,0ffffffffh
        XOR EAX,EAX
        ADD ESP,0ch
        REPNE SCASB
        NOT ECX
        SUB EDI,ECX
        MOV byte ptr [ESP + 013h],01h
        MOV ESI,EDI
        MOV EDX,ECX
        MOV EDI,EBP
        OR ECX,0ffffffffh
        REPNE SCASB
        MOV ECX,EDX
        DEC EDI
        SHR ECX,02h
        REP MOVSD
        MOV ECX,EDX
        AND ECX,03h
        REP MOVSB
        MOV EDI,dword ptr [ESP + 034h]
        XOR ESI,ESI
        JMP loc_005d3cf5
    loc_005d3cc3:
        MOV ECX,dword ptr [EBX + 04h]
        DEC ECX
        MOV EAX,ECX
        MOV dword ptr [EBX + 04h],ECX
        TEST EAX,EAX
        JG loc_005d3d6e
        MOV EAX,dword ptr [EBX]
        PUSH 01h
        MOV ECX,EBX
        CALL dword ptr [EAX]
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        ADD ESP,020h
        RET
    loc_005d3ce6:
        CALL fileShortName
        ADD ESP,04h
        MOV EBP,EAX
        MOV byte ptr [ESP + 013h],00h
    loc_005d3cf5:
        CMP EBX,ESI
        JZ loc_005d3d53
        MOV ECX,dword ptr [ESP + 044h]
        MOV EDX,dword ptr [ESP + 040h]
        MOV EAX,dword ptr [ESP + 03ch]
        PUSH ECX
        PUSH EDX
        PUSH EAX
        PUSH EDI
        PUSH EBP
        MOV ECX,EBX
        CALL load_texture_image_005ea190
        CMP EAX,01h
        JNZ loc_005d3d3e
        MOV AL,byte ptr [ESP + 013h]
        TEST AL,AL
        JZ loc_005d3d2b
        CMP EBP,ESI
        JZ loc_005d3d2b
        PUSH EBP
        CALL _memFree
        ADD ESP,04h
    loc_005d3d2b:
        MOV ECX,dword ptr [ESP + 038h]
        POP EDI
        POP ESI
        POP EBP
        MOV dword ptr [ECX],EBX
        MOV EAX,01h
        POP EBX
        ADD ESP,020h
        RET
    loc_005d3d3e:
        MOV ECX,dword ptr [EBX + 04h]
        DEC ECX
        MOV EAX,ECX
        MOV dword ptr [EBX + 04h],ECX
        CMP EAX,ESI
        JG loc_005d3d53
        MOV EDX,dword ptr [EBX]
        PUSH 01h
        MOV ECX,EBX
        CALL dword ptr [EDX]
    loc_005d3d53:
        MOV AL,byte ptr [ESP + 013h]
        TEST AL,AL
        JZ loc_005d3d68
        CMP EBP,ESI
        JZ loc_005d3d68
        PUSH EBP
        CALL _memFree
        ADD ESP,04h
    loc_005d3d68:
        MOV EAX,dword ptr [ESP + 038h]
        MOV dword ptr [EAX],ESI
    loc_005d3d6e:
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        ADD ESP,020h
        RET
    }
}

}

