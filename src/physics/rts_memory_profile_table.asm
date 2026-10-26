.386
.model flat
option casemap:none

EXTERN ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z:PROC
EXTERN ?rts_unsigned_default_string_1000ccb0@physics@nr@@YIPBDPAURtsUnsignedProfile@12@PAXPADI@Z:PROC
EXTERN ?rts_unsigned_delete_1000cd40@physics@nr@@YIPAURtsUnsignedProfile@12@PAU312@PAXE@Z:PROC
EXTERN ?rts_unsigned_equals_default_1000cc60@physics@nr@@YIIPAURtsUnsignedProfile@12@PAX@Z:PROC
EXTERN ?rts_unsigned_initialize_1000cbc0@physics@nr@@YIXPAURtsUnsignedProfile@12@PAXHPBD22PAIHH@Z:PROC
EXTERN ?rts_unsigned_parsed_string_1000cce0@physics@nr@@YIPBDPAURtsUnsignedProfile@12@PAXPADI@Z:PROC
EXTERN ?rts_unsigned_reset_default_1000cc00@physics@nr@@YIPAXPAURtsUnsignedProfile@12@PAX@Z:PROC
EXTERN ?rts_unsigned_restore_1000cc50@physics@nr@@YIPAXPAURtsUnsignedProfile@12@PAX@Z:PROC
EXTERN ?rts_unsigned_set_1000cc10@physics@nr@@YIXPAURtsUnsignedProfile@12@PAXPAD_N@Z:PROC
EXTERN ?rts_unsigned_value_string_1000cc80@physics@nr@@YIPBDPAURtsUnsignedProfile@12@PAXPADI@Z:PROC
EXTERN ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC
EXTERN ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC
EXTERN ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ:PROC

.const
ALIGN 4
PUBLIC _rts_unsigned_profile_table_10025320
_rts_unsigned_profile_table_10025320 LABEL DWORD
    DD ?rts_unsigned_delete_1000cd40@physics@nr@@YIPAURtsUnsignedProfile@12@PAU312@PAXE@Z
    DD ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z
    DD ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ
    DD ?rts_unsigned_set_1000cc10@physics@nr@@YIXPAURtsUnsignedProfile@12@PAXPAD_N@Z
    DD ?rts_unsigned_restore_1000cc50@physics@nr@@YIPAXPAURtsUnsignedProfile@12@PAX@Z
    DD ?rts_unsigned_equals_default_1000cc60@physics@nr@@YIIPAURtsUnsignedProfile@12@PAX@Z
    DD ?rts_unsigned_value_string_1000cc80@physics@nr@@YIPBDPAURtsUnsignedProfile@12@PAXPADI@Z
    DD ?rts_unsigned_default_string_1000ccb0@physics@nr@@YIPBDPAURtsUnsignedProfile@12@PAXPADI@Z
    DD ?rts_unsigned_parsed_string_1000cce0@physics@nr@@YIPBDPAURtsUnsignedProfile@12@PAXPADI@Z
    DD ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z
    DD ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z
    DD ?rts_unsigned_initialize_1000cbc0@physics@nr@@YIXPAURtsUnsignedProfile@12@PAXHPBD22PAIHH@Z
    DD ?rts_unsigned_reset_default_1000cc00@physics@nr@@YIPAXPAURtsUnsignedProfile@12@PAX@Z
END
