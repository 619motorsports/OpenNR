#include "startup_graphics_options.h"

namespace nr2003::core {

using namespace nr2003::graphics;

// NR2003.exe 004415E0..00441615.
void __cdecl renderer_filename_004415e0(char* output, std::uint32_t capacity) {
    if (!output) return;
    if (capacity >= 256) {
        copy_n_006c4b00(output, renderer_filename_0072c6f8, capacity - 1);
        output[capacity - 1] = '\0';
    } else {
        *output = '\0';
    }
}

// NR2003.exe 00443070..00443075.
std::uint8_t __cdecl value_00443070() { return sequences_enabled_0072d590; }

// NR2003.exe 00443080..00443089.
void __cdecl set_sequences_enabled_00443080(std::uint8_t enabled) { sequences_enabled_0072d590 = enabled; }

// NR2003.exe 00443090..00443095.
std::uint8_t __cdecl value_00443090() { return menu_animations_enabled_0072d591; }

// NR2003.exe 004430A0..004430B3.
void __cdecl set_menu_animations_enabled_004430a0(std::uint8_t enabled) {
    menu_animations_enabled_0072d591 = enabled;
    task_flag_00f728fc = enabled == 0;
}

}
