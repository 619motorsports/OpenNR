#include "track_material_profile_lifetime.h"
#include "core/crt_startup.h"

namespace nr::physics {

// NR2003.exe 0x0050F840, complete original body.
__declspec(naked) void __cdecl destroy_track_wear_profile_0050f840() {
    __asm {
        MOV ECX,offset track_wear_profile_00ba72b8
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050F8A0, complete original body.
__declspec(naked) void __cdecl destroy_track_loss_profile_0050f8a0() {
    __asm {
        MOV ECX,offset track_loss_profile_00bcf6fc
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050F900, complete original body.
__declspec(naked) void __cdecl destroy_track_exponent_profile_0050f900() {
    __asm {
        MOV ECX,offset track_exponent_profile_00bc0bc8
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050F960, complete original body.
__declspec(naked) void __cdecl destroy_track_heat_profile_0050f960() {
    __asm {
        MOV ECX,offset track_heat_profile_00ba7288
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050F9C0, complete original body.
__declspec(naked) void __cdecl destroy_track_materials_profile_0050f9c0() {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV ESI,offset track_material_profiles_00b9cbc0 + 0x398
        MOV EDI,0x14
    L0050f9cc:
        SUB ESI,0x2e
        MOV ECX,ESI
        CALL nr2003::core::SeriesProfileValue::destroy_005cfcd2
        DEC EDI
        JNZ L0050f9cc
        POP EDI
        POP ESI
        RET
    }
}

// NR2003.exe 0x0050FA30, complete original body.
__declspec(naked) void __cdecl destroy_track_wear_override_profile_0050fa30() {
    __asm {
        MOV ECX,offset track_wear_override_profile_00bb3f60
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050FA90, complete original body.
__declspec(naked) void __cdecl destroy_track_loss_override_profile_0050fa90() {
    __asm {
        MOV ECX,offset track_loss_override_profile_00ba7250
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050FAF0, complete original body.
__declspec(naked) void __cdecl destroy_track_exponent_override_profile_0050faf0() {
    __asm {
        MOV ECX,offset track_exponent_override_profile_00bcf6c0
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050FB50, complete original body.
__declspec(naked) void __cdecl destroy_track_heat_override_profile_0050fb50() {
    __asm {
        MOV ECX,offset track_heat_override_profile_00ba721c
        JMP nr2003::core::SeriesProfileValue::destroy_005cfcd2
    }
}

// NR2003.exe 0x0050FBB0, complete original body.
__declspec(naked) void __cdecl destroy_track_material_overrides_profile_0050fbb0() {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV ESI,offset track_material_override_profiles_00bc0bf8 + 0x398
        MOV EDI,0x14
    L0050fbbc:
        SUB ESI,0x2e
        MOV ECX,ESI
        CALL nr2003::core::SeriesProfileValue::destroy_005cfcd2
        DEC EDI
        JNZ L0050fbbc
        POP EDI
        POP ESI
        RET
    }
}

}
