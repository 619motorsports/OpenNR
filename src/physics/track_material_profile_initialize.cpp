#include "track_material_profile.h"

namespace nr::physics {

// NR2003.exe 0x0050F800, complete original body.
__declspec(naked) void __cdecl initialize_track_wear_profile_0050f800() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_wear_profile_00ba72b8],offset float_profile_table_006ed6e8
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x8],EAX
        MOV dword ptr [track_wear_profile_00ba72b8 + 0xc],EAX
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x10],EAX
        MOV [track_wear_profile_00ba72b8 + 0x1c],AL
        MOV [track_wear_profile_00ba72b8 + 0x1d],AL
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x1e],EAX
        RET
    }
}

// NR2003.exe 0x0050F860, complete original body.
__declspec(naked) void __cdecl initialize_track_loss_profile_0050f860() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_loss_profile_00bcf6fc],offset float_profile_table_006ed6e8
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x8],EAX
        MOV dword ptr [track_loss_profile_00bcf6fc + 0xc],EAX
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x10],EAX
        MOV [track_loss_profile_00bcf6fc + 0x1c],AL
        MOV [track_loss_profile_00bcf6fc + 0x1d],AL
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x1e],EAX
        RET
    }
}

// NR2003.exe 0x0050F8C0, complete original body.
__declspec(naked) void __cdecl initialize_track_exponent_profile_0050f8c0() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_exponent_profile_00bc0bc8],offset float_profile_table_006ed6e8
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x8],EAX
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0xc],EAX
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x10],EAX
        MOV [track_exponent_profile_00bc0bc8 + 0x1c],AL
        MOV [track_exponent_profile_00bc0bc8 + 0x1d],AL
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x1e],EAX
        RET
    }
}

// NR2003.exe 0x0050F920, complete original body.
__declspec(naked) void __cdecl initialize_track_heat_profile_0050f920() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_heat_profile_00ba7288],offset float_profile_table_006ed6e8
        MOV dword ptr [track_heat_profile_00ba7288 + 0x8],EAX
        MOV dword ptr [track_heat_profile_00ba7288 + 0xc],EAX
        MOV dword ptr [track_heat_profile_00ba7288 + 0x10],EAX
        MOV [track_heat_profile_00ba7288 + 0x1c],AL
        MOV [track_heat_profile_00ba7288 + 0x1d],AL
        MOV dword ptr [track_heat_profile_00ba7288 + 0x1e],EAX
        RET
    }
}

// NR2003.exe 0x0050F9F0, complete original body.
__declspec(naked) void __cdecl initialize_track_wear_override_profile_0050f9f0() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_wear_override_profile_00bb3f60],offset float_profile_table_006ed6e8
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x8],EAX
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0xc],EAX
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x10],EAX
        MOV [track_wear_override_profile_00bb3f60 + 0x1c],AL
        MOV [track_wear_override_profile_00bb3f60 + 0x1d],AL
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x1e],EAX
        RET
    }
}

// NR2003.exe 0x0050FA50, complete original body.
__declspec(naked) void __cdecl initialize_track_loss_override_profile_0050fa50() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_loss_override_profile_00ba7250],offset float_profile_table_006ed6e8
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x8],EAX
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0xc],EAX
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x10],EAX
        MOV [track_loss_override_profile_00ba7250 + 0x1c],AL
        MOV [track_loss_override_profile_00ba7250 + 0x1d],AL
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x1e],EAX
        RET
    }
}

// NR2003.exe 0x0050FAB0, complete original body.
__declspec(naked) void __cdecl initialize_track_exponent_override_profile_0050fab0() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_exponent_override_profile_00bcf6c0],offset float_profile_table_006ed6e8
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x8],EAX
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0xc],EAX
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x10],EAX
        MOV [track_exponent_override_profile_00bcf6c0 + 0x1c],AL
        MOV [track_exponent_override_profile_00bcf6c0 + 0x1d],AL
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x1e],EAX
        RET
    }
}

// NR2003.exe 0x0050FB10, complete original body.
__declspec(naked) void __cdecl initialize_track_heat_override_profile_0050fb10() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [track_heat_override_profile_00ba721c],offset float_profile_table_006ed6e8
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x8],EAX
        MOV dword ptr [track_heat_override_profile_00ba721c + 0xc],EAX
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x10],EAX
        MOV [track_heat_override_profile_00ba721c + 0x1c],AL
        MOV [track_heat_override_profile_00ba721c + 0x1d],AL
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x1e],EAX
        RET
    }
}

}
