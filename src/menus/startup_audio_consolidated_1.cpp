#include "startup_audio.h"
#include "startup_audio_bank_lifecycle.h"

// === src/menus/startup_audio.cpp ===
namespace nr2003::core {

using namespace nr2003::menus;
using nr2003::graphics::startup_home_005cfd1a;
using nr2003::graphics::startup_chdir_005cfd14;

// Main 00556D40.
std::int32_t __cdecl begin_00556d40() {
    if (!startup_chdir_005cfd14(startup_home_005cfd1a())) {
        return 0;
    }
    initialize_sound_flags_00557400();
    if (!mode_0056e2b0() && begin_audio_device_004ee810(0)) {
        if (!load_sound_banks_00556a50()) {
            return 0;
        }
        begin_sound_dispatch_00453070();
    }
    return 1;
}

// Main 00556D90.
void __cdecl end_00556d90() {
    end_sound_dispatch_00453090();
    release_sound_banks_00556bb0();
    end_audio_device_004ee920();
}

// Main 0057DD30.
std::int32_t __cdecl begin_0057dd30() {
    return 1;
}

// Main 0057DD40.
void __cdecl end_0057dd40() {}

}

// === src/menus/startup_audio_flags.cpp ===
namespace nr2003::menus {


// Main 00557400.
void __cdecl initialize_sound_flags_00557400() {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(sound_flags_00c01290);
    for (std::size_t i = 0; i < 20; ++i) {
        words[i] = 0;
        words[i + 20] = 2;
    }
    words[0x34 / 4] = 3;
    words[0x3c / 4] = 1;
    words[0x40 / 4] = 1;
    words[0x48 / 4] = 1;
    words[0x4c / 4] = 1;
    words[0x2c / 4] = 2;
    words[0x14 / 4] = 2;
    words[0x18 / 4] = 2;
    words[0x1c / 4] = 2;
    words[0x20 / 4] = 2;
    words[0x38 / 4] = 2;
    words[0x30 / 4] = 2;
    words[0x24 / 4] = 2;
    words[0x84 / 4] = 3;
    words[0x74 / 4] = 2;
}

}

// === src/menus/startup_audio_data.cpp ===
namespace nr2003::menus {

const char sound_directory_0074da60[6] = "SOUND";
const char engine_sound_filename_0074da68[11] = "engvol.ces";
const char tire_asphalt_filename_0074d094[17] = "tire_asphalt.ces";
const char tire_grass_filename_0074d0a8[15] = "tire_grass.ces";
const char tire_gravel_filename_0074d0b8[16] = "tire_gravel.ces";
const char tire_rumble_filename_0074d0c8[16] = "tire_rumble.ces";
const char* const tire_bank_filenames_0074d0dc[4] = {
    tire_asphalt_filename_0074d094,
    tire_grass_filename_0074d0a8,
    tire_gravel_filename_0074d0b8,
    tire_rumble_filename_0074d0c8
};

}

// === src/menus/startup_audio_vector.cpp ===
namespace nr2003::menus {

void __stdcall construct_sound_sample_array_00401fc0(
    void* storage, std::uint32_t stride, std::uint32_t count, void* constructor) {
    if (static_cast<std::int32_t>(count - 1U) < 0) return;

    using Construct = void (__thiscall*)(void*);
    const auto construct = reinterpret_cast<Construct>(constructor);
    auto record = reinterpret_cast<std::uintptr_t>(storage);
    do {
        construct(reinterpret_cast<void*>(record));
        record += stride;
    } while (--count != 0);
}

}
