#include "audio_buffer_layout.h"

namespace nr2003::menus {

void* __fastcall audio_buffer_voice_slot_004f42f0(void* storage) {
    return static_cast<std::uint8_t*>(storage) + 4;
}

void __fastcall mark_audio_buffer_004f4300(void* storage) {
    static_cast<volatile AudioBuffer*>(storage)->flag_1c = 1;
}

std::uint8_t __fastcall audio_buffer_ready_004f4310(void*) { return 1; }

std::uint8_t __fastcall accept_audio_buffer_gain_004f4320(void*, void*, float) { return 1; }

void __fastcall restore_audio_buffer_base_006c4940(void*) {}

float __fastcall audio_buffer_base_rate_006c4950(void* storage) {
    return static_cast<volatile AudioBuffer*>(storage)->rate;
}

}
