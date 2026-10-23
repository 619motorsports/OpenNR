.386
.model flat
EXTERN ?rts_file_name_10006a60@physics@nr@@YAPBDPAX@Z:PROC
EXTERN ?rts_read_float_10006720@physics@nr@@YAIPAX0@Z:PROC
EXTERN ?rts_read_uint16_100067c0@physics@nr@@YAIPAX0@Z:PROC
EXTERN ?rts_read_uint8_100067a0@physics@nr@@YAIPAX0@Z:PROC
.data
ALIGN 4
PUBLIC __imp_?fileName@@YAPBDPAVPapyFile@@@Z
__imp_?fileName@@YAPBDPAVPapyFile@@@Z DD OFFSET ?rts_file_name_10006a60@physics@nr@@YAPBDPAX@Z
PUBLIC __imp_?fileReadFloat@@YA?AW4success@@PAVPapyFile@@PAM@Z
__imp_?fileReadFloat@@YA?AW4success@@PAVPapyFile@@PAM@Z DD OFFSET ?rts_read_float_10006720@physics@nr@@YAIPAX0@Z
PUBLIC __imp_?fileReadUint16@@YA?AW4success@@PAVPapyFile@@PAG@Z
__imp_?fileReadUint16@@YA?AW4success@@PAVPapyFile@@PAG@Z DD OFFSET ?rts_read_uint16_100067c0@physics@nr@@YAIPAX0@Z
PUBLIC __imp_?fileReadUint8@@YA?AW4success@@PAVPapyFile@@PAE@Z
__imp_?fileReadUint8@@YA?AW4success@@PAVPapyFile@@PAE@Z DD OFFSET ?rts_read_uint8_100067a0@physics@nr@@YAIPAX0@Z
END
