#include "wave_voice_stereo_22050_16.h"
#include "core/x87_integer.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::menus {

static inline void copy_stereo_frames(std::uintptr_t output, std::uintptr_t input, std::uint32_t frames) {
    auto words = (frames << 2) >> 2;
    for (std::uint32_t index = 0; index != words; ++index)
        *reinterpret_cast<volatile std::uint32_t*>(output + index * 4) =
            *reinterpret_cast<volatile std::uint32_t*>(input + index * 4);
}

std::uint32_t __fastcall read_stereo_22050_16_voice_004f13b0(WaveVoice* voice, void*,
    std::uint32_t* output, std::uint32_t frames, std::uint32_t) {
    auto* source = static_cast<volatile WaveVoice*>(voice);
    auto* first_block = source->input.block;
    auto size = first_block ? static_cast<volatile WaveBlock*>(first_block)->size : 0;
    auto length = static_cast<std::uint32_t>(size / 4);
    auto block = reinterpret_cast<std::uintptr_t>(source->input.block) + 8;
    auto cursor = reinterpret_cast<std::uintptr_t>(source->data);
    auto bytes = length * 4;
    auto remaining = static_cast<std::uint32_t>(static_cast<std::int32_t>(bytes - cursor + block) >> 1) >> 1;
    auto copied = frames <= remaining ? frames : remaining;
    auto destination = reinterpret_cast<std::uintptr_t>(output);
    copy_stereo_frames(destination, cursor, copied);
    cursor += copied * 4;
    auto pending = frames - copied;
    if (pending && source->argument_2d && length) {
        destination += copied * 4;
        while (pending >= length) {
            pending -= length;
            copy_stereo_frames(destination, block, bytes >> 2);
            bytes = length * 4;
            destination += bytes;
        }
        cursor = block + pending * 4;
        copy_stereo_frames(destination, block, pending);
        pending = 0;
    }
    source->data = reinterpret_cast<std::uint8_t*>(cursor);
    return frames - pending;
}

std::uint32_t __fastcall skip_stereo_22050_16_voice_004f14c0(WaveVoice* voice, void*, std::uint32_t frames) {
    auto* source = static_cast<volatile WaveVoice*>(voice);
    auto* first_block = source->input.block;
    auto size = first_block ? static_cast<volatile WaveBlock*>(first_block)->size : 0;
    auto length = static_cast<std::uint32_t>(size / 4);
    auto cursor = reinterpret_cast<std::uintptr_t>(source->data);
    auto* block = source->input.block;
    auto start = reinterpret_cast<std::uintptr_t>(block) + 8;
    auto late_size = block ? static_cast<volatile WaveBlock*>(block)->size : 0;
    if (source->argument_2d) {
        auto offset = static_cast<std::uint32_t>(static_cast<std::int32_t>(cursor - start) >> 1);
        source->data = reinterpret_cast<std::uint8_t*>(start + ((offset + frames * 2) % length) * 2);
        return frames;
    }
    if (!length) return 0;
    auto available = (reinterpret_cast<std::uintptr_t>(block) - cursor + 8 + static_cast<std::uint32_t>(late_size)) >> 2;
    if (frames > available) {
        source->data = reinterpret_cast<std::uint8_t*>(cursor + available * 4);
        return available;
    }
    source->data = reinterpret_cast<std::uint8_t*>(cursor + frames * 4);
    return frames;
}

// Main 004F1550 / Server 004F1060 align the converted offset down to a frame.
void __fastcall seek_stereo_22050_16_voice_004f1550(WaveVoice* voice, void*, float fraction) {
    auto& fields = *static_cast<volatile WaveVoice*>(voice);
    const auto* const block = static_cast<const volatile WaveBlock*>(fields.input.block);
    const auto bytes = block ? static_cast<std::uint32_t>(block->size) : 0u;
    auto offset = static_cast<long double>(bytes);
    __asm__ volatile("fmuls %1" : "+t"(offset) : "m"(fraction));
    const auto frame = static_cast<std::uint32_t>(core::binding_truncate_integer(offset)) & ~3u;
    fields.data = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(fields.input.block) + frame + 4);
}

// Main 004F1590 / Server 004F10A0 return an extended quotient in ST0.
long double __fastcall stereo_voice_position_x87(WaveVoice*)
    __asm__("?stereo_22050_16_voice_position_004f1590@menus@nr2003@@YIMPAUWaveVoice@12@@Z");

long double __fastcall stereo_voice_position_x87(WaveVoice* voice) {
    const auto& fields = *static_cast<const volatile WaveVoice*>(voice);
    const auto base = reinterpret_cast<std::uintptr_t>(fields.input.block) + 8;
    const auto cursor = reinterpret_cast<std::uintptr_t>(fields.data);
    const auto* const block = static_cast<const volatile WaveBlock*>(fields.input.block);
    const auto size = block ? block->size : std::int32_t{0};
    auto bytes = static_cast<long double>(static_cast<std::int32_t>(cursor - base));
    __asm__ volatile("fidivl %1" : "+t"(bytes) : "m"(size));
    return bytes;
}

}
