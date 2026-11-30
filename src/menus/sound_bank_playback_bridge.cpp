#include "sound_bank_playback_control.h"

#include <cstring>

namespace nr2003 {
namespace {
// Forward the float word without loading it into an FP register.
__forceinline std::uint8_t __fastcall evaluate_sound_buffer_curve(
    menus::SoundBuffer* buffer, void* scratch, menus::SoundCurvePoint* point, std::uint32_t inputBits, std::uint32_t options) {
    auto* decoder = buffer->decoder;
    if (!decoder) {
        point->output = 1.0f;
        return 0;
    }
    using Evaluate = decltype(&evaluate_sound_buffer_curve);
    const auto method = reinterpret_cast<Evaluate>((*static_cast<void***>(decoder))[1]);
    [[clang::musttail]] return method(static_cast<menus::SoundBuffer*>(decoder), scratch, point, inputBits, options);
}

double audio_clock(const unsigned char* bytes) {
    double value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}
}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {
std::uint8_t __fastcall evaluate_sound_buffer_curve_004e9ce0(
    SoundBuffer* buffer, void* scratch, SoundCurvePoint* point, std::uint32_t inputBits, std::uint32_t options) {
    [[clang::musttail]] return evaluate_sound_buffer_curve(buffer, scratch, point, inputBits, options);
}

double __cdecl sound_bank_time_004eebf0() {
    return audio_clock(sound_bank_clock_00a6c238);
}
}

#else
namespace server {
extern unsigned char server_zero_state_00760000[0x84f000];

std::uint8_t __fastcall evaluate_sound_buffer_curve_004e97f0(
    menus::SoundBuffer* buffer, void* scratch, menus::SoundCurvePoint* point, std::uint32_t inputBits, std::uint32_t options) {
    [[clang::musttail]] return evaluate_sound_buffer_curve(buffer, scratch, point, inputBits, options);
}

double __cdecl sound_bank_time_004ee700() {
    return audio_clock(server_zero_state_00760000 + (0x00a6b2a8 - 0x00760000));
}

// Server 004EE710..004EE725.
void __cdecl reset_sound_bank_time_004ee710() {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(server_zero_state_00760000 + (0x00a6b2a8 - 0x00760000));
    words[0] = 0;
    words[1] = 0;
}
}
#endif
}
