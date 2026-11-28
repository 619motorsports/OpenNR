#include "application_profile.h"
#include "resource_objects.h"

namespace nr2003 {
namespace menus {

// Main .data 00755E60 and 00755E68: separate, dword-aligned cache paths.
#pragma section(".data$profile_cache_paths", read, write)
__declspec(allocate(".data$profile_cache_paths")) alignas(4) const char profile_directory_00755e60[] = "LAYOUT";
__declspec(allocate(".data$profile_cache_paths")) alignas(4) const char profile_image_name_00755e68[] = "art\\dialog";

// Main .data 007565AC..007565BB: the bitmap loader copies ".stp" as dword + byte.
#pragma section(".data$profile_bitmap_path", read, write)
__declspec(allocate(".data$profile_bitmap_path")) const std::uint32_t bitmap_extension_word_007565ac[1] = {0x7074732E};
__declspec(allocate(".data$profile_bitmap_path")) const std::uint8_t bitmap_extension_tail_007565b0[1] = {0};
__declspec(allocate(".data$profile_bitmap_path")) alignas(4) const char bitmap_directory_007565b4[] = "layout";

#pragma section(".data$profile_image_format", read, write)
__declspec(allocate(".data$profile_image_format")) alignas(4) const char image_suffix_format_007565fc[] = "%s%c";

void* base_resource_table_006f8da4[3] = {
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(destroy_base_005fab50)
};

void* bitmap_resource_table_006faa70[3] = {
    reinterpret_cast<void*>(valid_bitmap_0061b7f0),
    reinterpret_cast<void*>(read_bitmap_0061b6b0),
    reinterpret_cast<void*>(destroy_bitmap_0061b800)
};

void* bff_resource_table_006f8d98[3] = {
    reinterpret_cast<void*>(valid_bff_005fab10),
    reinterpret_cast<void*>(read_bff_005f9fa0),
    reinterpret_cast<void*>(destroy_bff_005fab20)
};

void* wave_resource_table_006fa01c[3] = {
    reinterpret_cast<void*>(valid_wave_00612c60),
    reinterpret_cast<void*>(read_wave_00619c90),
    reinterpret_cast<void*>(destroy_wave_00612c70)
};

}
}
