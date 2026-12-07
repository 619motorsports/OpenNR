#pragma once
#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>

namespace nr2003::core {
#pragma pack(push, 1)
struct SessionVoiceRecord {
    volatile std::uint32_t state;
    const char* volatile name;
    volatile std::uint32_t value_08;
    volatile std::uint32_t value_0c;
    volatile std::uint32_t value_10;
    volatile std::uint32_t value_14;
    volatile std::uint32_t value_18;
    volatile std::uint8_t load_required;
    void* volatile resource;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SessionVoiceRecord) == 33), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceRecord, resource) == 29), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceRecord, name) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceRecord, load_required) == 28), "");

// External views; the native storage owners remain separate.
extern std::uint8_t session_voice_storage_0089e474[];
extern SessionVoiceRecord session_voice_secondary_008a1e58[];
extern volatile std::uint8_t session_voice_active_0089e46c;
extern volatile std::uint32_t session_voice_callback_0089e460;

struct SessionVoiceControl {
    std::uint32_t __thiscall initialize_004538c0();
    void __thiscall shutdown_00453930();
    void __thiscall set_callback_00454940(std::uint32_t value);
};

void __cdecl release_session_voice_primary_00453640();
void __cdecl reset_session_voice_primary_00453680();
void __cdecl release_session_voice_secondary_004537c0();
std::uint32_t __cdecl prepare_session_voice_004536e0();
std::uint32_t __cdecl complete_session_voice_00453800();
void __cdecl set_session_voice_active_00454890(std::uint8_t value);

std::uint32_t __cdecl load_session_voice_primary_004533f0();
std::uint32_t __cdecl load_session_voice_secondary_00453700();
void __cdecl set_session_voice_text_004548f0(const wchar_t* text);
}
