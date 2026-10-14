#include "track_material_profile.h"
#include "core/series_flag.h"

namespace nr::physics {

// NR2003.exe 0x0050FBD0, complete original body.
__declspec(naked) std::uint32_t __cdecl load_track_material_profile_0050fbd0(const char*) {
    __asm {
        MOV EAX,[track_profile_pointer_0074b910]
        MOV ECX,dword ptr [track_profile_pointer_0074b89c]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_profile_text_0074b9e8
        PUSH 0x28
        MOV ECX,offset track_wear_profile_00ba72b8
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_tire_wear_0074b9d8]
        MOV ECX,dword ptr [track_profile_pointer_0074b940]
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x26],EDX
        MOV EAX,EDX
        MOV EDX,dword ptr [track_profile_pointer_0074b8b0]
        PUSH 0x2
        PUSH 0x2
        PUSH ECX
        PUSH EDX
        PUSH offset track_profile_text_0074b9f0
        PUSH 0x28
        MOV ECX,offset track_heat_profile_00ba7288
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x22],offset track_tire_wear_0074b9d8
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x2a],EAX
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EAX,[track_tire_heat_0074b9dc]
        MOV EDX,dword ptr [track_profile_pointer_0074b980]
        MOV dword ptr [track_heat_profile_00ba7288 + 0x26],EAX
        MOV ECX,EAX
        MOV EAX,[track_profile_pointer_0074b8cc]
        PUSH 0x2
        PUSH 0x2
        PUSH EDX
        PUSH EAX
        MOV dword ptr [track_heat_profile_00ba7288 + 0x2a],ECX
        PUSH offset track_profile_text_0074b9f8
        PUSH 0x28
        MOV ECX,offset track_loss_profile_00bcf6fc
        MOV dword ptr [track_heat_profile_00ba7288 + 0x22],offset track_tire_heat_0074b9dc
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV ECX,dword ptr [track_tire_wear_loss]
        MOV EAX,[track_profile_pointer_0074b9d4]
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x26],ECX
        MOV EDX,ECX
        MOV ECX,dword ptr [track_profile_pointer_0074b8e4]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_profile_text_0074ba00
        PUSH 0x28
        MOV ECX,offset track_exponent_profile_00bc0bc8
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x22],offset track_tire_wear_loss
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x2a],EDX
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_tire_wear_exp]
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x22],offset track_tire_wear_exp
        MOV EAX,EDX
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x26],EDX
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x2a],EAX
        XOR EAX,EAX
    L0050fccf:
        MOV CL,byte ptr [EAX + track_profile_text_0074ba08]
        MOV byte ptr [EAX + track_material_section_00ba71d8],CL
        INC EAX
        TEST CL,CL
        JNZ L0050fccf
        PUSH ESI
        PUSH EDI
        PUSH -0x1
        CALL nr2003::core::series_category_name_0056c0f0
        MOV EDI,EAX
        OR ECX,0xffffffff
        XOR EAX,EAX
        ADD ESP,0x4
        REPNE SCASB
        NOT ECX
        SUB EDI,ECX
        PUSH 0x2
        MOV ESI,EDI
        MOV EDX,ECX
        MOV EDI,offset track_material_section_00ba71d8
        OR ECX,0xffffffff
        REPNE SCASB
        MOV ECX,EDX
        DEC EDI
        SHR ECX,0x2
        REP MOVSD
        MOV EAX,[track_profile_pointer_0074b910]
        MOV ECX,EDX
        AND ECX,0x3
        PUSH 0x2
        REP MOVSB
        MOV ECX,dword ptr [track_profile_pointer_0074b89c]
        PUSH EAX
        PUSH ECX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        MOV ECX,offset track_wear_override_profile_00bb3f60
        MOV dword ptr [track_wear_override_00bad914],0xcceb79a3
        MOV dword ptr [track_heat_override_00bad924],0xcceb79a3
        MOV dword ptr [track_loss_override_00ba72e8],0xcceb79a3
        MOV dword ptr [track_exponent_override_00bad91c],0xcceb79a3
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_wear_override_00bad914]
        MOV ECX,dword ptr [track_profile_pointer_0074b940]
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x26],EDX
        MOV EAX,EDX
        MOV EDX,dword ptr [track_profile_pointer_0074b8b0]
        PUSH 0x2
        PUSH 0x2
        PUSH ECX
        PUSH EDX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        MOV ECX,offset track_heat_override_profile_00ba721c
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x22],offset track_wear_override_00bad914
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x2a],EAX
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EAX,[track_heat_override_00bad924]
        MOV EDX,dword ptr [track_profile_pointer_0074b980]
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x26],EAX
        MOV ECX,EAX
        MOV EAX,[track_profile_pointer_0074b8cc]
        PUSH 0x2
        PUSH 0x2
        PUSH EDX
        PUSH EAX
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x2a],ECX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        MOV ECX,offset track_loss_override_profile_00ba7250
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x22],offset track_heat_override_00bad924
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV ECX,dword ptr [track_loss_override_00ba72e8]
        MOV EAX,[track_profile_pointer_0074b9d4]
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x26],ECX
        MOV EDX,ECX
        MOV ECX,dword ptr [track_profile_pointer_0074b8e4]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_material_section_00ba71d8
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x22],offset track_loss_override_00ba72e8
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x2a],EDX
        PUSH 0x28
        MOV ECX,offset track_exponent_override_profile_00bcf6c0
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_exponent_override_00bad91c]
        MOV ECX,0x14
        MOV EAX,EDX
        MOV EDI,offset track_material_overrides_00ba7170
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x2a],EAX
        MOV EAX,0xcceb79a3
        REP STOSD
        MOV ECX,0x14
        MOV EAX,0x3f800000
        MOV EDI,offset track_material_grips_0074fb30
        XOR ESI,ESI
        REP STOSD
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x26],EDX
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x22],offset track_exponent_override_00bad91c
        XOR EDI,EDI
    L0050fe61:
        MOV ECX,dword ptr [EDI + track_material_descriptions_0074fae0]
        MOV EDX,dword ptr [EDI + track_material_keys_0074f7d8]
        PUSH 0x2
        PUSH 0x2
        PUSH ECX
        PUSH EDX
        PUSH offset track_profile_text_0074ba10
        PUSH 0x28
        LEA ECX,[ESI + track_material_profiles_00b9cbc0]
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        FLD dword ptr [EDI + track_material_grips_0074fb30]
        MOV ECX,dword ptr [EDI + track_material_keys_0074f7d8]
        LEA EAX,[EDI + track_material_grips_0074fb30]
        FST dword ptr [ESI + track_material_profiles_00b9cbc0 + 0x26]
        FSTP dword ptr [ESI + track_material_profiles_00b9cbc0 + 0x2a]
        MOV dword ptr [ESI + track_material_profiles_00b9cbc0 + 0x22],EAX
        MOV EAX,dword ptr [EDI + track_material_descriptions_0074fae0]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        LEA ECX,[ESI + track_material_override_profiles_00bc0bf8]
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        FLD dword ptr [EDI + track_material_overrides_00ba7170]
        LEA EAX,[EDI + track_material_overrides_00ba7170]
        ADD EDI,0x4
        FST dword ptr [ESI + track_material_override_profiles_00bc0bf8 + 0x26]
        FSTP dword ptr [ESI + track_material_override_profiles_00bc0bf8 + 0x2a]
        MOV dword ptr [ESI + track_material_override_profiles_00bc0bf8 + 0x22],EAX
        ADD ESI,0x2e
        CMP ESI,0x398
        JL L0050fe61
        MOV EDX,dword ptr [ESP + 0xc]
        PUSH EDX
        PUSH 0x28
        CALL nr2003::core::load_profile_005cfd26
        ADD ESP,0x8
        MOV ECX,offset track_wear_profile_00ba72b8
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_heat_profile_00ba7288
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_loss_profile_00bcf6fc
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_exponent_profile_00bc0bc8
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_wear_override_profile_00bb3f60
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_heat_override_profile_00ba721c
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_loss_override_profile_00ba7250
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_exponent_override_profile_00bcf6c0
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        XOR ESI,ESI
    L0050ff58:
        LEA ECX,[ESI + track_material_profiles_00b9cbc0]
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        LEA ECX,[ESI + track_material_override_profiles_00bc0bf8]
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        ADD ESI,0x2e
        CMP ESI,0x398
        JL L0050ff58
        FLD dword ptr [track_wear_override_00bad914]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        POP EDI
        POP ESI
        FNSTSW AX
        TEST AH,0x44
        JNP L0050ff98
        MOV EAX,[track_wear_override_00bad914]
        MOV [track_tire_wear_0074b9d8],EAX
    L0050ff98:
        FLD dword ptr [track_heat_override_00bad924]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        FNSTSW AX
        TEST AH,0x44
        JNP L0050ffb7
        MOV ECX,dword ptr [track_heat_override_00bad924]
        MOV dword ptr [track_tire_heat_0074b9dc],ECX
    L0050ffb7:
        FLD dword ptr [track_loss_override_00ba72e8]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        FNSTSW AX
        TEST AH,0x44
        JNP L0050ffd6
        MOV EDX,dword ptr [track_loss_override_00ba72e8]
        MOV dword ptr [track_tire_wear_loss],EDX
    L0050ffd6:
        FLD dword ptr [track_exponent_override_00bad91c]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        FNSTSW AX
        TEST AH,0x44
        JNP L0050fff3
        MOV EAX,[track_exponent_override_00bad91c]
        MOV [track_tire_wear_exp],EAX
    L0050fff3:
        XOR EAX,EAX
    L0050fff5:
        MOV ECX,dword ptr [EAX + track_material_overrides_00ba7170]
        CMP ECX,0xcceb79a3
        JZ L00510009
        MOV dword ptr [EAX + track_material_grips_0074fb30],ECX
    L00510009:
        ADD EAX,0x4
        CMP EAX,0x50
        JL L0050fff5
        XOR EAX,EAX
    L00510013:
        FLD dword ptr [EAX + track_material_scales_006f6570]
        FMUL dword ptr [EAX + track_material_grips_0074fb30]
        ADD EAX,0x4
        CMP EAX,0x50
        FSTP dword ptr [EAX + track_material_grips_0074fb30 - 0x4]
        JL L00510013
        MOV EAX,0x1
        RET
    }
}

}
