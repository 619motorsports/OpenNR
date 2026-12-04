#include "menus/rts_profile_defaults.h"
#include "menus/rts_profile_save.h"
#include "menus/rts_streaming_source.h"
#include "physics/rts_archive_lifecycle.h"
#include "physics/rts_archive_manager.h"
#include "physics/rts_custom_memory.h"
#include "physics/rts_directory_find.h"
#include "physics/rts_file_scalar_read.h"
#include "physics/rts_piff_read.h"
#include "physics/rts_profile.h"
#include "physics/rts_public_compressed.h"
#include "physics/rts_startup_providers.h"

namespace nr::physics {

// COFF import cells for standalone rts.dll recovery links.
// Compiled with Clang i686-pc-windows-msvc so __asm__ emits literal __imp_?... symbols.
extern "C" {
decltype(&rts_file_name_10006a60) file_name
    __asm__("__imp_?fileName@@YAPBDPAVPapyFile@@@Z") = rts_file_name_10006a60;
decltype(&rts_read_float_10006720) file_read_float
    __asm__("__imp_?fileReadFloat@@YA?AW4success@@PAVPapyFile@@PAM@Z") = rts_read_float_10006720;
decltype(&rts_read_uint16_100067c0) file_read_uint16
    __asm__("__imp_?fileReadUint16@@YA?AW4success@@PAVPapyFile@@PAG@Z") = rts_read_uint16_100067c0;
decltype(&rts_read_uint8_100067a0) file_read_uint8
    __asm__("__imp_?fileReadUint8@@YA?AW4success@@PAVPapyFile@@PAE@Z") = rts_read_uint8_100067a0;
decltype(&rts_file_read_int32_10006780) file_read_int32
    __asm__("__imp_?_fileReadInt32@@YA?AW4success@@PAVPapyFile@@PAJ@Z") = rts_file_read_int32_10006780;
decltype(&rts_file_seek_current_10006800) file_seek_current
    __asm__("__imp_?fileSeekFromCurrent@@YA?AW4success@@PAVPapyFile@@J@Z") = rts_file_seek_current_10006800;
decltype(&rts_piff_parse_1000d630) piff_parse_container
    __asm__("__imp_?piffParseContainer@@YA?AW4success@@PAXPAUpiffParseList@@HPAVPapyFile@@@Z") =
        rts_piff_parse_1000d630;
decltype(&rts_piff_peek_1000d4c0) piff_peek_header
    __asm__("__imp_?piffPeekChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z") = rts_piff_peek_1000d4c0;
decltype(&rts_piff_header_1000d530) piff_read_header
    __asm__("__imp_?piffReadChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z") = rts_piff_header_1000d530;

// rts.dll transport/file/profile import cells.
decltype(&rts_file_exists_10005e80) file_exists
    __asm__("__imp_?fileExists@@YA_NPBD@Z") = rts_file_exists_10005e80;
decltype(&rts_memory_start_directory_10008040) file_get_home_dir
    __asm__("__imp_?fileGetHomeDir@@YAPBDXZ") = rts_memory_start_directory_10008040;
decltype(&rts_profile_read_file_10006680) file_read_exact
    __asm__("__imp_?_fileReadExact@@YA?AW4success@@PAVPapyFile@@PAXK@Z") = rts_profile_read_file_10006680;
decltype(&rts_archive_read_uint32_100067e0) file_read_uint32
    __asm__("__imp_?_fileReadUint32@@YA?AW4success@@PAVPapyFile@@PAK@Z") = rts_archive_read_uint32_100067e0;
decltype(&rts_memory_allocate_1000c530) mem_alloc
    __asm__("__imp_?_memAlloc@@YA?AW4success@@PAPAXK@Z") = rts_memory_allocate_1000c530;
decltype(&rts_memory_change_directory_10007ee0) file_chdir
    __asm__("__imp_?fileChDir@@YA?AW4success@@PBD@Z") = rts_memory_change_directory_10007ee0;
decltype(&rts_profile_close_file_10005bf0) file_close
    __asm__("__imp_?fileClose@@YA?AW4success@@PAVPapyFile@@@Z") = rts_profile_close_file_10005bf0;
decltype(&rts_file_read_compressed_10003250) file_read_compressed
    __asm__("__imp_?fileReadCompressed@@YA?AW4success@@PAVPapyFile@@PADKK@Z") =
        rts_file_read_compressed_10003250;
decltype(&rts_archive_read_int16_10006760) file_read_int16
    __asm__("__imp_?fileReadInt16@@YA?AW4success@@PAVPapyFile@@PAF@Z") = rts_archive_read_int16_10006760;
decltype(&nr2003::menus::seek_stream_file_10006900) file_seek_from_start
    __asm__("__imp_?fileSeekFromStart@@YA?AW4success@@PAVPapyFile@@J@Z") =
        nr2003::menus::seek_stream_file_10006900;
decltype(&rts_archive_file_write_10006a80) file_write
    __asm__("__imp_?fileWrite@@YA?AW4success@@PAVPapyFile@@PBXK@Z") = rts_archive_file_write_10006a80;
decltype(&rts_archive_begin_10008110) libfile_begin
    __asm__("__imp_?libfileBegin@@YA?AW4success@@XZ") = rts_archive_begin_10008110;
decltype(&rts_profile_open_read_10008340) libfile_open_read
    __asm__("__imp_?libfileOpenRead@@YA?AW4success@@PAPAVPapyFile@@PBD@Z") = rts_profile_open_read_10008340;
decltype(&rts_save_profiles_10010e30) profile_manager_save
    __asm__("__imp_?Save@ProfileManager@@SA?AW4success@@HQBD@Z") = rts_save_profiles_10010e30;
decltype(&rts_set_profile_defaults_10011ea0) profile_manager_set_defaults
    __asm__("__imp_?SetDefaults@ProfileManager@@SA?AW4success@@XZ") = rts_set_profile_defaults_10011ea0;
decltype(&rts_archive_file_position_100060d0) file_get_current_position
    __asm__("__imp_?fileGetCurrentPosition@@YAKPAVPapyFile@@@Z") = rts_archive_file_position_100060d0;
decltype(&rts_profile_file_size_100069f0) file_size
    __asm__("__imp_?fileSize@@YAKPAVPapyFile@@@Z") = rts_profile_file_size_100069f0;
decltype(&rts_memory_free_1000c5b0) mem_free
    __asm__("__imp_?_memFree@@YAXPAX@Z") = rts_memory_free_1000c5b0;
decltype(&rts_directory_find_done_10005e30) file_find_done
    __asm__("__imp_?fileFindDone@@YAXXZ") = rts_directory_find_done_10005e30;
decltype(&rts_archive_end_100082e0) libfile_end
    __asm__("__imp_?libfileEnd@@YAXXZ") = rts_archive_end_100082e0;
}

} // namespace nr::physics
