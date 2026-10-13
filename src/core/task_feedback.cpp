#include "task_feedback.h"
#include "../network/communication.h"

namespace nr2003::core {

using nr2003::network::primary_context_005c2d50;
using nr2003::network::context_mode_005c2d20;
using nr2003::network::task_rate_005f7c50;
static const float feedback_window = 60.0f;
static const float feedback_gain = -0.01f;
static const float feedback_derivative = 0.3f;

// NR2003.exe 0x005F7780. Keep the original x87 intermediates and stores.
__declspec(naked) void __cdecl service_tasks_005f7780(bool, bool) {
    __asm {
        PUSH ECX
        PUSH EBX
        MOV BL,byte ptr [ESP + 010h]
        TEST BL,BL
        PUSH ESI
        JZ feedback_005f779b
        MOV EAX,[task_signals_007559b8 + 034h]
        TEST EAX,EAX
        JZ feedback_005f779b
        MOV EAX,[task_signals_007559b8 + 034h]
        CALL EAX
    feedback_005f779b:
        MOV AL,byte ptr [ESP + 010h]
        TEST AL,AL
        JZ feedback_005f77b4
        MOV EAX,[task_signals_007559b8 + 044h]
        TEST EAX,EAX
        JZ feedback_005f77b4
        MOV ECX,dword ptr [task_signals_007559b8 + 044h]
        CALL ECX
    feedback_005f77b4:
        TEST BL,BL
        JZ feedback_005f78e4
        MOV EAX,[task_signals_007559b8 + 038h]
        TEST EAX,EAX
        JZ feedback_005f77cd
        MOV EDX,dword ptr [task_signals_007559b8 + 038h]
        CALL EDX
    feedback_005f77cd:
        call advance_server_signal_005f7940
        MOV EAX,[task_signals_007559b8 + 03ch]
        TEST EAX,EAX
        JZ feedback_005f77e2
        MOV EAX,[task_signals_007559b8 + 03ch]
        CALL EAX
    feedback_005f77e2:
        MOV EAX,[task_signals_007559b8 + 040h]
        TEST EAX,EAX
        JZ feedback_005f77f3
        MOV ECX,dword ptr [task_signals_007559b8 + 040h]
        CALL ECX
    feedback_005f77f3:
        MOV EDX,dword ptr [task_signals_007559b8 + 030h]
        CALL EDX
        MOV ESI,EAX
        MOV dword ptr [ESP + 08h],ESI
        call primary_context_005c2d50
        TEST EAX,EAX
        JZ feedback_005f78c2
        PUSH EAX
        call context_mode_005c2d20
        ADD ESP,04h
        CMP EAX,01h
        JZ feedback_005f78c2
        call task_rate_005f7c50
        MOV dword ptr [ESP + 014h],EAX
        FILD dword ptr [ESP + 014h]
        // Preserve the original DC C0 form of FADD ST(0), ST(0).
        _emit 0DCh
        _emit 0C0h
        FDIVR dword ptr [feedback_count_00f7213c]
        FSTP dword ptr [ESP + 014h]
        call task_rate_005f7c50
        MOV dword ptr [ESP + 010h],EAX
        MOV EAX,dword ptr [ESP + 014h]
        FILD dword ptr [ESP + 010h]
        FMUL dword ptr [feedback_window]
        FDIVR dword ptr [feedback_rate_00f72140]
        FLD dword ptr [feedback_count_00f7213c]
        FSUB dword ptr [ESP + 014h]
        FIADD dword ptr [ESP + 08h]
        FSTP dword ptr [feedback_count_00f7213c]
        FLD dword ptr [feedback_rate_00f72140]
        FSUB st(0),st(1)
        FLD dword ptr [task_signals_007559b8]
        FADD st(0),st(1)
        FSTP dword ptr [feedback_rate_00f72140]
        FSTP st(0)
        FLD dword ptr [ESP + 014h]
        FMUL dword ptr [feedback_gain]
        FLD dword ptr [ESP + 014h]
        FSUB dword ptr [feedback_previous_00f72150]
        MOV [feedback_previous_00f72150],EAX
        FMUL dword ptr [feedback_derivative]
        FSUBP st(1),st(0)
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 010h]
        MOV ECX,dword ptr [ESP + 010h]
        PUSH ECX
        FSTP st(0)
        call set_task_rate_adjust_005f7b30
        ADD ESP,04h
        POP ESI
        POP EBX
        ADD ESP,04h
        JMP advance_background_signal_005f78f0
    feedback_005f78c2:
        PUSH 03f800000h
        call set_task_rate_adjust_005f7b30
        ADD ESP,04h
        TEST ESI,ESI
        JG feedback_005f78e4
        JGE feedback_005f78da
        call advance_background_signal_005f78f0
    feedback_005f78da:
        POP ESI
        POP EBX
        ADD ESP,04h
        JMP advance_background_signal_005f78f0
    feedback_005f78e4:
        POP ESI
        POP EBX
        POP ECX
        RET
    }
}

}

