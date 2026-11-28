#include "wave_voice_mono_22050_16.h"
#include <intrin.h>
#include <cstring>

#pragma intrinsic(memcpy)
#pragma runtime_checks("", off)
namespace nr2003::menus {

// Main 004F1600..004F1648 retains the native argument reads around both constructor calls.
__declspec(noinline) WaveVoice* __fastcall initialize_wave_voice_004f1600(WaveVoice* voice, void*, float, WaveBuffer, std::int32_t) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word repeat = homes[2];
    auto* input = reinterpret_cast<WaveBuffer*>(const_cast<Word*>(homes + 1));
    WaveBuffer copy;
    copy_wave_buffer_004ee120(&copy, input, input);
    const Word scale_bits = homes[0];
    float scale;
    std::memcpy(&scale, &scale_bits, sizeof(scale));
    initialize_pcm_voice_004edb70(voice, copy.block, scale, copy, static_cast<std::int32_t>(repeat));
    const Word block = homes[1];
    static_cast<volatile WaveVoice*>(voice)->table = mono_22050_16_voice_table_006f3aa0;
    if (block != 0) {
        auto* references = reinterpret_cast<volatile Word*>(block);
        *references = *references - 1u;
        if (*references == 0) mem_free_005cfccc(reinterpret_cast<void*>(block));
    }
    return voice;
}

}
#pragma runtime_checks("", restore)
