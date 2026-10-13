#include "coefficient_table.h"
#include "model_wear.h"
#include "damage_update.h"

namespace nr::physics {

static const float wear_speed_threshold = 0.12408f;
static const float zero = 0.0f;
static const float one = 1.0f;
static const float history_step = 0.2f;
static const auto lap_count_method = &ModelLapRecords::lap_count_005443c0;
static const auto lap_flag_method = &ModelLapFlags::lap_flag_005438c0;
static_assert(sizeof(lap_count_method) == 4 && sizeof(lap_flag_method) == 4);

// NR2003.exe 0x0052F430 through 0x0052F761.
__declspec(naked) void __cdecl update_model_wear_0052f430() {
    __asm {
        SUB ESP,028h
        LEA EAX,[ESP + 04h]
        MOV dword ptr [ESP + 04h],00h
        PUSH EAX
        call next_enabled_model_004f5f70
        ADD ESP,04h
        TEST AL,AL
        JZ wear_0052f75e
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
    wear_0052f454:
        MOV ECX,dword ptr [ESP + 014h]
        MOV AL,byte ptr [ECX + 059bh]
        TEST AL,AL
        JZ wear_0052f745
        call model_time_00509a20
        MOV EAX,dword ptr [ESP + 014h]
        FLD st(0)
        FSUB dword ptr [EAX + 01caah]
        FSTP dword ptr [ESP + 018h]
        FSTP dword ptr [EAX + 01caah]
        MOV ECX,dword ptr [ESP + 014h]
        FLD dword ptr [ECX + 01862h]
        FCOMP dword ptr wear_speed_threshold
        FNSTSW AX
        AND EAX,04100h
        JNZ wear_0052f4dd
        FLD dword ptr [ECX + 01972h]
        FCOMP dword ptr zero
        FNSTSW AX
        AND EAX,04100h
        JNZ wear_0052f4dd
        FLD dword ptr [ECX + 01992h]
        FLD dword ptr [ECX + 0199eh]
        FLD dword ptr [ECX + 01972h]
        FLD st(1)
        FMUL st(0),st(2)
        FLD st(3)
        FMUL st(0),st(4)
        FADDP st(1),st(0)
        FLD st(1)
        FMUL st(0),st(2)
        FDIVP st(1),st(0)
        FSTP dword ptr [ESP + 01ch]
        FSTP st(0)
        FSTP st(0)
        FSTP st(0)
        JMP wear_0052f4e5
    wear_0052f4dd:
        MOV dword ptr [ESP + 01ch],00h
    wear_0052f4e5:
        call track_tire_wear_value_00510080
        MOV EDX,dword ptr [ESP + 014h]
        FMUL dword ptr [EDX + 01872h]
        FMUL dword ptr [coefficient_records_0074aa70 + 0508h]
        FMUL dword ptr [ESP + 01ch]
        FMUL dword ptr [ESP + 018h]
        FSTP dword ptr [ESP + 018h]
        call race_mode_005099b0
        CMP EAX,05h
        JZ wear_0052f534
        call race_configuration_00544bf0
        MOV EAX,dword ptr [EAX + 050h]
        MOV dword ptr [ESP + 024h],00h
        AND EAX,03h
        INC EAX
        MOV dword ptr [ESP + 020h],EAX
        FILD qword ptr [ESP + 020h]
        FMUL dword ptr [ESP + 018h]
        FSTP dword ptr [ESP + 018h]
    wear_0052f534:
        call race_configuration_00544bf0
        TEST dword ptr [EAX + 04ch],02000000h
        JZ wear_0052f54e
        FLD dword ptr [coefficient_records_0074aa70 + 0760h]
        FMUL dword ptr [ESP + 018h]
        JMP wear_0052f552
    wear_0052f54e:
        FLD dword ptr [ESP + 018h]
    wear_0052f552:
        FLD dword ptr [coefficient_records_0074aa70 + 06e8h]
        FMUL st(0),st(1)
        MOV ECX,dword ptr [ESP + 014h]
        XOR ESI,ESI
        FST dword ptr [ESP + 030h]
        FSTP dword ptr [ESP + 028h]
        FMUL dword ptr [coefficient_records_0074aa70 + 0700h]
        FST dword ptr [ESP + 034h]
        FSTP dword ptr [ESP + 02ch]
    wear_0052f576:
        MOV EAX,dword ptr [ECX + ESI*04h + 01ceah]
        CMP EAX,01h
        JZ wear_0052f586
        TEST EAX,EAX
        JNZ wear_0052f5d2
    wear_0052f586:
        FLD dword ptr [ESP + ESI*04h + 028h]
        FADD dword ptr [ECX + ESI*04h + 01caeh]
        LEA EAX,[ECX + ESI*04h + 01caeh]
        FSTP dword ptr [EAX]
        MOV ECX,dword ptr [ESP + 014h]
        FLD dword ptr [ECX + ESI*04h + 01caeh]
        FCOMP dword ptr one
        FNSTSW AX
        AND EAX,04100h
        JNZ wear_0052f5c3
        MOV dword ptr [ECX + ESI*04h + 01caeh],03f800000h
        MOV ECX,dword ptr [ESP + 014h]
    wear_0052f5c3:
        MOV dword ptr [ECX + ESI*04h + 01ceah],01h
        MOV ECX,dword ptr [ESP + 014h]
    wear_0052f5d2:
        INC ESI
        CMP ESI,04h
        JL wear_0052f576
        MOV EDI,dword ptr [ECX + 05b2h]
        call model_interface_00538ab0
        MOV EDX,dword ptr [EAX]
        PUSH EDI
        MOV ECX,EAX
        CALL dword ptr [EDX + 030h]
        MOV ECX,EAX
        call dword ptr lap_count_method
        MOV ECX,dword ptr [ESP + 014h]
        MOV EDI,EAX
        CMP EDI,dword ptr [ECX + 01ce2h]
        JLE wear_0052f740
        MOV dword ptr [ECX + 01ce2h],EDI
        call race_interface_00538ae0
        MOV EDX,dword ptr [EAX]
        MOV ECX,EAX
        CALL dword ptr [EDX + 038h]
        TEST EAX,EAX
        MOV EAX,dword ptr [ESP + 014h]
        SETZ BL
        MOV EBP,dword ptr [EAX + 05b2h]
        call model_interface_00538ab0
        MOV EDX,dword ptr [EAX]
        PUSH EDI
        PUSH EBP
        MOV ECX,EAX
        CALL dword ptr [EDX + 030h]
        MOV ECX,EAX
        call dword ptr lap_flag_method
        MOV EDX,dword ptr [ESP + 014h]
        TEST AL,AL
        FLD dword ptr [EDX + ESI*04h + 01cbeh]
        FCOMP dword ptr zero
        SETZ CL
        MOV byte ptr [ESP + 013h],CL
        FNSTSW AX
        AND EAX,04100h
        JNZ wear_0052f68d
        TEST BL,BL
        JZ wear_0052f68d
        TEST CL,CL
        JZ wear_0052f68d
        MOV ESI,dword ptr [EDX + 01cdeh]
        MOV EAX,04h
        INC ESI
        MOV dword ptr [EDX + 01cdeh],ESI
        MOV EDX,dword ptr [ESP + 014h]
        CMP dword ptr [EDX + 01cdeh],EAX
        JLE wear_0052f68d
        MOV dword ptr [EDX + 01cdeh],EAX
        MOV EDX,dword ptr [ESP + 014h]
    wear_0052f68d:
        FILD dword ptr [EDX + 01cdeh]
        XOR ECX,ECX
        FMUL dword ptr history_step
        FSUBR dword ptr one
        FLD dword ptr one
        FSUB st(0),st(1)
        JMP wear_0052f6af
    wear_0052f6ab:
        MOV EDX,dword ptr [ESP + 014h]
    wear_0052f6af:
        FLD dword ptr [ECX + EDX*01h + 01cbeh]
        FCOMP dword ptr zero
        LEA ESI,[ECX + EDX*01h + 01cbeh]
        FNSTSW AX
        AND EAX,04100h
        JNZ wear_0052f708
        FLD dword ptr [ESI]
        FCOMP dword ptr [ECX + EDX*01h + 01caeh]
        LEA EDI,[ECX + EDX*01h + 01caeh]
        FNSTSW AX
        TEST AH,05h
        JP wear_0052f708
        TEST BL,BL
        JZ wear_0052f708
        MOV AL,byte ptr [ESP + 013h]
        TEST AL,AL
        JZ wear_0052f708
        FLD dword ptr [EDI]
        FSUB dword ptr [ESI]
        LEA EAX,[ECX + EDX*01h + 01cceh]
        FMUL st(0),st(2)
        FLD st(1)
        FMUL dword ptr [EAX]
        FADDP st(1),st(0)
        FSTP dword ptr [EAX]
        MOV EDX,dword ptr [ESP + 014h]
    wear_0052f708:
        MOV EAX,dword ptr [ECX + EDX*01h + 01caeh]
        MOV dword ptr [ECX + EDX*01h + 01cbeh],EAX
        ADD ECX,04h
        CMP ECX,010h
        JL wear_0052f6ab
        MOV EAX,dword ptr [ESP + 014h]
        FLD dword ptr [EAX + 0180ah]
        FMUL st(0),st(2)
        FXCH st(1)
        FMUL dword ptr [EAX + 01ce6h]
        FADDP st(1),st(0)
        FSTP dword ptr [EAX + 01ce6h]
        MOV ECX,dword ptr [ESP + 014h]
        FSTP st(0)
    wear_0052f740:
        call update_damage
    wear_0052f745:
        LEA ECX,[ESP + 014h]
        PUSH ECX
        call next_enabled_model_004f5f70
        ADD ESP,04h
        TEST AL,AL
        JNZ wear_0052f454
        POP EDI
        POP ESI
        POP EBP
        POP EBX
    wear_0052f75e:
        ADD ESP,028h
        RET
    }
}

}

