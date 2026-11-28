#include "wave_voice_mono_22050.h"
#include <intrin.h>
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::_ftol;

#pragma runtime_checks("", off)
// Main 004F1AC0..004F1B92 reloads the request before publishing the final cursor.
__declspec(noinline) std::uint32_t __fastcall read_mono_22050_voice_004f1ac0(WaveVoice* voice, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    volatile auto* object = voice;
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word length = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word second = reinterpret_cast<Word>(object->input.block);
    Word cursor = reinterpret_cast<Word>(object->data);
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
    const Word first = reinterpret_cast<Word>(object->input.block);
    const Word first_bytes = first != 0 ? *reinterpret_cast<const volatile Word*>(first + 4u) : 0;
    const Word second = reinterpret_cast<Word>(object->input.block);
    const Word cursor = reinterpret_cast<Word>(object->data);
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

__declspec(naked) void __fastcall seek_mono_22050_voice_004f1c20(WaveVoice*, void*, float) {
    __asm {
        sub esp, 0x8
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 0x10]
        test eax, eax
        je mono22050_4f1c32
        mov eax, dword ptr [eax + 0x4]
        jmp mono22050_4f1c34
    mono22050_4f1c32:
        xor eax, eax
    mono22050_4f1c34:
        mov dword ptr [esp + 0x4], eax
        mov dword ptr [esp + 0x8], 0x0
        fild qword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x10]
        call _ftol
        mov ecx, dword ptr [esi + 0x10]
        lea edx, [eax + ecx + 0x7]
        mov dword ptr [esi + 0x14], edx
        pop esi
        add esp, 0x8
        ret 0x4
    }
}

__declspec(naked) float __fastcall mono_22050_voice_position_004f1c60(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 0x10]
        mov edx, dword ptr [ecx + 0x14]
        mov ecx, dword ptr [ecx + 0x10]
        sub esp, 0x8
        add eax, 0x8
        test ecx, ecx
        je mono22050_4f1c78
        mov ecx, dword ptr [ecx + 0x4]
        jmp mono22050_4f1c7a
    mono22050_4f1c78:
        xor ecx, ecx
    mono22050_4f1c7a:
        sub edx, eax
        mov dword ptr [esp + 0x4], 0x0
        // Keep the original explicit zero displacements in these four instructions.
        _emit 0x89
        _emit 0x54
        _emit 0x24
        _emit 0x00
        _emit 0xDB
        _emit 0x44
        _emit 0x24
        _emit 0x00
        _emit 0x89
        _emit 0x4C
        _emit 0x24
        _emit 0x00
        _emit 0xDA
        _emit 0x74
        _emit 0x24
        _emit 0x00
        add esp, 0x8
        ret
    }
}

}

