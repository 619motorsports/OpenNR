#include "wave_voice_methods.h"
#include <intrin.h>
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::_ftol;

// Main 004F21D0..004F21EC doubles the byte count with DWORD wrap.
__declspec(noinline) std::int32_t __fastcall mono_voice_length_004f21d0(WaveVoice* voice) {
    const volatile auto* state = voice;
    if (state->argument_2d != 0) return -1;
    const volatile auto* block = state->input.block;
    return block ? static_cast<std::int32_t>(static_cast<std::uint32_t>(block->size) * 2u) : 0;
}

#pragma runtime_checks("", off)
// Main 004F21F0..004F2328 retains per-sample phase stores and the public tail counter.
__declspec(noinline) std::uint32_t __fastcall read_mono_voice_004f21f0(WaveVoice* voice, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    Word cursor = reinterpret_cast<Word>(object->data);
    const Word loop_samples = first_bytes + first_bytes;
    const Word second = reinterpret_cast<Word>(object->input.block);
    const Word begin = second + 8u;
    const Word second_bytes = second != 0 ? *reinterpret_cast<const volatile Word*>(second + 4u) : 0;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[1];
    const volatile Word end = second + second_bytes + 8u;
    if (remaining != 0) {
        Word output = homes[0];
        while (remaining != 0 && cursor != end) {
            const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
            *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
            output += 2u;
            const auto phase = object->unknown_28;
            object->unknown_28 = static_cast<std::uint8_t>(phase ^ 1u);
            cursor += phase;
            --remaining;
        }
        if (remaining != 0 && object->argument_2d != 0 && loop_samples != 0) {
            cursor = begin;
            while (remaining >= loop_samples) {
                if (begin != end) {
                    auto phase = object->unknown_28;
                    do {
                        const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
                        *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
                        output += 2u;
                        cursor += phase;
                        phase = static_cast<std::uint8_t>(phase ^ 1u);
                    } while (cursor != end);
                    object->unknown_28 = phase;
                }
                remaining -= loop_samples;
                cursor = begin;
            }
            if (remaining != 0) {
                auto phase = object->unknown_28;
                homes[0] = remaining;
                Word tail;
                do {
                    const Word sample = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
                    *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>((sample ^ 0x80u) << 8);
                    output += 2u;
                    cursor += phase;
                    tail = homes[0] - 1u;
                    phase = static_cast<std::uint8_t>(phase ^ 1u);
                    --remaining;
                    homes[0] = tail;
                } while (tail != 0);
                object->unknown_28 = phase;
            }
        }
    }
    const Word result = homes[1] - remaining;
    object->data = reinterpret_cast<std::uint8_t*>(cursor);
    return result;
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
// Main 004F2330..004F23E0 publishes each initial phase, then batches the wrapped tail phase.
__declspec(noinline) std::uint32_t __fastcall skip_mono_voice_004f2330(WaveVoice* voice, void*, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word loop_samples = first_bytes + first_bytes;
    const Word second = reinterpret_cast<Word>(object->input.block);
    Word cursor = reinterpret_cast<Word>(object->data);
    const Word begin = second + 8u;
    const Word second_bytes = second != 0 ? *reinterpret_cast<const volatile Word*>(second + 4u) : 0;
    const auto* request = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = *request;
    const Word end = second + second_bytes + 8u;
    while (remaining != 0 && cursor != end) {
        const auto phase = object->unknown_28;
        object->unknown_28 = static_cast<std::uint8_t>(phase ^ 1u);
        cursor += phase;
        --remaining;
    }
    if (remaining != 0 && object->argument_2d != 0 && loop_samples != 0) {
        cursor = begin;
        while (remaining >= loop_samples) remaining -= loop_samples;
        if (remaining != 0) {
            auto phase = object->unknown_28;
            Word tail = remaining;
            do {
                cursor += phase;
                phase = static_cast<std::uint8_t>(phase ^ 1u);
                --remaining;
            } while (--tail != 0);
            object->unknown_28 = phase;
        }
    }
    const Word original = *request;
    object->data = reinterpret_cast<std::uint8_t*>(cursor);
    return original - remaining;
}
#pragma runtime_checks("", restore)

__declspec(naked) void __fastcall seek_mono_voice_004f23f0(WaveVoice*, void*, float) {
    __asm {
        sub esp, 08h
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 010h]
        test eax, eax
        je mono_4f2402
        mov eax, dword ptr [eax + 04h]
        jmp mono_4f2404
    mono_4f2402:
        xor eax, eax
    mono_4f2404:
        mov dword ptr [esp + 04h], eax
        mov dword ptr [esp + 08h], 00h
        fild qword ptr [esp + 04h]
        fmul dword ptr [esp + 010h]
        call _ftol
        mov ecx, dword ptr [esi + 010h]
        lea edx, [eax + ecx + 07h]
        mov dword ptr [esi + 014h], edx
        pop esi
        add esp, 08h
        ret 04h
    }
}

__declspec(naked) float __fastcall mono_voice_position_004f2430(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 010h]
        mov edx, dword ptr [ecx + 014h]
        mov ecx, dword ptr [ecx + 010h]
        sub esp, 08h
        add eax, 08h
        test ecx, ecx
        je mono_4f2448
        mov ecx, dword ptr [ecx + 04h]
        jmp mono_4f244a
    mono_4f2448:
        xor ecx, ecx
    mono_4f244a:
        sub edx, eax
        mov dword ptr [esp + 04h], 00h
        // Keep the original zero displacement in MOV [ESP], EDX.
        _emit 089h
        _emit 054h
        _emit 024h
        _emit 000h
        // FILD dword ptr [ESP].
        _emit 0dbh
        _emit 044h
        _emit 024h
        _emit 000h
        // MOV [ESP], ECX.
        _emit 089h
        _emit 04ch
        _emit 024h
        _emit 000h
        // FIDIV dword ptr [ESP].
        _emit 0dah
        _emit 074h
        _emit 024h
        _emit 000h
        add esp, 08h
        ret
    }
}

}

