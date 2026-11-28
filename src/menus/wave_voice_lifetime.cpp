#include "wave_voice_methods.h"
#include "wave_voice_fields.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

#pragma runtime_checks("", off)
// Main 004ECF10..004ECF2F captures the delete flag before publishing the base table.
__declspec(noinline) WaveVoice* __fastcall destroy_voice_base_004ecf10(WaveVoice* voice, void*, std::uint8_t) {
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto captured = *flag;
    static_cast<volatile WaveVoice*>(voice)->table = wave_voice_table_006f3938;
    if ((captured & 1u) != 0) mem_free_005cfccc(voice);
    return voice;
}
#pragma runtime_checks("", restore)

// Main 004EDBD0..004EDC51 prefers the processor before compressed-state release.
__declspec(noinline) void __fastcall dispose_pcm_voice_004edbd0(WaveVoice* voice) {
    dispose_pcm_fields<mem_free_005cfccc, free_compressed_state_004f0da0>(
        voice, wave_voice_table_006f3938, pcm_voice_table_006f39f4);
}

#pragma runtime_checks("", off)
// Main 004EE160..004EE181 checks the late delete flag before the null guard.
__declspec(noinline) WaveVoice* __fastcall destroy_pcm_voice_004ee160(WaveVoice* voice, void*, std::uint8_t) {
    dispose_pcm_voice_004edbd0(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0 && voice != nullptr) mem_free_005cfccc(voice);
    return voice;
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
// Main 004F2100..004F210A publishes the mono table before PCM disposal.
__declspec(noinline) void __fastcall dispose_mono_voice_004f2100(WaveVoice* voice) {
    static_cast<volatile WaveVoice*>(voice)->table = mono_11025_voice_table_006f3b3c;
    dispose_pcm_voice_004edbd0(voice);
}

// Main 004F2470..004F248F reads the delete flag after disposal.
__declspec(noinline) WaveVoice* __fastcall destroy_mono_voice_004f2470(WaveVoice* voice, void*, std::uint8_t) {
    dispose_mono_voice_004f2100(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) free_wave_voice_004f21b0(voice, 0x2E);
    return voice;
}
#pragma runtime_checks("", restore)

}

