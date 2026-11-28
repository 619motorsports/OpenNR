#include "sound_bank_pcm.h"

#pragma runtime_checks("", off)
#include "sound_bank_pcm_detail.h"

namespace nr2003::menus::pcm {
namespace {

template<MmxProbe Probe>
void copy_same(void* output, const void* input, std::uint32_t samples, const float& gain) {
    const auto fixed = fixed_gain(&gain);
    const auto scalar_gain = static_cast<std::uint32_t>(fixed);
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);

    if ((Probe() & 1u) && samples >= 4) {
        const auto lanes = packed_gain(fixed);
        // The add tails can read the MMX registers left by these copy paths.
        __asm movq mm2, qword ptr [lanes]
        do {
            __asm {
                mov eax, source
                mov edx, destination
                movq mm0, qword ptr [eax]
                pmulhw mm0, mm2
                psllw mm0, 1
                movq qword ptr [edx], mm0
            }
            source += 4;
            destination += 4;
            samples -= 4;
        } while (samples >= 4);
    }

    for (; samples; --samples)
        (destination++)->bits = scale_sample<15>((source++)->bits, scalar_gain);
    __asm emms
}

template<MmxProbe Probe>
void copy_downmix(void* output, const void* input, std::uint32_t frames, const float& gain) {
    const auto fixed = fixed_gain(&gain);
    const auto scalar_gain = static_cast<std::uint32_t>(fixed);
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);

    if ((Probe() & 1u) && frames >= 4) {
        const auto lanes = packed_gain(fixed);
        __asm movq mm2, qword ptr [lanes]
        do {
            __asm {
                mov eax, source
                mov edx, destination
                movq mm0, qword ptr [eax]
                pmaddwd mm0, mm2
                psrad mm0, 16
                movq mm1, qword ptr [eax + 8]
                pmaddwd mm1, mm2
                psrad mm1, 16
                packssdw mm0, mm1
                movq qword ptr [edx], mm0
            }
            source += 8;
            destination += 4;
            frames -= 4;
        } while (frames >= 4);
    }

    for (; frames; --frames, source += 2)
        (destination++)->bits = downmix_sample(source, scalar_gain);
    __asm emms
}

void copy_upmix(void* output, const void* input, std::uint32_t frames, const float& gain) {
    const auto scalar_gain = static_cast<std::uint32_t>(fixed_gain(&gain));
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);
    for (; frames; --frames, destination += 2) {
        const auto sample = scale_sample<15>((source++)->bits, scalar_gain);
        destination[0].bits = sample;
        destination[1].bits = sample;
    }
}

} // namespace
} // namespace nr2003::menus::pcm

namespace nr2003::menus {

// Main 004EB960-004EBA0C, 004EBA10-004EBADD, 004EBAE0-004EBB2A.
void __cdecl copy_sound_pcm_004eb960(void* output, const void* input, std::uint32_t samples, float gain) {
    pcm::copy_same<sound_mmx_available_005cfea6>(output, input, samples, gain);
}

void __cdecl copy_sound_pcm_stereo_mono_004eba10(void* output, const void* input, std::uint32_t frames, float gain) {
    pcm::copy_downmix<sound_mmx_available_005cfea6>(output, input, frames, gain);
}

void __cdecl copy_sound_pcm_mono_stereo_004ebae0(void* output, const void* input, std::uint32_t frames, float gain) {
    pcm::copy_upmix(output, input, frames, gain);
}

} // namespace nr2003::menus

namespace nr2003::server {

// Server 004EB470-004EB51C, 004EB520-004EB5ED, 004EB5F0-004EB63A.
void __cdecl copy_sound_pcm_004eb470(void* output, const void* input, std::uint32_t samples, float gain) {
    menus::pcm::copy_same<sound_mmx_available_005cf9b6>(output, input, samples, gain);
}

void __cdecl copy_sound_pcm_stereo_mono_004eb520(void* output, const void* input, std::uint32_t frames, float gain) {
    menus::pcm::copy_downmix<sound_mmx_available_005cf9b6>(output, input, frames, gain);
}

void __cdecl copy_sound_pcm_mono_stereo_004eb5f0(void* output, const void* input, std::uint32_t frames, float gain) {
    menus::pcm::copy_upmix(output, input, frames, gain);
}

} // namespace nr2003::server

#pragma runtime_checks("", restore)
