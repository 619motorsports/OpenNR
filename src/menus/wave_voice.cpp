#include "wave_voice_fields.h"
#include <intrin.h>
#include "wave_voice.h"
#include "wave_voice_pool.h"
#include "core/crt_startup.h"
#include "wave_voice_methods.h"
#include "sound_dispatch_voice.h"
#include "wave_voice_mono_22050.h"
#include "wave_voice_mono_5500.h"
#include "../core/task_clock_math.h"
#include "wave_voice_mono_22050_16.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered constructors require MSVC x86 argument homes.
#endif

namespace nr2003::menus {

// Main 004ECF90..004ECFB1 forwards the original scale bits after both state stores.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) WaveVoice* __fastcall initialize_voice_base_004ecf90(
    WaveVoice* voice, void*, float, std::int32_t) {
    const auto* const homes = static_cast<const volatile WaveWord*>(_AddressOfReturnAddress()) + 1;
    const auto mode = homes[1];
    const auto scale = homes[0];
    initialize_wave_base_fields(voice, wave_voice_table_006f3938, scale, mode);
    return voice;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// Main 004EDB70..004EDBCF reads the flag after the buffer reference increment.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) WaveVoice* __fastcall initialize_pcm_voice_004edb70(
    WaveVoice* voice, void*, float, WaveBuffer, std::int32_t) {
    const auto* const homes = static_cast<const volatile WaveWord*>(_AddressOfReturnAddress()) + 1;
    return initialize_pcm_fields<mem_free_005cfccc>(voice, wave_voice_table_006f3938, pcm_voice_table_006f39f4, homes);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// Main 004F20B0 reads the original buffer home again after PCM construction.
__declspec(noinline) WaveVoice* __fastcall initialize_wave_voice_004f20b0(
    WaveVoice* voice, void*, float, WaveBuffer, std::int32_t) {
    const auto* const homes = static_cast<const volatile WaveWord*>(_AddressOfReturnAddress()) + 1;
    const auto flags = homes[2];
    WaveBuffer input;
    copy_wave_buffer_004ee120(&input, nullptr, reinterpret_cast<const WaveBuffer*>(const_cast<const WaveWord*>(homes + 1)));
    using Initialize = WaveVoice* (__fastcall*)(WaveVoice*, void*, WaveWord, WaveBuffer, WaveWord);
    reinterpret_cast<Initialize>(initialize_pcm_voice_004edb70)(voice, nullptr, homes[0], input, flags);
    auto* const original = reinterpret_cast<WaveBlock*>(homes[1]);
    static_cast<volatile WaveVoice*>(voice)->table = mono_11025_voice_table_006f3b3c;
    if (original) {
        auto& references = static_cast<volatile WaveBlock*>(original)->references;
        references = references - 1;
        if (!references) mem_free_005cfccc(original);
    }
    return voice;
}

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

