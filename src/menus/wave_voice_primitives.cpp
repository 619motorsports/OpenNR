#include "wave_voice_methods.h"

namespace nr2003::menus {

float __fastcall voice_unit_004ecee0(WaveVoice*) { return 1.0f; }
bool __fastcall voice_false_004ecef0(WaveVoice*) { return false; }
bool __fastcall voice_true_004ecf00(WaveVoice*) { return true; }
std::int32_t __fastcall pcm_one_004ee140(WaveVoice*) { return 1; }
std::int32_t __fastcall pcm_one_004ee150(WaveVoice*) { return 1; }

// Main 004EDC60; a null input still produces cursor 8.
void __fastcall reset_pcm_cursor_004edc60(WaveVoice* voice) {
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    const auto base = reinterpret_cast<std::uintptr_t>(fields.input.block);
    fields.unknown_28 = 0;
    auto* const data = reinterpret_cast<std::uint8_t*>(base + 8);
    fields.data = data;
    fields.cursor = data;
}

// Main 004F1250.
WaveBuffer* __fastcall initialize_empty_wave_buffer_004f1250(WaveBuffer* input) {
    input->block = nullptr;
    return input;
}

}

