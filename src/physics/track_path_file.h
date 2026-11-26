#pragma once
#include <cstdint>
#include "runtime/rts.h"

namespace nr2003::core {
struct PapyFile;
extern std::uint8_t track_frame_row_00b8faa0[];
extern std::uint8_t track_notify_rows_00749378[];
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile**, const char*);
std::int32_t __cdecl file_close_005cfd08(PapyFile*);
std::int32_t __cdecl file_read_exact_005cfdb6(PapyFile*, void*, std::uint32_t);
void __cdecl memory_free_005cfccc(void*);
}
namespace nr2003::menus {
std::int32_t __cdecl mem_allocate_005cfce4(void**, std::uint32_t);
}
namespace nr::physics {
// Genuine state views; storage bounds remain open.
extern std::uint8_t track_path_options_0071e7f4[];
extern std::uint8_t track_path_loaded_00b8fa7c[];
struct TrackPathGeometry { void __thiscall derive_0050bfe0(std::int32_t); };
void* __cdecl load_track_path_file_0050c630(const char*, std::int32_t);
void __cdecl copy_track_path_rows_0050c830(void*, const void*);
void __cdecl seed_track_path_rows_0050c870(void*);
void __cdecl delete_track_path_0050c8b0(void*);
}

namespace nr2003::server {
extern std::uint8_t track_path_options_0071d7f4[];
struct TrackPathGeometry { void __thiscall derive_0050baf0(std::int32_t); };
void* __cdecl load_track_path_file_0050c140(const char*, std::int32_t);
void __cdecl copy_track_path_rows_0050c340(void*, const void*);
void __cdecl seed_track_path_rows_0050c380(void*);
}
