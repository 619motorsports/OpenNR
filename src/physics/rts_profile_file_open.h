#pragma once

#include "rts_profile_file_operations.h"

namespace nr::physics {

using RtsFailedLoadCallback = std::uint32_t (__cdecl*)(std::uint32_t);

extern std::uint8_t rts_file_failed_load_callback_1003bdf0[];
extern std::uint8_t rts_file_primary_drive_1003deec[];
extern std::uint8_t rts_file_alternate_enabled_1003def0[];
extern std::uint8_t rts_file_alternate_drive_1003def4[];
extern std::uint8_t rts_file_alternate_active_1003def8[];
extern std::uint8_t rts_file_path_separator_1002b30c[];
extern char rts_file_open_log_1002b310[];
extern std::uint8_t rts_archive_path_separator_1002b42e[];
extern std::uint8_t rts_archive_alternate_separator_1002b430[];

std::uint32_t __cdecl rts_profile_open_bridge_10008720(void**, const char*);
std::uint32_t __cdecl rts_profile_open_shared_10009430(void**, const char*);
std::uint32_t __cdecl rts_file_open_modify_10006440(std::uint32_t output_address, std::uint32_t name_address);
std::uint32_t __cdecl rts_file_open_raw_100064c0(void**, const char*);
std::uint32_t __cdecl rts_file_open_append_10006540(std::uint32_t output_address, std::uint32_t name_address);
std::uint32_t __cdecl rts_file_open_direct_10005a70(void**, const char*);
std::uint32_t __cdecl rts_file_open_native_100073e0(void**, const char*);
std::uint32_t __cdecl rts_file_set_failed_callback_10006360(std::uint32_t callback_address);
std::uint32_t __cdecl rts_file_get_failed_callback_100063d0(RtsFailedLoadCallback*);
std::uint32_t __cdecl rts_file_get_failed_callback_direct_10006340(RtsFailedLoadCallback*);

// Actual native dependencies. These declarations create no storage or replacement backend.
std::uint32_t __cdecl rts_file_get_drive_100062c0(std::uint32_t*);
std::uint32_t __cdecl rts_file_set_drive_10006980(std::uint32_t);
std::uint32_t __cdecl rts_file_get_directory_10006140(char*);
std::uint32_t __cdecl rts_file_push_directory_10007f50();
std::uint32_t __cdecl rts_file_pop_directory_10007fc0();
std::uint8_t __cdecl rts_file_log_enabled_10007a70();
void __cdecl rts_file_log_10007a80(const char*, ...);

// ABI-only tags. The source does not construct host instances or infer complete object extents.
struct RtsRawFileOpaque {
    std::uint32_t __thiscall buffered_position_10007390();
    std::uint32_t __thiscall read_buffered_10007530(std::uint32_t*, void*, std::uint32_t);
    std::uint32_t __thiscall read_buffered_exact_10007660(void*, std::uint32_t);
    std::uint32_t __thiscall seek_buffered_current_100077b0(std::uint32_t);
    std::uint32_t __thiscall seek_buffered_end_10007810(std::uint32_t);
    std::uint32_t __thiscall seek_buffered_start_10007850(std::uint32_t);
    std::uint32_t __thiscall reject_buffered_write_10007890(const void*, std::uint32_t);
    void __thiscall destroy_buffered_10005240();
    RtsRawFileOpaque* __thiscall delete_buffered_10007af0(std::uint32_t);
    std::uint32_t __thiscall position_10006fc0();
    std::uint32_t __thiscall read_exact_10007180(void*, std::uint32_t);
    std::uint32_t __thiscall seek_current_100071d0(std::uint32_t);
    std::uint32_t __thiscall seek_end_10007210(std::uint32_t);
    std::uint32_t __thiscall seek_start_10007250(std::uint32_t);
    std::uint32_t __thiscall size_10007290();
    std::uint32_t __thiscall write_exact_10007300(const void*, std::uint32_t);
    const char* __thiscall name_10007aa0();
    void __thiscall set_name_10007ab0(const char*, std::uint32_t);
    const char* __thiscall suffix_10007ae0();
    void __thiscall destroy_10006d40();
    std::uint32_t __thiscall close_10006d60();
    RtsRawFileOpaque* __thiscall delete_base_10007b20(std::uint32_t);
    RtsRawFileOpaque* __thiscall delete_stream_10007b40(std::uint32_t);
    RtsRawFileOpaque* __thiscall construct_base_10006cf0(const char*, std::uint32_t);
    RtsRawFileOpaque* __thiscall construct_10007350(const char*, std::uint32_t);
    std::uint32_t __thiscall open_10006e80(const char*, std::uint32_t, std::uint32_t);
    std::uint32_t __thiscall read_10007110(std::uint32_t*, void*, std::uint32_t);
    std::uint32_t __thiscall prepare_100078a0(std::uint32_t);
};
struct RtsArchiveFileOpaque {
    RtsArchiveFileOpaque* __thiscall construct_100085b0(const char*, std::uint32_t);
    std::uint32_t __thiscall open_100092a0(std::uint32_t, const char*);
    void __thiscall allocate_buffer_10008660();
    std::uint32_t __thiscall open_entry_10008df0(std::uint32_t, const char*, const char*, const char*);
    std::uint32_t __thiscall read_at_most_10008ad0(std::uint32_t*, void*, std::uint32_t);
    std::uint32_t __thiscall read_exact_10008bc0(void*, std::uint32_t);
    std::uint32_t __thiscall seek_current_10008d20(std::uint32_t);
    std::uint32_t __thiscall seek_end_10008d60(std::uint32_t);
    std::uint32_t __thiscall seek_start_10008d90(std::uint32_t);
    std::uint32_t __thiscall reject_write_10008dc0(const void*, std::uint32_t);
    std::uint32_t __thiscall position_10008700();
    std::uint32_t __thiscall size_10008dd0();
    std::uint32_t __thiscall synchronize_10009810();
    std::uint32_t __thiscall close_10008690();
    std::uint32_t __thiscall destroy_10008630();
    void* __thiscall delete_1000a4e0(std::uint32_t);
};

}
