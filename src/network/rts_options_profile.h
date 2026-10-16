#pragma once

#include "rts_runtime_startup.h"
#include "../physics/rts_native_stdio.h"

namespace nr2003::network {

extern char rts_options_write_mode_1002b9dc[3];
extern char rts_options_line_format_1002b9e0[4];
extern char rts_options_read_mode_1002b9fc[3];

std::uint8_t* __fastcall rts_options_entry_1000d850(std::uint8_t*, void*, const char*);
std::uint32_t __fastcall rts_options_save_1000d960(std::uint8_t*, void*, const char*);
std::uint32_t __fastcall rts_options_parse_1000dde0(std::uint8_t*, void*);
bool __fastcall rts_options_read_line_1000e170(std::uint8_t*, void*, nr::physics::RtsFile*, char*);
char* __cdecl rts_options_fgets_10017aa2(char*, std::int32_t, nr::physics::RtsFile*);

}
