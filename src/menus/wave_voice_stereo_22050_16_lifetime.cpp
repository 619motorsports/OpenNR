#include "wave_voice_stereo_22050_16.h"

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
