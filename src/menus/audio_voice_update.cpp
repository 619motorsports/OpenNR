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
__declspec(naked) std::uint32_t __fastcall audio_voice_time_active_004f0810(void*) {
    __asm {
        FLD dword ptr [ECX + 018h]
        FCOMP dword ptr [audio_voice_duration_sentinel_006f3a2c]
        FNSTSW AX
        TEST AH,044h
        JNP L004f0833
        FLD dword ptr [ECX + 01ch]
        FCOMP dword ptr [ECX + 018h]
        FNSTSW AX
        TEST AH,05h
        JP L004f0833
        MOV EAX,01h
        RET
    L004f0833:
        XOR EAX,EAX
        RET
    }
}

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) void __fastcall advance_audio_voice_time_004f0840(void*, void*, float) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV AL,byte ptr [ESI + 0155h]
        TEST AL,AL
        JNZ L004f0890
        FLD dword ptr [ESP + 08h]
        FADD dword ptr [ESI + 01ch]
        FST dword ptr [ESI + 01ch]
        FLD dword ptr [ESI + 018h]
        FCOMP dword ptr [audio_voice_duration_sentinel_006f3a2c]
        FNSTSW AX
        TEST AH,044h
        JNP L004f088e
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ L004f088e
        FCOMP dword ptr [ESI + 018h]
        FNSTSW AX
        AND EAX,0100h
        JNZ L004f0890
        MOV EAX,dword ptr [ESI + 010h]
        PUSH EAX
        CALL ECX
        ADD ESP,04h
        MOV dword ptr [ESI + 0ch],00h
        POP ESI
        RET 04h
    L004f088e:
        FSTP st(0)
    L004f0890:
        POP ESI
        RET 04h
    }
}

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) void __fastcall apply_audio_voice_root_004f08a0(void*, void*, AudioRoot* const*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [EAX]
        TEST ECX,ECX
        JZ L004f08fd
        TEST ESI,ESI
        MOV dword ptr [ESP + 08h],ESI
        JZ L004f08b8
        INC dword ptr [ESI + 04h]
    L004f08b8:
        LEA EDX,[ESP + 08h]
        PUSH EDX
        CALL dispatch_audio_root_voice_004f3470
        MOV EAX,dword ptr [ESP + 08h]
        TEST EAX,EAX
        JZ L004f08df
        MOV EDX,dword ptr [EAX + 04h]
        MOV ECX,EAX
        ADD EAX,04h
        DEC EDX
        TEST EDX,EDX
        MOV dword ptr [EAX],EDX
        JNZ L004f08df
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EAX]
    L004f08df:
        MOV ECX,dword ptr [ESI + 08h]
        TEST ECX,ECX
        JZ L004f08f2
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 020h]
        FSTP dword ptr [ESI + 030h]
        POP ESI
        RET 04h
    L004f08f2:
        MOV dword ptr [ESI + 030h],00h
        POP ESI
        RET 04h
    L004f08fd:
        MOV dword ptr [ESI + 02ch],00h
        MOV dword ptr [ESI + 03ch],00h
        MOV dword ptr [ESI + 030h],03f800000h
        POP ESI
        RET 04h
    }
}

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) void __fastcall update_audio_voice_position_004f0980(void*, void*, const float*) {
    __asm {
        SUB ESP,08h
        PUSH EBX
        PUSH EBP
        MOV EBP,ECX
        PUSH ESI
        PUSH EDI
        MOV AL,byte ptr [EBP + 050h]
        TEST AL,AL
        JZ L004f0a69
        MOV AL,byte ptr [EBP + 051h]
        LEA EBX,[EBP + 0f6h]
        TEST AL,AL
        MOV ECX,016h
        MOV EDI,EBX
        JZ L004f0a0c
        LEA ESI,[EBP + 05eh]
        LEA EAX,[EBP + 052h]
        REP MOVSD
        LEA ECX,[EBP + 0b6h]
        PUSH EAX
        PUSH ECX
        PUSH EBX
        CALL transform_audio_voice_vector_005f6d20
        LEA EAX,[EBP + 05eh]
        ADD ESP,0ch
        MOV dword ptr [ESP + 01ch],EAX
        MOV dword ptr [ESP + 010h],EBX
        MOV dword ptr [ESP + 014h],EBX
        MOV EAX,dword ptr [ESP + 014h]
        MOV EBX,dword ptr [ESP + 010h]
        MOV ECX,dword ptr [ESP + 01ch]
        FLD dword ptr [EBX]
        FADD dword ptr [ECX]
        FLD dword ptr [EBX + 04h]
        FADD dword ptr [ECX + 04h]
        FLD dword ptr [EBX + 08h]
        FADD dword ptr [ECX + 08h]
        FXCH st(2)
        FSTP dword ptr [EAX]
        FSTP dword ptr [EAX + 04h]
        FSTP dword ptr [EAX + 08h]
        LEA EAX,[EBP + 0f6h]
        POP EDI
        MOV dword ptr [EBP + 014eh],EAX
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,08h
        RET 04h
    L004f0a0c:
        MOV EAX,dword ptr [ESP + 01ch]
        LEA EDX,[EBP + 052h]
        MOV ESI,EAX
        ADD EAX,058h
        PUSH EDX
        PUSH EAX
        REP MOVSD
        PUSH EBX
        CALL transform_audio_voice_vector_005f6d20
        ADD ESP,0ch
        MOV dword ptr [ESP + 014h],EBX
        MOV dword ptr [ESP + 010h],EBX
        MOV EAX,dword ptr [ESP + 010h]
        MOV EBX,dword ptr [ESP + 014h]
        MOV ECX,dword ptr [ESP + 01ch]
        FLD dword ptr [EBX]
        FADD dword ptr [ECX]
        FLD dword ptr [EBX + 04h]
        FADD dword ptr [ECX + 04h]
        FLD dword ptr [EBX + 08h]
        FADD dword ptr [ECX + 08h]
        FXCH st(2)
        FSTP dword ptr [EAX]
        FSTP dword ptr [EAX + 04h]
        FSTP dword ptr [EAX + 08h]
        LEA EAX,[EBP + 0f6h]
        POP EDI
        MOV dword ptr [EBP + 014eh],EAX
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,08h
        RET 04h
    L004f0a69:
        POP EDI
        MOV dword ptr [EBP + 014eh],00h
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,08h
        RET 04h
    }
}

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) std::uint32_t __fastcall audio_voice_special_004f0a80(void*) {
    __asm {
        MOV ECX,dword ptr [ECX + 08h]
        TEST ECX,ECX
        JZ L004f0a8c
        MOV EAX,dword ptr [ECX]
        JMP dword ptr [EAX + 024h]
    L004f0a8c:
        XOR AL,AL
        RET
    }
}

}
