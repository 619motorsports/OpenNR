.386
.model flat
; RTS import cells retain the existing provider entry and caller stack.
EXTERN ?rts_file_exists_10005e80@physics@nr@@YAIPBD@Z:PROC
EXTERN ?rts_memory_start_directory_10008040@physics@nr@@YAPBDXZ:PROC
EXTERN ?rts_profile_read_file_10006680@physics@nr@@YAIPAX0I@Z:PROC
EXTERN ?rts_archive_read_uint32_100067e0@physics@nr@@YAIPAX0@Z:PROC
EXTERN ?rts_memory_allocate_1000c530@physics@nr@@YAHPAPAXI@Z:PROC
EXTERN ?rts_memory_change_directory_10007ee0@physics@nr@@YAHPBD@Z:PROC
EXTERN ?rts_profile_close_file_10005bf0@physics@nr@@YAIPAX@Z:PROC
EXTERN ?rts_file_read_compressed_10003250@physics@nr@@YAIPAX0II@Z:PROC
EXTERN ?rts_archive_read_int16_10006760@physics@nr@@YAIPAX0@Z:PROC
EXTERN ?seek_stream_file_10006900@menus@nr2003@@YAIPAXI@Z:PROC
EXTERN ?rts_archive_file_write_10006a80@physics@nr@@YAIPAXPBXI@Z:PROC
EXTERN ?rts_archive_begin_10008110@physics@nr@@YAIXZ:PROC
EXTERN ?rts_profile_open_read_10008340@physics@nr@@YAIPAPAXPBD@Z:PROC
EXTERN ?rts_save_profiles_10010e30@physics@nr@@YAIHPBD@Z:PROC
EXTERN ?rts_set_profile_defaults_10011ea0@physics@nr@@YAIXZ:PROC
EXTERN ?rts_archive_file_position_100060d0@physics@nr@@YAIPAX@Z:PROC
EXTERN ?rts_profile_file_size_100069f0@physics@nr@@YAIPAX@Z:PROC
EXTERN ?rts_memory_free_1000c5b0@physics@nr@@YAXPAX@Z:PROC
EXTERN ?rts_directory_find_done_10005e30@physics@nr@@YAXXZ:PROC
EXTERN ?rts_archive_end_100082e0@physics@nr@@YAXXZ:PROC
.data
ALIGN 4
PUBLIC __imp_?fileExists@@YA_NPBD@Z
__imp_?fileExists@@YA_NPBD@Z DD OFFSET ?rts_file_exists_10005e80@physics@nr@@YAIPBD@Z
PUBLIC __imp_?fileGetHomeDir@@YAPBDXZ
__imp_?fileGetHomeDir@@YAPBDXZ DD OFFSET ?rts_memory_start_directory_10008040@physics@nr@@YAPBDXZ
PUBLIC __imp_?_fileReadExact@@YA?AW4success@@PAVPapyFile@@PAXK@Z
__imp_?_fileReadExact@@YA?AW4success@@PAVPapyFile@@PAXK@Z DD OFFSET ?rts_profile_read_file_10006680@physics@nr@@YAIPAX0I@Z
PUBLIC __imp_?_fileReadUint32@@YA?AW4success@@PAVPapyFile@@PAK@Z
__imp_?_fileReadUint32@@YA?AW4success@@PAVPapyFile@@PAK@Z DD OFFSET ?rts_archive_read_uint32_100067e0@physics@nr@@YAIPAX0@Z
PUBLIC __imp_?_memAlloc@@YA?AW4success@@PAPAXK@Z
__imp_?_memAlloc@@YA?AW4success@@PAPAXK@Z DD OFFSET ?rts_memory_allocate_1000c530@physics@nr@@YAHPAPAXI@Z
PUBLIC __imp_?fileChDir@@YA?AW4success@@PBD@Z
__imp_?fileChDir@@YA?AW4success@@PBD@Z DD OFFSET ?rts_memory_change_directory_10007ee0@physics@nr@@YAHPBD@Z
PUBLIC __imp_?fileClose@@YA?AW4success@@PAVPapyFile@@@Z
__imp_?fileClose@@YA?AW4success@@PAVPapyFile@@@Z DD OFFSET ?rts_profile_close_file_10005bf0@physics@nr@@YAIPAX@Z
PUBLIC __imp_?fileReadCompressed@@YA?AW4success@@PAVPapyFile@@PADKK@Z
__imp_?fileReadCompressed@@YA?AW4success@@PAVPapyFile@@PADKK@Z DD OFFSET ?rts_file_read_compressed_10003250@physics@nr@@YAIPAX0II@Z
PUBLIC __imp_?fileReadInt16@@YA?AW4success@@PAVPapyFile@@PAF@Z
__imp_?fileReadInt16@@YA?AW4success@@PAVPapyFile@@PAF@Z DD OFFSET ?rts_archive_read_int16_10006760@physics@nr@@YAIPAX0@Z
PUBLIC __imp_?fileSeekFromStart@@YA?AW4success@@PAVPapyFile@@J@Z
__imp_?fileSeekFromStart@@YA?AW4success@@PAVPapyFile@@J@Z DD OFFSET ?seek_stream_file_10006900@menus@nr2003@@YAIPAXI@Z
PUBLIC __imp_?fileWrite@@YA?AW4success@@PAVPapyFile@@PBXK@Z
__imp_?fileWrite@@YA?AW4success@@PAVPapyFile@@PBXK@Z DD OFFSET ?rts_archive_file_write_10006a80@physics@nr@@YAIPAXPBXI@Z
PUBLIC __imp_?libfileBegin@@YA?AW4success@@XZ
__imp_?libfileBegin@@YA?AW4success@@XZ DD OFFSET ?rts_archive_begin_10008110@physics@nr@@YAIXZ
PUBLIC __imp_?libfileOpenRead@@YA?AW4success@@PAPAVPapyFile@@PBD@Z
__imp_?libfileOpenRead@@YA?AW4success@@PAPAVPapyFile@@PBD@Z DD OFFSET ?rts_profile_open_read_10008340@physics@nr@@YAIPAPAXPBD@Z
PUBLIC __imp_?Save@ProfileManager@@SA?AW4success@@HQBD@Z
__imp_?Save@ProfileManager@@SA?AW4success@@HQBD@Z DD OFFSET ?rts_save_profiles_10010e30@physics@nr@@YAIHPBD@Z
PUBLIC __imp_?SetDefaults@ProfileManager@@SA?AW4success@@XZ
__imp_?SetDefaults@ProfileManager@@SA?AW4success@@XZ DD OFFSET ?rts_set_profile_defaults_10011ea0@physics@nr@@YAIXZ
PUBLIC __imp_?fileGetCurrentPosition@@YAKPAVPapyFile@@@Z
__imp_?fileGetCurrentPosition@@YAKPAVPapyFile@@@Z DD OFFSET ?rts_archive_file_position_100060d0@physics@nr@@YAIPAX@Z
PUBLIC __imp_?fileSize@@YAKPAVPapyFile@@@Z
__imp_?fileSize@@YAKPAVPapyFile@@@Z DD OFFSET ?rts_profile_file_size_100069f0@physics@nr@@YAIPAX@Z
PUBLIC __imp_?_memFree@@YAXPAX@Z
__imp_?_memFree@@YAXPAX@Z DD OFFSET ?rts_memory_free_1000c5b0@physics@nr@@YAXPAX@Z
PUBLIC __imp_?fileFindDone@@YAXXZ
__imp_?fileFindDone@@YAXXZ DD OFFSET ?rts_directory_find_done_10005e30@physics@nr@@YAXXZ
PUBLIC __imp_?libfileEnd@@YAXXZ
__imp_?libfileEnd@@YAXXZ DD OFFSET ?rts_archive_end_100082e0@physics@nr@@YAXXZ
END
