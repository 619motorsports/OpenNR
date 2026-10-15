#include "sound_bank_resource.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

__declspec(naked) float __fastcall sound_bank_unit_scale_004ecea0(SoundBankResource*, void*) {
    using nr::physics::track_one_006e97d8;
    __asm {
        fld dword ptr [track_one_006e97d8]
        ret
    }
}

}
