#include "track_material_profile.h"

namespace nr::physics {

static_assert(sizeof(track_material_profiles_00b9cbc0) == 20 * sizeof(PhysicsFloatProfile));
static_assert(sizeof(track_material_override_profiles_00bc0bf8) == sizeof(track_material_profiles_00b9cbc0));

// NR2003.exe 0x0050F980, complete original body.
__declspec(naked) void __cdecl initialize_track_material_profiles_0050f980() {
    __asm {
        MOV EAX,offset track_material_profiles_00b9cbc0 + 0xc
        MOV EDX,0x14
        XOR ECX,ECX
    L0050f98c:
        MOV dword ptr [EAX - 0x4],ECX
        MOV dword ptr [EAX],ECX
        MOV dword ptr [EAX + 0x4],ECX
        MOV byte ptr [EAX + 0x10],CL
        MOV byte ptr [EAX + 0x11],CL
        MOV dword ptr [EAX + 0x12],ECX
        MOV dword ptr [EAX - 0xc],offset float_profile_table_006ed6e8
        ADD EAX,0x2e
        DEC EDX
        JNZ L0050f98c
        RET
    }
}

// NR2003.exe 0x0050FB70, complete original body.
__declspec(naked) void __cdecl initialize_track_material_override_profiles_0050fb70() {
    __asm {
        MOV EAX,offset track_material_override_profiles_00bc0bf8 + 0xc
        MOV EDX,0x14
        XOR ECX,ECX
    L0050fb7c:
        MOV dword ptr [EAX - 0x4],ECX
        MOV dword ptr [EAX],ECX
        MOV dword ptr [EAX + 0x4],ECX
        MOV byte ptr [EAX + 0x10],CL
        MOV byte ptr [EAX + 0x11],CL
        MOV dword ptr [EAX + 0x12],ECX
        MOV dword ptr [EAX - 0xc],offset float_profile_table_006ed6e8
        ADD EAX,0x2e
        DEC EDX
        JNZ L0050fb7c
        RET
    }
}

}
