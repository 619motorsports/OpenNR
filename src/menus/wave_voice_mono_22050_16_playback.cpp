#include "wave_voice_mono_22050_16.h"
#include <intrin.h>
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::_ftol;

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
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word size = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word length = static_cast<Word>(static_cast<std::int32_t>(size) / 2);
    const Word second = reinterpret_cast<Word>(object->input.block);
    Word cursor = reinterpret_cast<Word>(object->data);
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
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word first_samples = static_cast<Word>(static_cast<std::int32_t>(first_bytes) / 2);
    const Word second = reinterpret_cast<Word>(object->input.block);
    const Word cursor = reinterpret_cast<Word>(object->data);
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

__declspec(naked) void __fastcall seek_mono_22050_16_voice_004f18e0(WaveVoice*, void*, float) {
    __asm {
        sub esp, 0x8
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 0x10]
        test eax, eax
        je mono16_4f18f2
        mov eax, dword ptr [eax + 0x4]
        jmp mono16_4f18f4
    mono16_4f18f2:
        xor eax, eax
    mono16_4f18f4:
        mov dword ptr [esp + 0x4], eax
        mov dword ptr [esp + 0x8], 0x0
        fild qword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x10]
        call _ftol
        mov ecx, dword ptr [esi + 0x10]
        and al, -0x2
        lea edx, [eax + ecx + 0x6]
        mov dword ptr [esi + 0x14], edx
        pop esi
        add esp, 0x8
        ret 0x4
    }
}

__declspec(naked) float __fastcall mono_22050_16_voice_position_004f1920(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 0x10]
        mov edx, dword ptr [ecx + 0x14]
        mov ecx, dword ptr [ecx + 0x10]
        sub esp, 0x8
        add eax, 0x8
        test ecx, ecx
        je mono16_4f1938
        mov ecx, dword ptr [ecx + 0x4]
        jmp mono16_4f193a
    mono16_4f1938:
        xor ecx, ecx
    mono16_4f193a:
        sub edx, eax
        mov dword ptr [esp + 0x4], 0x0
        // Keep the original explicit zero displacements.
        _emit 0x89
        _emit 0x54
        _emit 0x24
        _emit 0x00
        _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
        _emit 0x89
        _emit 0x4c
        _emit 0x24
        _emit 0x00
        _emit 0xda
        _emit 0x74
        _emit 0x24
        _emit 0x00
        add esp, 0x8
        ret
    }
}

}

