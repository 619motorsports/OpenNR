#include "startup_audio.h"

namespace nr2003::menus {

std::uint8_t sound_banks_00bf9810[5][0x1880]{};
std::uint8_t engine_sound_bank_00bf7268[0x1880]{};
void* sound_bank_resources_00c0150c[5]{};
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
