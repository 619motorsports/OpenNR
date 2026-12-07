#pragma once
#include "../platform/ptr32.h"

#include "wave_voice.h"

#include <cstring>
#include <intrin.h>

namespace nr2003::menus {

using WaveWord = std::uint32_t;

inline void initialize_wave_base_fields(WaveVoice* voice, void** table, WaveWord scale_bits, WaveWord mode) {
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    fields.argument_04 = mode;
    fields.table = table;
    float scale;
    std::memcpy(&scale, &scale_bits, sizeof scale);
    set_voice_scale_004ecfc0(voice, nullptr, scale);
}

inline void retain_wave_block(WaveBlock* block) {
    if (block) {
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&block->references));
    }
}

template <auto Free>
void release_wave_block(WaveBlock* block) {
    if (block) {
        const long remaining =
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&block->references));
        if (remaining == 0) Free(block);
    }
}

template <auto Free>
WaveVoice* initialize_pcm_fields(WaveVoice* voice, void** base_table, void** pcm_table,
    const volatile WaveWord* homes) {
    initialize_wave_base_fields(voice, base_table, homes[0], 0);
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    auto* const block = reinterpret_cast<WaveBlock*>(homes[1]);
    fields.input.block = block;
    retain_wave_block(block);
    const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
    auto* const data = reinterpret_cast<std::uint8_t*>(nr::platform::ptr_to_u32(block) + 8);
    fields.data = data;
    fields.unknown_1c = 0;
    fields.unknown_20 = 0;
    fields.unknown_24 = 0;
    fields.unknown_28 = 0;
    fields.unknown_29 = 0;
    fields.unknown_2b = 0;
    fields.argument_2d = flag;
    fields.table = pcm_table;
    fields.cursor = data;
    release_wave_block<Free>(block);
    return voice;
}

inline void invoke_voice_source(void* source, unsigned slot) {
    using Action = void (__thiscall*)(void*);
    auto* const table = *static_cast<void** volatile*>(source);
    reinterpret_cast<Action>(table[slot])(source);
}

template <auto Free, auto ReturnCompressed>
void dispose_pcm_fields(WaveVoice* voice, void** base_table, void** pcm_table) {
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    void* const processor = _InterlockedExchangePointer(
        reinterpret_cast<void* volatile*>(&voice->unknown_1c), nullptr);
    fields.table = pcm_table;
    if (processor) {
        invoke_voice_source(processor, 2);
    } else if (auto* state = static_cast<CompressedWaveState*>(_InterlockedExchangePointer(
                   reinterpret_cast<void* volatile*>(&voice->unknown_20), nullptr))) {
        auto* const input = static_cast<WaveBlock*>(_InterlockedExchangePointer(
            reinterpret_cast<void* volatile*>(state), nullptr));
        release_wave_block<Free>(input);
        ReturnCompressed(state, 0x2ed);
    }
    if (void* const child = _InterlockedExchangePointer(
            reinterpret_cast<void* volatile*>(&voice->unknown_24), nullptr)) {
        using Destroy = void (__fastcall*)(void*, void**, WaveWord);
        auto* const table = *static_cast<void** volatile*>(child);
        reinterpret_cast<Destroy>(table[0])(child, table, 1);
    }
    auto* const block = static_cast<WaveBlock*>(_InterlockedExchangePointer(
        reinterpret_cast<void* volatile*>(&voice->input.block), nullptr));
    release_wave_block<Free>(block);
    fields.table = base_table;
}

inline void initialize_callback_fields(WaveVoice* voice, void** table, void* source) {
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    fields.table = table;
    fields.unknown_1c = nr::platform::ptr_to_u32(source);
    if (source) invoke_voice_source(source, 1);
}

inline void dispose_callback_fields(WaveVoice* voice, void** table) {
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    auto* const source = reinterpret_cast<void*>(fields.unknown_1c);
    fields.table = table;
    if (source) {
        invoke_voice_source(source, 2);
        fields.unknown_1c = 0;
    }
}

inline void copy_callback_fields(WaveVoice* copy, WaveVoice* original, void** base_table, void** table) {
    auto& source = *static_cast<volatile WaveVoice*>(original);
    auto& fields = *static_cast<volatile WaveVoice*>(copy);
    const auto argument = source.argument_04;
    const auto scale = reinterpret_cast<volatile WaveWord*>(original)[2];
    fields.argument_04 = argument;
    reinterpret_cast<volatile WaveWord*>(copy)[3] = reinterpret_cast<volatile WaveWord*>(original)[3];
    auto* const block = source.input.block;
    reinterpret_cast<volatile WaveWord*>(copy)[2] = scale;
    fields.table = base_table;
    fields.input.block = block;
    retain_wave_block(block);
    auto* const data = source.data;
    auto* const cursor = source.cursor;
    fields.data = data;
    const auto context = source.unknown_1c;
    fields.cursor = cursor;
    const auto state = source.unknown_20;
    fields.unknown_1c = context;
    const auto output = source.unknown_24;
    fields.unknown_20 = state;
    const auto flag = source.unknown_28;
    fields.unknown_24 = output;
    const auto word_29 = source.unknown_29;
    fields.unknown_28 = flag;
    const auto word_2b = source.unknown_2b;
    fields.unknown_29 = word_29;
    const auto argument_byte = source.argument_2d;
    fields.unknown_2b = word_2b;
    fields.argument_2d = argument_byte;
    fields.table = table;
}

__declspec(noinline) inline void* copy_callback_source_field(WaveVoice* voice, void* source) {
    void* clone = nullptr;
    if (source) {
        using Clone = void* (__thiscall*)(void*);
        auto* const table = *static_cast<void** volatile*>(source);
        clone = reinterpret_cast<Clone>(table[0])(source);
    }
    static_cast<volatile WaveVoice*>(voice)->unknown_1c = nr::platform::ptr_to_u32(clone);
    return clone;
}

}
