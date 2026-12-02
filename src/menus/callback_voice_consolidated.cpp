#include "sound_dispatch_voice.h"
#include "wave_voice_fields.h"
#include <intrin.h>

// === src/menus/callback_voice_pool.cpp ===
namespace nr2003::menus {

WaveVoice* __cdecl allocate_callback_voice_004f31f0(std::uint32_t) {
    return pop_wave_pool_item<WaveVoice>(*static_cast<WaveVoicePool* volatile&>(wave_voice_pool_00a57430));
}

void __cdecl free_callback_voice_004f3210(WaveVoice* voice, std::uint32_t) {
    return_wave_pool_item(*static_cast<WaveVoicePool* volatile&>(wave_voice_pool_00a57430), voice);
}

}

// === src/menus/callback_voice_lifetime.cpp ===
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

// === src/menus/callback_voice_clone.cpp ===
namespace nr2003::menus {

void* __fastcall clone_callback_voice_source_004f3180(WaveVoice* voice, void*, void* source) {
    return copy_callback_source_field(voice, source);
}

WaveVoice* __fastcall clone_callback_voice_004f30e0(WaveVoice* original) {
    auto* source = static_cast<volatile WaveVoice*>(original);
    auto* copy = allocate_callback_voice_004f31f0(0x2e);
    if (copy) {
        copy_callback_fields(copy, original, wave_voice_table_006f3938, const_cast<void**>(callback_voice_table_006f3c0c));
    }
    // The native allocation-failure path also calls this method with a null receiver.
    clone_callback_voice_source_004f3180(copy, nullptr, reinterpret_cast<void*>(source->unknown_1c));
    return copy;
}

}

// === src/menus/callback_voice_methods.cpp ===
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

float __fastcall callback_voice_zero_004f3290(WaveVoice*) {
    return 0.0f;
}

}
