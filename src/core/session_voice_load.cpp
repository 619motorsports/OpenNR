#include "session_voice_load.h"
#include "../menus/resource_manager.h"
#include "../menus/sound_dispatch_voice.h"
#include "../runtime/rts.h"

namespace nr2003::core {
alignas(4) char session_voice_primary_directory_00733580[12] = "sound/spcc";
alignas(4) char session_voice_primary_fallback_0073358c[12] = "NOISE1.WAV";
alignas(4) char session_voice_primary_fallback_directory_00733598[12] = "sound/spcc";
alignas(4) char session_voice_default_name_007335a4[12] = "NOISE1.WAV";
alignas(4) char session_voice_secondary_directory_007335b0[12] = "sound/spcc";
alignas(4) char session_voice_secondary_fallback_007335bc[12] = "NOISE1.WAV";
alignas(4) char session_voice_secondary_fallback_directory_007335c8[12] = "sound/spcc";
alignas(4) char session_voice_subdirectory_007336d8[8] = "SPCC";
alignas(4) char session_voice_sound_directory_007336e0[8] = "SOUND";

namespace {
SessionVoiceRecord* primary() {
    return reinterpret_cast<SessionVoiceRecord*>(session_voice_storage_0089e474 + 12);
}
void clear_resource_flag(void* resource) {
    auto* data = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(resource) + 12);
    if (data != nullptr) *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(data) + 45) = 0;
}
void** table_of(void* object) { return *static_cast<void** volatile*>(object); }
}

// Main 004534B0..004534E8.
const char* __cdecl session_voice_name_004534b0(std::int32_t index) {
    if (index >= 0 && index < 403) return session_voice_definitions_0072f77c[index].name;
    if (index >= 403 && index < 413) return session_voice_extra_names_00732ab8[index - 403];
    return session_voice_default_name_007335a4;
}

// Main 004534F0..0045350F.
std::uint32_t __cdecl session_voice_state_004534f0(std::int32_t index) {
    return index >= 0 && index < 403 ? session_voice_definitions_0072f77c[index].state : 0;
}

// Main 004533F0..004534AE.
std::uint32_t __cdecl load_session_voice_primary_004533f0() {
    if (*static_cast<volatile std::uint8_t*>(menus::sound_dispatch_enabled_00732a3a) != 0) {
        for (std::int32_t i = 0; i != 413; ++i) {
            primary()[i].name = session_voice_name_004534b0(i);
            primary()[i].state = session_voice_state_004534f0(i);
            primary()[i].load_required = 1;
            refresh_session_voice_00453510(primary() + i);
        }
    } else {
        for (std::int32_t i = 0; i != 413; ++i) {
            const auto* name = session_voice_name_004534b0(i);
            auto* resource = menus::resource_manager_00611db0()->load_00612160(
                session_voice_primary_directory_00733580, name);
            primary()[i].resource = resource;
            if (resource == nullptr) {
                resource = menus::resource_manager_00611db0()->load_00612160(
                    session_voice_primary_fallback_directory_00733598, session_voice_primary_fallback_0073358c);
                primary()[i].resource = resource;
                if (resource == nullptr) { release_session_voice_primary_00453640(); return 0; }
                primary()[i].state = 0;
            } else {
                clear_resource_flag(resource);
                primary()[i].state = session_voice_state_004534f0(i);
            }
        }
    }
    return 1;
}

// Main 00453700..004537B3. The dispatch route really refreshes the primary bank.
std::uint32_t __cdecl load_session_voice_secondary_00453700() {
    if (*static_cast<volatile std::uint8_t*>(menus::sound_dispatch_enabled_00732a3a) != 0) {
        for (std::uint32_t i = 0; i != 132; ++i) {
            session_voice_secondary_008a1e58[i].name = session_voice_secondary_names_00733148[i];
            session_voice_secondary_008a1e58[i].load_required = 1;
            refresh_session_voice_00453510(primary() + i);
        }
    } else {
        for (std::uint32_t i = 0; i != 132; ++i) {
            const auto* name = session_voice_secondary_names_00733148[i];
            auto* resource = menus::resource_manager_00611db0()->load_00612160(
                session_voice_secondary_directory_007335b0, name);
            session_voice_secondary_008a1e58[i].resource = resource;
            if (resource == nullptr) {
                resource = menus::resource_manager_00611db0()->load_00612160(
                    session_voice_secondary_fallback_directory_007335c8, session_voice_secondary_fallback_007335bc);
                session_voice_secondary_008a1e58[i].resource = resource;
                if (resource == nullptr) { release_session_voice_primary_00453640(); return 0; }
            } else clear_resource_flag(resource);
            session_voice_secondary_008a1e58[i].state = 0;
        }
    }
    return 1;
}

// Main 00453510..0045363D captures the source and name before its guards.
void __cdecl refresh_session_voice_00453510(SessionVoiceRecord* record) {
    void* const source = static_cast<std::uint8_t* volatile&>(menus::sound_dispatch_source_00732a3c);
    const char* const name = record->name;
    if (source == nullptr || name == nullptr) return;
    if (record->load_required == 0) {
        const auto first = record->value_08;
        auto* table = table_of(source);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[9])(source, first);
        const auto second = record->value_0c;
        table = table_of(source);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[10])(source, second);
        return;
    }
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0) return;
    if (static_cast<int>(::fileChDir(session_voice_sound_directory_007336e0)) == 0) return;
    if (static_cast<int>(::fileChDir(session_voice_subdirectory_007336d8)) == 0) return;
    ::PapyFile* volatile file;
    if (static_cast<int>(::libfileOpenRead(const_cast<::PapyFile**>(&file), name)) != 1) return;
    auto* const opened_file = file;
    std::uint32_t first = 0, second = 0, third = 0;
    void* const temporary = decode_session_voice_004ed770(opened_file, 0x3f800000, 0, source, 0, 1,
        &first, reinterpret_cast<std::uint16_t*>(&second), reinterpret_cast<std::uint16_t*>(&third));
    auto* table = table_of(source);
    record->load_required = 0;
    record->value_08 = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[11])(source);
    table = table_of(source);
    const auto value = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[20])(source);
    const auto captured_second = *static_cast<volatile std::uint32_t*>(&second);
    const auto captured_first = *static_cast<volatile std::uint32_t*>(&first);
    record->value_0c = value;
    const auto captured_third = *static_cast<volatile std::uint32_t*>(&third);
    record->value_14 = captured_second;
    table = table_of(source);
    record->value_10 = captured_first;
    record->value_18 = captured_third;
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[8])(source, 0);
    ::fileClose(file);
    if (temporary != nullptr)
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table_of(temporary)[0])(temporary, 1);
}

// Main 004548F0..00454924.
void __cdecl set_session_voice_text_004548f0(const wchar_t* text) {
    session_voice_text_ready_008a19bd = 0;
    if (text != nullptr) crt_wide_copy_006c5ac2(session_voice_text_008a1a48, text);
    else *static_cast<volatile wchar_t*>(session_voice_text_008a1a48) = 0;
    session_voice_text_ready_008a19bd = 1;
}
}
