#include "track_material_profile.h"
#include "core/series_flag.h"

namespace nr::physics {

// NR2003.exe 0x005100C0, complete original body.
__declspec(naked) void __cdecl track_material_grip_005100c0(std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        CMP EAX,0x13
        JA L005100d1
        FLD dword ptr [EAX*0x4 + track_material_grips_0074fb30]
        RET
    L005100d1:
        FLD dword ptr [track_one_006e97d8]
        RET
    }
}

}
