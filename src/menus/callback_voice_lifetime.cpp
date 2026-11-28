#include "sound_dispatch_voice.h"
#include "wave_voice_fields.h"
#include <intrin.h>

namespace nr2003::menus {

WaveVoice* __cdecl create_callback_voice_004edb40(std::uint32_t scale, std::uint32_t argument, void* source, std::uint32_t) {
    auto* voice = allocate_callback_voice_004f31f0(0x2e);
    if (!voice) return nullptr;
    return initialize_callback_voice_004f3070(voice, nullptr, scale, argument, source);
}

WaveVoice* __fastcall initialize_callback_voice_004f3070(WaveVoice* voice, void*,
    std::uint32_t scale, std::uint32_t argument, void* source) {
    WaveBuffer input;
    initialize_empty_wave_buffer_004f1250(&input);
    // The native scale argument is a raw DWORD push, not an x87 reload.
    using Initialize = WaveVoice* (__fastcall*)(WaveVoice*, void*, std::uint32_t, WaveBuffer, std::int32_t);
    reinterpret_cast<Initialize>(initialize_pcm_voice_004edb70)(voice, nullptr, scale, input, static_cast<std::int32_t>(argument));
    initialize_callback_fields(voice, const_cast<void**>(callback_voice_table_006f3c0c), source);
    return voice;
}

void __fastcall dispose_callback_voice_004f30b0(WaveVoice* voice) {
    dispose_callback_fields(voice, const_cast<void**>(callback_voice_table_006f3c0c));
    dispose_pcm_voice_004edbd0(voice);
}

// Main 004F32A0 checks the delete byte after the source callback.
__declspec(noinline) WaveVoice* __fastcall destroy_callback_voice_004f32a0(WaveVoice* voice, void*, std::uint8_t) {
    dispose_callback_voice_004f30b0(voice);
    const auto* const flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1) != 0) free_callback_voice_004f3210(voice, 0x2e);
    return voice;
}

}
