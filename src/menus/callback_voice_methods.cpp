#include "sound_dispatch_voice.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

std::uint32_t __fastcall callback_voice_duration_004f31a0(WaveVoice* voice) {
    auto* fields = static_cast<volatile WaveVoice*>(voice);
    if (fields->argument_2d) return 0xffffffff;
    auto* source = reinterpret_cast<void*>(fields->unknown_1c);
    if (!source) return 0xffffffff;
    auto* output = reinterpret_cast<void*>(fields->unknown_24);
    if (!output) return 0xffffffff;
    auto** table = *reinterpret_cast<void** volatile*>(source);
    using Query = std::uint32_t (__fastcall*)(void*);
    if (!static_cast<std::uint8_t>(reinterpret_cast<Query>(table[15])(source))) return 0xffffffff;
    table = *reinterpret_cast<void** volatile*>(output);
    const auto first = reinterpret_cast<Query>(table[12])(output);
    table = *reinterpret_cast<void** volatile*>(source);
    const auto second = reinterpret_cast<Query>(table[12])(source);
    const auto product = first * second;
    table = *reinterpret_cast<void** volatile*>(output);
    const auto divisor = reinterpret_cast<Query>(table[11])(output);
    return product / divisor;
}

std::uint32_t __fastcall read_callback_voice_004f3230(WaveVoice* voice, void*,
    std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    auto* fields = static_cast<volatile WaveVoice*>(voice);
    auto* output = reinterpret_cast<void*>(fields->unknown_24);
    if (!output) return 0;
    if (!fields->unknown_1c) return 0;
    auto** table = *reinterpret_cast<void** volatile*>(output);
    using Read = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    return reinterpret_cast<Read>(table[3])(output, nullptr, first, second, third);
}

std::uint32_t __fastcall seek_callback_voice_004f3260(WaveVoice* voice, void*, std::uint32_t position) {
    auto* fields = static_cast<volatile WaveVoice*>(voice);
    if (!fields->unknown_1c) return 0;
    auto* output = reinterpret_cast<void*>(fields->unknown_24);
    if (!output) return 0;
    auto** table = *reinterpret_cast<void** volatile*>(output);
    using Seek = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t);
    return reinterpret_cast<Seek>(table[4])(output, nullptr, position);
}

// 004F3280 is the complete native RET 4 no-op.
void __fastcall callback_voice_noop_004f3280(WaveVoice*, void*, std::uint32_t) {}

__declspec(naked) float __fastcall callback_voice_zero_004f3290(WaveVoice*) {
    using nr::physics::track_zero_006ea454;
    __asm {
        FLD dword ptr [track_zero_006ea454]
        RET
    }
}

}
