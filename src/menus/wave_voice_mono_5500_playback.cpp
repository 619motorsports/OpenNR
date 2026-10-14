#include "wave_voice_mono_5500.h"
#include "../core/task_clock_math.h"

namespace nr2003::menus {

std::int32_t __fastcall mono_5500_voice_length_004f1de0(WaveVoice* voice) {
    if (voice->argument_2d) return -1;
    const auto bytes = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0;
    return static_cast<std::int32_t>(bytes << 2);
}

std::uint32_t __fastcall read_mono_5500_voice_004f1e00(
    WaveVoice* voice, void*, std::uint16_t* output, std::uint32_t count, std::uint32_t) {
    const auto size = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0;
    const auto loop_size = size << 2;
    auto* block = voice->input.block;
    auto* cursor = voice->data;
    auto* begin = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + 8);
    const auto bytes = block ? static_cast<std::uint32_t>(block->size) : 0;
    auto* end = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + bytes + 8);
    auto remaining = count;
    while (remaining && cursor != end) {
        const auto sample = static_cast<std::uint16_t>(static_cast<std::uint16_t>(*cursor ^ 0x80U) << 8);
        const auto phase = static_cast<std::uint8_t>(voice->unknown_28 + 1);
        *output++ = sample;
        voice->unknown_28 = phase & 3;
        cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (phase >> 2));
        --remaining;
    }
    if (remaining && voice->argument_2d && loop_size) {
        cursor = begin;
        while (remaining >= loop_size) {
            if (cursor != end) {
                auto phase = voice->unknown_28;
                do {
                    const auto sample = static_cast<std::uint16_t>(static_cast<std::uint16_t>(*cursor ^ 0x80U) << 8);
                    const auto next = static_cast<std::uint8_t>(phase + 1);
                    *output++ = sample;
                    cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (next >> 2));
                    phase = next & 3;
                } while (cursor != end);
                cursor = begin;
                voice->unknown_28 = phase;
            }
            remaining -= loop_size;
        }
        if (remaining) {
            auto phase = voice->unknown_28;
            do {
                const auto sample = static_cast<std::uint16_t>(static_cast<std::uint16_t>(*cursor ^ 0x80U) << 8);
                const auto next = static_cast<std::uint8_t>(phase + 1);
                *output++ = sample;
                cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (next >> 2));
                phase = next & 3;
            } while (--remaining);
            voice->unknown_28 = phase;
        }
    }
    voice->data = cursor;
    return count - remaining;
}

std::uint32_t __fastcall skip_mono_5500_voice_004f1f50(WaveVoice* voice, void*, std::uint32_t count) {
    const auto size = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0;
    const auto loop_size = size << 2;
    auto* block = voice->input.block;
    auto* cursor = voice->data;
    auto* begin = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + 8);
    const auto bytes = block ? static_cast<std::uint32_t>(block->size) : 0;
    auto* end = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(block) + bytes + 8);
    auto remaining = count;
    while (remaining && cursor != end) {
        const auto phase = static_cast<std::uint8_t>(voice->unknown_28 + 1);
        voice->unknown_28 = phase & 3;
        cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (phase >> 2));
        --remaining;
    }
    if (remaining && voice->argument_2d && loop_size) {
        cursor = begin;
        while (remaining >= loop_size) remaining -= loop_size;
        if (remaining) {
            auto phase = voice->unknown_28;
            do {
                const auto next = static_cast<std::uint8_t>(phase + 1);
                cursor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cursor) + (next >> 2));
                phase = next & 3;
            } while (--remaining);
            voice->unknown_28 = phase;
        }
    }
    voice->data = cursor;
    return count - remaining;
}

void __fastcall seek_mono_5500_voice_004f2010(WaveVoice* voice, void*, float position) {
    using nr2003::core::ftol_006c5018;
    const std::uint64_t byte_count = voice->input.block ? static_cast<std::uint32_t>(voice->input.block->size) : 0;
    std::uint32_t seek_offset;
    __asm {
        fild byte_count
        fmul position
        call ftol_006c5018
        mov seek_offset, eax
    }
    voice->data = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(voice->input.block) + seek_offset + 7);
}

// The original returns the unrounded x87 quotient in ST0.
__declspec(naked) float __fastcall mono_5500_voice_position_004f2050(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 10h]
        mov edx, dword ptr [ecx + 14h]
        mov ecx, dword ptr [ecx + 10h]
        sub esp, 8
        add eax, 8
        test ecx, ecx
        je position_zero_size
        mov ecx, dword ptr [ecx + 4]
        jmp position_size
    position_zero_size:
        xor ecx, ecx
    position_size:
        sub edx, eax
        mov dword ptr [esp + 4], 0
        mov dword ptr [esp], edx
        fild dword ptr [esp]
        mov dword ptr [esp], ecx
        fidiv dword ptr [esp]
        add esp, 8
        ret
    }
}

}
