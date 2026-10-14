#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 00469800..00469883.
__declspec(naked) void __cdecl begin_00469800() {
    __asm {
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV dword ptr [filter_allocator_00747b0c],offset allocate_filter_004697b0
        MOV dword ptr [filter_deallocator_00747b10],offset free_filter_004697d0
        XOR ESI,ESI
    filter_00469819:
        MOV EAX,dword ptr [ESI + filter_names_00735828]
        LEA EDI,[ESI + filters_008b82ac]
        LEA EBX,[ESI + exclusion_filters_008b82e0]
        PUSH EAX
        PUSH EDI
        MOV dword ptr [EDI],0x0
        MOV dword ptr [EBX],0x0
        CALL load_filter_00469890
        ADD ESP,0x8
        TEST EAX,EAX
        JZ filter_00469859
        MOV ECX,dword ptr [ESI + filter_exclusion_names_00735858]
        PUSH ECX
        PUSH EBX
        CALL load_filter_00469890
        ADD ESP,0x8
        TEST EAX,EAX
        JNZ filter_00469878
    filter_00469859:
        MOV EDX,dword ptr [EDI]
        PUSH EDX
        CALL release_filter_00469990
        MOV EAX,dword ptr [EBX]
        PUSH EAX
        CALL release_filter_00469990
        ADD ESP,0x8
        MOV dword ptr [EDI],0x0
        MOV dword ptr [EBX],0x0
    filter_00469878:
        ADD ESI,0x4
        CMP ESI,0x8
        JL filter_00469819
        POP EDI
        POP ESI
        POP EBX
        RET
    }
}

}
