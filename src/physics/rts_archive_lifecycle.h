#pragma once

#include "rts_archive_file.h"
#include "rts_directory_change.h"
#include "../network/rts_runtime_file_lifecycle.h"

namespace nr::physics {

extern std::uint8_t rts_archive_started_1003dee8[];
extern std::uint8_t rts_archive_owns_files_1003dee9[];
extern char rts_archive_config_probe_1002b3d4[];
extern char rts_archive_config_name_1002b3dc[];

std::uint32_t __cdecl rts_archive_exists_10008350(const char*);
std::uint32_t __cdecl rts_archive_exists_bridge_10008730(const char*);
std::uint32_t __cdecl rts_archive_exists_search_100096f0(const char*);
std::uint32_t __cdecl rts_file_exists_10005e80(const char*);
std::uint32_t __cdecl rts_file_initialized_10005b50();
std::uint32_t __cdecl rts_archive_begin_10008110();
void __cdecl rts_archive_configure_10008170();
void __cdecl rts_archive_end_100082e0();
void __cdecl rts_archive_flush_10006b00();
void __cdecl rts_archive_cache_begin_10003890();
void __cdecl rts_archive_cache_flush_10003940();
void __cdecl rts_archive_buffers_clear_10003960();
void __cdecl rts_archive_cache_end_100039d0();

struct RtsArchiveCacheLifecycleOpaque {
    void __thiscall clear_10003650();
};
struct RtsArchiveCacheTreeLifecycleOpaque {
    void __thiscall erase_100041c0(void*);
};

}
