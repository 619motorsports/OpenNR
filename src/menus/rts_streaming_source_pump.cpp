#include "rts_streaming_source.h"
#include "../physics/rts_profile.h"
#include "../physics/rts_startup_providers.h"

namespace nr2003::menus {

// Preserve native stack aliases, partial EAX results, and callback reloads.
__declspec(naked) void __fastcall pump_stream_source_10013e50(void*, void*, std::uint32_t) {
    using nr::physics::rts_memory_allocate_1000c530;
    using nr::physics::rts_profile_close_file_10005bf0;
    __asm {
        SUB ESP,0xc
        MOV EAX,dword ptr [ESP + 0x10]
        PUSH EBX
        PUSH EBP
        MOV EBP,ECX
        XOR EBX,EBX
        PUSH ESI
        MOV ECX,dword ptr [EBP + 0x9ce]
        INC ECX
        CMP EAX,EBX
        MOV dword ptr [EBP + 0x9ce],ECX
        JZ native_100140fe
        MOV AL,byte ptr [EBP + 0x9d5]
        TEST AL,AL
        JNZ native_100140fe
        MOV EAX,dword ptr [EBP + 0x8]
        CMP EAX,EBX
        JZ native_10013ef3
        CMP dword ptr [EBP + 0x14],EBX
        JNZ native_10013ef3
        MOV DL,byte ptr [EBP + 0x9d4]
        TEST DL,DL
        JNZ native_10014004
        PUSH EAX
        LEA EAX,[ESP + 0x18]
        PUSH EAX
        CALL rts_memory_allocate_1000c530
        MOV ECX,dword ptr [ESP + 0x1c]
        MOV ESI,EAX
        NEG ESI
        SBB ESI,ESI
        PUSH 0xd
        AND ESI,ECX
        LEA ECX,[ESP + 0x20]
        PUSH ECX
        MOV dword ptr [EBP + 0x14],ESI
        CALL rts_memory_allocate_1000c530
        ADD ESP,0x10
        TEST EAX,EAX
        JZ native_10013eeb
        MOV EAX,dword ptr [ESP + 0x14]
        CMP EAX,EBX
        JZ native_10013eeb
        MOV dword ptr [EAX],offset stream_buffer_base_table_10025488
        MOV dword ptr [EAX],offset stream_buffer_table_10025478
        MOV dword ptr [EAX + 0x8],ESI
        MOV dword ptr [EAX + 0x4],0x1
        MOV byte ptr [EAX + 0xc],BL
        JMP native_10013eed
    native_10013eeb:
        XOR EAX,EAX
    native_10013eed:
        MOV dword ptr [EBP + 0x9c5],EAX
    native_10013ef3:
        MOV AL,byte ptr [EBP + 0x2c]
        PUSH EDI
        TEST AL,AL
        JNZ native_10013f53
        MOV ECX,dword ptr [EBP + 0x9ca]
        LEA ESI,[EBP + 0x4f9]
        INC ECX
        LEA EDI,[EBP + 0x31]
        MOV dword ptr [EBP + 0x9ca],ECX
        MOV ECX,0x132
        REP MOVSD
        MOV dword ptr [EBP + 0xc],EBX
        MOV ECX,EBP
        MOV byte ptr [EBP + 0x9c9],0x1
        MOV dword ptr [EBP + 0x2d],EBX
        MOV dword ptr [EBP + 0x10],EBX
        MOV dword ptr [EBP + 0x1c],EBX
        MOV dword ptr [EBP + 0x18],EBX
        MOV dword ptr [EBP + 0x20],EBX
        MOV byte ptr [EBP + 0x9d3],0x1
        MOV dword ptr [EBP + 0x28],0xffffffff
        MOV byte ptr [EBP + 0x9d6],0x1
        CALL prepare_stream_segments_10013cc0
        DEC dword ptr [EBP + 0x9ca]
    native_10013f53:
        MOV AL,byte ptr [EBP + 0x9c9]
        TEST AL,AL
        JZ native_10013fc9
        MOV EDX,dword ptr [EBP + 0x9ca]
        MOV EAX,dword ptr [EBP + 0x24]
        INC EDX
        CMP EAX,EBX
        MOV dword ptr [EBP + 0x9ca],EDX
        JZ native_10013f7a
        PUSH EAX
        CALL rts_profile_close_file_10005bf0
        ADD ESP,0x4
    native_10013f7a:
        MOV dword ptr [EBP + 0xc],EBX
        MOV ECX,EBP
        MOV dword ptr [EBP + 0x24],EBX
        MOV dword ptr [EBP + 0x10],EBX
        MOV dword ptr [EBP + 0x1c],EBX
        MOV dword ptr [EBP + 0x18],EBX
        MOV dword ptr [EBP + 0x20],EBX
        MOV dword ptr [EBP + 0x28],0xffffffff
        CALL advance_stream_segment_10013c70
        MOV EAX,dword ptr [EBP + 0x24]
        CMP EAX,EBX
        JZ native_10013fae
        MOV EDX,dword ptr [EBP + 0x20]
        PUSH EDX
        PUSH EAX
        CALL seek_stream_file_10006900
        ADD ESP,0x8
    native_10013fae:
        MOV EAX,dword ptr [EBP + 0x9ca]
        MOV byte ptr [EBP + 0x9c9],0x0
        DEC EAX
        MOV byte ptr [EBP + 0x9d3],0x1
        MOV dword ptr [EBP + 0x9ca],EAX
    native_10013fc9:
        MOV EBX,dword ptr [EBP + 0x10]
        MOV EAX,dword ptr [EBP + 0x28]
        MOV ECX,dword ptr [EBP + 0x31]
        MOV EDI,dword ptr [EBP + 0xc]
        CMP EAX,ECX
        MOV dword ptr [ESP + 0x14],EDI
        JGE native_100140f8
    native_10013fe1:
        MOV AL,byte ptr [EBP + 0x9d3]
        MOV dword ptr [ESP + 0x18],0x0
        TEST AL,AL
        MOV byte ptr [ESP + 0x13],0x0
        JZ native_10014014
        MOV ESI,dword ptr [EBP + 0x8]
        MOV byte ptr [EBP + 0x9d3],0x0
        JMP native_10014027
    native_10014004:
        DEC ECX
        POP ESI
        MOV dword ptr [EBP + 0x9ce],ECX
        POP EBP
        POP EBX
        ADD ESP,0xc
        RET 0x4
    native_10014014:
        CMP EDI,EBX
        JA native_10014023
        MOV ECX,dword ptr [EBP + 0x8]
        SUB ECX,EBX
        LEA ESI,[ECX + EDI*0x1 + -0x1]
        JMP native_10014028
    native_10014023:
        MOV ESI,EDI
        SUB ESI,EBX
    native_10014027:
        DEC ESI
    native_10014028:
        MOV EAX,dword ptr [ESP + 0x20]
        CMP ESI,EAX
        JBE native_10014032
        MOV ESI,EAX
    native_10014032:
        MOV ECX,dword ptr [EBP + 0x1c]
        MOV EAX,dword ptr [EBP + 0x18]
        SUB EAX,ECX
        CMP ESI,EAX
        JBE native_10014045
        MOV ESI,EAX
        MOV byte ptr [ESP + 0x13],0x1
    native_10014045:
        TEST ESI,ESI
        JZ native_100140bc
        MOV EDX,dword ptr [EBP + 0x20]
        MOV EAX,dword ptr [EBP + 0x24]
        ADD EDX,ECX
        MOV dword ptr [ESP + 0x18],ESI
        PUSH EDX
        PUSH EAX
        CALL seek_stream_file_10006900
        ADD ESP,0x8
        TEST EAX,EAX
        JZ native_100140bc
        CMP EDI,EBX
        JBE native_10014079
        MOV ECX,dword ptr [EBP + 0x14]
        PUSH ESI
        ADD ECX,EBX
        PUSH ECX
        MOV ECX,EBP
        CALL read_stream_segment_10013d90
        ADD EBX,ESI
        JMP native_100140bc
    native_10014079:
        MOV EDI,dword ptr [EBP + 0x8]
        MOV ECX,EBP
        SUB EDI,EBX
        CMP ESI,EDI
        JA native_1001409c
        MOV EDX,dword ptr [EBP + 0x14]
        PUSH ESI
        ADD EDX,EBX
        PUSH EDX
        CALL read_stream_segment_10013d90
        LEA EAX,[ESI + EBX*0x1]
        XOR EDX,EDX
        DIV dword ptr [EBP + 0x8]
        MOV EBX,EDX
        JMP native_100140b8
    native_1001409c:
        MOV EAX,dword ptr [EBP + 0x14]
        PUSH EDI
        ADD EAX,EBX
        PUSH EAX
        CALL read_stream_segment_10013d90
        MOV ECX,dword ptr [EBP + 0x14]
        SUB ESI,EDI
        PUSH ESI
        PUSH ECX
        MOV ECX,EBP
        CALL read_stream_segment_10013d90
        MOV EBX,ESI
    native_100140b8:
        MOV EDI,dword ptr [ESP + 0x14]
    native_100140bc:
        MOV AL,byte ptr [ESP + 0x13]
        TEST AL,AL
        JZ native_100140f8
        MOV EAX,dword ptr [EBP + 0x24]
        TEST EAX,EAX
        JZ native_100140db
        PUSH EAX
        CALL rts_profile_close_file_10005bf0
        ADD ESP,0x4
        MOV dword ptr [EBP + 0x24],0x0
    native_100140db:
        MOV EDX,dword ptr [ESP + 0x18]
        MOV ESI,dword ptr [ESP + 0x20]
        SUB ESI,EDX
        MOV ECX,EBP
        MOV dword ptr [ESP + 0x20],ESI
        CALL advance_stream_segment_10013c70
        TEST AL,AL
        JNZ native_10013fe1
    native_100140f8:
        MOV dword ptr [EBP + 0x10],EBX
        XOR EBX,EBX
        POP EDI
    native_100140fe:
        MOV AL,byte ptr [EBP + 0x9d6]
        TEST AL,AL
        JZ native_1001411e
        MOV ECX,dword ptr [EBP + 0x9c1]
        CMP ECX,EBX
        JZ native_1001411e
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 0xc]
        MOV byte ptr [EBP + 0x9d6],0x0
    native_1001411e:
        MOV EAX,dword ptr [EBP + 0x9ce]
        POP ESI
        DEC EAX
        MOV dword ptr [EBP + 0x9ce],EAX
        POP EBP
        POP EBX
        ADD ESP,0xc
        RET 0x4
    }
}

}
