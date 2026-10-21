#pragma once
#include "session_voice_lifecycle.h"

class PapyFile;
namespace nr2003::core {
#pragma pack(push, 1)
struct SessionVoiceDefinition {
    volatile std::uint32_t state;
    const char* volatile name;
    std::uint8_t fields_08[18];
};
#pragma pack(pop)
static_assert(sizeof(SessionVoiceDefinition) == 26);

extern SessionVoiceDefinition session_voice_definitions_0072f77c[];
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
wchar_t* __cdecl crt_wide_copy_006c5ac2(wchar_t* output, const wchar_t* input);

// Genuine wave decoder; its complete recovery remains separate.
void* __cdecl decode_session_voice_004ed770(::PapyFile*, std::uint32_t, std::uint32_t,
    void*, std::uint32_t, std::uint32_t, std::uint32_t*, std::uint16_t*, std::uint16_t*);
}
