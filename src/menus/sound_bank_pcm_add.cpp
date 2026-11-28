#include "sound_bank_pcm.h"

#pragma runtime_checks("", off)
#include "sound_bank_pcm_detail.h"

namespace nr2003::menus::pcm {
namespace {

template<MmxProbe Probe>
void add_same(void* output, const void* input, std::uint32_t samples, const float& gain) {
    const auto fixed = fixed_gain(&gain);
    const auto scalar_gain = static_cast<std::uint32_t>(fixed);
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);

    if ((Probe() & 1u) && samples >= 16) {
        const auto lanes = packed_gain(fixed);
        __asm movq mm5, qword ptr [lanes]
        do {
            __asm {
                mov eax, source
                mov edx, destination
                movq mm0, qword ptr [eax]
                movq mm1, qword ptr [eax + 8]
                movq mm2, qword ptr [eax + 16]
                movq mm3, qword ptr [eax + 24]
                pmulhw mm0, mm5
                pmulhw mm1, mm5
                pmulhw mm2, mm5
                pmulhw mm3, mm5
                psllw mm0, 1
                psllw mm1, 1
                psllw mm2, 1
                psllw mm3, 1
                paddw mm0, qword ptr [edx]
                paddw mm1, qword ptr [edx + 8]
                paddw mm2, qword ptr [edx + 16]
                paddw mm3, qword ptr [edx + 24]
                movq qword ptr [edx], mm0
                movq qword ptr [edx + 8], mm1
                movq qword ptr [edx + 16], mm2
                movq qword ptr [edx + 24], mm3
            }
            source += 16;
            destination += 16;
            samples -= 16;
        } while (samples >= 16);
    }

    // The stock tail reads live MM5 even when the 16-sample loop did not run.
    for (; samples >= 4; samples -= 4, source += 4, destination += 4) {
        __asm {
            mov eax, source
            mov edx, destination
            movq mm0, qword ptr [eax]
            pmulhw mm0, mm5
            psllw mm0, 1
            paddw mm0, qword ptr [edx]
            movq qword ptr [edx], mm0
        }
    }

    for (; samples; --samples, ++destination) {
        const auto sample = scale_sample<15>((source++)->bits, scalar_gain);
        destination->bits = static_cast<std::uint16_t>(destination->bits + sample);
    }
    __asm emms
}

template<MmxProbe Probe>
void add_downmix(void* output, const void* input, std::uint32_t frames, const float& gain) {
    const auto fixed = fixed_gain(&gain);
    const auto scalar_gain = static_cast<std::uint32_t>(fixed);
    auto destination = static_cast<Destination>(output);
    auto source = static_cast<Source>(input);

    if ((Probe() & 1u) && frames >= 16) {
        const auto lanes = packed_gain(fixed);
        __asm movq mm7, qword ptr [lanes]
        do {
            __asm {
                mov eax, source
                mov edx, destination
                movq mm0, qword ptr [eax]
                movq mm1, qword ptr [eax + 8]
                pmaddwd mm0, mm7
                movq mm2, qword ptr [eax + 16]
                pmaddwd mm1, mm7
                psrad mm0, 16
                movq mm3, qword ptr [eax + 24]
                pmaddwd mm2, mm7
                psrad mm1, 16
                movq mm4, qword ptr [eax + 32]
                pmaddwd mm3, mm7
                psrad mm2, 16
                movq mm5, qword ptr [eax + 40]
                pmaddwd mm4, mm7
                psrad mm3, 16
                packssdw mm0, mm1
                movq mm6, qword ptr [eax + 48]
                pmaddwd mm5, mm7
                psrad mm4, 16
                movq mm1, qword ptr [eax + 56]
                psrad mm5, 16
                pmaddwd mm6, mm7
                pmaddwd mm1, mm7
                packssdw mm2, mm3
                psrad mm6, 16
                psrad mm1, 16
                paddw mm0, qword ptr [edx]
                packssdw mm4, mm5
                paddw mm2, qword ptr [edx + 8]
                packssdw mm6, mm1
                paddw mm4, qword ptr [edx + 16]
                paddw mm6, qword ptr [edx + 24]
                movq qword ptr [edx], mm0
                movq qword ptr [edx + 8], mm2
                movq qword ptr [edx + 16], mm4
                movq qword ptr [edx + 24], mm6
            }
            source += 32;
            destination += 16;
            frames -= 16;
        } while (frames >= 16);
    }

    // The tail uses MM2, not MM7. A full block leaves its mixed frames 4-7 in MM2.
    for (; frames >= 4; frames -= 4, source += 8, destination += 4) {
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
            paddw mm0, qword ptr [edx]
            movq qword ptr [edx], mm0
        }
    }

    for (; frames; --frames, source += 2, ++destination) {
        const auto sample = downmix_sample(source, scalar_gain);
        destination->bits = static_cast<std::uint16_t>(destination->bits + sample);
    }
    __asm emms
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
