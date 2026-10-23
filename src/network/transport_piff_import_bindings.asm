.386
.model flat
EXTERN ?rts_file_read_int32_10006780@physics@nr@@YAIPAX0@Z:PROC
EXTERN ?rts_file_seek_current_10006800@physics@nr@@YAIPAXH@Z:PROC
EXTERN ?rts_piff_parse_1000d630@physics@nr@@YAIPAXPAURtsPiffParseEntry@12@H0@Z:PROC
EXTERN ?rts_piff_peek_1000d4c0@physics@nr@@YAIPAI0PAHPAX@Z:PROC
EXTERN ?rts_piff_header_1000d530@physics@nr@@YAIPAI0PAHPAX@Z:PROC
.data
ALIGN 4
PUBLIC __imp_?_fileReadInt32@@YA?AW4success@@PAVPapyFile@@PAJ@Z
__imp_?_fileReadInt32@@YA?AW4success@@PAVPapyFile@@PAJ@Z DD OFFSET ?rts_file_read_int32_10006780@physics@nr@@YAIPAX0@Z
PUBLIC __imp_?fileSeekFromCurrent@@YA?AW4success@@PAVPapyFile@@J@Z
__imp_?fileSeekFromCurrent@@YA?AW4success@@PAVPapyFile@@J@Z DD OFFSET ?rts_file_seek_current_10006800@physics@nr@@YAIPAXH@Z
PUBLIC __imp_?piffParseContainer@@YA?AW4success@@PAXPAUpiffParseList@@HPAVPapyFile@@@Z
__imp_?piffParseContainer@@YA?AW4success@@PAXPAUpiffParseList@@HPAVPapyFile@@@Z DD OFFSET ?rts_piff_parse_1000d630@physics@nr@@YAIPAXPAURtsPiffParseEntry@12@H0@Z
PUBLIC __imp_?piffPeekChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z
__imp_?piffPeekChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z DD OFFSET ?rts_piff_peek_1000d4c0@physics@nr@@YAIPAI0PAHPAX@Z
PUBLIC __imp_?piffReadChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z
__imp_?piffReadChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z DD OFFSET ?rts_piff_header_1000d530@physics@nr@@YAIPAI0PAHPAX@Z
END
