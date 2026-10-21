#include "session_voice_interfaces.h"
#include "../physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main 004F2F30..004F2F4C and 004F25B0..004F25CD use logical shifts.
std::uint32_t __fastcall source_mono_length_004f2f30(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    if (current->argument_2d) return 0xffffffff;
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    if (!provider) return 0;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[12])(provider) >> 1;
}
std::uint32_t __fastcall source_nonmono_length_004f25b0(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    if (current->argument_2d) return 0xffffffff;
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    if (!provider) return 0;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[12])(provider) >> 2;
}
// Main 004F2F90..004F2FCF. Keep all public words live beside the count local.
std::uint32_t __fastcall read_source_mono_004f2f90(SessionSourceVoice* voice, void*, void* volatile output,
    std::uint32_t volatile samples, std::uint32_t volatile) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    std::uint32_t count = 0;
    const auto same = output;
    output = same;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, const_cast<void**>(&output), samples * 2u, 2, &count);
    return count >> 1;
}
// Main 004F2610..004F2651.
std::uint32_t __fastcall read_source_nonmono_004f2610(SessionSourceVoice* voice, void*, void* volatile output,
    std::uint32_t volatile samples, std::uint32_t volatile) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    std::uint32_t count = 0;
    const auto same = output;
    output = same;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, const_cast<void**>(&output), samples * 4u, 4, &count);
    return count >> 2;
}
namespace {
struct SkipResult { std::uint32_t count; void* output; };
static_assert(sizeof(SkipResult) == 8 && offsetof(SkipResult, output) == 4);
}
// Main 004F2FD0..004F300F and 004F2660..004F26A1.
std::uint32_t __fastcall skip_source_mono_004f2fd0(SessionSourceVoice* voice, void*, std::uint32_t volatile samples) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    SkipResult result;
    result.count = 0;
    result.output = nullptr;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, &result.output, samples * 2u, 2, &result.count);
    return result.count >> 1;
}
std::uint32_t __fastcall skip_source_nonmono_004f2660(SessionSourceVoice* voice, void*, std::uint32_t volatile samples) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    SkipResult result;
    result.count = 0;
    result.output = nullptr;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, &result.output, samples * 4u, 4, &result.count);
    return result.count >> 2;
}
// Main 004F3010..004F3012 and 004F26B0..004F26B2 are empty callee-cleanup bodies.
void __fastcall seek_source_mono_004f3010(SessionSourceVoice*, void*, std::uint32_t) {}
void __fastcall seek_source_nonmono_004f26b0(SessionSourceVoice*, void*, std::uint32_t) {}
// Main 004F3020..004F3026 and 004F26C0..004F26C6 load the existing zero constant.
float __fastcall source_mono_position_004f3020(SessionSourceVoice*) { return nr::physics::track_zero_006ea454; }
float __fastcall source_nonmono_position_004f26c0(SessionSourceVoice*) { return nr::physics::track_zero_006ea454; }
// Main 004F3030..004F3035, 004F26D0..004F26D5, 004F3040..004F3045, 004F26E0..004F26E5.
std::uint32_t __fastcall source_mono_width_004f3030(SessionSourceVoice*) { return 2; }
std::uint32_t __fastcall source_nonmono_width_004f26d0(SessionSourceVoice*) { return 4; }
std::uint32_t __fastcall source_mono_format_004f3040(SessionSourceVoice*) { return 1; }
std::uint32_t __fastcall source_nonmono_format_004f26e0(SessionSourceVoice*) { return 1; }
// Main 004F26F0..004F26F2 defines only AL.
bool __fastcall source_nonmono_stereo_004f26f0(SessionSourceVoice*) { return true; }
// Main 004F2840..004F2859 returns the provider length without scaling.
std::uint32_t __fastcall source_5512_length_004f2840(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    if (current->argument_2d) return 0xffffffff;
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    if (!provider) return 0;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[12])(provider);
}
// Main 004F2D20..004F2DAC. The provider writes the public samples word.
std::uint32_t __fastcall skip_source_5512_004f2d20(SessionSourceVoice* voice, void*, std::uint32_t volatile samples) {
    struct Scratch { void* output; SessionSourceVoice* voice; } volatile scratch;
    static_assert(sizeof(Scratch) == 8 && offsetof(Scratch, voice) == 4);
    scratch.voice = voice;
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    const auto phase = static_cast<volatile SessionSourceVoice*>(voice)->unknown_28;
    const auto requested = samples;
    const auto total = phase + requested;
    const auto count = (total >> 2) + ((total & 3) != 0);
    samples = 0;
    scratch.output = nullptr;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, const_cast<void**>(&scratch.output), count, 1, const_cast<std::uint32_t*>(&samples));
    auto result = static_cast<std::uint32_t>((4 - static_cast<int>(phase)) % 4) + samples * 4u;
    if (result > requested) result = requested;
    static_cast<volatile SessionSourceVoice*>(scratch.voice)->unknown_28 = (phase + result) & 3;
    return result;
}
// Main 004F2DB0..004F2DB2 is an empty callee-cleanup body.
void __fastcall seek_source_5512_004f2db0(SessionSourceVoice*, void*, std::uint32_t) {}
// Main 004F2DC0..004F2DC6 loads the existing zero constant.
float __fastcall source_5512_position_004f2dc0(SessionSourceVoice*) { return nr::physics::track_zero_006ea454; }
// Main 004F2DD0..004F2DD5 and 004F2DE0..004F2DE5.
std::uint32_t __fastcall source_5512_width_004f2dd0(SessionSourceVoice*) { return 1; }
std::uint32_t __fastcall source_5512_format_004f2de0(SessionSourceVoice*) { return 4; }

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
