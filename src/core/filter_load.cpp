#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 00469890..0046998D.
__declspec(naked) std::int32_t __cdecl load_filter_00469890(void**, const char*) {
    __asm {
        PUSH EBX
        MOV EBX,dword ptr [ESP + 0x8]
        PUSH ESI
        PUSH EDI
        TEST EBX,EBX
        JZ filter_00469988
        MOV ESI,dword ptr [ESP + 0x14]
        TEST ESI,ESI
        JZ filter_00469988
        CALL file_home_directory_005cfd1a
        PUSH EAX
        CALL file_change_directory_005cfd14
        ADD ESP,0x4
        TEST EAX,EAX
        JZ filter_00469982
        PUSH offset filter_text_00735894
        CALL file_change_directory_005cfd14
        ADD ESP,0x4
        TEST EAX,EAX
        JZ filter_00469982
        LEA EAX,[ESP + 0x10]
        PUSH ESI
        PUSH EAX
        CALL file_open_read_005cfd0e
        ADD ESP,0x8
        TEST EAX,EAX
        JZ filter_00469982
        MOV ECX,dword ptr [ESP + 0x10]
        PUSH ECX
        CALL file_size_005cfe22
        MOV EDI,EAX
        ADD ESP,0x4
        TEST EDI,EDI
        JLE filter_00469975
        LEA EDX,[ESP + 0x14]
        PUSH EDI
        PUSH EDX
        CALL mem_allocate_005cfce4
        MOV ECX,dword ptr [ESP + 0x1c]
        MOV ESI,EAX
        ADD ESP,0x8
        NEG ESI
        SBB ESI,ESI
        AND ESI,ECX
        TEST ESI,ESI
        MOV dword ptr [EBX],ESI
        JZ filter_00469975
        MOV EAX,dword ptr [ESP + 0x10]
        PUSH EDI
        PUSH ESI
        PUSH EAX
        CALL file_read_exact_005cfdb6
        ADD ESP,0xc
        CMP EAX,0x1
        JNZ filter_0046996c
        MOV ECX,dword ptr [ESI + 0x4]
        MOV EAX,0x8
        CMP ECX,EAX
        JLE filter_0046994d
    filter_0046993f:
        MOV BL,byte ptr [EAX + ESI*0x1]
        XOR BL,0xba
        MOV byte ptr [EAX + ESI*0x1],BL
        INC EAX
        CMP EAX,ECX
        JL filter_0046993f
    filter_0046994d:
        ADD ECX,ESI
        PUSH ECX
        PUSH ESI
        CALL fix_filter_pointers_004e34f0
        MOV ECX,dword ptr [ESP + 0x18]
        PUSH ECX
        CALL file_close_005cfd08
        ADD ESP,0xc
        MOV EAX,0x1
        POP EDI
        POP ESI
        POP EBX
        RET
    filter_0046996c:
        PUSH ESI
        CALL memory_free_005cfccc
        ADD ESP,0x4
    filter_00469975:
        MOV EDX,dword ptr [ESP + 0x10]
        PUSH EDX
        CALL file_close_005cfd08
        ADD ESP,0x4
    filter_00469982:
        MOV dword ptr [EBX],0x0
    filter_00469988:
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET
    }
}

}
