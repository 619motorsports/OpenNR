.386
.model flat
EXTERN ?rts_directory_first_10005f70@physics@nr@@YAIPADPBD@Z:PROC
EXTERN ?rts_directory_next_10006060@physics@nr@@YAIPAD@Z:PROC
.data
ALIGN 4
PUBLIC __imp_?fileFindFirstDir@@YA?AW4success@@PADPBD@Z
__imp_?fileFindFirstDir@@YA?AW4success@@PADPBD@Z DD OFFSET ?rts_directory_first_10005f70@physics@nr@@YAIPADPBD@Z
PUBLIC __imp_?fileFindNextDir@@YA?AW4success@@PAD@Z
__imp_?fileFindNextDir@@YA?AW4success@@PAD@Z DD OFFSET ?rts_directory_next_10006060@physics@nr@@YAIPAD@Z
END
