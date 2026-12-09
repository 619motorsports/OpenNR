#include "../platform/msvc_alias.h"
#include "startup_audio.h"
#include "startup_audio_bank_lifecycle.h"
#include "../core/crt_startup.h"
#include "../core/filter_startup.h"
#include "wave_factory.h"
#include "sound_curves.h"
#include "sound_bank_layout.h"
#include <cstddef>

// === src/menus/startup_audio_initialize.cpp ===
namespace nr2003::menus {

std::uint8_t audio_spatial_selection_00748429[1]{1};

using sound_bank_startup::destroy_sound_bank;
using sound_bank_startup::destroy_sound_buffer;
using sound_bank_startup::initialize_sound_bank;
using sound_bank_startup::initialize_sound_sample;

namespace {
// 00412370 restores the embedded buffer table before freeing the decoder.
void* __fastcall delete_sound_buffer_00412370(SoundBuffer* buffer, void*, std::uint32_t flags) {
    destroy_sound_buffer(*buffer, sound_sample_table_006ec874);
    if (flags & 1) ::_memFree(buffer);
    return buffer;
}

void __cdecl destroy_sound_banks_00556950() {
    for (unsigned i = 5; i != 0;)
        destroy_sound_bank(*reinterpret_cast<SoundBank*>(sound_banks_00bf9810[--i]), sound_sample_table_006ec874);
}

void __cdecl destroy_engine_sound_bank_00556a30() {
    destroy_sound_bank(*reinterpret_cast<SoundBank*>(engine_sound_bank_00bf7268), sound_sample_table_006ec874);
}
}

const void* const sound_sample_table_006ec874[]{reinterpret_cast<const void*>(delete_sound_buffer_00412370)};

void* __fastcall initialize_sound_sample_005578d0(void* sample, void*) {
    initialize_sound_sample(*static_cast<SoundSample*>(sample), sound_sample_table_006ec874);
    return sample;
}

void __cdecl initialize_sound_banks_005568f0() {
    for (auto& storage : sound_banks_00bf9810)
        initialize_sound_bank(*reinterpret_cast<SoundBank*>(storage), sound_sample_table_006ec874);
}

void __cdecl initialize_engine_sound_bank_00556990() {
    initialize_sound_bank(*reinterpret_cast<SoundBank*>(engine_sound_bank_00bf7268), sound_sample_table_006ec874);
}

void __cdecl start_sound_banks_005568e0() {
    initialize_sound_banks_005568f0();
    core::register_exit_006c4f40(destroy_sound_banks_00556950);
}

void __cdecl start_engine_sound_bank_00556980() {
    initialize_engine_sound_bank_00556990();
    core::register_exit_006c4f40(destroy_engine_sound_bank_00556a30);
}

}

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
using menus::sound_bank_startup::ModelBankDescriptor;

ModelBankDescriptor* model_bank_pair() {
    return reinterpret_cast<ModelBankDescriptor*>(main_zero_state_00761000 + (0x00763780 - 0x00761000));
}

void __cdecl destroy_model_bank_pair_00411e70() {
    menus::sound_bank_startup::destroy_model_bank_pair(model_bank_pair(), menus::sound_sample_table_006ec874);
}
}

// Main slot 164 at 00411D10 constructs the pair and registers reverse cleanup.
void __cdecl cpp_initializer_00411d10() {
    menus::sound_bank_startup::initialize_model_bank_pair(model_bank_pair(), menus::sound_sample_table_006ec874);
    register_exit_006c4f40(destroy_model_bank_pair_00411e70);
}
}

// === src/menus/startup_audio_bank_readers.cpp ===
namespace nr2003::menus {

using nr2003::core::file_read_exact_005cfdb6;
using nr2003::graphics::startup_allocate_005cfce4;
using nr2003::graphics::startup_free_005cfccc;
using nr2003::graphics::startup_open_005cfd0e;
using nr2003::graphics::startup_close_005cfd08;

namespace {

#pragma pack(push, 1)
struct DecoderType0 {
    const void* const* table;
    std::uint8_t unknown_04[28];
};
struct DecoderType1 {
    const void* const* table;
    std::uint8_t unknown_04[28];
    std::uint8_t flag_20;
    std::uint8_t unknown_21[0x840];
    const void* callbacks[3];
};
struct DecoderType2 {
    const void* const* table;
    std::uint8_t unknown_04[48];
    std::uint8_t flag_34;
    std::uint8_t unknown_35[0x818];
    const void* callbacks[3];
};
struct DecoderType4 { const void* const* table; };
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(DecoderType0) == 0x20), "");
NR_ASSERT_LAYOUT_32((sizeof(DecoderType1) == 0x86D), "");
NR_ASSERT_LAYOUT_32((offsetof(DecoderType1, callbacks) == 0x861), "");
NR_ASSERT_LAYOUT_32((sizeof(DecoderType2) == 0x859), "");
NR_ASSERT_LAYOUT_32((offsetof(DecoderType2, callbacks) == 0x84D), "");
NR_ASSERT_LAYOUT_32((sizeof(DecoderType4) == 4), "");

void* allocate_decoder(std::uint32_t kind, std::uint32_t bytes) {
    void* allocation = reinterpret_cast<void*>(static_cast<std::uintptr_t>(kind));
    if (startup_allocate_005cfce4(&allocation, bytes) == 0) return nullptr;
    return allocation;
}

}

void __fastcall read_sound_bank_004ea2d0(void* receiver, void*, ::PapyFile* file) {
    auto* bank = static_cast<SoundBank*>(receiver);
    auto* native_file = reinterpret_cast<nr2003::core::PapyFile*>(file);
    for (std::uint32_t index = 0; index != 32; ++index) {
        bank->ordered_samples[index] = &bank->samples[index];
    }

    file_read_exact_005cfdb6(native_file, &bank->version, 4);
    if (bank->version <= 1) return;

    file_read_exact_005cfdb6(native_file, bank->values_1824, 8);
    for (std::uint32_t index = 0; index != 8; ++index) {
        file_read_exact_005cfdb6(native_file, &bank->values_182c[index], 4);
        file_read_exact_005cfdb6(native_file, &bank->values_184c[index], 4);
    }
    for (std::uint32_t index = 0; index != 4; ++index) {
        file_read_exact_005cfdb6(native_file, &bank->values_186c[index], 4);
    }
    file_read_exact_005cfdb6(native_file, &bank->sample_count, 4);

    auto next = reinterpret_cast<std::uintptr_t>(bank->ordered_samples);
    for (std::int32_t index = 0; index < bank->sample_count; ++index) {
        auto* sample = *reinterpret_cast<SoundSample**>(next);
        read_sound_sample_004ea090(sample, nullptr, file, static_cast<std::uint32_t>(bank->version));
        sample = *reinterpret_cast<SoundSample**>(next);
        sample->index = static_cast<std::uint32_t>(index);
        next += sizeof(SoundSample*);
    }
}

void __fastcall release_sound_sample_004ea030(void* receiver, void*) {
    auto* sample = static_cast<SoundSample*>(receiver);
    if (!sample->resource) return;

    using Destroy = void (__thiscall*)(void*, std::uint32_t);
    const auto* table = *static_cast<const void* const**>(sample->resource);
    reinterpret_cast<Destroy>(const_cast<void*>(table[0]))(sample->resource, 1);
    sample->resource = nullptr;
}

std::int32_t __fastcall load_sound_sample_004ea050(void* receiver, void*) {
    auto* sample = static_cast<SoundSample*>(receiver);
    if (!sample->resource) {
        sample->resource = create_sound_sample_resource_004ed320(
            sample->filename, 1.0f, sample->value_a4 == 0 ? 1 : 0);
    }
    return sample->resource != nullptr ? 1 : 0;
}

void __fastcall read_sound_sample_004ea090(
    void* receiver, void*, ::PapyFile* file, std::uint32_t version) {
    auto* sample = static_cast<SoundSample*>(receiver);
    auto* native_file = reinterpret_cast<nr2003::core::PapyFile*>(file);
    file_read_exact_005cfdb6(native_file, sample->filename, 64);
    file_read_exact_005cfdb6(native_file, &sample->value_a0, 4);
    file_read_exact_005cfdb6(native_file, &sample->value_a4, 4);
    file_read_exact_005cfdb6(native_file, &sample->value_a8, 4);
    file_read_exact_005cfdb6(native_file, &sample->flag_b8, 1);
    file_read_exact_005cfdb6(native_file, &sample->value_ac, 4);
    file_read_exact_005cfdb6(native_file, &sample->value_b0, 4);
    read_sound_buffer_pair_004e9f30(&sample->buffer_pairs[1], nullptr, file, version);
    read_sound_buffer_pair_004e9f30(&sample->buffer_pairs[0], nullptr, file, version);
}

void __fastcall read_sound_buffer_pair_004e9f30(
    void* receiver, void*, ::PapyFile* file, std::uint32_t version) {
    auto* pair = static_cast<SoundBufferPair*>(receiver);
    read_sound_buffer_004e9e80(&pair->buffers[0], nullptr, file, version);
    read_sound_buffer_004e9e80(&pair->buffers[1], nullptr, file, version);
}

void __fastcall read_sound_buffer_004e9e80(
    void* receiver, void*, ::PapyFile* file, std::uint32_t version) {
    auto* buffer = static_cast<SoundBuffer*>(receiver);
    file_read_exact_005cfdb6(
        reinterpret_cast<nr2003::core::PapyFile*>(file), &buffer->decoder_kind, 4);
    select_sound_decoder_004e9d10(buffer, nullptr, buffer->decoder_kind);
    if (!buffer->decoder) return;

    using Read = void (__thiscall*)(void*, ::PapyFile*, std::uint32_t);
    const auto* table = *static_cast<const void* const**>(buffer->decoder);
    reinterpret_cast<Read>(const_cast<void*>(table[2]))(buffer->decoder, file, version);
}

void __fastcall select_sound_decoder_004e9d10(void* receiver, void*, std::uint32_t kind) {
    auto* buffer = static_cast<SoundBuffer*>(receiver);
    if (buffer->decoder) startup_free_005cfccc(buffer->decoder);
    buffer->decoder_kind = kind;

    switch (kind) {
    case 0:
        if (auto* decoder = static_cast<DecoderType0*>(allocate_decoder(kind, sizeof(DecoderType0)))) {
            decoder->table = sound_decoder_base_table_006f38dc;
            buffer->decoder = decoder;
            decoder->table = sound_decoder_type_0_table_006f3864;
            return;
        }
        break;
    case 1:
        if (auto* decoder = static_cast<DecoderType1*>(allocate_decoder(kind, sizeof(DecoderType1)))) {
            decoder->table = sound_decoder_base_table_006f38dc;
            buffer->decoder = decoder;
            decoder->flag_20 = 0;
            decoder->table = sound_decoder_type_1_table_006f3884;
            decoder->callbacks[0] = reinterpret_cast<const void*>(evaluate_exponential_boundary_004e9500);
            decoder->callbacks[1] = reinterpret_cast<const void*>(evaluate_exponential_first_004e9510);
            decoder->callbacks[2] = reinterpret_cast<const void*>(evaluate_exponential_cached_004e9540);
            return;
        }
        break;
    case 2:
        if (auto* decoder = static_cast<DecoderType2*>(allocate_decoder(kind, sizeof(DecoderType2)))) {
            decoder->table = sound_decoder_base_table_006f38dc;
            buffer->decoder = decoder;
            decoder->flag_34 = 0;
            decoder->table = sound_decoder_type_2_table_006f38b0;
            decoder->callbacks[0] = reinterpret_cast<const void*>(evaluate_bezier_first_004e9130);
            decoder->callbacks[1] = reinterpret_cast<const void*>(evaluate_bezier_cached_004e9180);
            decoder->callbacks[2] = reinterpret_cast<const void*>(evaluate_bezier_last_004e9200);
            return;
        }
        break;
    case 4:
        if (auto* decoder = static_cast<DecoderType4*>(allocate_decoder(kind, sizeof(DecoderType4)))) {
            decoder->table = sound_decoder_base_table_006f38dc;
            buffer->decoder = decoder;
            decoder->table = sound_decoder_type_4_table_006f3838;
            return;
        }
        break;
    default:
        break;
    }
    buffer->decoder = nullptr;
}

void* __cdecl create_sound_sample_resource_004ed320(
    const char* filename, float scale, std::int32_t option) {
    if (!filename || !*filename) return nullptr;

    auto* file = reinterpret_cast<::PapyFile*>(const_cast<char*>(filename));
    if (startup_open_005cfd0e(&file, filename) == 0) return nullptr;
    void* resource = create_wave_004ed370(
        reinterpret_cast<PapyFile*>(file), scale, option, -1);
    startup_close_005cfd08(file);
    return resource;
}

}
