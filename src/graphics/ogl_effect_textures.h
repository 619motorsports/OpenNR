#pragma once
#include "ogl_texture_refresh.h"

namespace nr::graphics {
namespace detail {
// Each native thunk reloads its IAT slot on every call.
__declspec(noinline) inline success change_effect_directory(const char* path) { return fileChDir(path); }
__declspec(noinline) inline success close_effect_file(PapyFile* file) { return fileClose(file); }
}
extern char ogl_effect_directory_1006ec64[];
extern char ogl_effect_dirt_1006ec6c[];
extern char ogl_effect_spark_1006ec74[];
extern char ogl_effect_smoke_1006ec7c[];
extern char ogl_effect_glow_1006ec84[];
extern char ogl_effect_directory_1006ec8c[];
extern char ogl_effect_format_1006ec94[];
extern char ogl_effect_directory_1006eca0[];
extern char ogl_effect_skidmark_file_1006eca8[];
extern char ogl_effect_skidmark_name_1006ecb8[];

// The actual renderer CRT provider remains unresolved.
std::int32_t __cdecl format_ogl_effect_name_10059e2e(char*, const char*, ...);
std::uint32_t __fastcall load_ogl_effect_textures_1000c9a0(void*);
std::uint32_t __fastcall load_ogl_effect_sequence_1000ca50(void*, void*, const char*, void**, std::int32_t);
std::uint32_t __fastcall release_ogl_effect_textures_1000cc10(void*);
std::uint32_t __fastcall load_ogl_skidmark_texture_1000df80(void*);
}
