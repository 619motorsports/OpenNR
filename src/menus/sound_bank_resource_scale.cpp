#include "sound_bank_resource.h"
#if defined(NR2003_SERVER_AUDIO)
#include "../core/session_model_geometry.h"
#else
#include "../physics/track_coordinates.h"
#endif

#if !defined(NR2003_SERVER_AUDIO)
namespace nr2003::menus {

float __fastcall sound_bank_unit_scale_004ecea0(SoundBankResource *, void *) {
  return static_cast<const volatile float &>(nr::physics::track_one_006e97d8);
}

} // namespace nr2003::menus

#else
namespace nr2003::server {

// Server 004EC9B0 reads its own binary32 unit cell and returns in ST0.
__declspec(naked) float __fastcall
sound_bank_unit_scale_004ec9b0(menus::SoundBankResource *, void *) {
  __asm {
        fld dword ptr session_one_006e87d8
        ret
  }
}

} // namespace nr2003::server
#endif
