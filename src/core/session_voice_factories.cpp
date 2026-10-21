#include "session_voice_decode.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
menus::WaveVoice* take_voice() {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* first = static_cast<volatile menus::WaveVoicePool*>(pool)->first;
    auto* last = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    if (first == last) return nullptr;
    static_cast<volatile menus::WaveVoicePool*>(pool)->first = *reinterpret_cast<void* volatile*>(first);
    return static_cast<menus::WaveVoice*>(first);
}
}
// Main 004F2860..004F2876, 004F2F50..004F2F66, and 004F25D0..004F25E6.
menus::WaveVoice* __cdecl allocate_session_voice_004f2860(std::uint32_t) { return take_voice(); }
menus::WaveVoice* __cdecl allocate_session_voice_004f2f50(std::uint32_t) { return take_voice(); }
menus::WaveVoice* __cdecl allocate_session_voice_004f25d0(std::uint32_t) { return take_voice(); }

// Main 004F1250..004F1258.
menus::WaveBuffer* __fastcall clear_session_wave_buffer_004f1250(menus::WaveBuffer* buffer) { buffer->block = nullptr; return buffer; }

// Main 004F2720..004F274E.
menus::WaveVoice* __fastcall initialize_session_voice_004f2720(menus::WaveVoice* voice, void*,
    std::uint32_t volatile scale, std::uint32_t repeat, void* volatile source) {
    const auto captured_repeat = repeat;
    menus::WaveBuffer buffer;
    clear_session_wave_buffer_004f1250(&buffer);
    using Initialize = menus::WaveVoice* (__fastcall*)(menus::WaveVoice*, void*, std::uint32_t, menus::WaveBuffer, std::uint32_t);
    reinterpret_cast<Initialize>(menus::initialize_pcm_voice_004edb70)(voice, nullptr, scale, buffer, captured_repeat);
    const auto captured_source = reinterpret_cast<std::uint32_t>(source);
    static_cast<volatile menus::WaveVoice*>(voice)->table = const_cast<void**>(session_voice_table_006f3ba4);
    static_cast<volatile menus::WaveVoice*>(voice)->unknown_1c = captured_source;
    return voice;
}
// Main 004F2E10..004F2E3E.
menus::WaveVoice* __fastcall initialize_session_voice_004f2e10(menus::WaveVoice* voice, void*,
    std::uint32_t volatile scale, std::uint32_t repeat, void* volatile source) {
    const auto captured_repeat = repeat;
    menus::WaveBuffer buffer;
    clear_session_wave_buffer_004f1250(&buffer);
    using Initialize = menus::WaveVoice* (__fastcall*)(menus::WaveVoice*, void*, std::uint32_t, menus::WaveBuffer, std::uint32_t);
    reinterpret_cast<Initialize>(menus::initialize_pcm_voice_004edb70)(voice, nullptr, scale, buffer, captured_repeat);
    const auto captured_source = reinterpret_cast<std::uint32_t>(source);
    static_cast<volatile menus::WaveVoice*>(voice)->table = const_cast<void**>(session_voice_table_006f3bd8);
    static_cast<volatile menus::WaveVoice*>(voice)->unknown_1c = captured_source;
    return voice;
}
// Main 004F2490..004F24BE.
menus::WaveVoice* __fastcall initialize_session_voice_004f2490(menus::WaveVoice* voice, void*,
    std::uint32_t volatile scale, std::uint32_t repeat, void* volatile source) {
    const auto captured_repeat = repeat;
    menus::WaveBuffer buffer;
    clear_session_wave_buffer_004f1250(&buffer);
    using Initialize = menus::WaveVoice* (__fastcall*)(menus::WaveVoice*, void*, std::uint32_t, menus::WaveBuffer, std::uint32_t);
    reinterpret_cast<Initialize>(menus::initialize_pcm_voice_004edb70)(voice, nullptr, scale, buffer, captured_repeat);
    const auto captured_source = reinterpret_cast<std::uint32_t>(source);
    static_cast<volatile menus::WaveVoice*>(voice)->table = const_cast<void**>(session_voice_table_006f3b70);
    static_cast<volatile menus::WaveVoice*>(voice)->unknown_1c = captured_source;
    return voice;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
