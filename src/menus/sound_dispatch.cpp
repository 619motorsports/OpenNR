#include "sound_dispatch_voice.h"

namespace nr2003::menus {

std::uint8_t sound_dispatch_enabled_00732a3a[1]{1};

void __cdecl begin_sound_dispatch_00453070() {
    initialize_sound_dispatch_004530b0();
}

void __cdecl end_sound_dispatch_00453090() {
    dispose_sound_dispatch_00453110();
}

void __cdecl initialize_sound_dispatch_004530b0() {
    if (*static_cast<volatile std::uint8_t*>(sound_dispatch_enabled_00732a3a)) {
        auto* voice = create_callback_voice_004edb40(0x3f800000, 0, sound_dispatch_state_008a2f60, 0);
        *reinterpret_cast<WaveVoice* volatile*>(sound_dispatch_voice_008a396c) = voice;
        *static_cast<volatile std::uint8_t*>(sound_dispatch_running_008a39f4) = 1;
    }
}

void __cdecl update_sound_dispatch_004530e0() {
    if (*static_cast<volatile std::uint8_t*>(sound_dispatch_enabled_00732a3a) &&
        *static_cast<volatile std::uint8_t*>(sound_dispatch_running_008a39f4)) {
        auto* source = static_cast<std::uint8_t* volatile&>(sound_dispatch_source_00732a3c);
        auto** table = *reinterpret_cast<void** volatile*>(source);
        using Update = void (__fastcall*)(void*, void*, std::uint32_t);
        reinterpret_cast<Update>(table[6])(source, nullptr, 0x1e78);
    }
}

void __cdecl dispose_sound_dispatch_00453110() {
    if (!*static_cast<volatile std::uint8_t*>(sound_dispatch_enabled_00732a3a)) return;
    auto* voice = *reinterpret_cast<WaveVoice* volatile*>(sound_dispatch_voice_008a396c);
    if (!voice) return;
    using Destroy = void* (__fastcall*)(WaveVoice*, void*, std::uint8_t);
    reinterpret_cast<Destroy>(static_cast<volatile WaveVoice*>(voice)->table[0])(voice, nullptr, 1);
    auto* source = static_cast<std::uint8_t* volatile&>(sound_dispatch_source_00732a3c);
    *reinterpret_cast<WaveVoice* volatile*>(sound_dispatch_voice_008a396c) = nullptr;
    auto** table = *reinterpret_cast<void** volatile*>(source);
    using Stop = void (__fastcall*)(void*);
    reinterpret_cast<Stop>(table[14])(source);
    *static_cast<volatile std::uint8_t*>(sound_dispatch_running_008a39f4) = 0;
}

}
