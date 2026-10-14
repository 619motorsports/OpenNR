#pragma once

#include "startup_dib.h"
#include "pixels.h"
#include "../core/game_main.h"
#include "../runtime/rts.h"

namespace nr2003::graphics {

extern void* startup_window_00986ce4;
extern const void* const startup_dib_table_006f3810[1];
extern const void* const startup_format_table_004e8d48[9];
extern const char startup_copyright_00748414[14];

StartupDib* __fastcall destroy_startup_dib_004e8e10(StartupDib*, void*, std::uint32_t);
std::uint8_t* __fastcall read_startup_argb4444_004e8d70(
    const nr::graphics::PixelSurface*, void*, std::uint8_t*, std::int32_t, std::int32_t);
std::uint8_t* __fastcall construct_startup_color_00465b80(
    std::uint8_t*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

// Original six-byte RTS import jumps, not additional recovered bodies.
void* __cdecl startup_handle_005cfe9a();
const char* __cdecl startup_home_005cfd1a();
success __cdecl startup_chdir_005cfd14(const char*);
success __cdecl startup_allocate_005cfce4(void**, unsigned long);
success __cdecl startup_open_005cfd0e(::PapyFile**, const char*);
const char* __cdecl startup_file_name_005cfea0(::PapyFile*);
success __cdecl startup_close_005cfd08(::PapyFile*);
void __cdecl startup_free_005cfccc(void*);

}

namespace nr2003::core {

void __cdecl startup_intro_004e7e90(const char*, std::int32_t, std::int32_t);

}
