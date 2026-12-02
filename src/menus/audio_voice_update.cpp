#include "audio_tick.h"
#include <cstring>
#include "../physics/track_coordinates.h"
#include "../physics/track_initialization.h"
#include "../network/socket_service.h"
#include "../core/task_scheduler.h"
#include "../core/game_main.h"

namespace nr2003::server {
void __fastcall dispatch_audio_root_voice_004f2f80(menus::AudioRoot*, void*, void**);
}

namespace nr2003 {
namespace {

template<class T>
volatile T& voice_field(void* voice, unsigned offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(voice) + offset);
}

template<auto Dispatch>
void apply_audio_voice_root(void* voice, menus::AudioRoot* const* root_slot) {
    auto* root = *static_cast<menus::AudioRoot* const volatile*>(root_slot);
    if (!root) {
        voice_field<std::uint32_t>(voice, 0x2c) = 0;
        voice_field<std::uint32_t>(voice, 0x3c) = 0;
        voice_field<std::uint32_t>(voice, 0x30) = 0x3f800000;
        return;
    }
    void* retained = voice;
    if (voice) ++voice_field<std::uint32_t>(voice, 4);
    Dispatch(root, nullptr, &retained);
    if (retained && --voice_field<std::uint32_t>(retained, 4) == 0) {
        using Destroy = void* (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<Destroy>((*static_cast<void***>(retained))[0])(retained, 1);
    }
    auto* source = voice_field<void*>(voice, 8);
    if (!source) {
        voice_field<std::uint32_t>(voice, 0x30) = 0;
        return;
    }
    using GetRate = float (__thiscall*)(void*);
    voice_field<float>(voice, 0x30) =
        reinterpret_cast<GetRate>((*static_cast<void***>(source))[8])(source);
}

void update_audio_voice_position(void* voice, const float* position) {
    if (!voice_field<std::uint8_t>(voice, 0x50)) {
        voice_field<const float*>(voice, 0x14e) = nullptr;
        return;
    }
    auto* bytes = static_cast<std::uint8_t*>(voice);
    auto* output = reinterpret_cast<float*>(bytes + 0xf6);
    auto* pose = voice_field<std::uint8_t>(voice, 0x51)
        ? reinterpret_cast<const float*>(bytes + 0x5e) : position;
    for (unsigned i = 0; i != 22; ++i) {
        voice_field<std::uint32_t>(output, 4 * i) =
            *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(pose) + 4 * i);
    }
    menus::transform_audio_voice_vector_005f6d20(output, pose + 22, reinterpret_cast<const float*>(bytes + 0x52));
    output[0] += pose[0];
    output[1] += pose[1];
    output[2] += pose[2];
    voice_field<const float*>(voice, 0x14e) = output;
}

}

#if defined(NR2003_SERVER_AUDIO)
namespace server {

// Server 004F03B0..004F0426.
void __fastcall apply_audio_voice_root_004f03b0(void* voice, void*, menus::AudioRoot* const* root) {
    apply_audio_voice_root<dispatch_audio_root_voice_004f2f80>(voice, root);
}

// Server 004F0490..004F058D matches Main 004F0980 and uses the same vector math.
void __fastcall update_audio_voice_position_004f0490(void* voice, void*, const float* position) {
    update_audio_voice_position(voice, position);
}

}
#endif
}

#if !defined(NR2003_SERVER_AUDIO)
namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006e9808;
using nr::physics::track_constant_006ea4b0;
using nr2003::network::task_rate_005f7c50;
using nr2003::core::task_cpu_rate_005f7fb0;
using nr2003::core::rdtsc_005cfcfc;

// Main 004F0810.
std::uint32_t __fastcall audio_voice_time_active_004f0810(void* voice) {
    float sentinel = 0.0f;
    std::memcpy(&sentinel, audio_voice_duration_sentinel_006f3a2c, sizeof(sentinel));
    const float duration = voice_field<float>(voice, 0x18);
    if (duration == sentinel) {
        return 0;
    }
    return voice_field<float>(voice, 0x1c) < duration ? 1u : 0u;
}

// Main 004F0840.
void __fastcall advance_audio_voice_time_004f0840(void* voice, void*, float delta) {
    if (voice_field<std::uint8_t>(voice, 0x155) != 0) {
        return;
    }
    const float elapsed = delta + voice_field<float>(voice, 0x1c);
    voice_field<float>(voice, 0x1c) = elapsed;
    float sentinel = 0.0f;
    std::memcpy(&sentinel, audio_voice_duration_sentinel_006f3a2c, sizeof(sentinel));
    const float duration = voice_field<float>(voice, 0x18);
    if (duration == sentinel) {
        return;
    }
    using Callback = void (__cdecl*)(std::uint32_t);
    auto* callback = voice_field<Callback>(voice, 0x0c);
    if (!callback) {
        return;
    }
    if (elapsed >= duration) {
        callback(voice_field<std::uint32_t>(voice, 0x10));
        voice_field<Callback>(voice, 0x0c) = nullptr;
    }
}

// Main 004F08A0..004F0916.
void __fastcall apply_audio_voice_root_004f08a0(void* voice, void*, AudioRoot* const* root) {
    apply_audio_voice_root<dispatch_audio_root_voice_004f3470>(voice, root);
}

// Main 004F0980..004F0A7D.
void __fastcall update_audio_voice_position_004f0980(void* voice, void*, const float* position) {
    update_audio_voice_position(voice, position);
}

// Main 004F0A80.
std::uint32_t __fastcall audio_voice_special_004f0a80(void* voice) {
    auto* source = voice_field<void*>(voice, 0x08);
    if (!source) {
        return 0;
    }
    using Query = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Query>((*static_cast<void***>(source))[9])(source);
}

}
#endif
