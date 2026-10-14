#include "track_material_profile.h"
#include "core/series_flag.h"

namespace nr::physics {

// NR2003.exe 0x005100E0, complete original body.
__declspec(naked) void __cdecl track_material_auxiliary_005100e0(std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        CMP EAX,0x13
        JA L005100f1
        FLD dword ptr [EAX*0x4 + track_material_auxiliary_006f65c0]
        RET
    L005100f1:
        FLD dword ptr [track_zero_006ea454]
        RET
    }
}

}
