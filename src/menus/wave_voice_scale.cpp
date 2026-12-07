#include "../platform/msvc_alias.h"
#include "wave_voice.h"

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

namespace nr2003::menus {

// Main 004ECFC0. Store the clamped input before the extended square root.
void __fastcall set_voice_scale_004ecfc0(WaveVoice* voice, void*, float scale) {
    const float clamped = scale < 0.0f ? 0.0f : scale > 1.0f ? 1.0f : scale;
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    fields.scale = clamped;
    fields.root_scale = static_cast<float>(__builtin_sqrtl(static_cast<long double>(clamped)) * 10.0L);
}

}

