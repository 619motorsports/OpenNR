#include "wave_voice_stereo_22050_16.h"
#include "core/task_clock_math.h"

namespace nr2003::menus {

using nr2003::core::ftol_006c5018;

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

// Keep the native x87 result and conversion precision without a float spill.
__declspec(naked) void __fastcall seek_stereo_22050_16_voice_004f1550(WaveVoice*, void*, float) {
    __asm {
        SUB ESP,8
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 10h]
        TEST EAX,EAX
        JZ seek_empty
        MOV EAX,dword ptr [EAX + 4]
        JMP seek_size
    seek_empty:
        XOR EAX,EAX
    seek_size:
        MOV dword ptr [ESP + 4],EAX
        MOV dword ptr [ESP + 8],0
        FILD qword ptr [ESP + 4]
        FMUL dword ptr [ESP + 10h]
        CALL ftol_006c5018
        MOV ECX,dword ptr [ESI + 10h]
        AND AL,0fch
        LEA EDX,[EAX + ECX + 4]
        MOV dword ptr [ESI + 14h],EDX
        POP ESI
        ADD ESP,8
        RET 4
    }
}

__declspec(naked) float __fastcall stereo_22050_16_voice_position_004f1590(WaveVoice*) {
    __asm {
        MOV EAX,dword ptr [ECX + 10h]
        MOV EDX,dword ptr [ECX + 14h]
        MOV ECX,dword ptr [ECX + 10h]
        SUB ESP,8
        ADD EAX,8
        TEST ECX,ECX
        JZ position_empty
        MOV ECX,dword ptr [ECX + 4]
        JMP position_size
    position_empty:
        XOR ECX,ECX
    position_size:
        SUB EDX,EAX
        MOV dword ptr [ESP + 4],0
        MOV dword ptr [ESP],EDX
        FILD dword ptr [ESP]
        MOV dword ptr [ESP],ECX
        FIDIV dword ptr [ESP]
        ADD ESP,8
        RET
    }
}

}
