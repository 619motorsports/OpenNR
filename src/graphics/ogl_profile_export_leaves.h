#pragma once
#include <cstdint>

namespace nr::graphics {
std::uint32_t __fastcall ogl_profile_FileID_1000a810(void*);
std::uint32_t __fastcall ogl_profile_SectionName_1000a820(void*);
const char* __fastcall ogl_program_profile_GetFileName_1000b340(void*);
std::uint32_t __fastcall ogl_profile_Comment_10015580(void*);
std::uint32_t __fastcall ogl_profile_ValueOption_10015590(void*);
std::uint32_t __fastcall ogl_profile_DefaultOption_100155a0(void*);
std::uint8_t __fastcall ogl_profile_FoundInFile_100155b0(void*);
std::uint8_t __fastcall ogl_profile_FoundOnCommandLine_100155c0(void*);
std::uint32_t __fastcall ogl_profile_NextValue_100155d0(void*);
std::uint32_t __fastcall ogl_profile_KeyName_10022900(void*);
std::uint8_t __fastcall ogl_profile_SetFoundInFile_10015560(void*, void*, std::uint8_t volatile);
std::uint8_t __fastcall ogl_profile_SetFoundOnCommandLine_10015570(void*, void*, std::uint8_t volatile);
}

// rend_ogl.dll ordinal 18, 10015660. This declaration does not publish a PE export.
void __cdecl ParseString(char*, char*, unsigned int);
