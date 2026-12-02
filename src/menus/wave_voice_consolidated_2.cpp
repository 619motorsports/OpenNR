#include "wave_voice_methods.h"
#include <intrin.h>
#include "wave_voice_stereo_22050_16.h"

// === src/menus/wave_voice_mono.cpp ===
namespace nr2003::menus {

// Main 004F21D0..004F21EC doubles the byte count with DWORD wrap.
__declspec(noinline) std::int32_t __fastcall mono_voice_length_004f21d0(WaveVoice* voice) {
    const volatile auto* state = voice;
    if (state->argument_2d != 0) return -1;
    const volatile auto* block = state->input.block;
    return block ? static_cast<std::int32_t>(static_cast<std::uint32_t>(block->size) * 2u) : 0;
}

#pragma runtime_checks("", off)
// Main 004F21F0..004F2328 retains per-sample phase stores and the public tail counter.
__declspec(noinline) std::uint32_t __fastcall read_mono_voice_004f21f0(WaveVoice* voice, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    Word cursor = reinterpret_cast<Word>(object->data);
    const Word loop_samples = first_bytes + first_bytes;
    const Word second = reinterpret_cast<Word>(object->input.block);
    const Word begin = second + 8u;
    const Word second_bytes = second != 0 ? *reinterpret_cast<const volatile Word*>(second + 4u) : 0;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[1];
    const volatile Word end = second + second_bytes + 8u;
    if (remaining != 0) {
        Word output = homes[0];
        while (remaining != 0 && cursor != end) {
            const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
            *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
            output += 2u;
            const auto phase = object->unknown_28;
            object->unknown_28 = static_cast<std::uint8_t>(phase ^ 1u);
            cursor += phase;
            --remaining;
        }
        if (remaining != 0 && object->argument_2d != 0 && loop_samples != 0) {
            cursor = begin;
            while (remaining >= loop_samples) {
                if (begin != end) {
                    auto phase = object->unknown_28;
                    do {
                        const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
                        *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
                        output += 2u;
                        cursor += phase;
                        phase = static_cast<std::uint8_t>(phase ^ 1u);
                    } while (cursor != end);
                    object->unknown_28 = phase;
                }
                remaining -= loop_samples;
                cursor = begin;
            }
            if (remaining != 0) {
                auto phase = object->unknown_28;
                homes[0] = remaining;
                Word tail;
                do {
                    const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
                    *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
                    output += 2u;
                    cursor += phase;
                    tail = homes[0] - 1u;
                    phase = static_cast<std::uint8_t>(phase ^ 1u);
                    --remaining;
                    homes[0] = tail;
                } while (tail != 0);
                object->unknown_28 = phase;
            }
        }
    }
    const Word result = homes[1] - remaining;
    object->data = reinterpret_cast<std::uint8_t*>(cursor);
    return result;
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
// Main 004F2330..004F23E0 publishes each initial phase, then batches the wrapped tail phase.
__declspec(noinline) std::uint32_t __fastcall skip_mono_voice_004f2330(WaveVoice* voice, void*, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word loop_samples = first_bytes + first_bytes;
    const Word second = reinterpret_cast<Word>(object->input.block);
    Word cursor = reinterpret_cast<Word>(object->data);
    const Word begin = second + 8u;
    const Word second_bytes = second != 0 ? *reinterpret_cast<const volatile Word*>(second + 4u) : 0;
    const auto* request = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = *request;
    const Word end = second + second_bytes + 8u;
    while (remaining != 0 && cursor != end) {
        const auto phase = object->unknown_28;
        object->unknown_28 = static_cast<std::uint8_t>(phase ^ 1u);
        cursor += phase;
        --remaining;
    }
    if (remaining != 0 && object->argument_2d != 0 && loop_samples != 0) {
        cursor = begin;
        while (remaining >= loop_samples) remaining -= loop_samples;
        if (remaining != 0) {
            auto phase = object->unknown_28;
            Word tail = remaining;
            do {
                cursor += phase;
                phase = static_cast<std::uint8_t>(phase ^ 1u);
                --remaining;
            } while (--tail != 0);
            object->unknown_28 = phase;
        }
    }
    const Word original = *request;
    object->data = reinterpret_cast<std::uint8_t*>(cursor);
    return original - remaining;
}
#pragma runtime_checks("", restore)

// Main 004F23F0.
void __fastcall seek_mono_voice_004f23f0(WaveVoice* voice, void*, float position) {
    const auto size = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0u;
    const auto seek_offset = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(static_cast<double>(size) * static_cast<double>(position)));
    voice->data = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(voice->input.block) + seek_offset + 7u);
}

// Main 004F2430.
float __fastcall mono_voice_position_004f2430(WaveVoice* voice) {
    const auto block = reinterpret_cast<std::uintptr_t>(voice->input.block);
    const auto cursor = reinterpret_cast<std::uintptr_t>(voice->data);
    const auto size = voice->input.block ? static_cast<std::int32_t>(voice->input.block->size) : 0;
    const auto delta = static_cast<std::int32_t>(cursor - (block + 8u));
    return static_cast<float>(static_cast<double>(delta) / static_cast<double>(size));
}

}
#pragma runtime_checks("", restore)

// === src/menus/wave_voice_stereo_22050_16_lifetime.cpp ===
namespace nr2003::menus {

WaveVoice* __cdecl allocate_wave_voice_004f1370(std::uint32_t) {
    auto* pool = static_cast<volatile WaveVoicePool*>(wave_voice_pool_00a57430);
    auto* first = pool->first;
    auto* last = pool->last;
    if (first == last) return nullptr;
    pool->first = *static_cast<void* volatile*>(first);
    return static_cast<WaveVoice*>(first);
}

void __cdecl free_wave_voice_004f1390(WaveVoice* voice, std::uint32_t) {
    auto* pool = static_cast<volatile WaveVoicePool*>(wave_voice_pool_00a57430);
    auto* last = pool->last;
    pool->last = voice;
    *static_cast<void* volatile*>(last) = voice;
}

WaveVoice* __fastcall initialize_wave_voice_004f1260(WaveVoice* voice, void*, float scale,
    WaveBuffer buffer, std::int32_t repeat) {
    auto repeat_value = *static_cast<volatile std::int32_t*>(&repeat);
    WaveBuffer copy;
    copy_wave_buffer_004ee120(&copy, nullptr, &buffer);
    auto bits = *reinterpret_cast<volatile std::uint32_t*>(&scale);
    using Initialize = WaveVoice* (__fastcall*)(WaveVoice*, void*, std::uint32_t, WaveBuffer, std::int32_t);
    reinterpret_cast<Initialize>(initialize_pcm_voice_004edb70)(voice, nullptr, bits, copy, repeat_value);
    auto* block = static_cast<volatile WaveBuffer*>(&buffer)->block;
    static_cast<volatile WaveVoice*>(voice)->table = const_cast<void**>(stereo_22050_16_voice_table_006f3a6c);
    if (block) {
        auto* references = reinterpret_cast<volatile std::uint32_t*>(block);
        *references = *references - 1;
        if (*references == 0) mem_free_005cfccc(block);
    }
    return voice;
}

void __fastcall dispose_stereo_22050_16_voice_004f12b0(WaveVoice* voice) {
    static_cast<volatile WaveVoice*>(voice)->table = const_cast<void**>(stereo_22050_16_voice_table_006f3a6c);
    dispose_pcm_voice_004edbd0(voice);
}

WaveVoice* __fastcall clone_stereo_22050_16_voice_004f12c0(WaveVoice* voice) {
    auto* result = allocate_wave_voice_004f1370(0x2e);
    if (!result) return nullptr;
    auto* source = static_cast<volatile WaveVoice*>(voice);
    auto* target = static_cast<volatile WaveVoice*>(result);
    auto argument = source->argument_04;
    auto scale = *reinterpret_cast<volatile std::uint32_t*>(&voice->scale);
    target->argument_04 = argument;
    auto root_scale = *reinterpret_cast<volatile std::uint32_t*>(&voice->root_scale);
    *reinterpret_cast<volatile std::uint32_t*>(&result->root_scale) = root_scale;
    auto* block = source->input.block;
    *reinterpret_cast<volatile std::uint32_t*>(&result->scale) = scale;
    target->table = wave_voice_table_006f3938;
    target->input.block = block;
    if (block) {
        auto& references = static_cast<volatile WaveBlock*>(block)->references;
        references = references + 1;
    }
    auto* data = source->data;
    auto* cursor = source->cursor;
    target->data = data;
    auto value_1c = source->unknown_1c;
    target->cursor = cursor;
    auto value_20 = source->unknown_20;
    target->unknown_1c = value_1c;
    auto value_24 = source->unknown_24;
    target->unknown_20 = value_20;
    auto value_28 = source->unknown_28;
    target->unknown_24 = value_24;
    auto value_29 = source->unknown_29;
    target->unknown_28 = value_28;
    auto value_2b = source->unknown_2b;
    target->unknown_29 = value_29;
    auto value_2d = source->argument_2d;
    target->unknown_2b = value_2b;
    target->argument_2d = value_2d;
    target->table = const_cast<void**>(stereo_22050_16_voice_table_006f3a6c);
    return result;
}

std::int32_t __fastcall stereo_22050_16_voice_length_004f1340(WaveVoice* voice) {
    auto* source = static_cast<volatile WaveVoice*>(voice);
    if (source->argument_2d) return -1;
    auto* block = source->input.block;
    auto size = block ? static_cast<volatile WaveBlock*>(block)->size : 0;
    return size / 4;
}

std::uint8_t __fastcall stereo_22050_16_voice_format_004f15d0(WaveVoice*) {
    return 1;
}

WaveVoice* __fastcall destroy_stereo_22050_16_voice_004f15e0(WaveVoice* voice, void*, std::uint8_t flags) {
    dispose_stereo_22050_16_voice_004f12b0(voice);
    if (flags & 1) free_wave_voice_004f1390(voice, 0x2e);
    return voice;
}

// Main 006F3A6C has thirteen slots and its own stereo format flag.
void* const stereo_22050_16_voice_table_006f3a6c[13]{
    reinterpret_cast<void*>(destroy_stereo_22050_16_voice_004f15e0),
    reinterpret_cast<void*>(clone_stereo_22050_16_voice_004f12c0),
    reinterpret_cast<void*>(stereo_22050_16_voice_length_004f1340),
    reinterpret_cast<void*>(read_stereo_22050_16_voice_004f13b0),
    reinterpret_cast<void*>(skip_stereo_22050_16_voice_004f14c0),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_stereo_22050_16_voice_004f1550),
    reinterpret_cast<void*>(stereo_22050_16_voice_position_004f1590),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(stereo_22050_16_voice_format_004f15d0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150),
};

}
