.386
.model flat
option casemap:none
EXTERN ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z:PROC
EXTERN ?rts_boolean_default_string_10003d70@physics@nr@@YIPBDPAURtsBooleanProfile@12@PAXPADI@Z:PROC
EXTERN ?rts_boolean_delete_1000cd10@physics@nr@@YIPAURtsBooleanProfile@12@PAU312@PAXE@Z:PROC
EXTERN ?rts_boolean_equals_default_10003d20@physics@nr@@YIIPAURtsBooleanProfile@12@PAX@Z:PROC
EXTERN ?rts_boolean_initialize_10003cc0@physics@nr@@YIXPAURtsBooleanProfile@12@PAXHPBD22PAEHH@Z:PROC
EXTERN ?rts_boolean_parsed_string_10003da0@physics@nr@@YIPBDPAURtsBooleanProfile@12@PAXPADI@Z:PROC
EXTERN ?rts_boolean_reset_default_10003d00@physics@nr@@YIPAXPAURtsBooleanProfile@12@PAX@Z:PROC
EXTERN ?rts_boolean_restore_10003d10@physics@nr@@YIPAXPAURtsBooleanProfile@12@PAX@Z:PROC
EXTERN ?rts_boolean_set_10002f80@physics@nr@@YIXPAURtsBooleanProfile@12@PAXPAD_N@Z:PROC
EXTERN ?rts_boolean_value_string_10003d40@physics@nr@@YIPBDPAURtsBooleanProfile@12@PAXPADI@Z:PROC
EXTERN ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC
EXTERN ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC
EXTERN ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ:PROC

.const
ALIGN 4
PUBLIC _rts_boolean_profile_table_10025354
_rts_boolean_profile_table_10025354 LABEL DWORD
    DD ?rts_boolean_delete_1000cd10@physics@nr@@YIPAURtsBooleanProfile@12@PAU312@PAXE@Z
    DD ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z
    DD ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ
    DD ?rts_boolean_set_10002f80@physics@nr@@YIXPAURtsBooleanProfile@12@PAXPAD_N@Z
    DD ?rts_boolean_restore_10003d10@physics@nr@@YIPAXPAURtsBooleanProfile@12@PAX@Z
    DD ?rts_boolean_equals_default_10003d20@physics@nr@@YIIPAURtsBooleanProfile@12@PAX@Z
    DD ?rts_boolean_value_string_10003d40@physics@nr@@YIPBDPAURtsBooleanProfile@12@PAXPADI@Z
    DD ?rts_boolean_default_string_10003d70@physics@nr@@YIPBDPAURtsBooleanProfile@12@PAXPADI@Z
    DD ?rts_boolean_parsed_string_10003da0@physics@nr@@YIPBDPAURtsBooleanProfile@12@PAXPADI@Z
    DD ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z
    DD ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z
    DD ?rts_boolean_initialize_10003cc0@physics@nr@@YIXPAURtsBooleanProfile@12@PAXHPBD22PAEHH@Z
    DD ?rts_boolean_reset_default_10003d00@physics@nr@@YIPAXPAURtsBooleanProfile@12@PAX@Z
END
