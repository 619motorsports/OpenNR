#include "sound_dispatch_voice.h"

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
    auto* fields = static_cast<volatile WaveVoice*>(voice);
    fields->table = const_cast<void**>(callback_voice_table_006f3c0c);
    fields->unknown_1c = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(source));
    if (source) {
        auto** table = *reinterpret_cast<void** volatile*>(source);
        using Retain = void (__fastcall*)(void*);
        reinterpret_cast<Retain>(table[1])(source);
    }
    return voice;
}

void __fastcall dispose_callback_voice_004f30b0(WaveVoice* voice) {
    auto* fields = static_cast<volatile WaveVoice*>(voice);
    auto* source = reinterpret_cast<void*>(fields->unknown_1c);
    fields->table = const_cast<void**>(callback_voice_table_006f3c0c);
    if (source) {
        auto** table = *reinterpret_cast<void** volatile*>(source);
        using Release = void (__fastcall*)(void*);
        reinterpret_cast<Release>(table[2])(source);
        fields->unknown_1c = 0;
    }
    dispose_pcm_voice_004edbd0(voice);
}

WaveVoice* __fastcall destroy_callback_voice_004f32a0(WaveVoice* voice, void*, std::uint8_t flags) {
    dispose_callback_voice_004f30b0(voice);
    if (flags & 1) free_callback_voice_004f3210(voice, 0x2e);
    return voice;
}

}
