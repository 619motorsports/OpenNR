#include "sound_bank_resource.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

float __fastcall sound_bank_unit_scale_004ecea0(SoundBankResource*, void*) {
    return static_cast<const volatile float&>(nr::physics::track_one_006e97d8);
}

}

namespace nr2003::server {

float __fastcall sound_bank_unit_scale_004ec9b0(menus::SoundBankResource*, void*) {
    return 1.0f;
}

}
