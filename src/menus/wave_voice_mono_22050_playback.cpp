#include "../platform/ptr32.h"
#include "wave_voice_mono_22050.h"
#include <intrin.h>

namespace nr2003::menus {

#pragma runtime_checks("", off)
// Main 004F1AC0..004F1B92 reloads the request before publishing the final cursor.
__declspec(noinline) std::uint32_t __fastcall read_mono_22050_voice_004f1ac0(WaveVoice* voice, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = nr::platform::ptr_to_u32(object->input.block);
    const Word length = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word second = nr::platform::ptr_to_u32(object->input.block);
    Word cursor = nr::platform::ptr_to_u32(object->data);
    const Word second_bytes = second != 0 ? *reinterpret_cast<const volatile Word*>(second + 4u) : 0;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[1];
    const Word begin = second + 8u;
    const Word end = second + second_bytes + 8u;
    if (remaining != 0) {
        Word output = homes[0];
        while (remaining != 0 && cursor != end) {
            const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
            *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
            output += 2u;
            ++cursor;
            --remaining;
        }
        if (remaining != 0 && object->argument_2d != 0 && length != 0) {
            cursor = begin;
            while (remaining >= length) {
                if (begin != end) {
                    do {
                        const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
                        *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
                        output += 2u;
                        ++cursor;
                    } while (cursor != end);
                }
                remaining -= length;
                cursor = begin;
            }
            if (remaining != 0) {
                Word tail = remaining;
                do {
                    const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
                    *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
                    output += 2u;
                    ++cursor;
                    --remaining;
                } while (--tail != 0);
            }
        }
    }
    const Word result = homes[1] - remaining;
    object->data = reinterpret_cast<std::uint8_t*>(cursor);
    return result;
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
// Main 004F1BA0..004F1C1A retains both input/length snapshots and the late request read.
__declspec(noinline) std::uint32_t __fastcall skip_mono_22050_voice_004f1ba0(WaveVoice* voice, void*, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = nr::platform::ptr_to_u32(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word second = nr::platform::ptr_to_u32(object->input.block);
    const Word cursor = nr::platform::ptr_to_u32(object->data);
    const Word base = second + 8u;
    const Word second_bytes = second != 0 ? *reinterpret_cast<const volatile Word*>(second + 4u) : 0;
    const auto* request = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (object->argument_2d != 0) {
        const Word count = *request;
        object->data = reinterpret_cast<std::uint8_t*>(base + ((cursor - base + count) % first_bytes));
        return count;
    }
    if (first_bytes == 0) return 0;
    const Word remaining = second - cursor + second_bytes + 8u;
    const Word count = *request;
    const Word skipped = count > remaining ? remaining : count;
    object->data = reinterpret_cast<std::uint8_t*>(cursor + skipped);
    return skipped;
}
#pragma runtime_checks("", restore)

// Main 004F1C20.
void __fastcall seek_mono_22050_voice_004f1c20(WaveVoice* voice, void*, float position) {
    const auto size = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0u;
    const auto seek_offset = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(static_cast<double>(size) * static_cast<double>(position)));
    voice->data = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(voice->input.block) + seek_offset + 7u);
}

// Main 004F1C60.
float __fastcall mono_22050_voice_position_004f1c60(WaveVoice* voice) {
    const auto block = reinterpret_cast<std::uintptr_t>(voice->input.block);
    const auto cursor = reinterpret_cast<std::uintptr_t>(voice->data);
    const auto size = voice->input.block ? static_cast<std::int32_t>(voice->input.block->size) : 0;
    const auto delta = static_cast<std::int32_t>(cursor - (block + 8u));
    return static_cast<float>(static_cast<double>(delta) / static_cast<double>(size));
}

}

