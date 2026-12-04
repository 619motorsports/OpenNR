#pragma once

#include "runtime/rts_startup.h"

#include <cstdint>

namespace nr::graphics {

struct alignas(4) OglRtsProgramProfile {
    std::uint8_t storage[0x110];
};

// Stock rend_ogl.dll passes stack storage in ECX at 1001A72A, 1001AACA,
// 1001ACE9, and 1001AE58. The RTS constructor returns that receiver in EAX
// and pops one filename argument (1000D8D0..1000D8D5). The callers ignore EAX.
// Fastcall keeps ECX and the callee-popped arguments in their thiscall locations.
// Its second register argument, EDX, is unused by the provider.
extern "C" {
__declspec(dllimport) OglRtsProgramProfile* __fastcall ogl_rts_program_profile_open(
    OglRtsProgramProfile*, void*, const char*);
__declspec(dllimport) void __fastcall ogl_rts_program_profile_destroy(OglRtsProgramProfile*);
__declspec(dllimport) std::uint32_t __fastcall ogl_rts_program_profile_get_integer(
    OglRtsProgramProfile*, void*, const char*, const char*, std::int32_t*, std::int32_t);
__declspec(dllimport) std::uint32_t __fastcall ogl_rts_program_profile_get_text(
    OglRtsProgramProfile*, void*, const char*, const char*, char*, const char*, std::uint32_t);
__declspec(dllimport) std::uint32_t __fastcall ogl_rts_program_profile_set_integer(
    OglRtsProgramProfile*, void*, const char*, const char*, std::int32_t, std::uint32_t);
__declspec(dllimport) std::uint32_t __fastcall ogl_rts_program_profile_set_text(
    OglRtsProgramProfile*, void*, const char*, const char*, const char*, std::uint32_t);
__declspec(dllimport) std::uint32_t __fastcall ogl_rts_program_profile_save(
    OglRtsProgramProfile*, void*, const char*);
}

// Stock rend_ogl.dll thunks and import slots. The imported methods pop
// 0x10, 0x10, 4, 4, 0x10, 0x14, and 0 stack bytes, respectively.
// 10057E10 -> 10065300
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_program_profile_set_text@24=__imp_?SetOption@ProgramProfile@@QAE?AW4success@@PBD00_N@Z")
// 10057E0A -> 10065304
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_program_profile_set_integer@24=__imp_?SetOption@ProgramProfile@@QAE?AW4success@@PBD0J_N@Z")
// 10057E04 -> 10065308
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_program_profile_save@12=__imp_?SaveOptionFile@ProgramProfile@@QAE?AW4success@@PBD@Z")
// 10057DFE -> 1006530C
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_program_profile_open@12=__imp_??0ProgramProfile@@QAE@PBD@Z")
// 10057DF8 -> 10065310
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_program_profile_get_integer@24=__imp_?GetOption@ProgramProfile@@QAE?AW4success@@PBD0PAJJ@Z")
// 10057DF2 -> 10065314
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_program_profile_get_text@28=__imp_?GetOption@ProgramProfile@@QAE?AW4success@@PBD0PAD0K@Z")
// 10057DEC -> 10065318
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_program_profile_destroy@4=__imp_??1ProgramProfile@@UAE@XZ")

// rts_startup.h declares fileGetHomeDir (10057DB0 -> 10065340) and
// fileChDir (10057DAA -> 10065344). The caller pops the directory argument.

} // namespace nr::graphics
