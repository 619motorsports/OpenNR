#include "track_material_profile_lifetime.h"
#include "core/crt_startup.h"

namespace nr::physics {

// NR2003.exe 0x0050F7F0, complete original body.
__declspec(naked) void __cdecl startup_track_wear_profile_0050f7f0() {
    __asm {
        CALL initialize_track_wear_profile_0050f800
        JMP register_track_wear_profile_0050f830
    }
}

// NR2003.exe 0x0050F850, complete original body.
__declspec(naked) void __cdecl startup_track_loss_profile_0050f850() {
    __asm {
        CALL initialize_track_loss_profile_0050f860
        JMP register_track_loss_profile_0050f890
    }
}

// NR2003.exe 0x0050F8B0, complete original body.
__declspec(naked) void __cdecl startup_track_exponent_profile_0050f8b0() {
    __asm {
        CALL initialize_track_exponent_profile_0050f8c0
        JMP register_track_exponent_profile_0050f8f0
    }
}

// NR2003.exe 0x0050F910, complete original body.
__declspec(naked) void __cdecl startup_track_heat_profile_0050f910() {
    __asm {
        CALL initialize_track_heat_profile_0050f920
        JMP register_track_heat_profile_0050f950
    }
}

// NR2003.exe 0x0050F970, complete original body.
__declspec(naked) void __cdecl startup_track_materials_profile_0050f970() {
    __asm {
        CALL initialize_track_material_profiles_0050f980
        JMP register_track_materials_profile_0050f9b0
    }
}

// NR2003.exe 0x0050F9E0, complete original body.
__declspec(naked) void __cdecl startup_track_wear_override_profile_0050f9e0() {
    __asm {
        CALL initialize_track_wear_override_profile_0050f9f0
        JMP register_track_wear_override_profile_0050fa20
    }
}

// NR2003.exe 0x0050FA40, complete original body.
__declspec(naked) void __cdecl startup_track_loss_override_profile_0050fa40() {
    __asm {
        CALL initialize_track_loss_override_profile_0050fa50
        JMP register_track_loss_override_profile_0050fa80
    }
}

// NR2003.exe 0x0050FAA0, complete original body.
__declspec(naked) void __cdecl startup_track_exponent_override_profile_0050faa0() {
    __asm {
        CALL initialize_track_exponent_override_profile_0050fab0
        JMP register_track_exponent_override_profile_0050fae0
    }
}

// NR2003.exe 0x0050FB00, complete original body.
__declspec(naked) void __cdecl startup_track_heat_override_profile_0050fb00() {
    __asm {
        CALL initialize_track_heat_override_profile_0050fb10
        JMP register_track_heat_override_profile_0050fb40
    }
}

// NR2003.exe 0x0050FB60, complete original body.
__declspec(naked) void __cdecl startup_track_material_overrides_profile_0050fb60() {
    __asm {
        CALL initialize_track_material_override_profiles_0050fb70
        JMP register_track_material_overrides_profile_0050fba0
    }
}

}
