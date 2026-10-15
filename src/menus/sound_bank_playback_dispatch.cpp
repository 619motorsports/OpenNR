#include "sound_bank_pcm.h"

namespace nr2003::menus {

std::uint32_t __fastcall process_sound_bank_zero_004ec530(
    SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options) {
    auto* parent = resource->parent;
    if (!parent || resource->values_790[1] == 0) return 0;
    const auto requested = frames > 12000u ? 12000u : frames;
    const auto mode = *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(parent) + 0x1C);
    std::uint32_t first = 0;
    std::uint32_t second = 0;
    std::uint32_t result = 0;
    if (mode == 2) {
        first = mix_sound_bank_primary_004eb4d0(resource, nullptr, output, requested, options);
        result = requested;
    } else if (mode == 0) {
        first = mix_sound_bank_zero_phase_004ec8d0(resource, nullptr, output, requested, options);
        parent = resource->parent;
        if (*reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(parent) + 0x1C) == 2) {
            const auto channels = (options & 0xFFu) != 0 ? 1u : 2u;
            const auto next = reinterpret_cast<std::uintptr_t>(output) + 2u * channels * first;
            second = mix_sound_bank_primary_004eb4d0(resource, nullptr, reinterpret_cast<void*>(next), requested - first, options);
        }
        result = first + second;
    } else if (mode == 1) {
        first = mix_sound_bank_one_phase_004ec970(resource, nullptr, output, requested, options);
        result = first;
    }
    if (resource->owns_parent) {
        parent = resource->parent;
        *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(parent) + 0x20) = first;
        *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(parent) + 0x24) = second;
    }
    return result;
}

std::uint32_t __fastcall process_sound_bank_one_004ecd60(
    SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options) {
    auto* parent = resource->parent;
    if (!parent || resource->values_790[1] == 0) return 0;
    const auto requested = frames > 12000u ? 12000u : frames;
    if (*reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(parent) + 0x1C) != 2) return 0;
    mix_sound_bank_primary_004eb4d0(resource, nullptr, output, requested, options);
    return requested;
}

}
