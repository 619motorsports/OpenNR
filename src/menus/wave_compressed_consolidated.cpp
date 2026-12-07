#include "../platform/ptr32.h"
#include "wave_compressed.h"
#include "wave_voice_pool.h"
#include <intrin.h>
#include "runtime/vorbisfile_native.h"
#include "wave_compressed_playback.h"
#include <cstring>
#include "wave_compressed_lifetime.h"
#include "../core/crt_startup.h"

// === src/menus/wave_compressed_pool.cpp ===
namespace nr2003::menus {


// Main 004F0D80..004F0D96 reserves the final link as the empty sentinel.
__declspec(noinline) CompressedWaveState* __cdecl allocate_compressed_state_004f0d80(std::uint32_t) {
    volatile auto* pool = compressed_wave_pool_00acc8ac;
    auto* first = static_cast<CompressedWaveState*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* const volatile*>(first);
    pool->first = next;
    return first;
}

// Main 004F0DA0..004F0DB1 publishes the tail before its previous link.
__declspec(noinline) void __cdecl free_compressed_state_004f0da0(CompressedWaveState* state, std::uint32_t) {
    return_wave_pool_item(*static_cast<CompressedWavePool* volatile&>(compressed_wave_pool_00acc8ac), state);
}

}

// === src/menus/wave_compressed_callbacks.cpp ===
namespace nr2003::menus {

using nr2003::core::divide_signed64_006c6b50;

// Main 004F0BA0 / Server 004F06B0. The size home holds the return count during the copy.
#pragma runtime_checks("", off)
__declspec(noinline) std::uint32_t __cdecl read_compressed_callback_004f0ba0(
    void*, std::uint32_t, std::uint32_t, CompressedWaveState*) {
    using Word = std::uint32_t;
    auto* const homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word state = homes[3];
    auto* const block = *reinterpret_cast<WaveBlock* const volatile*>(state);
    std::int32_t size = 0;
    if (block) {
        auto& refs = static_cast<volatile WaveBlock*>(block)->references;
        const auto count = refs;
        size = static_cast<volatile WaveBlock*>(block)->size;
        refs = count + 1;
        const auto remaining = refs - 1;
        refs = remaining;
        if (!remaining) {
            dispose_wave_block_004f0f90(block);
            mem_free_005cfccc(block);
        }
    }
    if (size <= 0) return 0;

    const auto high = *reinterpret_cast<const volatile Word*>(state + 0x2e4);
    const auto low = *reinterpret_cast<const volatile Word*>(state + 0x2e0);
    const auto element_size = homes[1];
    const auto offset = (static_cast<std::uint64_t>(high) << 32) | low;
    const auto available = static_cast<std::int64_t>(static_cast<std::uint64_t>(size) - offset);
    const auto count = divide_signed64_006c6b50(available, element_size);
    const auto requested = homes[2];
    homes[1] = count < requested ? static_cast<Word>(count) : requested;

    if (block) ++static_cast<volatile WaveBlock*>(block)->references;
    const auto bytes = homes[1] * element_size;
    const auto source = nr::platform::ptr_to_u32(block) + 8u + low;
    const auto destination = homes[0];
    __movsd(reinterpret_cast<unsigned long*>(destination),
        reinterpret_cast<const unsigned long*>(source), bytes / 4);
    const auto whole = bytes & ~3u;
    __movsb(reinterpret_cast<unsigned char*>(destination + whole),
        reinterpret_cast<const unsigned char*>(source + whole), bytes & 3u);
    if (block) {
        auto& refs = static_cast<volatile WaveBlock*>(block)->references;
        const auto remaining = refs - 1;
        refs = remaining;
        if (!remaining) mem_free_005cfccc(block);
    }

    auto* const position = reinterpret_cast<volatile Word*>(homes[3] + 0x2e0);
    const auto prior_low = position[0];
    const auto prior_high = position[1];
    const auto next_low = prior_low + bytes;
    position[0] = next_low;
    position[1] = prior_high + static_cast<Word>(next_low < prior_low);
    return homes[1];
}

// Main 004F0C90..004F0D36. End-relative seeks subtract the requested offset.
__declspec(noinline) std::int32_t __cdecl seek_compressed_callback_004f0c90(
    CompressedWaveState*, std::int64_t, std::int32_t) {
    using Word = std::uint32_t;
    auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word state = homes[0];
    const Word block = *reinterpret_cast<const volatile Word*>(state);
    std::int32_t size = 0;
    if (block != 0) {
        const Word references = *reinterpret_cast<const volatile Word*>(block);
        size = *reinterpret_cast<const volatile std::int32_t*>(block + 4u);
        *reinterpret_cast<volatile Word*>(block) = references + 1u;
    }
    if (block != 0) {
        const Word remaining = *reinterpret_cast<const volatile Word*>(block) - 1u;
        *reinterpret_cast<volatile Word*>(block) = remaining;
        if (remaining == 0) mem_free_005cfccc(reinterpret_cast<void*>(block));
    }
    if (size <= 0) return -1;
    const Word origin = homes[3];
    Word low;
    Word high;
    if (origin == 0) {
        low = homes[1];
        high = homes[2];
    } else if (origin == 1) {
        const Word prior_low = *reinterpret_cast<const volatile Word*>(state + 0x2e0u);
        const Word requested_low = homes[1];
        const Word requested_high = homes[2];
        low = prior_low + requested_low;
        const Word prior_high = *reinterpret_cast<const volatile Word*>(state + 0x2e4u);
        high = prior_high + requested_high + static_cast<Word>(low < prior_low);
    } else if (origin == 2) {
        const Word requested_low = homes[1];
        const Word requested_high = homes[2];
        const Word total = static_cast<Word>(size);
        low = total - requested_low;
        high = 0u - requested_high - static_cast<Word>(total < requested_low);
    } else {
        return -1;
    }
    if (high != 0 || low > static_cast<Word>(size)) return -1;
    *reinterpret_cast<volatile Word*>(state + 0x2e0u) = low;
    *reinterpret_cast<volatile Word*>(state + 0x2e4u) = high;
    return 0;
}
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)

// === src/menus/wave_compressed_primitives.cpp ===
namespace nr2003::menus {

// Main 004F0D40..004F0D42.
__declspec(noinline) std::int32_t __cdecl close_compressed_callback_004f0d40(CompressedWaveState*) {
    return 0;
}

// Main 004F0D50..004F0D5A reads only the low offset word.
__declspec(noinline) std::int32_t __cdecl tell_compressed_callback_004f0d50(CompressedWaveState* state) {
    return *reinterpret_cast<const volatile std::int32_t*>(&state->byte_offset);
}

// Main 004F0D60..004F0D7E retains the separate low and high offset stores.
__declspec(noinline) CompressedWaveState* __fastcall initialize_compressed_state_004f0d60(CompressedWaveState* state) {
    volatile auto* output = state;
    output->input.block = nullptr;
    auto* offset = reinterpret_cast<volatile std::uint32_t*>(&state->byte_offset);
    offset[0] = 0;
    offset[1] = 0;
    output->output_bytes = 0;
    output->valid = 0;
    return state;
}

// Main 004F0F90 contains only RET.
__declspec(noinline) void __fastcall dispose_wave_block_004f0f90(WaveBlock*) {}

}

// === src/menus/wave_compressed_decode.cpp ===
namespace nr2003::menus {
namespace {

const ::VorbisCallbacks callbacks{
    reinterpret_cast<decltype(::VorbisCallbacks::read)>(read_compressed_callback_004f0ba0),
    reinterpret_cast<decltype(::VorbisCallbacks::seek)>(seek_compressed_callback_004f0c90),
    reinterpret_cast<decltype(::VorbisCallbacks::close)>(close_compressed_callback_004f0d40),
    reinterpret_cast<decltype(::VorbisCallbacks::tell)>(tell_compressed_callback_004f0d50),
};

void drop_block(WaveBlock* block) {
    if (!block) return;
    auto& references = static_cast<volatile WaveBlock*>(block)->references;
    const auto remaining = references - 1;
    references = remaining;
    if (!remaining) mem_free_005cfccc(block);
}

} // namespace

// Main 004F0DC0 / Server 004F08D0 open the decoder with an owned memory source.
bool __fastcall decode_compressed_wave_004f0dc0(CompressedWaveState* state, void*, WaveBuffer copy,
    std::uint16_t* channels, std::uint32_t* rate) {
    auto* const block = copy.block;
    if (block) ++static_cast<volatile WaveBlock*>(block)->references;
    auto& fields = *static_cast<volatile CompressedWaveState*>(state);
    drop_block(fields.input.block);
    fields.input.block = block;

    auto* const decoder = reinterpret_cast<::VorbisFile*>(state->decoder);
    const bool failed = ::ov_open_callbacks(state, decoder, nullptr, 0, callbacks) != 0;
    if (!failed) {
        auto* const info = ::ov_info(decoder, -1);
        const auto count = *reinterpret_cast<const volatile std::uint16_t*>(&info->channels);
        fields.info = reinterpret_cast<VorbisInfo*>(info);
        const auto frequency = static_cast<const volatile ::VorbisInfo*>(info)->rate;
        *static_cast<volatile std::uint16_t*>(channels) = count;
        *static_cast<volatile std::uint32_t*>(rate) = static_cast<std::uint32_t>(frequency);
        fields.pcm_total_low = static_cast<std::uint32_t>(::ov_pcm_total(decoder, -1));
        fields.bitstream = 0;
        fields.valid = 1;
    }
    drop_block(block);
    return failed;
}

// Main 004F0EF0 / Server 004F0A00 clear validity after ov_clear.
void __fastcall close_compressed_wave_004f0ef0(CompressedWaveState* state) {
    ::ov_clear(reinterpret_cast<::VorbisFile*>(state->decoder));
    static_cast<volatile CompressedWaveState*>(state)->valid = 0;
}

} // namespace nr2003::menus

namespace nr2003::server {
using namespace menus;

CompressedWaveState* __fastcall initialize_compressed_state_004f0870(CompressedWaveState* state) {
    return initialize_compressed_state_004f0d60(state);
}

bool __fastcall decode_compressed_wave_004f08d0(CompressedWaveState* state, void*, WaveBuffer copy,
    std::uint16_t* channels, std::uint32_t* rate) {
    return decode_compressed_wave_004f0dc0(state, nullptr, copy, channels, rate);
}

void __fastcall close_compressed_wave_004f0a00(CompressedWaveState* state) {
    close_compressed_wave_004f0ef0(state);
}

}

// === src/menus/wave_compressed_decoder_playback.cpp ===
namespace nr2003::menus {

void __fastcall reset_compressed_decoder_004f0ea0(CompressedWaveState* state) {
    if (state->valid) {
        ::ov_pcm_seek(reinterpret_cast<::VorbisFile*>(state->decoder), 0);
        state->output_bytes = 0;
    }
}

void __fastcall seek_compressed_decoder_004f0ed0(CompressedWaveState* state, void*, std::uint32_t position) {
    if (state->valid) ::ov_pcm_seek(reinterpret_cast<::VorbisFile*>(state->decoder), position);
}

std::uint32_t __fastcall read_compressed_decoder_004f0f10(
    CompressedWaveState* state, void*, void* output, std::uint32_t frames) {
    if (!state->valid) return 0;
    std::uint32_t channels;
    std::memcpy(&channels, reinterpret_cast<const std::uint8_t*>(state->info) + 4, sizeof(channels));
    auto remaining = channels * frames * 2U;
    std::uint32_t produced = 0;
    do {
        const auto count = ::ov_read(reinterpret_cast<::VorbisFile*>(state->decoder),
            reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(output) + produced),
            static_cast<std::int32_t>(remaining), 0, 2, 1, &state->bitstream);
        if (count <= 0) break;
        remaining -= static_cast<std::uint32_t>(count);
        produced += static_cast<std::uint32_t>(count);
    } while (static_cast<std::int32_t>(remaining) > 0);
    state->output_bytes += produced;
    return produced;
}

}

// === src/menus/wave_compressed_lifetime.cpp ===
namespace nr2003::menus {

WaveVoice* __fastcall initialize_compressed_voice_004f0fa0(
    WaveVoice* voice, void*, float scale, std::int32_t argument, CompressedWaveState* state) {
    WaveBuffer input;
    initialize_empty_wave_buffer_004f1250(&input);
    initialize_pcm_voice_004edb70(voice, nullptr, scale, input, argument);
    voice->table = const_cast<void**>(compressed_voice_table_006f3a38);
    voice->unknown_20 = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(state));
    return voice;
}

void __fastcall dispose_compressed_voice_004f0fd0(WaveVoice* voice) {
    auto* state = static_cast<CompressedWaveState*>(_InterlockedExchangePointer(
        reinterpret_cast<void* volatile*>(&voice->unknown_20), nullptr));
    voice->table = const_cast<void**>(compressed_voice_table_006f3a38);
    if (state) {
        auto* block = static_cast<WaveBlock*>(_InterlockedExchangePointer(
            reinterpret_cast<void* volatile*>(&state->input.block), nullptr));
        if (block && _InterlockedDecrement(reinterpret_cast<volatile long*>(&block->references)) == 0)
            mem_free_005cfccc(block);
        free_compressed_state_004f0da0(state, 0x2ED);
    }
    dispose_pcm_voice_004edbd0(voice);
}

WaveVoice* __fastcall destroy_compressed_voice_004f1230(WaveVoice* voice, void*, std::uint8_t flags) {
    dispose_compressed_voice_004f0fd0(voice);
    if (flags & 1) free_wave_voice_004f1100(voice, 0x2E);
    return voice;
}

}

// === src/menus/wave_compressed_voice_pool.cpp ===
namespace nr2003::menus {

WaveVoice* __cdecl allocate_wave_voice_004f10e0(std::uint32_t) {
    auto* first = static_cast<WaveVoice*>(wave_voice_pool_00a57430->first);
    if (first == wave_voice_pool_00a57430->last) return nullptr;
    wave_voice_pool_00a57430->first = first->table;
    return first;
}

void __cdecl free_wave_voice_004f1100(WaveVoice* voice, std::uint32_t) {
    auto* last = wave_voice_pool_00a57430->last;
    wave_voice_pool_00a57430->last = voice;
    std::memcpy(last, &voice, sizeof(voice));
}

}

// === src/menus/wave_compressed_state_storage.cpp ===
namespace nr2003::menus {


void __cdecl initialize_compressed_pool_004f0b10() {
    initialize_wave_pool_links<sizeof(CompressedWaveState)>(compressed_wave_storage_00ac6af8);
}

void __cdecl bind_compressed_pool_004f0b90() {
    compressed_wave_pool_00acc8ac = &compressed_wave_storage_00ac6af8.pool;
}

}

// === src/menus/wave_compressed_startup.cpp ===
namespace nr2003::menus {

void __cdecl finalize_compressed_pool_004f0b70() {}

std::int32_t __cdecl register_compressed_pool_exit_004f0b60() {
    return nr2003::core::register_exit_006c4f40(finalize_compressed_pool_004f0b70);
}

std::int32_t __cdecl start_compressed_pool_004f0b00() {
    initialize_compressed_pool_004f0b10();
    return register_compressed_pool_exit_004f0b60();
}

void __cdecl start_compressed_pool_binding_004f0b80() {
    bind_compressed_pool_004f0b90();
}

}

// === src/menus/wave_compressed_voice_table.cpp ===
namespace nr2003::menus {

void* const compressed_voice_table_006f3a38[13] = {
    reinterpret_cast<void*>(destroy_compressed_voice_004f1230),
    reinterpret_cast<void*>(clone_compressed_voice_004f1020),
    reinterpret_cast<void*>(compressed_voice_length_004f10c0),
    reinterpret_cast<void*>(read_compressed_voice_004f1120),
    reinterpret_cast<void*>(skip_compressed_voice_004f1140),
    reinterpret_cast<void*>(reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(seek_compressed_voice_004f11a0),
    reinterpret_cast<void*>(compressed_voice_position_004f11e0),
    reinterpret_cast<void*>(voice_unit_004ecee0),
    reinterpret_cast<void*>(voice_false_004ecef0),
    reinterpret_cast<void*>(voice_true_004ecf00),
    reinterpret_cast<void*>(pcm_one_004ee140),
    reinterpret_cast<void*>(pcm_one_004ee150)
};

}

// === src/menus/wave_compressed_clone.cpp ===
namespace nr2003::menus {

CompressedWaveState* __fastcall compressed_voice_state_004ed680(WaveVoice* voice) {
    return reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
}

void __fastcall rebuild_compressed_voice_state_004ed690(WaveVoice* voice, void*, WaveVoice* source) {
    if (!compressed_voice_state_004ed680(source)) return;
    std::uint32_t rate = 0;
    std::uint32_t channels = 0;
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    if (state) {
        auto* block = static_cast<WaveBlock*>(_InterlockedExchangePointer(
            reinterpret_cast<void* volatile*>(&state->input.block), nullptr));
        if (block && _InterlockedDecrement(reinterpret_cast<volatile long*>(&block->references)) == 0)
            mem_free_005cfccc(block);
        free_compressed_state_004f0da0(state, 0x2ED);
    }
    state = allocate_compressed_state_004f0d80(0x2ED);
    if (state) state = initialize_compressed_state_004f0d60(state);
    voice->unknown_20 = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(state));
    if (!state) return;
    WaveBuffer input{compressed_voice_state_004ed680(source)->input.block};
    if (input.block) _InterlockedIncrement(reinterpret_cast<volatile long*>(&input.block->references));
    read_compressed_wave_004edd70(&input, state, reinterpret_cast<std::uint16_t*>(&channels), &rate);
    auto* block = input.block;
    if (block && _InterlockedDecrement(reinterpret_cast<volatile long*>(&block->references)) == 0)
        mem_free_005cfccc(block);
}

WaveVoice* __fastcall clone_compressed_voice_004f1020(WaveVoice* voice) {
    auto* copy = allocate_wave_voice_004f10e0(0x2E);
    if (copy) {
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
        copy->table = const_cast<void**>(compressed_voice_table_006f3a38);
    }
    // Preserve the original unchecked store even when allocation returns null.
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(copy) + 0x20) = 0;
    rebuild_compressed_voice_state_004ed690(copy, nullptr, voice);
    return copy;
}

}
