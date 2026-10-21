#include "session_voice_interfaces.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
void copy_fields(SessionSourceVoice* voice, SessionSourceVoice* result, void* const* table) {
    auto* source = static_cast<volatile SessionSourceVoice*>(voice);
    auto* target = static_cast<volatile SessionSourceVoice*>(result);
    auto argument = source->argument_04;
    auto scale = *reinterpret_cast<volatile std::uint32_t*>(&voice->scale);
    target->argument_04 = argument;
    auto root_scale = *reinterpret_cast<volatile std::uint32_t*>(&voice->root_scale);
    *reinterpret_cast<volatile std::uint32_t*>(&result->root_scale) = root_scale;
    auto* block = source->input.block;
    *reinterpret_cast<volatile std::uint32_t*>(&result->scale) = scale;
    target->table = menus::wave_voice_table_006f3938;
    target->input.block = block;
    if (block) ++reinterpret_cast<volatile std::uint32_t*>(block)[0];
    auto* data = source->data;
    auto* cursor = source->cursor;
    target->data = data;
    auto provider = source->unknown_1c;
    target->cursor = cursor;
    auto value20 = source->unknown_20;
    target->unknown_1c = provider;
    auto value24 = source->unknown_24;
    target->unknown_20 = value20;
    auto value28 = source->unknown_28;
    target->unknown_24 = value24;
    auto value29 = source->unknown_29;
    target->unknown_28 = value28;
    auto value2b = source->unknown_2b;
    target->unknown_29 = value29;
    auto value2d = source->argument_2d;
    target->unknown_2b = value2b;
    target->argument_2d = value2d;
    target->table = const_cast<void**>(table);
}
}
// Main 004F2E40..004F2E63 and 004F24C0..004F24E3.
void __fastcall dispose_source_mono_004f2e40(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    current->table = const_cast<void**>(session_voice_table_006f3bd8);
    if (provider) {
        auto* table = *reinterpret_cast<void** volatile*>(provider);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(provider);
        current->unknown_1c = 0;
    }
    menus::dispose_pcm_voice_004edbd0(voice);
}
void __fastcall dispose_source_nonmono_004f24c0(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    current->table = const_cast<void**>(session_voice_table_006f3b70);
    if (provider) {
        auto* table = *reinterpret_cast<void** volatile*>(provider);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(provider);
        current->unknown_1c = 0;
    }
    menus::dispose_pcm_voice_004edbd0(voice);
}
// Main 004F2F10..004F2F2E and 004F2590..004F25AE.
void* __fastcall attach_source_mono_004f2f10(SessionSourceVoice* voice, void*, void* provider) {
    void* result = nullptr;
    if (provider) result = reinterpret_cast<void*(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[0])(provider);
    static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c = reinterpret_cast<std::uint32_t>(result);
    return result;
}
void* __fastcall attach_source_nonmono_004f2590(SessionSourceVoice* voice, void*, void* provider) {
    void* result = nullptr;
    if (provider) result = reinterpret_cast<void*(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[0])(provider);
    static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c = reinterpret_cast<std::uint32_t>(result);
    return result;
}
// Main 004F2E70..004F2F09 and 004F24F0..004F2589.
SessionSourceVoice* __fastcall clone_source_mono_004f2e70(SessionSourceVoice* voice) {
    auto* result = allocate_session_voice_004f2f50(0x2e);
    if (result) copy_fields(voice, result, session_voice_table_006f3bd8);
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    attach_source_mono_004f2f10(result, nullptr, provider);
    return result;
}
SessionSourceVoice* __fastcall clone_source_nonmono_004f24f0(SessionSourceVoice* voice) {
    auto* result = allocate_session_voice_004f25d0(0x2e);
    if (result) copy_fields(voice, result, session_voice_table_006f3b70);
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    attach_source_nonmono_004f2590(result, nullptr, provider);
    return result;
}
// Main 004F2F70..004F2F81 and 004F25F0..004F2601.
void __cdecl free_source_mono_004f2f70(SessionSourceVoice* voice, std::uint32_t) {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* tail = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    static_cast<volatile menus::WaveVoicePool*>(pool)->last = voice;
    *reinterpret_cast<void* volatile*>(tail) = voice;
}
void __cdecl free_source_nonmono_004f25f0(SessionSourceVoice* voice, std::uint32_t) {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* tail = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    static_cast<volatile menus::WaveVoicePool*>(pool)->last = voice;
    *reinterpret_cast<void* volatile*>(tail) = voice;
}
// Main 004F3050..004F306F and 004F2700..004F271F.
SessionSourceVoice* __fastcall delete_source_mono_004f3050(SessionSourceVoice* voice, void*, std::uint32_t volatile flags) {
    dispose_source_mono_004f2e40(voice);
    if (static_cast<std::uint8_t>(flags) & 1) free_source_mono_004f2f70(voice, 0x2e);
    return voice;
}
SessionSourceVoice* __fastcall delete_source_nonmono_004f2700(SessionSourceVoice* voice, void*, std::uint32_t volatile flags) {
    dispose_source_nonmono_004f24c0(voice);
    if (static_cast<std::uint8_t>(flags) & 1) free_source_nonmono_004f25f0(voice, 0x2e);
    return voice;
}
// Main 004F2750..004F2773.
void __fastcall dispose_source_5512_004f2750(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    current->table = const_cast<void**>(session_voice_table_006f3ba4);
    if (provider) {
        auto* table = *reinterpret_cast<void** volatile*>(provider);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(provider);
        current->unknown_1c = 0;
    }
    menus::dispose_pcm_voice_004edbd0(voice);
}
// Main 004F2820..004F283E.
void* __fastcall attach_source_5512_004f2820(SessionSourceVoice* voice, void*, void* provider) {
    void* result = nullptr;
    if (provider) result = reinterpret_cast<void*(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[0])(provider);
    static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c = reinterpret_cast<std::uint32_t>(result);
    return result;
}
// Main 004F2780..004F2819.
SessionSourceVoice* __fastcall clone_source_5512_004f2780(SessionSourceVoice* voice) {
    auto* result = allocate_session_voice_004f2860(0x2e);
    if (result) copy_fields(voice, result, session_voice_table_006f3ba4);
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    attach_source_5512_004f2820(result, nullptr, provider);
    return result;
}
// Main 004F2880..004F2891.
void __cdecl free_source_5512_004f2880(SessionSourceVoice* voice, std::uint32_t) {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* tail = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    static_cast<volatile menus::WaveVoicePool*>(pool)->last = voice;
    *reinterpret_cast<void* volatile*>(tail) = voice;
}
// Main 004F2DF0..004F2E0F.
SessionSourceVoice* __fastcall delete_source_5512_004f2df0(SessionSourceVoice* voice, void*, std::uint32_t volatile flags) {
    dispose_source_5512_004f2750(voice);
    if (static_cast<std::uint8_t>(flags) & 1) free_source_5512_004f2880(voice, 0x2e);
    return voice;
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
