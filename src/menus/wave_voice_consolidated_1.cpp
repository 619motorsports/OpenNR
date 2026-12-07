#include "../platform/ptr32.h"
#include "wave_voice_fields.h"
#include <intrin.h>
#include "wave_voice.h"
#include "wave_voice_pool.h"
#include "core/crt_startup.h"
#include "wave_voice_methods.h"
#include "sound_dispatch_voice.h"
#include "wave_voice_mono_22050.h"
#include "wave_voice_mono_5500.h"
#include "../core/task_clock_math.h"
#include "wave_voice_mono_22050_16.h"

// === src/menus/wave_voice_allocator.cpp ===
namespace nr2003::menus {


// Main 004F2190..004F21A6 reserves the last link as the empty sentinel.
__declspec(noinline) WaveVoice* __cdecl allocate_wave_voice_004f2190(std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* first = static_cast<WaveVoice*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* const volatile*>(first);
    pool->first = next;
    return first;
}

}

// === src/menus/wave_voice_pool.cpp ===
namespace nr2003::menus {


// Main 004ED270..004ED2BB reloads the stored stride after each link write.
__declspec(noinline) void __cdecl initialize_voice_pool_004ed270() {
    initialize_wave_pool_links<sizeof(WaveVoice)>(wave_voice_storage_00a57438);
}

// Main 004ED260 registers the single RET at 004ED2D0.
static void __cdecl finish_voice_pool_004ed2d0() {}

std::int32_t __cdecl start_voice_pool_004ed260() {
    initialize_voice_pool_004ed270();
    return core::register_exit_006c4f40(finish_voice_pool_004ed2d0);
}

// Main 004ED2F0..004ED2FA publishes the shared pool owner.
__declspec(noinline) void __cdecl bind_voice_pool_004ed2f0() {
    *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430) = &wave_voice_storage_00a57438.pool;
}

// Main 004F21B0..004F21C1 publishes the new tail before its previous link.
__declspec(noinline) void __cdecl free_wave_voice_004f21b0(WaveVoice* voice, std::uint32_t) {
    return_wave_pool_item(*static_cast<WaveVoicePool* volatile&>(wave_voice_pool_00a57430), voice);
}

}

// === src/menus/wave_voice_primitives.cpp ===
namespace nr2003::menus {

float __fastcall voice_unit_004ecee0(WaveVoice*) { return 1.0f; }
bool __fastcall voice_false_004ecef0(WaveVoice*) { return false; }
bool __fastcall voice_true_004ecf00(WaveVoice*) { return true; }
std::int32_t __fastcall pcm_one_004ee140(WaveVoice*) { return 1; }
std::int32_t __fastcall pcm_one_004ee150(WaveVoice*) { return 1; }

// Main 004EDC60 and Server 004ED770. A null input still gives cursor 8.
void __fastcall reset_pcm_cursor_004edc60(WaveVoice* voice) {
    auto* cursor = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(voice->input.block) + 8u);
    voice->unknown_28 = 0;
    voice->data = cursor;
    voice->cursor = cursor;
}

// Main 004F1250.
WaveBuffer* __fastcall initialize_empty_wave_buffer_004f1250(WaveBuffer* input) {
    input->block = nullptr;
    return input;
}

}

// === src/menus/wave_voice_lifetime.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

#pragma runtime_checks("", off)
// Main 004ECF10..004ECF2F captures the delete flag before publishing the base table.
__declspec(noinline) WaveVoice* __fastcall destroy_voice_base_004ecf10(WaveVoice* voice, void*, std::uint8_t) {
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto captured = *flag;
    static_cast<volatile WaveVoice*>(voice)->table = wave_voice_table_006f3938;
    if ((captured & 1u) != 0) mem_free_005cfccc(voice);
    return voice;
}
#pragma runtime_checks("", restore)

// Main 004EDBD0..004EDC51 prefers the processor before compressed-state release.
__declspec(noinline) void __fastcall dispose_pcm_voice_004edbd0(WaveVoice* voice) {
    dispose_pcm_fields<mem_free_005cfccc, free_compressed_state_004f0da0>(
        voice, wave_voice_table_006f3938, pcm_voice_table_006f39f4);
}

#pragma runtime_checks("", off)
// Main 004EE160..004EE181 checks the late delete flag before the null guard.
__declspec(noinline) WaveVoice* __fastcall destroy_pcm_voice_004ee160(WaveVoice* voice, void*, std::uint8_t) {
    dispose_pcm_voice_004edbd0(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0 && voice != nullptr) mem_free_005cfccc(voice);
    return voice;
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
// Main 004F2100..004F210A publishes the mono table before PCM disposal.
__declspec(noinline) void __fastcall dispose_mono_voice_004f2100(WaveVoice* voice) {
    static_cast<volatile WaveVoice*>(voice)->table = mono_11025_voice_table_006f3b3c;
    dispose_pcm_voice_004edbd0(voice);
}

// Main 004F2470..004F248F reads the delete flag after disposal.
__declspec(noinline) WaveVoice* __fastcall destroy_mono_voice_004f2470(WaveVoice* voice, void*, std::uint8_t) {
    dispose_mono_voice_004f2100(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) free_wave_voice_004f21b0(voice, 0x2E);
    return voice;
}
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)

// === src/menus/wave_voice_base_tables.cpp ===
namespace nr2003::menus {

void* wave_voice_table_006f3938[11] = {
    reinterpret_cast<void*>(destroy_voice_base_004ecf10),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00)
};

void* pcm_voice_table_006f39f4[13] = {
    reinterpret_cast<void*>(destroy_pcm_voice_004ee160),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

// Main 006F3C0C, 13 entries.
void* const callback_voice_table_006f3c0c[] = {
    reinterpret_cast<void*>(destroy_callback_voice_004f32a0),
    reinterpret_cast<void*>(clone_callback_voice_004f30e0),
    reinterpret_cast<void*>(callback_voice_duration_004f31a0),
    reinterpret_cast<void*>(read_callback_voice_004f3230),
    reinterpret_cast<void*>(seek_callback_voice_004f3260),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(callback_voice_noop_004f3280),
    reinterpret_cast<void*>(callback_voice_zero_004f3290),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}

// === src/menus/wave_voice_mono_table.cpp ===
namespace nr2003::menus {

void* mono_11025_voice_table_006f3b3c[13] = {
    reinterpret_cast<void*>(destroy_mono_voice_004f2470),
    reinterpret_cast<void*>(clone_mono_voice_004f2110),
    reinterpret_cast<void*>(mono_voice_length_004f21d0),
    reinterpret_cast<void*>(read_mono_voice_004f21f0),
    reinterpret_cast<void*>(skip_mono_voice_004f2330),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_voice_004f23f0),
    reinterpret_cast<void*>(mono_voice_position_004f2430),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}

// === src/menus/wave_voice_clone.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::menus {

// Main 004F2110..004F218A. Capture each lane at its native copy epoch.
__declspec(noinline) WaveVoice* __fastcall clone_mono_voice_004f2110(WaveVoice* voice) {
    using Word = std::uint32_t;
    auto* const result = allocate_wave_voice_004f2190(0x2eu);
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
    target[0] = nr::platform::ptr_to_u32(mono_11025_voice_table_006f3b3c);
    return result;
}
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)

// === src/menus/wave_voice_mono_22050_table.cpp ===
namespace nr2003::menus {

void* mono_22050_voice_table_006f3ad4[13] = {
    reinterpret_cast<void*>(destroy_mono_22050_voice_004f1ca0),
    reinterpret_cast<void*>(clone_mono_22050_voice_004f19e0),
    reinterpret_cast<void*>(mono_22050_voice_length_004f1aa0),
    reinterpret_cast<void*>(read_mono_22050_voice_004f1ac0),
    reinterpret_cast<void*>(skip_mono_22050_voice_004f1ba0),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_22050_voice_004f1c20),
    reinterpret_cast<void*>(mono_22050_voice_position_004f1c60),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}

// === src/menus/wave_voice_mono_22050_pool.cpp ===
namespace nr2003::menus {

// Main 004F1A60..004F1A76 retains the shared pool's reserved last link.
__declspec(noinline) WaveVoice* __cdecl allocate_wave_voice_004f1a60(std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* first = static_cast<WaveVoice*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* const volatile*>(first);
    pool->first = next;
    return first;
}

// Main 004F1A80..004F1A91 publishes the new tail before its previous link.
__declspec(noinline) void __cdecl free_wave_voice_004f1a80(WaveVoice* voice, std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* last = pool->last;
    pool->last = voice;
    *reinterpret_cast<WaveVoice* volatile*>(last) = voice;
}

}

// === src/menus/wave_voice_mono_22050_lifetime.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::menus {

// Main 004F19D0..004F19DA publishes the mono table before PCM disposal.
__declspec(noinline) void __fastcall dispose_mono_22050_voice_004f19d0(WaveVoice* voice) {
    static_cast<volatile WaveVoice*>(voice)->table = mono_22050_voice_table_006f3ad4;
    dispose_pcm_voice_004edbd0(voice);
}

// Main 004F1CA0..004F1CBF reads the delete flag after the disposal callback.
__declspec(noinline) WaveVoice* __fastcall destroy_mono_22050_voice_004f1ca0(WaveVoice* voice, void*, std::uint8_t) {
    dispose_mono_22050_voice_004f19d0(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) free_wave_voice_004f1a80(voice, 0x2E);
    return voice;
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/menus/wave_voice_mono_22050_length.cpp ===
namespace nr2003::menus {

// Main 004F1AA0..004F1AB8 returns the signed byte count unchanged.
__declspec(noinline) std::int32_t __fastcall mono_22050_voice_length_004f1aa0(WaveVoice* voice) {
    const volatile auto* state = voice;
    if (state->argument_2d != 0) return -1;
    const volatile auto* block = state->input.block;
    return block ? block->size : 0;
}

}

// === src/menus/wave_voice_mono_5500_construct.cpp ===
namespace nr2003::menus {

WaveVoice* __fastcall initialize_wave_voice_004f1cc0(
    WaveVoice* voice, void*, float scale, WaveBuffer input, std::int32_t argument) {
    WaveBuffer copy;
    copy_wave_buffer_004ee120(&copy, nullptr, &input);
    initialize_pcm_voice_004edb70(voice, nullptr, scale, copy, argument);
    voice->table = const_cast<void**>(mono_5500_voice_table_006f3b08);
    if (input.block && _InterlockedDecrement(reinterpret_cast<volatile long*>(&input.block->references)) == 0)
        mem_free_005cfccc(input.block);
    return voice;
}

}

// === src/menus/wave_voice_mono_5500_lifetime.cpp ===
namespace nr2003::menus {

void __fastcall dispose_mono_5500_voice_004f1d10(WaveVoice* voice) {
    voice->table = const_cast<void**>(mono_5500_voice_table_006f3b08);
    dispose_pcm_voice_004edbd0(voice);
}

WaveVoice* __fastcall clone_mono_5500_voice_004f1d20(WaveVoice* voice) {
    auto* copy = allocate_wave_voice_004f1da0(0x2E);
    if (!copy) return nullptr;
    const float scale = voice->scale;
    copy->argument_04 = voice->argument_04;
    copy->root_scale = voice->root_scale;
    auto* block = voice->input.block;
    copy->scale = scale;
    copy->table = wave_voice_table_006f3938;
    copy->input.block = block;
    if (block) _InterlockedIncrement(reinterpret_cast<volatile long*>(&block->references));
    copy->data = voice->data;
    copy->cursor = voice->cursor;
    copy->unknown_1c = voice->unknown_1c;
    copy->unknown_20 = voice->unknown_20;
    copy->unknown_24 = voice->unknown_24;
    copy->unknown_28 = voice->unknown_28;
    copy->unknown_29 = voice->unknown_29;
    copy->unknown_2b = voice->unknown_2b;
    copy->argument_2d = voice->argument_2d;
    copy->table = const_cast<void**>(mono_5500_voice_table_006f3b08);
    return copy;
}

WaveVoice* __fastcall destroy_mono_5500_voice_004f2090(WaveVoice* voice, void*, std::uint8_t flags) {
    dispose_mono_5500_voice_004f1d10(voice);
    if (flags & 1) free_wave_voice_004f1dc0(voice, 0x2E);
    return voice;
}

}

// === src/menus/wave_voice_mono_5500_playback.cpp ===
namespace nr2003::menus {

std::int32_t __fastcall mono_5500_voice_length_004f1de0(WaveVoice* voice) {
    if (voice->argument_2d) return -1;
    const auto bytes = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0;
    return static_cast<std::int32_t>(bytes << 2);
}

std::uint32_t __fastcall read_mono_5500_voice_004f1e00(
    WaveVoice* voice, void*, std::uint16_t* output, std::uint32_t count, std::uint32_t) {
    const auto size = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0;
    const auto loop_size = size << 2;
    auto* block = voice->input.block;
    auto* cursor = voice->data;
    auto* begin = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + 8);
    const auto bytes = block ? static_cast<std::uint32_t>(block->size) : 0;
    auto* end = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + bytes + 8);
    auto remaining = count;
    while (remaining && cursor != end) {
        const auto sample = static_cast<std::uint16_t>(static_cast<std::uint16_t>(*cursor ^ 0x80U) << 8);
        const auto phase = static_cast<std::uint8_t>(voice->unknown_28 + 1);
        *output++ = sample;
        voice->unknown_28 = phase & 3;
        cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (phase >> 2));
        --remaining;
    }
    if (remaining && voice->argument_2d && loop_size) {
        cursor = begin;
        while (remaining >= loop_size) {
            if (cursor != end) {
                auto phase = voice->unknown_28;
                do {
                    const auto sample = static_cast<std::uint16_t>(static_cast<std::uint16_t>(*cursor ^ 0x80U) << 8);
                    const auto next = static_cast<std::uint8_t>(phase + 1);
                    *output++ = sample;
                    cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (next >> 2));
                    phase = next & 3;
                } while (cursor != end);
                cursor = begin;
                voice->unknown_28 = phase;
            }
            remaining -= loop_size;
        }
        if (remaining) {
            auto phase = voice->unknown_28;
            do {
                const auto sample = static_cast<std::uint16_t>(static_cast<std::uint16_t>(*cursor ^ 0x80U) << 8);
                const auto next = static_cast<std::uint8_t>(phase + 1);
                *output++ = sample;
                cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (next >> 2));
                phase = next & 3;
            } while (--remaining);
            voice->unknown_28 = phase;
        }
    }
    voice->data = cursor;
    return count - remaining;
}

std::uint32_t __fastcall skip_mono_5500_voice_004f1f50(WaveVoice* voice, void*, std::uint32_t count) {
    const auto size = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0;
    const auto loop_size = size << 2;
    auto* block = voice->input.block;
    auto* cursor = voice->data;
    auto* begin = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + 8);
    const auto bytes = block ? static_cast<std::uint32_t>(block->size) : 0;
    auto* end = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + bytes + 8);
    auto remaining = count;
    while (remaining && cursor != end) {
        const auto phase = static_cast<std::uint8_t>(voice->unknown_28 + 1);
        voice->unknown_28 = phase & 3;
        cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (phase >> 2));
        --remaining;
    }
    if (remaining && voice->argument_2d && loop_size) {
        cursor = begin;
        while (remaining >= loop_size) remaining -= loop_size;
        if (remaining) {
            auto phase = voice->unknown_28;
            do {
                const auto next = static_cast<std::uint8_t>(phase + 1);
                cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (next >> 2));
                phase = next & 3;
            } while (--remaining);
            voice->unknown_28 = phase;
        }
    }
    voice->data = cursor;
    return count - remaining;
}

// Main 004F2010.
void __fastcall seek_mono_5500_voice_004f2010(WaveVoice* voice, void*, float position) {
    const auto byte_count = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0u;
    const auto seek_offset = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(static_cast<double>(byte_count) * static_cast<double>(position)));
    voice->data = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(voice->input.block) + seek_offset + 7u);
}

// Main 004F2050.
float __fastcall mono_5500_voice_position_004f2050(WaveVoice* voice) {
    const auto block = reinterpret_cast<std::uintptr_t>(voice->input.block);
    const auto cursor = reinterpret_cast<std::uintptr_t>(voice->data);
    const auto size = voice->input.block ? static_cast<std::int32_t>(voice->input.block->size) : 0;
    const auto delta = static_cast<std::int32_t>(cursor - (block + 8u));
    return static_cast<float>(static_cast<double>(delta) / static_cast<double>(size));
}

}

// === src/menus/wave_voice_mono_5500_pool.cpp ===
namespace nr2003::menus {

WaveVoice* __cdecl allocate_wave_voice_004f1da0(std::uint32_t) {
    auto* voice = wave_voice_pool_00a57430->first;
    if (voice == wave_voice_pool_00a57430->last) return nullptr;
    wave_voice_pool_00a57430->first = *static_cast<void**>(voice);
    return static_cast<WaveVoice*>(voice);
}

void __cdecl free_wave_voice_004f1dc0(WaveVoice* voice, std::uint32_t) {
    auto* last = wave_voice_pool_00a57430->last;
    wave_voice_pool_00a57430->last = voice;
    *static_cast<void**>(last) = voice;
}

}

// === src/menus/wave_voice_mono_5500_table.cpp ===
namespace nr2003::menus {

void* const mono_5500_voice_table_006f3b08[13] = {
    reinterpret_cast<void*>(destroy_mono_5500_voice_004f2090),
    reinterpret_cast<void*>(clone_mono_5500_voice_004f1d20),
    reinterpret_cast<void*>(mono_5500_voice_length_004f1de0),
    reinterpret_cast<void*>(read_mono_5500_voice_004f1e00),
    reinterpret_cast<void*>(skip_mono_5500_voice_004f1f50),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_5500_voice_004f2010),
    reinterpret_cast<void*>(mono_5500_voice_position_004f2050),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}

// === src/menus/wave_voice_mono_22050_16_table.cpp ===
namespace nr2003::menus {

void* mono_22050_16_voice_table_006f3aa0[13] = {
    reinterpret_cast<void*>(destroy_mono_22050_16_voice_004f1960),
    reinterpret_cast<void*>(clone_mono_22050_16_voice_004f1660),
    reinterpret_cast<void*>(mono_22050_16_voice_length_004f16e0),
    reinterpret_cast<void*>(read_mono_22050_16_voice_004f1750),
    reinterpret_cast<void*>(skip_mono_22050_16_voice_004f1850),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_mono_22050_16_voice_004f18e0),
    reinterpret_cast<void*>(mono_22050_16_voice_position_004f1920),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}

// === src/menus/wave_voice_mono_22050_16_pool.cpp ===
namespace nr2003::menus {

// Main 004F1710..004F1726 retains the shared pool's reserved last link.
__declspec(noinline) WaveVoice* __cdecl allocate_wave_voice_004f1710(std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* first = static_cast<WaveVoice*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* const volatile*>(first);
    pool->first = next;
    return first;
}

// Main 004F1730..004F1741 publishes the new tail before its previous link.
__declspec(noinline) void __cdecl free_wave_voice_004f1730(WaveVoice* voice, std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* last = pool->last;
    pool->last = voice;
    *reinterpret_cast<WaveVoice* volatile*>(last) = voice;
}

}

// === src/menus/wave_voice_mono_22050_16_lifetime.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::menus {

// Main 004F1650..004F165A publishes the mono table before PCM disposal.
__declspec(noinline) void __fastcall dispose_mono_22050_16_voice_004f1650(WaveVoice* voice) {
    static_cast<volatile WaveVoice*>(voice)->table = mono_22050_16_voice_table_006f3aa0;
    dispose_pcm_voice_004edbd0(voice);
}

// Main 004F1960..004F197F reads the delete flag after the disposal callback.
__declspec(noinline) WaveVoice* __fastcall destroy_mono_22050_16_voice_004f1960(WaveVoice* voice, void*, std::uint8_t) {
    dispose_mono_22050_16_voice_004f1650(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) free_wave_voice_004f1730(voice, 0x2E);
    return voice;
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/menus/wave_voice_mono_22050_16_length.cpp ===
namespace nr2003::menus {

// Main 004F16E0..004F1702 halves the signed byte count toward zero.
__declspec(noinline) std::int32_t __fastcall mono_22050_16_voice_length_004f16e0(WaveVoice* voice) {
    const volatile auto* state = voice;
    if (state->argument_2d != 0) return -1;
    const volatile auto* block = state->input.block;
    return block ? block->size / 2 : 0;
}

}
