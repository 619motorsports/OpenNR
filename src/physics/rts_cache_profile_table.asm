.386
.model flat
option casemap:none

EXTERN ?rts_integer_delete_10004190@physics@nr@@YIPAUSeriesIntegerProfile@core@nr2003@@PAU345@PAXE@Z:PROC
EXTERN ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z:PROC
EXTERN ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ:PROC
EXTERN ?rts_integer_set_10003e70@physics@nr@@YIXPAUSeriesIntegerProfile@core@nr2003@@PAXPAD_N@Z:PROC
EXTERN ?rts_integer_restore_10003eb0@physics@nr@@YIPAXPAUSeriesIntegerProfile@core@nr2003@@PAX@Z:PROC
EXTERN ?rts_integer_equals_default_10003ec0@physics@nr@@YIIPAUSeriesIntegerProfile@core@nr2003@@PAX@Z:PROC
EXTERN ?rts_integer_value_string_10003ee0@physics@nr@@YIPBDPAUSeriesIntegerProfile@core@nr2003@@PAXPADI@Z:PROC
EXTERN ?rts_integer_default_string_10003f10@physics@nr@@YIPBDPAUSeriesIntegerProfile@core@nr2003@@PAXPADI@Z:PROC
EXTERN ?rts_integer_parsed_string_10003f40@physics@nr@@YIPBDPAUSeriesIntegerProfile@core@nr2003@@PAXPADI@Z:PROC
EXTERN ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC
EXTERN ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC

EXTERN ?rts_integer_initialize_10003e20@physics@nr@@YIXPAUSeriesIntegerProfile@core@nr2003@@PAXHPBD22PAIHH@Z:PROC
EXTERN ?rts_integer_reset_default_10003e60@physics@nr@@YIPAXPAUSeriesIntegerProfile@core@nr2003@@PAX@Z:PROC
.const
ALIGN 4
PUBLIC _rts_integer_profile_table_10025214
_rts_integer_profile_table_10025214 LABEL DWORD
    DD ?rts_integer_delete_10004190@physics@nr@@YIPAUSeriesIntegerProfile@core@nr2003@@PAU345@PAXE@Z
    DD ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z
    DD ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ
    DD ?rts_integer_set_10003e70@physics@nr@@YIXPAUSeriesIntegerProfile@core@nr2003@@PAXPAD_N@Z
    DD ?rts_integer_restore_10003eb0@physics@nr@@YIPAXPAUSeriesIntegerProfile@core@nr2003@@PAX@Z
    DD ?rts_integer_equals_default_10003ec0@physics@nr@@YIIPAUSeriesIntegerProfile@core@nr2003@@PAX@Z
    DD ?rts_integer_value_string_10003ee0@physics@nr@@YIPBDPAUSeriesIntegerProfile@core@nr2003@@PAXPADI@Z
    DD ?rts_integer_default_string_10003f10@physics@nr@@YIPBDPAUSeriesIntegerProfile@core@nr2003@@PAXPADI@Z
    DD ?rts_integer_parsed_string_10003f40@physics@nr@@YIPBDPAUSeriesIntegerProfile@core@nr2003@@PAXPADI@Z
    DD ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z
    DD ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z
    DD ?rts_integer_initialize_10003e20@physics@nr@@YIXPAUSeriesIntegerProfile@core@nr2003@@PAXHPBD22PAIHH@Z
    DD ?rts_integer_reset_default_10003e60@physics@nr@@YIPAXPAUSeriesIntegerProfile@core@nr2003@@PAX@Z
END
