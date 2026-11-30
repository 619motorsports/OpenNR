#include "crt_startup.h"
#include "session_model_geometry.h"
#include "task_clock_math.h"
#include "../menus/audio_channel_reconcile.h"

namespace nr2003::server {

extern float audio_volume_0074756c;
extern std::int32_t audio_requested_mode_00a6b2c0;
extern "C" int (__cdecl* server_windows_version_006e8534)();
std::int32_t __cdecl reset_audio_channel_capacity_004ef770(std::int32_t);

std::int32_t audio_selection_007315a4 = 2;
float relative_volumes_0072c88c[7]{1.0f, 0.6f, 0.5f, 1.0f, 0.8f, 1.0f, 0.9f};

namespace {

template<unsigned Address, class T>
volatile T& audio_cell() {
    static_assert(Address >= 0x00760000 && Address - 0x00760000 + sizeof(T) <= sizeof(server_zero_state_00760000));
    return *reinterpret_cast<volatile T*>(server_zero_state_00760000 + (Address - 0x00760000));
}

constexpr float extra_voice_scale_006f3a2c = 0.251f;

constexpr std::int32_t clamp(std::int32_t value, std::int32_t low, std::int32_t high) {
    return value < low ? low : value > high ? high : value;
}

template<unsigned Offset, std::int32_t Low, std::int32_t High>
std::int32_t clamped_option() {
    auto& option = static_cast<volatile std::uint32_t&>(sound_options_0072c82c.values[Offset / 4]);
    const auto value = static_cast<std::int32_t>(option);
    const auto result = clamp(value, Low, High);
    if (result != value) option = static_cast<std::uint32_t>(result);
    return result;
}

template<unsigned Offset, std::int32_t Default>
std::int32_t enumerated_option(std::uint32_t maximum) {
    auto& option = static_cast<volatile std::uint32_t&>(sound_options_0072c82c.values[Offset / 4]);
    const auto value = option;
    if (value <= maximum) return static_cast<std::int32_t>(value);
    option = Default;
    return Default;
}

// 004F32D0, reached through the 00556E50 and 006C45B0 tail entries.
void set_audio_volume_004f32d0(float value) {
    std::uint16_t status;
    __asm {
        fld value
        fcomp dword ptr [session_zero_006e9454]
        fnstsw ax
        mov status, ax
    }
    const auto lower = status & 0x0500u;
    if (lower == 0x0100u || lower == 0x0400u) {
        static_cast<volatile float&>(audio_volume_0074756c) = 0.0f;
        return;
    }
    __asm {
        fld value
        fcomp dword ptr [session_one_006e87d8]
        fnstsw ax
        mov status, ax
    }
    static_cast<volatile float&>(audio_volume_0074756c) = (status & 0x4100u) == 0 ? 1.0f : value;
}

} // namespace

// 004EF450..004EF4E0. Write the voice request before the Windows-version query;
// the stock query path reloads the count for the remaining fields.
std::int32_t __cdecl register_audio_channel_004ef450(
    std::int32_t voices, std::uint8_t flag, std::int32_t buffer_bytes, std::int32_t sample_channels) {
    auto& count = static_cast<volatile std::int32_t&>(audio_channel_count_00a6b268);
    auto index = count;
    if (index >= 256) return -1;
    static_cast<volatile menus::AudioChannelRecord&>(audio_channels_00a678f0[index]).requested_voices = voices;
    if (buffer_bytes == 12 && sample_channels == 2) {
        const auto forced = audio_cell<0x00a6b2c8, std::int32_t>();
        if (forced > 1) {
            buffer_bytes = static_cast<std::int32_t>(static_cast<std::uint32_t>(forced) * 6);
            sample_channels = forced;
        } else {
            const auto version = server_windows_version_006e8534(); // 005CF9C2
            index = count;
            if (version == 3) {
                buffer_bytes = 18;
                sample_channels = 3;
            }
        }
    }
    auto& channel = static_cast<volatile menus::AudioChannelRecord&>(audio_channels_00a678f0[index]);
    count = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
    channel.buffer_bytes = buffer_bytes;
    channel.sample_channels = sample_channels;
    channel.flag = flag;
    return index;
}

// 004EF4F0..004EF511. Publish even a failed registration (-1) and return it in EAX.
std::int32_t __cdecl register_audio_special_channel_004ef4f0(
    std::int32_t voices, std::uint8_t flag, std::int32_t buffer_bytes, std::int32_t sample_channels) {
    const auto index = register_audio_channel_004ef450(voices, flag, buffer_bytes, sample_channels);
    static_cast<volatile std::int32_t&>(audio_special_channel_00747494) = index;
    return index;
}

// 00556DD0..00556E33. The 006C4B28 conversion consumes the live x87 product.
std::int32_t __cdecl configure_audio_channels_00556dd0(std::int32_t voices) {
    using nr2003::core::_ftol;
    std::int32_t extra;
    __asm {
        fild voices
        fmul dword ptr [extra_voice_scale_006f3a2c]
        call _ftol
        mov extra, eax
    }
    const auto count = static_cast<std::uint32_t>(voices);
    reset_audio_channel_capacity_004ef770(static_cast<std::int32_t>(count + static_cast<std::uint32_t>(extra) + 4));
    register_audio_channel_004ef450(static_cast<std::int32_t>(count - 1), 1, 12, 2);
    audio_cell<0x00c00574, std::int32_t>() = register_audio_channel_004ef450(1, 0, 54, 48);
    audio_cell<0x00c00578, std::int32_t>() = register_audio_channel_004ef450(extra, 1, 12, 2);
    return register_audio_special_channel_004ef4f0(4, 1, 12, 2);
}

// 00443FC0..004440B5. The profile loader applies these options even on failure.
std::int32_t __cdecl apply_audio_options_00443fc0() {
    // 00443D40 -> 00443F90 -> 00556D20 -> 004EF270 and
    // 00443D80 -> 00556D80 -> 004EF820 pass valid enum values unchanged.
    static_cast<volatile std::int32_t&>(audio_requested_mode_00a6b2c0) = enumerated_option<0x00, 0>(3);
    static_cast<volatile std::int32_t&>(audio_channel_mode_0074749c) = enumerated_option<0x04, 0>(2);
    configure_audio_channels_00556dd0(clamped_option<0x50, 8, 24>()); // 00443E70 / 00443FE3

    auto percent = clamped_option<0x08, 0, 100>(); // 00443DC0
    float volume;
    __asm {
        fild percent
        fmul dword ptr [session_percent_006e94a4]
        fstp volume
    }
    set_audio_volume_004f32d0(volume);
    const auto flags = enumerated_option<0x58, 2>(3); // 00443F30
    audio_cell<0x008a0ab4, std::uint8_t>() = static_cast<std::uint8_t>(flags >> 1); // 00453200 -> 004548E0
    audio_cell<0x0089d4c8, std::uint8_t>() = static_cast<std::uint8_t>(flags & 1); // 004531F0 -> 004548D0

    auto& gains = audio_cell<0x00a563a0, float[64]>();
    for (auto& gain : gains) gain = 0.0f;
    gains[0] = 1.0f;
    for (unsigned index = 0; index < 7; ++index) {
        percent = clamp(static_cast<std::int32_t>(sound_options_0072c82c.values[4 + index]), 0, 100);
        const auto* relative = &relative_volumes_0072c88c[index];
        auto* gain = &gains[index];
        __asm {
            fild percent
            fmul dword ptr [session_percent_006e94a4]
            mov eax, relative
            fmul dword ptr [eax]
            mov eax, gain
            fstp dword ptr [eax]
        }
    }
    // Getter 00443E10 redirects channel 8 to 0072C858; 004440A1 writes gain 63.
    percent = clamp(static_cast<std::int32_t>(sound_options_0072c82c.values[11]), 0, 100);
    auto* gain = &gains[63];
    __asm {
        fild percent
        fmul dword ptr [session_percent_006e94a4]
        mov eax, gain
        fstp dword ptr [eax]
    }
    const auto selection = enumerated_option<0x54, 2>(2); // 00443ED0 -> 00453210
    static_cast<volatile std::int32_t&>(audio_selection_007315a4) = selection;
    return selection;
}

} // namespace nr2003::server
