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
__declspec(naked) void __cdecl process_audio_channels_004eed60(std::int32_t, AudioRoot*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0fffffff8h
        SUB ESP,02ch
        PUSH EBX
        PUSH ESI
        PUSH EDI
        CALL task_cpu_rate_005f7fb0
        MOV dword ptr [ESP + 018h],EAX
        MOV EAX,EDX
        AND EDX,07fffffffh
        AND EAX,080000000h
        MOV dword ptr [ESP + 01ch],EDX
        FILD qword ptr [ESP + 018h]
        MOV dword ptr [ESP + 01ch],EAX
        MOV dword ptr [ESP + 018h],00h
        FILD qword ptr [ESP + 018h]
        MOV EAX,[audio_channel_count_00a6c1f8]
        DEC EAX
        FCHS
        FADDP st(1),st(0)
        TEST EAX,EAX
        FDIVR qword ptr [track_constant_006e9808]
        FSTP qword ptr [ESP + 028h]
        JL L004eee96
        LEA ECX,[EAX + EAX*02h]
        LEA EBX,[ECX + ECX*08h]
        ADD EBX,EBX
        SUB EBX,EAX
        ADD EBX,offset audio_channels_00a68880 + 010h
        INC EAX
        MOV dword ptr [ESP + 010h],EAX
    L004eedcb:
        MOV EDX,dword ptr [EBX + 08h]
        LEA ECX,[EBX + 010h]
        PUSH EDX
        CALL limit_audio_priority_list_004f3830
        LEA EAX,[ESP + 0ch]
        MOV ECX,EBX
        PUSH EAX
        CALL active_audio_list_begin_004efea0
        MOV ECX,dword ptr [ESP + 0ch]
        CMP ECX,EBX
        JZ L004eee84
    L004eedef:
        MOV EAX,dword ptr [ECX + 08h]
        TEST EAX,EAX
        JZ L004eee75
        MOV byte ptr [EAX + 01dh],00h
        MOV ECX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [ECX + 08h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 0ch]
        MOV ESI,dword ptr [EAX]
        TEST ESI,ESI
        JZ L004eee71
        MOV EAX,dword ptr [ESI + 04ch]
        TEST EAX,EAX
        JZ L004eee2b
        CMP dword ptr [ESI + 04h],03h
        JGE L004eee24
        MOV ECX,ESI
        CALL audio_voice_time_active_004f0810
        TEST AL,AL
        JZ L004eee47
    L004eee24:
        MOV EAX,dword ptr [ESI + 04ch]
        TEST EAX,EAX
        JNZ L004eee36
    L004eee2b:
        MOV ECX,ESI
        CALL audio_voice_time_active_004f0810
        TEST AL,AL
        JZ L004eee47
    L004eee36:
        MOV ECX,dword ptr [ESI + 04ch]
        MOV EAX,03h
        CMP ECX,EAX
        JNZ L004eee71
        CMP dword ptr [ESI + 04h],EAX
        JGE L004eee71
    L004eee47:
        MOV byte ptr [ESI + 0154h],01h
        MOV EAX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [EAX + 08h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 08h]
        MOV EAX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [EAX + 08h]
        MOV byte ptr [ECX + 01dh],01h
        MOV EDX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [EDX + 08h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 014h]
    L004eee71:
        MOV ECX,dword ptr [ESP + 0ch]
    L004eee75:
        MOV ECX,dword ptr [ECX + 04h]
        CMP ECX,EBX
        MOV dword ptr [ESP + 0ch],ECX
        JNZ L004eedef
    L004eee84:
        MOV EAX,dword ptr [ESP + 010h]
        SUB EBX,035h
        DEC EAX
        MOV dword ptr [ESP + 010h],EAX
        JNZ L004eedcb
    L004eee96:
        MOV AL,[audio_tick_step_ready_00a6c1fc]
        TEST AL,01h
        JNZ L004eeebf
        OR AL,01h
        MOV [audio_tick_step_ready_00a6c1fc],AL
        CALL task_rate_005f7c50
        MOV dword ptr [ESP + 018h],EAX
        FILD dword ptr [ESP + 018h]
        FDIVR dword ptr [track_one_006e97d8]
        FSTP dword ptr [audio_tick_step_00a6c230]
    L004eeebf:
        XOR EDI,EDI
        MOV dword ptr [ESP + 010h],EDI
    L004eeec5:
        MOV EBX,EDI
        LEA ECX,[ESP + 0ch]
        SHL EBX,04h
        ADD EBX,offset audio_registration_lists_00a6bfb8
        PUSH ECX
        MOV ECX,EBX
        CALL registered_audio_list_begin_004efec0
        MOV ESI,dword ptr [ESP + 0ch]
        CMP ESI,EBX
        JZ L004ef0b3
    L004eeee8:
        MOV ECX,dword ptr [ESI + 08h]
        TEST ECX,ECX
        JZ L004ef0a4
        TEST EDI,EDI
        JNZ L004eefeb
        CMP dword ptr [ECX + 04ch],03h
        JNZ L004eef15
        MOV AL,byte ptr [ECX + 0154h]
        TEST AL,AL
        JNZ L004ef00b
        CMP dword ptr [ECX + 04h],01h
        JG L004eef26
    L004eef15:
        CALL audio_voice_time_active_004f0810
        TEST AL,AL
        JZ L004ef007
    L004eef22:
        MOV ESI,dword ptr [ESP + 0ch]
    L004eef26:
        MOV EDX,dword ptr [audio_tick_step_00a6c230]
        MOV ECX,dword ptr [ESI + 08h]
        PUSH EDX
        CALL advance_audio_voice_time_004f0840
        TEST EDI,EDI
        JZ L004eef47
        CMP EDI,03h
        JZ L004eef47
        CMP EDI,dword ptr [EBP + 08h]
        JNZ L004ef0a0
    L004eef47:
        MOV EAX,dword ptr [EBP + 0ch]
        MOV EDX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [EAX + 08h]
        PUSH ECX
        MOV ECX,dword ptr [EDX + 08h]
        CALL update_audio_voice_position_004f0980
        MOV ECX,dword ptr [ESP + 0ch]
        LEA EAX,[EBP + 0ch]
        PUSH EAX
        MOV ECX,dword ptr [ECX + 08h]
        CALL apply_audio_voice_root_004f08a0
        MOV EDX,dword ptr [ESP + 0ch]
        MOV AL,[audio_spatial_selection_00748429]
        TEST AL,AL
        MOV ECX,dword ptr [EDX + 08h]
        MOV ESI,dword ptr [ECX + 038h]
        JZ L004eefa1
        CMP dword ptr [listener_mode_00748430],02h
        JNZ L004eefa1
        MOV EAX,dword ptr [ECX + 014eh]
        TEST EAX,EAX
        JNZ L004eefb4
        MOV DL,byte ptr [ECX + 0152h]
        TEST DL,DL
        JNZ L004eef9d
        MOV EAX,dword ptr [ECX + 014h]
    L004eef9d:
        TEST EAX,EAX
        JNZ L004eefb4
    L004eefa1:
        CALL audio_voice_special_004f0a80
        MOV EDI,dword ptr [ESP + 010h]
        TEST AL,AL
        JZ L004eefb4
        MOV ESI,dword ptr [audio_special_channel_0074842c]
    L004eefb4:
        CMP ESI,dword ptr [audio_channel_count_00a6c1f8]
        JGE L004ef08e
        LEA EAX,[ESI + ESI*02h]
        LEA EAX,[EAX + EAX*08h]
        ADD EAX,EAX
        SUB EAX,ESI
        MOV ECX,dword ptr [EAX + audio_channels_00a68880 + 018h]
        TEST ECX,ECX
        JLE L004ef08e
        MOV ECX,dword ptr [ESP + 0ch]
        ADD ECX,08h
        PUSH ECX
        LEA ECX,[EAX + audio_channels_00a68880 + 020h]
        JMP L004ef09b
    L004eefeb:
        CMP dword ptr [ECX + 04h],01h
        JG L004eef26
        CALL audio_voice_time_active_004f0810
        TEST AL,AL
        JNZ L004eef22
        CMP EDI,03h
        JNZ L004ef036
    L004ef007:
        MOV ESI,dword ptr [ESP + 0ch]
    L004ef00b:
        MOV ECX,dword ptr [audio_completed_head_00a6bf80]
        MOV EDX,dword ptr [audio_completed_tail_00a6bf84]
        MOV EAX,dword ptr [ECX + 04h]
        CMP EAX,EDX
        JZ L004ef03a
        ADD ESI,08h
        PUSH ESI
        CALL assign_audio_voice_reference_004f0000
        MOV ECX,dword ptr [audio_completed_head_00a6bf80]
        MOV EDX,dword ptr [ECX + 04h]
        MOV dword ptr [audio_completed_head_00a6bf80],EDX
    L004ef036:
        MOV ESI,dword ptr [ESP + 0ch]
    L004ef03a:
        CMP ESI,EBX
        MOV EDI,ESI
        JZ L004ef07e
        MOV EAX,dword ptr [EBX + 08h]
        TEST EAX,EAX
        JZ L004ef07e
        MOV EDI,dword ptr [ESI + 04h]
        MOV EAX,dword ptr [ESI]
        MOV ECX,EDI
        MOV dword ptr [EAX + 04h],ECX
        MOV EDX,dword ptr [ESI + 04h]
        MOV EAX,dword ptr [ESI]
        LEA ECX,[ESI + 08h]
        MOV dword ptr [EDX],EAX
        MOV dword ptr [ESI + 04h],00h
        MOV dword ptr [ESI],00h
        CALL release_audio_channel_reference_004f0040
        MOV EAX,dword ptr [EBX + 0ch]
        ADD EAX,03000h
        MOV ECX,dword ptr [EAX]
        MOV dword ptr [ESI],ECX
        MOV dword ptr [EAX],ESI
        DEC dword ptr [EBX + 08h]
    L004ef07e:
        MOV dword ptr [ESP + 0ch],EDI
        MOV ESI,dword ptr [EDI]
        MOV EDI,dword ptr [ESP + 010h]
        MOV dword ptr [ESP + 0ch],ESI
        JMP L004ef0a4
    L004ef08e:
        MOV EDX,dword ptr [ESP + 0ch]
        MOV ECX,offset audio_channels_00a68880 + 020h
        ADD EDX,08h
        PUSH EDX
    L004ef09b:
        CALL insert_audio_priority_voice_004f38a0
    L004ef0a0:
        MOV ESI,dword ptr [ESP + 0ch]
    L004ef0a4:
        MOV ESI,dword ptr [ESI + 04h]
        CMP ESI,EBX
        MOV dword ptr [ESP + 0ch],ESI
        JNZ L004eeee8
    L004ef0b3:
        INC EDI
        CMP EDI,02h
        MOV dword ptr [ESP + 010h],EDI
        JLE L004eeec5
        MOV EDX,dword ptr [audio_channel_count_00a6c1f8]
        LEA EAX,[EDX + -01h]
        TEST EAX,EAX
        JL L004ef17d
        LEA ECX,[EAX + EAX*02h]
        LEA ECX,[ECX + ECX*08h]
        ADD ECX,ECX
        SUB ECX,EAX
        INC EAX
        MOV dword ptr [ESP + 0ch],ECX
        MOV dword ptr [ESP + 018h],EAX
    L004ef0e5:
        MOV EAX,dword ptr [ESP + 0ch]
        MOV EBX,dword ptr [EAX + audio_channels_00a68880 + 014h]
        LEA EAX,[EAX + audio_channels_00a68880 + 010h]
        CMP EBX,EAX
        JZ L004ef163
    L004ef0f9:
        MOV ECX,dword ptr [EBX + 08h]
        TEST ECX,ECX
        JZ L004ef152
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 0ch]
        MOV EDI,dword ptr [EAX]
        TEST EDI,EDI
        JZ L004ef152
        MOV EAX,dword ptr [ESP + 0ch]
        LEA ECX,[ESP + 010h]
        PUSH ECX
        LEA ESI,[EAX + audio_channels_00a68880 + 020h]
        MOV ECX,ESI
        CALL pending_audio_list_begin_004efeb0
        MOV EAX,dword ptr [ESP + 010h]
        CMP EAX,ESI
        JZ L004ef14a
    L004ef129:
        CMP dword ptr [EAX + 08h],EDI
        JZ L004ef139
        MOV EAX,dword ptr [EAX + 04h]
        CMP EAX,ESI
        MOV dword ptr [ESP + 010h],EAX
        JNZ L004ef129
    L004ef139:
        CMP EAX,ESI
        JZ L004ef14a
        ADD EAX,08h
        MOV ECX,ESI
        PUSH EAX
        CALL remove_audio_priority_voice_004f3ab0
        JMP L004ef152
    L004ef14a:
        MOV ECX,dword ptr [EBX + 08h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 08h]
    L004ef152:
        MOV EAX,dword ptr [ESP + 0ch]
        MOV EBX,dword ptr [EBX + 04h]
        LEA EAX,[EAX + audio_channels_00a68880 + 010h]
        CMP EBX,EAX
        JNZ L004ef0f9
    L004ef163:
        MOV ECX,dword ptr [ESP + 0ch]
        MOV EAX,dword ptr [ESP + 018h]
        SUB ECX,035h
        DEC EAX
        MOV dword ptr [ESP + 0ch],ECX
        MOV dword ptr [ESP + 018h],EAX
        JNZ L004ef0e5
    L004ef17d:
        MOV ECX,dword ptr [audio_channel_count_00a6c1f8]
        LEA EAX,[ECX + -01h]
        TEST EAX,EAX
        JL L004ef3c3
        LEA ECX,[EAX + EAX*02h]
        LEA ECX,[ECX + ECX*08h]
        ADD ECX,ECX
        SUB ECX,EAX
        INC EAX
        MOV dword ptr [ESP + 0ch],ECX
        MOV dword ptr [ESP + 018h],EAX
    L004ef1a1:
        MOV EDX,dword ptr [ESP + 0ch]
        MOV ESI,dword ptr [EDX + audio_channels_00a68880 + 014h]
        MOV EDI,dword ptr [EDX + audio_channels_00a68880 + 028h]
        LEA EAX,[EDX + audio_channels_00a68880 + 010h]
        CMP ESI,EAX
        JZ L004ef1eb
        MOV EBX,EDX
    L004ef1bd:
        TEST EDI,EDI
        JZ L004ef1eb
        MOV ECX,dword ptr [ESI + 08h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 0ch]
        CMP dword ptr [EAX],00h
        JNZ L004ef1de
        MOV ECX,dword ptr [ESI + 08h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 014h]
        MOV EAX,dword ptr [ESI + 08h]
        DEC EDI
        MOV byte ptr [EAX + 01dh],01h
    L004ef1de:
        MOV ESI,dword ptr [ESI + 04h]
        LEA EAX,[EBX + audio_channels_00a68880 + 010h]
        CMP ESI,EAX
        JNZ L004ef1bd
    L004ef1eb:
        MOV AL,[audio_poll_buffers_00a6c234]
        TEST AL,AL
        JZ L004ef282
        MOV ECX,dword ptr [ESP + 0ch]
        MOV dword ptr [ESP + 010h],00h
        MOV dword ptr [ESP + 014h],00h
        MOV EDI,dword ptr [ECX + audio_channels_00a68880 + 014h]
        LEA EBX,[ECX + audio_channels_00a68880 + 010h]
        CMP EDI,EBX
        JZ L004ef282
    L004ef21c:
        CALL rdtsc_005cfcfc
        MOV ECX,dword ptr [EDI + 08h]
        MOV dword ptr [ESP + 034h],EDX
        MOV ESI,EAX
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 018h]
        CALL rdtsc_005cfcfc
        LEA EAX,[EAX + EAX*04h]
        MOV dword ptr [ESP + 024h],00h
        LEA EAX,[EAX + EAX*04h]
        LEA EAX,[EAX + EAX*04h]
        SHL EAX,03h
        MOV ECX,EAX
        LEA EAX,[ESI + ESI*04h]
        LEA EAX,[EAX + EAX*04h]
        LEA EDX,[EAX + EAX*04h]
        SHL EDX,03h
        SUB ECX,EDX
        MOV dword ptr [ESP + 020h],ECX
        FILD qword ptr [ESP + 020h]
        FMUL qword ptr [ESP + 028h]
        FADD qword ptr [ESP + 010h]
        FST qword ptr [ESP + 010h]
        FCOMP qword ptr [audio_poll_limit_006ecfd0]
        FNSTSW AX
        AND EAX,04100h
        JZ L004ef282
        MOV EDI,dword ptr [EDI + 04h]
        CMP EDI,EBX
        JNZ L004ef21c
    L004ef282:
        MOV EAX,dword ptr [ESP + 0ch]
        MOV ESI,dword ptr [EAX + audio_channels_00a68880 + 014h]
        LEA EBX,[EAX + audio_channels_00a68880 + 010h]
        CMP ESI,EBX
        JZ L004ef345
    L004ef29a:
        MOV ECX,dword ptr [ESI + 08h]
        TEST ECX,ECX
        JZ L004ef330
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 0ch]
        CMP dword ptr [EAX],00h
        JNZ L004ef301
        MOV EAX,dword ptr [EBX + 018h]
        TEST EAX,EAX
        JZ L004ef301
        MOV EBX,dword ptr [ESP + 0ch]
        MOV EAX,dword ptr [EBX + audio_channels_00a68880 + 024h]
        LEA EBX,[EBX + audio_channels_00a68880 + 020h]
        CMP EAX,EBX
        JZ L004ef301
        MOV ECX,dword ptr [ESI + 08h]
        LEA EDI,[EAX + 08h]
        PUSH EDI
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 04h]
        MOV ECX,dword ptr [ESI + 08h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 014h]
        PUSH EDI
        MOV ECX,EBX
        CALL remove_audio_priority_voice_004f3ab0
        MOV EAX,dword ptr [EBP + 0ch]
        MOV EDI,dword ptr [EDI]
        MOV ECX,dword ptr [EAX + 08h]
        PUSH ECX
        MOV ECX,EDI
        CALL update_audio_voice_position_004f0980
        LEA EDX,[EBP + 0ch]
        MOV ECX,EDI
        PUSH EDX
        CALL apply_audio_voice_root_004f08a0
    L004ef301:
        MOV ECX,dword ptr [ESI + 08h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 0ch]
        MOV EDI,dword ptr [EAX]
        TEST EDI,EDI
        JZ L004ef328
        MOV AL,byte ptr [EDI + 0156h]
        TEST AL,AL
        JZ L004ef328
        MOV ECX,dword ptr [ESI + 08h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 014h]
        MOV byte ptr [EDI + 0156h],00h
    L004ef328:
        MOV ECX,dword ptr [ESI + 08h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 010h]
    L004ef330:
        MOV ECX,dword ptr [ESP + 0ch]
        MOV ESI,dword ptr [ESI + 04h]
        LEA EBX,[ECX + audio_channels_00a68880 + 010h]
        CMP ESI,EBX
        JNZ L004ef29a
    L004ef345:
        MOV ESI,dword ptr [EBX + 014h]
        LEA EDI,[EBX + 010h]
        CMP ESI,EDI
        JZ L004ef3a9
    L004ef34f:
        CMP ESI,EDI
        MOV EBX,ESI
        JZ L004ef3a3
        MOV EAX,dword ptr [EDI + 08h]
        TEST EAX,EAX
        JZ L004ef3a3
        MOV EBX,dword ptr [ESI + 04h]
        MOV EDX,dword ptr [ESI]
        MOV EAX,EBX
        MOV dword ptr [EDX + 04h],EAX
        MOV ECX,dword ptr [ESI + 04h]
        MOV EDX,dword ptr [ESI]
        MOV dword ptr [ECX],EDX
        MOV dword ptr [ESI + 04h],00h
        MOV dword ptr [ESI],00h
        MOV ECX,dword ptr [ESI + 08h]
        TEST ECX,ECX
        JZ L004ef390
        MOV EAX,dword ptr [ECX + 04h]
        DEC EAX
        MOV dword ptr [ECX + 04h],EAX
        JNZ L004ef390
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EAX]
    L004ef390:
        MOV EAX,dword ptr [EDI + 0ch]
        ADD EAX,03018h
        MOV ECX,dword ptr [EAX + 04h]
        MOV dword ptr [ECX],ESI
        MOV dword ptr [EAX + 04h],ESI
        DEC dword ptr [EDI + 08h]
    L004ef3a3:
        CMP EBX,EDI
        MOV ESI,EBX
        JNZ L004ef34f
    L004ef3a9:
        MOV ECX,dword ptr [ESP + 0ch]
        MOV EAX,dword ptr [ESP + 018h]
        SUB ECX,035h
        DEC EAX
        MOV dword ptr [ESP + 0ch],ECX
        MOV dword ptr [ESP + 018h],EAX
        JNZ L004ef1a1
    L004ef3c3:
        MOV EAX,dword ptr [EBP + 0ch]
        TEST EAX,EAX
        JZ L004ef3e1
        MOV ESI,dword ptr [EAX + 04h]
        MOV ECX,EAX
        ADD EAX,04h
        DEC ESI
        MOV EDX,ESI
        TEST EDX,EDX
        MOV dword ptr [EAX],ESI
        JNZ L004ef3e1
        MOV EDX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EDX]
    L004ef3e1:
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}
