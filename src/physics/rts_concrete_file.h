#pragma once

#include "rts_profile_file_open.h"

namespace nr::physics {

extern const std::uintptr_t rts_file_base_table_100252b8[13];
extern const std::uintptr_t rts_file_stream_table_10025284[13];
extern const std::uintptr_t rts_file_raw_table_10025250[13];
extern const std::uintptr_t rts_file_archive_table_100252ec[13];

extern char rts_file_mode_1002b2dc[4];
extern char rts_file_mode_1002b2e0[3];
extern char rts_file_mode_1002b2e4[3];
extern char rts_file_mode_1002b2e8[4];
extern char rts_file_mode_1002b2ec[4];
extern char rts_file_mode_1002b2f0[4];
extern char rts_file_mode_1002b2f4[3];

// Genuine native CRT provider. No host stream or replacement read function supplies it.
std::uint32_t __cdecl rts_read_stream_1001748d(void*, std::uint32_t, std::uint32_t, RtsFile*);
std::uint32_t __cdecl rts_read_stream_locked_100174bc(void*, std::uint32_t, std::uint32_t, RtsFile*);

}
