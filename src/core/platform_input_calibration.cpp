#include "platform_input.h"
#include "task_clock_math.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_initialization.h"

namespace nr2003::core {
using nr::physics::track_edge_constant_006ea668;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006ea4b0;
using nr::physics::track_zero_006ea454;

// NR2003.exe 005D0A40, 649 bytes. Live x87 values cross the original conversion calls.
// The emitted pairs retain the original alternate FADD ST0 encoding.
__declspec(naked) void __cdecl input_calibrate_axis_005d0a40(std::int32_t) {
    __asm {
        SUB ESP,0x8
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ESI*0x4 + input_minimum_00f5d210]
        MOV ECX,dword ptr [ESI*0x4 + input_maximum_00f5d2d0]
        SUB ECX,EAX
        MOV dword ptr [ESP + 0x8],EAX
        MOV dword ptr [ESP + 0x10],ECX
        FILD dword ptr [ESP + 0x10]
        FMUL qword ptr [input_calibration_margin_006f85a0]
        FIADD dword ptr [ESP + 0x8]
        FADD qword ptr [track_edge_constant_006ea668]
        CALL ftol_006c5018
        MOV dword ptr [ESP + 0x10],EAX
        MOV dword ptr [ESI*0x4 + input_low_limit_00f5d250],EAX
        FILD dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ESI*0x4 + input_maximum_00f5d2d0]
        MOV ECX,dword ptr [ESI*0x4 + input_minimum_00f5d210]
        FILD dword ptr [ESI*0x4 + input_center_00f5d290]
        MOV dword ptr [ESP + 0x10],EAX
        SUB EAX,ECX
        FILD dword ptr [ESP + 0x10]
        MOV dword ptr [ESP + 0x10],EAX
        FADD qword ptr [track_edge_constant_006ea668]
        FILD dword ptr [ESP + 0x10]
        FMUL qword ptr [input_calibration_margin_006f85a0]
        FSUBP st(1), st(0)
        CALL ftol_006c5018
        MOV dword ptr [ESP + 0x10],EAX
        MOV dword ptr [ESI*0x4 + input_high_limit_00f5d310],EAX
        FILD dword ptr [ESP + 0x10]
        FST dword ptr [ESP + 0x10]
        FSUBR st(0),st(1)
        FSTP dword ptr [ESP + 0x8]
        FLD st(0)
        FSUB st(0),st(2)
        FSTP dword ptr [ESP + 0x4]
        FLD st(1)
        FSUB dword ptr [ESP + 0x10]
        FMUL dword ptr [ESP + 0x4]
        FMUL dword ptr [ESP + 0x8]
        FCOM dword ptr [track_one_006e97d8]
        FNSTSW AX
        TEST AH,0x5
        JP L005d0b06
        FSTP st(0)
        FLD dword ptr [track_one_006e97d8]
    L005d0b06:
        FDIVR dword ptr [track_one_006e97d8]
        FLD st(1)
        _emit 0xdc
        _emit 0xc0
        FSUB st(0),st(3)
        FSUB dword ptr [ESP + 0x10]
        FMUL st(0), st(1)
        FSTP dword ptr [ESI*0x4 + input_quadratic_00f5d354]
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [ESP + 0x10]
        FLD st(3)
        FMUL st(0), st(4)
        FLD st(0)
        FADD st(0),st(2)
        FLD st(4)
        FMUL st(0), st(5)
        _emit 0xdc
        _emit 0xc0
        FSUBP st(1), st(0)
        FMUL st(0), st(3)
        FSTP dword ptr [ESI*0x4 + input_linear_00f5d394]
        FLD dword ptr [ESP + 0x10]
        FADD st(0),st(5)
        FMUL st(0), st(4)
        FSUB st(0),st(1)
        FSUB st(0),st(2)
        FMUL st(0), st(3)
        FMUL st(0), st(4)
        FSTP dword ptr [ESI*0x4 + input_constant_00f5d3d4]
        FSTP st(0)
        FSTP st(0)
        FSTP st(0)
        FSTP st(0)
        FLD dword ptr [ESI*0x4 + input_quadratic_00f5d354]
        FLD st(1)
        FMULP st(1), st(0)
        _emit 0xdc
        _emit 0xc0
        FADD dword ptr [ESI*0x4 + input_linear_00f5d394]
        FCOMP qword ptr [track_constant_006ea4b0]
        FNSTSW AX
        TEST AH,0x5
        JNP L005d0bc8
        FLD dword ptr [ESI*0x4 + input_quadratic_00f5d354]
        FMUL dword ptr [ESP + 0x10]
        _emit 0xdc
        _emit 0xc0
        FADD dword ptr [ESI*0x4 + input_linear_00f5d394]
        FCOMP qword ptr [track_constant_006ea4b0]
        FNSTSW AX
        TEST AH,0x5
        JNP L005d0bc8
        MOV EAX,[input_curve_mask_00f5d350]
        MOV EDX,0x1
        MOV ECX,ESI
        PUSH ESI
        SHL EDX,CL
        FSTP st(0)
        NOT EDX
        AND EAX,EDX
        MOV [input_curve_mask_00f5d350],EAX
        CALL input_update_axis_005d04d0
        ADD ESP,0x4
        POP ESI
        ADD ESP,0x8
        RET
    L005d0bc8:
        FLD dword ptr [ESP + 0x4]
        FLD dword ptr [ESP + 0x8]
        FLD st(1)
        FMUL st(0), st(2)
        FLD st(1)
        FMUL st(0), st(2)
        MOV EAX,0x1
        MOV ECX,ESI
        SHL EAX,CL
        MOV ECX,dword ptr [input_curve_mask_00f5d350]
        FCOMPP
        OR ECX,EAX
        MOV dword ptr [input_curve_mask_00f5d350],ECX
        FNSTSW AX
        AND EAX,0x4100
        MOV EAX,dword ptr [ESI*0x4 + input_center_00f5d290]
        FSTP st(0)
        FSTP st(0)
        MOV dword ptr [ESP + 0x4],EAX
        JNZ L005d0c42
        MOV ECX,dword ptr [ESI*0x4 + input_maximum_00f5d2d0]
        SUB ECX,EAX
        FSTP st(0)
        MOV dword ptr [ESP + 0x8],ECX
        FILD dword ptr [ESP + 0x8]
        FMUL qword ptr [input_calibration_margin_006f85a0]
        FIADD dword ptr [ESP + 0x4]
        FADD qword ptr [track_edge_constant_006ea668]
        CALL ftol_006c5018
        MOV dword ptr [ESP + 0x8],EAX
        MOV dword ptr [ESI*0x4 + input_low_limit_00f5d250],EAX
        FILD dword ptr [ESP + 0x8]
        JMP L005d0c7b
    L005d0c42:
        FILD dword ptr [ESP + 0x4]
        SUB EAX,dword ptr [ESI*0x4 + input_minimum_00f5d210]
        FADD qword ptr [track_edge_constant_006ea668]
        MOV dword ptr [ESP + 0x10],EAX
        FILD dword ptr [ESP + 0x10]
        FMUL qword ptr [input_calibration_margin_006f85a0]
        FSUBP st(1), st(0)
        CALL ftol_006c5018
        MOV dword ptr [ESP + 0x10],EAX
        MOV dword ptr [ESI*0x4 + input_high_limit_00f5d310],EAX
        FILD dword ptr [ESP + 0x10]
        FSTP dword ptr [ESP + 0x10]
    L005d0c7b:
        FLD dword ptr [ESP + 0x10]
        FCOMP
        FNSTSW AX
        TEST AH,0x41
        JP L005d0c90
        FLD dword ptr [track_zero_006ea454]
        JMP L005d0c9c
    L005d0c90:
        FLD dword ptr [ESP + 0x10]
        FSUB st(0),st(1)
        FDIVR dword ptr [track_one_006e97d8]
    L005d0c9c:
        MOV dword ptr [ESI*0x4 + input_quadratic_00f5d354],0x0
        PUSH ESI
        FST dword ptr [ESI*0x4 + input_linear_00f5d394]
        FMUL st(0), st(1)
        FCHS
        FSTP dword ptr [ESI*0x4 + input_constant_00f5d3d4]
        FSTP st(0)
        CALL input_update_axis_005d04d0
        ADD ESP,0x4
        POP ESI
        ADD ESP,0x8
        RET
    }
}

}

