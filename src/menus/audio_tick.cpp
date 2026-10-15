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
__declspec(naked) void __cdecl update_audio_tick_004ef3f0() {
    __asm {
        MOV AL,[audio_started_00a6c240]
        SUB ESP,018h
        PUSH EBX
        XOR EBX,EBX
        PUSH EBP
        PUSH ESI
        CMP AL,BL
        PUSH EDI
        JZ L004ef66c
        CALL task_rate_005f7c50
        MOV ECX,EAX
        MOV EAX,01h
        CDQ
        IDIV ECX
        MOV dword ptr [ESP + 024h],EAX
        FILD dword ptr [ESP + 024h]
        FADD qword ptr [sound_bank_clock_00a6c238]
        FSTP qword ptr [sound_bank_clock_00a6c238]
        CALL update_audio_backend_mode_004ef780
        CALL update_audio_channel_mode_004efd30
        PUSH EBX
        CALL reconcile_audio_channel_buffers_004efc90
        ADD ESP,04h
        LEA ECX,[ESP + 018h]
        MOV dword ptr [ESP + 018h],EBX
        CALL retain_audio_voice_reference_00483be0
    L004ef449:
        MOV EAX,dword ptr [audio_registration_tail_00a6c1f4]
        MOV ECX,dword ptr [audio_registration_head_00a6c1f0]
        CMP EAX,ECX
        JZ L004ef4bd
        PUSH EAX
        LEA ECX,[ESP + 01ch]
        CALL assign_audio_voice_reference_004f0000
        PUSH EBX
        LEA ECX,[ESP + 020h]
        CALL initialize_audio_voice_reference_004effe0
        MOV ECX,dword ptr [audio_registration_tail_00a6c1f4]
        LEA EDX,[ESP + 01ch]
        PUSH EDX
        CALL assign_audio_voice_reference_004f0000
        LEA ECX,[ESP + 01ch]
        CALL release_audio_channel_reference_004f0040
        MOV EAX,dword ptr [audio_registration_tail_00a6c1f4]
        LEA EDX,[ESP + 024h]
        PUSH EDX
        MOV ECX,dword ptr [EAX + 04h]
        MOV dword ptr [audio_registration_tail_00a6c1f4],ECX
        MOV ECX,offset audio_registration_lists_00a6bfb8
        CALL registered_audio_list_begin_004efec0
        LEA EAX,[ESP + 018h]
        LEA ECX,[ESP + 024h]
        PUSH EAX
        LEA EDX,[ESP + 024h]
        PUSH ECX
        PUSH EDX
        MOV ECX,offset audio_registration_lists_00a6bfb8
        CALL insert_registered_audio_voice_004efed0
        JMP L004ef449
    L004ef4bd:
        MOV EAX,[audio_root_current_00a6bfe8]
        LEA ECX,[ESP + 010h]
        MOV dword ptr [ESP + 010h],EAX
        CALL retain_audio_root_reference_004f0120
        MOV ECX,dword ptr [audio_current_group_00a6c248]
        MOV dword ptr [ESP + 020h],00h
        MOV dword ptr [ESP + 024h],ECX
        MOV dword ptr [ESP + 01ch],EBX
        MOV EDI,offset audio_root_lists_00a6bf88
    L004ef4ea:
        LEA EDX,[ESP + 014h]
        MOV ECX,EDI
        PUSH EDX
        CALL registered_audio_root_begin_004eff30
        MOV ESI,dword ptr [ESP + 014h]
        MOV EDX,dword ptr [ESP + 010h]
        CMP ESI,EDI
        JZ L004ef5d2
    L004ef506:
        MOV ECX,dword ptr [ESI + 08h]
        LEA EBP,[ESI + 08h]
        CMP ECX,EBX
        JZ L004ef5c3
        CMP dword ptr [ECX + 04h],01h
        JLE L004ef578
        FLD dword ptr [ECX + 0ch]
        FCOMP dword ptr [ESP + 020h]
        FNSTSW AX
        AND EAX,04100h
        JNZ L004ef5c3
        MOV EAX,dword ptr [ECX + 0ch]
        MOV dword ptr [ESP + 020h],EAX
        MOV EAX,ECX
        CMP EDX,EAX
        JZ L004ef56e
        CMP EDX,EBX
        JZ L004ef556
        MOV ESI,dword ptr [EDX + 04h]
        LEA EAX,[EDX + 04h]
        DEC ESI
        MOV ECX,EDX
        MOV EDX,ESI
        MOV dword ptr [EAX],ESI
        CMP EDX,EBX
        JNZ L004ef556
        MOV EDX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EDX]
    L004ef556:
        MOV EAX,dword ptr [EBP]
        LEA ECX,[ESP + 010h]
        MOV dword ptr [ESP + 010h],EAX
        CALL retain_audio_root_reference_004f0120
        MOV EDX,dword ptr [ESP + 010h]
        MOV ESI,dword ptr [ESP + 014h]
    L004ef56e:
        MOV ECX,dword ptr [ESP + 01ch]
        MOV dword ptr [ESP + 024h],ECX
        JMP L004ef5c3
    L004ef578:
        CMP ESI,EDI
        MOV EBP,ESI
        JZ L004ef5b8
        CMP dword ptr [EDI + 08h],EBX
        JZ L004ef5b8
        MOV EBP,dword ptr [ESI + 04h]
        MOV EDX,dword ptr [ESI]
        MOV EAX,EBP
        MOV dword ptr [EDX + 04h],EAX
        MOV ECX,dword ptr [ESI + 04h]
        MOV EDX,dword ptr [ESI]
        MOV dword ptr [ECX],EDX
        LEA ECX,[ESI + 08h]
        MOV dword ptr [ESI + 04h],EBX
        MOV dword ptr [ESI],EBX
        CALL release_audio_root_reference_004f0080
        MOV EAX,dword ptr [EDI + 0ch]
        ADD EAX,060h
        MOV ECX,dword ptr [EAX]
        MOV dword ptr [ESI],ECX
        MOV dword ptr [EAX],ESI
        MOV EAX,dword ptr [EDI + 08h]
        MOV EDX,dword ptr [ESP + 010h]
        DEC EAX
        MOV dword ptr [EDI + 08h],EAX
    L004ef5b8:
        MOV dword ptr [ESP + 014h],EBP
        MOV ESI,dword ptr [EBP]
        MOV dword ptr [ESP + 014h],ESI
    L004ef5c3:
        MOV ESI,dword ptr [ESI + 04h]
        CMP ESI,EDI
        MOV dword ptr [ESP + 014h],ESI
        JNZ L004ef506
    L004ef5d2:
        MOV ESI,dword ptr [ESP + 01ch]
        ADD EDI,010h
        INC ESI
        CMP EDI,offset audio_root_lists_00a6bf88 + 020h
        MOV dword ptr [ESP + 01ch],ESI
        JLE L004ef4ea
        MOV ECX,dword ptr [audio_backend_00a6c244]
        CMP ECX,EBX
        JZ L004ef602
        MOV EDX,dword ptr [ECX]
        LEA EAX,[ESP + 010h]
        PUSH EAX
        CALL dword ptr [EDX + 08h]
        MOV EDX,dword ptr [ESP + 010h]
    L004ef602:
        PUSH ECX
        MOV EAX,ESP
        MOV dword ptr [EAX],EDX
        MOV EAX,dword ptr [ESP + 014h]
        CMP EAX,EBX
        JZ L004ef612
        INC dword ptr [EAX + 04h]
    L004ef612:
        MOV ECX,dword ptr [ESP + 028h]
        PUSH ECX
        CALL process_audio_channels_004eed60
        MOV ECX,dword ptr [audio_backend_00a6c244]
        ADD ESP,08h
        CMP ECX,EBX
        JZ L004ef62e
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 0ch]
    L004ef62e:
        MOV EAX,dword ptr [ESP + 010h]
        CMP EAX,EBX
        JZ L004ef64d
        MOV ESI,dword ptr [EAX + 04h]
        MOV ECX,EAX
        ADD EAX,04h
        DEC ESI
        MOV EDX,ESI
        CMP EDX,EBX
        MOV dword ptr [EAX],ESI
        JNZ L004ef64d
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EAX]
    L004ef64d:
        MOV EAX,dword ptr [ESP + 018h]
        CMP EAX,EBX
        JZ L004ef66c
        MOV ESI,dword ptr [EAX + 04h]
        MOV ECX,EAX
        ADD EAX,04h
        DEC ESI
        MOV EDX,ESI
        CMP EDX,EBX
        MOV dword ptr [EAX],ESI
        JNZ L004ef66c
        MOV EDX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EDX]
    L004ef66c:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,018h
        RET
    }
}

}
