#include "../platform/ptr32.h"
#include "wave_voice_mono_22050_16.h"
#include <intrin.h>

namespace nr2003::menus {

namespace {
// Native REP MOVSD precedes REP MOVSB, including for overlapping ranges.
__declspec(noinline) void __cdecl copy_mono16_forward(std::uint32_t output, std::uint32_t input, std::uint32_t bytes) {
    auto words = bytes >> 2;
    while (words != 0) {
        const auto value = *reinterpret_cast<const volatile std::uint32_t*>(input);
        *reinterpret_cast<volatile std::uint32_t*>(output) = value;
        input += 4u;
        output += 4u;
        --words;
    }
    auto tail = bytes & 3u;
    while (tail != 0) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(input);
        *reinterpret_cast<volatile std::uint8_t*>(output) = value;
        ++input;
        ++output;
        --tail;
    }
}
}

#pragma runtime_checks("", off)
// Main 004F1750..004F1847 retains the public output cursor and late count reloads.
__declspec(noinline) std::uint32_t __fastcall read_mono_22050_16_voice_004f1750(WaveVoice* voice, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = nr::platform::ptr_to_u32(object->input.block);
    const Word size = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word length = static_cast<Word>(static_cast<std::int32_t>(size) / 2);
    const Word second = nr::platform::ptr_to_u32(object->input.block);
    Word cursor = nr::platform::ptr_to_u32(object->data);
    Word bytes = length + length;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word requested = homes[1];
    const Word begin = second + 8u;
    const Word available = static_cast<Word>(static_cast<std::int32_t>(bytes - cursor + begin) >> 1);
    const Word copied = requested > available ? available : requested;
    const Word initial_bytes = copied + copied;
    const Word output = homes[0];
    const Word full_bytes = initial_bytes & ~3u;
    copy_mono16_forward(output, cursor, full_bytes);
    const Word late_request = homes[1];
    copy_mono16_forward(output + full_bytes, cursor + full_bytes, initial_bytes & 3u);
    cursor += initial_bytes;
    Word pending = late_request - copied;
    if (pending != 0 && object->argument_2d != 0 && length != 0) {
        homes[0] = homes[0] + initial_bytes;
        while (pending >= length) {
            const Word destination = homes[0];
            pending -= length;
            copy_mono16_forward(destination, begin, bytes);
            bytes = length + length;
            homes[0] = homes[0] + bytes;
        }
        const Word destination = homes[0];
        const Word tail_bytes = pending + pending;
        cursor = begin + tail_bytes;
        copy_mono16_forward(destination, begin, tail_bytes);
        pending = 0;
    }
    object->data = reinterpret_cast<std::uint8_t*>(cursor);
    return homes[1] - pending;
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
// Main 004F1850..004F18D7 uses signed length halving and unsigned loop remainder.
__declspec(noinline) std::uint32_t __fastcall skip_mono_22050_16_voice_004f1850(WaveVoice* voice, void*, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = nr::platform::ptr_to_u32(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word first_samples = static_cast<Word>(static_cast<std::int32_t>(first_bytes) / 2);
    const Word second = nr::platform::ptr_to_u32(object->input.block);
    const Word cursor = nr::platform::ptr_to_u32(object->data);
    const Word base = second + 8u;
    const Word second_bytes = second != 0 ? *reinterpret_cast<const volatile Word*>(second + 4u) : 0;
    const auto* request = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (object->argument_2d != 0) {
        const Word count = *request;
        const Word position = static_cast<Word>(static_cast<std::int32_t>(cursor - base) >> 1);
        object->data = reinterpret_cast<std::uint8_t*>(base + 2u * ((position + count) % first_samples));
        return count;
    }
    if (first_samples == 0) return 0;
    const Word count = *request;
    const Word remaining = (second - cursor + second_bytes + 8u) >> 1;
    const Word skipped = count > remaining ? remaining : count;
    object->data = reinterpret_cast<std::uint8_t*>(cursor + 2u * skipped);
    return skipped;
}
#pragma runtime_checks("", restore)

// Main 004F18E0.
void __fastcall seek_mono_22050_16_voice_004f18e0(WaveVoice* voice, void*, float position) {
    const auto size = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0u;
    const auto seek_offset = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(static_cast<double>(size) * static_cast<double>(position))) & ~1u;
    voice->data = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(voice->input.block) + seek_offset + 6u);
}

// Main 004F1920.
float __fastcall mono_22050_16_voice_position_004f1920(WaveVoice* voice) {
    const auto block = reinterpret_cast<std::uintptr_t>(voice->input.block);
    const auto cursor = reinterpret_cast<std::uintptr_t>(voice->data);
    const auto size = voice->input.block ? static_cast<std::int32_t>(voice->input.block->size) : 0;
    const auto delta = static_cast<std::int32_t>(cursor - (block + 8u));
    return static_cast<float>(static_cast<double>(delta) / static_cast<double>(size));
}

}

