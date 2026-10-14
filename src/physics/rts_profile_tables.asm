.386
.model flat
option casemap:none

EXTERN ?delete_rts_10002f50@SeriesProfileValue@core@nr2003@@QAEPAU123@E@Z:PROC
EXTERN ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z:PROC
EXTERN ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ:PROC
EXTERN ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC
EXTERN ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z:PROC
EXTERN ?delete_file_10011ef0@RtsProfileOpaque@physics@nr@@QAEPAU123@E@Z:PROC
EXTERN _rts_profile_purecall_10016732:PROC

.const
ALIGN 4
PUBLIC _rts_profile_value_table_100251e8
_rts_profile_value_table_100251e8 LABEL DWORD
    DD ?delete_rts_10002f50@SeriesProfileValue@core@nr2003@@QAEPAU123@E@Z
    DD ?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z
    DD ?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ
    DD _rts_profile_purecall_10016732
    DD _rts_profile_purecall_10016732
    DD _rts_profile_purecall_10016732
    DD _rts_profile_purecall_10016732
    DD _rts_profile_purecall_10016732
    DD _rts_profile_purecall_10016732
    DD ?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z
    DD ?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z

PUBLIC _rts_profile_file_table_10025420
_rts_profile_file_table_10025420 LABEL DWORD
    DD ?delete_file_10011ef0@RtsProfileOpaque@physics@nr@@QAEPAU123@E@Z
END
