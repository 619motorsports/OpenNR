#pragma once
#include "../platform/msvc_alias.h"
#include "crt_wide_copy.h"
#include "session_voice_lifecycle.h"
#include <cstddef>
#include <cstdint>

class PapyFile;
namespace nr2003::core {
#pragma pack(push, 1)
struct SessionVoiceDefinition {
    std::uint32_t ordinal;
    volatile std::uint32_t message_id;
    const char* volatile filename;
    std::uint32_t value_0c;
    std::uint32_t group_10;
    std::uint16_t flags;
    std::int32_t tail_16;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SessionVoiceDefinition) == 26), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinition, ordinal) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinition, message_id) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinition, filename) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinition, value_0c) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinition, group_10) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinition, flags) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinition, tail_16) == 0x16), "");

struct SessionVoiceDefinitionStorage {
    char names[5092];
    SessionVoiceDefinition rows[403];
};
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinitionStorage, names) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionVoiceDefinitionStorage, rows) == 0x13e4), "");
NR_ASSERT_LAYOUT_32((sizeof(SessionVoiceDefinitionStorage) == 0x3cd2), "");

alignas(4) extern SessionVoiceDefinitionStorage session_voice_definitions_0072e394;
extern const char* volatile session_voice_extra_names_00732ab8[];
extern const char* volatile session_voice_secondary_names_00733148[];
extern char session_voice_primary_directory_00733580[];
extern char session_voice_primary_fallback_0073358c[];
extern char session_voice_primary_fallback_directory_00733598[];
extern char session_voice_default_name_007335a4[];
extern char session_voice_secondary_directory_007335b0[];
extern char session_voice_secondary_fallback_007335bc[];
extern char session_voice_secondary_fallback_directory_007335c8[];
extern char session_voice_subdirectory_007336d8[];
extern char session_voice_sound_directory_007336e0[];
extern volatile std::uint8_t session_voice_text_ready_008a19bd;
extern wchar_t session_voice_text_008a1a48[];

const char* __cdecl session_voice_name_004534b0(std::int32_t index);
std::uint32_t __cdecl session_voice_state_004534f0(std::int32_t index);
void __cdecl refresh_session_voice_00453510(SessionVoiceRecord* record);

// Genuine wave decoder; its complete recovery remains separate.
void* __cdecl decode_session_voice_004ed770(::PapyFile*, std::uint32_t, std::uint32_t,
    void*, std::uint32_t, std::uint32_t, std::uint32_t*, std::uint16_t*, std::uint16_t*);
}
