#include "audio_tick.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_initialization.h"
#include "../network/socket_service.h"
#include "../core/task_scheduler.h"
#include "../core/game_main.h"

namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006e9808;
using nr::physics::track_constant_006ea4b0;
using nr2003::network::task_rate_005f7c50;
using nr2003::core::task_cpu_rate_005f7fb0;
using nr2003::core::rdtsc_005cfcfc;

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) void __fastcall insert_audio_priority_voice_004f38a0(AudioChannelList*, void*, void* const*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0fffffff8h
        SUB ESP,014h
        PUSH EBX
        MOV EBX,dword ptr [EBP + 08h]
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [EBX]
        PUSH EDI
        FLD dword ptr [ECX + 030h]
        FMUL dword ptr [ECX + 02ch]
        FLD dword ptr [ECX + 034h]
        FCOMPP
        FNSTSW AX
        TEST AH,05h
        JP L004f38cd
        FLD dword ptr [ECX + 030h]
        FMUL dword ptr [ECX + 02ch]
        JMP L004f38d0
    L004f38cd:
        FLD dword ptr [ECX + 034h]
    L004f38d0:
        FST qword ptr [ESP + 010h]
        FCOMP qword ptr [track_constant_006ea4b0]
        FNSTSW AX
        TEST AH,041h
        JNP L004f3aa6
        MOV ECX,dword ptr [ECX + 08h]
        TEST ECX,ECX
        JZ L004f38f1
        FLD dword ptr [ECX + 0ch]
        JMP L004f38f7
    L004f38f1:
        FLD dword ptr [track_zero_006ea454]
    L004f38f7:
        FSTP qword ptr [ESP + 018h]
        LEA EAX,[ESP + 0ch]
        MOV ECX,ESI
        PUSH EAX
        CALL pending_audio_list_begin_004efeb0
        MOV EDX,dword ptr [ESP + 0ch]
        CMP EDX,ESI
        JZ L004f3979
    L004f390f:
        MOV ECX,dword ptr [EDX + 08h]
        TEST ECX,ECX
        JZ L004f396e
        FLD dword ptr [ECX + 030h]
        FMUL dword ptr [ECX + 02ch]
        FLD dword ptr [ECX + 034h]
        FCOMPP
        FNSTSW AX
        TEST AH,05h
        JP L004f3930
        FLD dword ptr [ECX + 030h]
        FMUL dword ptr [ECX + 02ch]
        JMP L004f3933
    L004f3930:
        FLD dword ptr [ECX + 034h]
    L004f3933:
        FCOM qword ptr [ESP + 010h]
        FNSTSW AX
        TEST AH,05h
        JNP L004f39c4
        FCOMP qword ptr [ESP + 010h]
        FNSTSW AX
        TEST AH,044h
        JP L004f396e
        MOV ECX,dword ptr [ECX + 08h]
        TEST ECX,ECX
        JZ L004f3959
        FLD dword ptr [ECX + 0ch]
        JMP L004f395f
    L004f3959:
        FLD dword ptr [track_zero_006ea454]
    L004f395f:
        FCOMP qword ptr [ESP + 018h]
        FNSTSW AX
        TEST AH,05h
        JNP L004f3a20
    L004f396e:
        MOV EDX,dword ptr [EDX + 04h]
        CMP EDX,ESI
        MOV dword ptr [ESP + 0ch],EDX
        JNZ L004f390f
    L004f3979:
        MOV EAX,dword ptr [ESI + 0ch]
        PUSH offset audio_root_node_label_00740780
        PUSH 01h
        PUSH 0ch
        LEA ECX,[EAX + 03018h]
        CALL allocate_audio_priority_node_004f3bc0
        TEST EAX,EAX
        JZ L004f3a81
        PUSH 00h
        PUSH 00h
        PUSH EBX
        MOV ECX,EAX
        CALL initialize_registered_audio_node_004eff40
        TEST EAX,EAX
        JZ L004f3a81
        MOV ECX,dword ptr [ESI]
        MOV dword ptr [EAX + 04h],ESI
        MOV dword ptr [EAX],ECX
        MOV dword ptr [ESI],EAX
        MOV dword ptr [ECX + 04h],EAX
        MOV EAX,dword ptr [ESI + 08h]
        INC EAX
        MOV dword ptr [ESI + 08h],EAX
        JMP L004f3a8d
    L004f39c4:
        MOV EAX,dword ptr [ESI + 0ch]
        PUSH offset audio_root_node_label_00740780
        PUSH 01h
        PUSH 0ch
        LEA ECX,[EAX + 03018h]
        FSTP st(0)
        CALL allocate_audio_priority_node_004f3bc0
        TEST EAX,EAX
        JZ L004f3a8d
        PUSH 00h
        PUSH 00h
        PUSH EBX
        MOV ECX,EAX
        CALL initialize_registered_audio_node_004eff40
        TEST EAX,EAX
        JZ L004f3a8d
        MOV ECX,dword ptr [ESP + 0ch]
        MOV dword ptr [EAX + 04h],ECX
        MOV EDX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [EDX]
        MOV dword ptr [EAX],ECX
        MOV EDX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [EDX]
        MOV dword ptr [ECX + 04h],EAX
        MOV EDX,dword ptr [ESP + 0ch]
        MOV dword ptr [EDX],EAX
        MOV EAX,dword ptr [ESI + 08h]
        INC EAX
        MOV dword ptr [ESI + 08h],EAX
        JMP L004f3a8d
    L004f3a20:
        MOV EAX,dword ptr [ESI + 0ch]
        PUSH offset audio_root_node_label_00740780
        PUSH 01h
        PUSH 0ch
        LEA ECX,[EAX + 03018h]
        CALL allocate_audio_priority_node_004f3bc0
        MOV EDI,EAX
        TEST EDI,EDI
        JZ L004f3a7a
        PUSH EBX
        LEA ECX,[EDI + 08h]
        MOV dword ptr [EDI],00h
        MOV dword ptr [EDI + 04h],00h
        CALL initialize_audio_priority_reference_004f3be0
        MOV EAX,dword ptr [ESP + 0ch]
        MOV dword ptr [EDI + 04h],EAX
        MOV ECX,dword ptr [ESP + 0ch]
        MOV EDX,dword ptr [ECX]
        MOV dword ptr [EDI],EDX
        MOV EAX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [EAX]
        MOV EAX,dword ptr [ESI + 08h]
        INC EAX
        MOV dword ptr [ECX + 04h],EDI
        MOV EDX,dword ptr [ESP + 0ch]
        MOV dword ptr [ESI + 08h],EAX
        MOV dword ptr [EDX],EDI
        JMP L004f3a8d
    L004f3a7a:
        LEA EAX,[ESP + 010h]
        PUSH EAX
        JMP L004f3a86
    L004f3a81:
        LEA ECX,[ESP + 010h]
        PUSH ECX
    L004f3a86:
        MOV ECX,ESI
        CALL store_audio_priority_cursor_004f3b30
    L004f3a8d:
        MOV EDX,dword ptr [ESI + 08h]
        MOV EAX,dword ptr [ESI + 010h]
        CMP EDX,EAX
        JLE L004f3aa6
        MOV EAX,dword ptr [ESI]
        MOV ECX,ESI
        PUSH EAX
        LEA EAX,[ESP + 014h]
        PUSH EAX
        CALL erase_audio_priority_node_004f3b40
    L004f3aa6:
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET 04h
    }
}

}
