#include "track_material_profile.h"
#include "core/series_flag.h"

namespace nr::physics {

// NR2003.exe 0x00510040, complete original body.
__declspec(naked) void __cdecl write_track_material_record_00510040(const void*) {
    __asm {
        MOV ECX,dword ptr [ESP + 0x4]
        MOV EAX,dword ptr [ECX + 0x50]
        MOV [track_tire_wear_0074b9d8],EAX
        MOV EDX,dword ptr [ECX + 0x54]
        MOV dword ptr [track_tire_heat_0074b9dc],EDX
        MOV EAX,dword ptr [ECX + 0x58]
        MOV [track_tire_wear_loss],EAX
        MOV EDX,dword ptr [ECX + 0x5c]
        MOV EAX,offset track_material_grips_0074fb30
        MOV dword ptr [track_tire_wear_exp],EDX
        SUB ECX,EAX
    L0051006d:
        MOV EDX,dword ptr [ECX + EAX*0x1]
        MOV dword ptr [EAX],EDX
        ADD EAX,0x4
        CMP EAX,offset track_material_grips_0074fb30 + 0x50
        JL L0051006d
        RET
    }
}

}
