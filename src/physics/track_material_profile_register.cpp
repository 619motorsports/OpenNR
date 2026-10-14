#include "track_material_profile_lifetime.h"
#include "core/crt_startup.h"

namespace nr::physics {

// NR2003.exe 0x0050F830, complete original body.
__declspec(naked) void __cdecl register_track_wear_profile_0050f830() {
    __asm {
        PUSH offset destroy_track_wear_profile_0050f840
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050F890, complete original body.
__declspec(naked) void __cdecl register_track_loss_profile_0050f890() {
    __asm {
        PUSH offset destroy_track_loss_profile_0050f8a0
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050F8F0, complete original body.
__declspec(naked) void __cdecl register_track_exponent_profile_0050f8f0() {
    __asm {
        PUSH offset destroy_track_exponent_profile_0050f900
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050F950, complete original body.
__declspec(naked) void __cdecl register_track_heat_profile_0050f950() {
    __asm {
        PUSH offset destroy_track_heat_profile_0050f960
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050F9B0, complete original body.
__declspec(naked) void __cdecl register_track_materials_profile_0050f9b0() {
    __asm {
        PUSH offset destroy_track_materials_profile_0050f9c0
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050FA20, complete original body.
__declspec(naked) void __cdecl register_track_wear_override_profile_0050fa20() {
    __asm {
        PUSH offset destroy_track_wear_override_profile_0050fa30
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050FA80, complete original body.
__declspec(naked) void __cdecl register_track_loss_override_profile_0050fa80() {
    __asm {
        PUSH offset destroy_track_loss_override_profile_0050fa90
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050FAE0, complete original body.
__declspec(naked) void __cdecl register_track_exponent_override_profile_0050fae0() {
    __asm {
        PUSH offset destroy_track_exponent_override_profile_0050faf0
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050FB40, complete original body.
__declspec(naked) void __cdecl register_track_heat_override_profile_0050fb40() {
    __asm {
        PUSH offset destroy_track_heat_override_profile_0050fb50
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

// NR2003.exe 0x0050FBA0, complete original body.
__declspec(naked) void __cdecl register_track_material_overrides_profile_0050fba0() {
    __asm {
        PUSH offset destroy_track_material_overrides_profile_0050fbb0
        CALL nr2003::core::register_exit_006c4f40
        POP ECX
        RET
    }
}

}
