#include "startup_audio.h"
#include "startup_audio_bank_lifecycle.h"

namespace nr2003::menus {

using sound_bank_startup::load_sound_banks;
using sound_bank_startup::release_sound_banks;

// Main 00556A50 and 00556BB0.
std::int32_t __cdecl load_sound_banks_00556a50() {
    return load_sound_banks<load_sound_resource_00593ad0, release_sound_resource_00593cc0,
        read_sound_bank_004ea2d0, load_sound_sample_004ea050, create_sound_bank_resource_004ea990>(
        reinterpret_cast<SoundBank*>(sound_banks_00bf9810),
        *reinterpret_cast<SoundBank*>(engine_sound_bank_00bf7268), sound_bank_resources_00c0150c,
        tire_bank_filenames_0074d0dc, sound_directory_0074da60, engine_sound_filename_0074da68);
}

void __cdecl release_sound_banks_00556bb0() {
    release_sound_banks<release_sound_resource_00593cc0, release_sound_sample_004ea030>(
        reinterpret_cast<SoundBank*>(sound_banks_00bf9810),
        *reinterpret_cast<SoundBank*>(engine_sound_bank_00bf7268), sound_bank_resources_00c0150c);
}

}

