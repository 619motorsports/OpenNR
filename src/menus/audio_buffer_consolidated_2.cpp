#include "audio_buffer_layout.h"
#include "../physics/track_coordinates.h"

// === src/menus/audio_buffer_voice.cpp ===
namespace nr2003::menus {

std::uint8_t __fastcall attach_audio_buffer_voice_006c4650(void* storage, void*, void** input) {
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    if (buffer->voice) {
        auto** table = buffer->table;
        using Detach = void (__fastcall*)(void*);
        reinterpret_cast<Detach>(table[2])(storage);
    }
    auto* old = static_cast<std::uint8_t*>(buffer->voice);
    auto* next = *static_cast<void* const volatile*>(input);
    if (old != next) {
        if (old) {
            auto* count = reinterpret_cast<volatile std::uint32_t*>(old + 4);
            const auto remaining = *count - 1;
            *count = remaining;
            if (!remaining) {
                auto** table = *reinterpret_cast<void** const volatile*>(old);
                using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                reinterpret_cast<Destroy>(table[0])(old, nullptr, 1);
            }
        }
        buffer->voice = next;
        if (next) {
            auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(next) + 4);
            *count = *count + 1;
        }
    }
    return 1;
}

void __fastcall detach_audio_buffer_voice_006c46a0(void* storage) {
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    auto* voice = static_cast<std::uint8_t*>(buffer->voice);
    if (voice) {
        auto* count = reinterpret_cast<volatile std::uint32_t*>(voice + 4);
        const auto remaining = *count - 1;
        *count = remaining;
        if (!remaining) {
            auto** table = *reinterpret_cast<void** const volatile*>(voice);
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>(table[0])(voice, nullptr, 1);
        }
        buffer->voice = nullptr;
    }
}

}

namespace nr2003::server {

// 006C4160 and 006C41B0 are byte-identical to the Main leaves.
std::uint8_t __fastcall attach_audio_buffer_voice_006c4160(menus::AudioBuffer* buffer, void*, void** voice) {
    return menus::attach_audio_buffer_voice_006c4650(buffer, nullptr, voice);
}

void __fastcall detach_audio_buffer_voice_006c41b0(menus::AudioBuffer* buffer) {
    menus::detach_audio_buffer_voice_006c46a0(buffer);
}

}

// === src/menus/audio_buffer_update.cpp ===
namespace nr2003::menus {

namespace detail {

void update_audio_buffer_voice(void* storage, const volatile float* channel_gain,
    const volatile std::uint8_t& spatial_fade) {
    using nr::physics::track_one_006e97d8;
    using nr::physics::track_zero_006ea454;
    using SetScalar = std::uint8_t (__fastcall*)(void*, void*, float);
    using SetVector = std::uint8_t (__fastcall*)(void*, void*, const float*);
    using SetMode = void (__fastcall*)(void*);
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    auto* voice = static_cast<std::uint8_t*>(buffer->voice);
    if (voice && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x155)) {
        const auto read_voice_float = [](const std::uint8_t* ptr, unsigned offset) {
            return *reinterpret_cast<const volatile float*>(ptr + offset);
        };
        const auto channel = *reinterpret_cast<const volatile std::uint32_t*>(voice + 0x24);
        float rate = read_voice_float(voice, 0x28);
        const std::uint32_t mode = buffer->mode;
        float pan = 0.0f;
        double ext_volume = static_cast<double>(read_voice_float(voice, 0x3c)) *
            static_cast<double>(channel_gain[channel]) *
            static_cast<double>(read_voice_float(voice, 0x20));
        float volume;
        if (mode == 2) {
            ext_volume *= static_cast<double>(read_voice_float(voice, 0x30));
            volume = static_cast<float>(ext_volume);
        } else {
            ext_volume = static_cast<double>(read_voice_float(voice, 0x30)) *
                static_cast<double>(read_voice_float(voice, 0x2c));
            volume = static_cast<float>(ext_volume);
            rate = static_cast<float>(static_cast<double>(read_voice_float(voice, 0x40)) *
                static_cast<double>(rate));
            if (mode == 1) {
                pan = read_voice_float(voice, 0x44);
            }
        }
        if (spatial_fade && mode == 2) {
            if (buffer->flag_1c) buffer->blend = 0;
            if (buffer->blend < audio_fade_threshold_006f3e30) {
                const double blend = static_cast<double>(buffer->blend);
                const double blend_cubed = blend * blend * blend;
                const double base_volume = static_cast<double>(read_voice_float(voice, 0x30)) *
                    static_cast<double>(read_voice_float(voice, 0x2c));
                ext_volume = base_volume * (static_cast<double>(track_one_006e97d8) - blend_cubed) +
                    ext_volume * blend_cubed;
                volume = static_cast<float>(ext_volume);
                const float next_blend = static_cast<float>(
                    static_cast<double>(buffer->blend) + static_cast<double>(audio_fade_step_006ea4cc));
                buffer->blend = next_blend;
                if (next_blend > track_one_006e97d8) buffer->blend = 1;
            }
        }
        if (!(ext_volume == static_cast<double>(buffer->volume))) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[8])(storage, nullptr, volume)) buffer->volume = volume;
        }
        if (!(rate == buffer->rate)) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[9])(storage, nullptr, rate)) {
                table = buffer->table;
                buffer->rate = rate;
                using GetActualRate = float (__thiscall*)(void*);
                buffer->actual_rate = reinterpret_cast<GetActualRate>(table[18])(storage);
            }
        }
        if (!(pan == buffer->pan) && buffer->mode == 1) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[10])(storage, nullptr, pan)) buffer->pan = pan;
        }
        voice = static_cast<std::uint8_t*>(buffer->voice);
        const float gain = read_voice_float(voice, 0x157);
        if (!(gain == buffer->gain)) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[14])(storage, nullptr, gain)) buffer->gain = gain;
        }
    } else if (!voice) {
        if (*reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(storage) + 0xc) != 0x3f800000) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[9])(storage, nullptr, 1)) {
                buffer->rate = 1;
                buffer->actual_rate = 1;
            }
        }
    }
    if (buffer->mode == 2) {
        voice = static_cast<std::uint8_t*>(buffer->voice);
        if (!voice) {
            auto** table = buffer->table;
            reinterpret_cast<SetMode>(table[15])(storage);
        } else if (!*reinterpret_cast<volatile std::uint8_t*>(voice + 0x155)) {
            auto* position = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
            if (!position && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
                position = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
            }
            if (position) {
                auto** table = buffer->table;
                reinterpret_cast<SetMode>(table[16])(storage);
                table = buffer->table;
                reinterpret_cast<SetVector>(table[11])(storage, nullptr, position);
                table = buffer->table;
                reinterpret_cast<SetVector>(table[12])(storage, nullptr, position + 3);
                voice = static_cast<std::uint8_t*>(buffer->voice);
                auto* source = *reinterpret_cast<std::uint8_t* const volatile*>(voice + 8);
                if (source) {
                    const float distance = *reinterpret_cast<const volatile float*>(source + 0x0c);
                    table = buffer->table;
                    reinterpret_cast<SetScalar>(table[13])(storage, nullptr, distance);
                }
            } else {
                auto** table = buffer->table;
                reinterpret_cast<SetMode>(table[15])(storage);
            }
        }
    }
    auto** table = buffer->table;
    using Process = std::uint8_t (__fastcall*)(void*);
    if (reinterpret_cast<Process>(table[17])(storage) && buffer->looping) {
        if (!(buffer->volume == track_zero_006ea454)) {
            table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[8])(storage, nullptr, 0)) buffer->volume = 0;
        }
    }
}

} // namespace detail

void __fastcall update_audio_buffer_voice_006c46d0(void* storage) {
    detail::update_audio_buffer_voice(storage, audio_channel_gain_00a57330, audio_spatial_fade_00748428);
}

}
