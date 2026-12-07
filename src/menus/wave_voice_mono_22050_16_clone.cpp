#include "../platform/ptr32.h"
#include "wave_voice_mono_22050_16.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::menus {

// Main 004F1660..004F16DA. Capture each lane at its native copy epoch.
__declspec(noinline) WaveVoice* __fastcall clone_mono_22050_16_voice_004f1660(WaveVoice* voice) {
    using Word = std::uint32_t;
    auto* const result = allocate_wave_voice_004f1710(0x2eu);
    if (result == nullptr) return nullptr;
    auto* const source = reinterpret_cast<const volatile Word*>(voice);
    auto* const target = reinterpret_cast<volatile Word*>(result);
    Word first = source[1];
    Word second = source[2];
    target[1] = first;
    first = source[3];
    target[3] = first;
    first = source[4];
    target[2] = second;
    target[0] = nr::platform::ptr_to_u32(wave_voice_table_006f3938);
    target[4] = first;
    if (first != 0) {
        _InterlockedIncrement(reinterpret_cast<volatile long*>(first));
    }
    first = source[5];
    second = source[6];
    target[5] = first;
    first = source[7];
    target[6] = second;
    second = source[8];
    target[7] = first;
    first = source[9];
    target[8] = second;
    const auto source_address = nr::platform::ptr_to_u32(voice);
    const auto target_address = nr::platform::ptr_to_u32(result);
    const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(source_address + 0x28u);
    target[9] = first;
    const auto first_word = *reinterpret_cast<const volatile std::uint16_t*>(source_address + 0x29u);
    *reinterpret_cast<volatile std::uint8_t*>(target_address + 0x28u) = flag;
    const auto second_word = *reinterpret_cast<const volatile std::uint16_t*>(source_address + 0x2bu);
    *reinterpret_cast<volatile std::uint16_t*>(target_address + 0x29u) = first_word;
    const auto final_byte = *reinterpret_cast<const volatile std::uint8_t*>(source_address + 0x2du);
    *reinterpret_cast<volatile std::uint16_t*>(target_address + 0x2bu) = second_word;
    *reinterpret_cast<volatile std::uint8_t*>(target_address + 0x2du) = final_byte;
    target[0] = nr::platform::ptr_to_u32(mono_22050_16_voice_table_006f3aa0);
    return result;
}
#pragma runtime_checks("", restore)

}
