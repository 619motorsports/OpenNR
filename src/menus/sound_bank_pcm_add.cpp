#include "sound_bank_pcm.h"

#pragma runtime_checks("", off)
#include "sound_bank_pcm_detail.h"

namespace nr2003::menus::pcm {
namespace {

template<MmxProbe Probe>
void add_same(void* output, const void* input, std::uint32_t samples, const float& gain) {
    const auto fixed = fixed_gain(&gain);
    const auto scalar_gain = static_cast<std::uint32_t>(fixed);
    const auto lane_gain = static_cast<std::uint16_t>(fixed);
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);

    if ((Probe() & 1u) && samples >= 4) {
        for (; samples >= 4; samples -= 4, source += 4, destination += 4) {
            for (std::uint32_t i = 0; i < 4; ++i) {
                destination[i].bits = static_cast<std::uint16_t>(
                    destination[i].bits + scale_sample_mmx(source[i].bits, lane_gain));
            }
        }
    }

    for (; samples; --samples, ++destination) {
        const auto sample = scale_sample<15>((source++)->bits, scalar_gain);
        destination->bits = static_cast<std::uint16_t>(destination->bits + sample);
    }
}

template<MmxProbe Probe>
void add_downmix(void* output, const void* input, std::uint32_t frames, const float& gain) {
    const auto fixed = fixed_gain(&gain);
    const auto scalar_gain = static_cast<std::uint32_t>(fixed);
    const auto lane_gain = static_cast<std::uint16_t>(fixed);
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);

    if ((Probe() & 1u) && frames >= 4) {
        for (; frames >= 4; frames -= 4, source += 8, destination += 4) {
            for (std::uint32_t i = 0; i < 4; ++i) {
                destination[i].bits = static_cast<std::uint16_t>(
                    destination[i].bits + downmix_sample_mmx(source + i * 2, lane_gain));
            }
        }
    }

    for (; frames; --frames, source += 2, ++destination) {
        const auto sample = downmix_sample(source, scalar_gain);
        destination->bits = static_cast<std::uint16_t>(destination->bits + sample);
    }
}

void add_upmix(void* output, const void* input, std::uint32_t frames, const float& gain) {
    const auto scalar_gain = static_cast<std::uint32_t>(fixed_gain(&gain));
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);
    for (; frames; --frames, destination += 2) {
        const auto sample = scale_sample<15>((source++)->bits, scalar_gain);
        destination[0].bits = static_cast<std::uint16_t>(destination[0].bits + sample);
        destination[1].bits = static_cast<std::uint16_t>(destination[1].bits + sample);
    }
}

} // namespace
} // namespace nr2003::menus::pcm

namespace nr2003::menus {

// Main 004EBB30-004EBC3D, 004EBC40-004EBDB2, 004EBDC0-004EBE0A.
void __cdecl add_sound_pcm_004ebb30(void* output, const void* input, std::uint32_t samples, float gain) {
    pcm::add_same<sound_mmx_available_005cfea6>(output, input, samples, gain);
}

void __cdecl add_sound_pcm_stereo_mono_004ebc40(void* output, const void* input, std::uint32_t frames, float gain) {
    pcm::add_downmix<sound_mmx_available_005cfea6>(output, input, frames, gain);
}

void __cdecl add_sound_pcm_mono_stereo_004ebdc0(void* output, const void* input, std::uint32_t frames, float gain) {
    pcm::add_upmix(output, input, frames, gain);
}

} // namespace nr2003::menus

namespace nr2003::server {

// Server 004EB640-004EB74D, 004EB750-004EB8C2, 004EB8D0-004EB91A.
void __cdecl add_sound_pcm_004eb640(void* output, const void* input, std::uint32_t samples, float gain) {
    menus::pcm::add_same<sound_mmx_available_005cf9b6>(output, input, samples, gain);
}

void __cdecl add_sound_pcm_stereo_mono_004eb750(void* output, const void* input, std::uint32_t frames, float gain) {
    menus::pcm::add_downmix<sound_mmx_available_005cf9b6>(output, input, frames, gain);
}

void __cdecl add_sound_pcm_mono_stereo_004eb8d0(void* output, const void* input, std::uint32_t frames, float gain) {
    menus::pcm::add_upmix(output, input, frames, gain);
}

} // namespace nr2003::server

#pragma runtime_checks("", restore)
