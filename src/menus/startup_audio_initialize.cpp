#include "startup_audio.h"
#include "startup_audio_bank_lifecycle.h"
#include "../core/crt_startup.h"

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
