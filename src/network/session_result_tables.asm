.686
.model flat
option casemap:none

; Two complete readonly23-slot native tables. No initializer runs.
EXTERN ?accept_0041b3d0@DefaultResultSink@menus@nr2003@@QAEXI@Z:PROC
EXTERN ?allocate_0041ab90@DefaultSessionResults@menus@nr2003@@QAEIII@Z:PROC
EXTERN ?allocate_0053a490@SessionResultRanks@core@nr2003@@QAEIII@Z:PROC
EXTERN ?clear_context_flags_00539dd0@SessionResultTransport@network@nr2003@@QAEPAXI@Z:PROC
EXTERN ?configuration_00539690@SessionResultTransport@network@nr2003@@QAEPAEXZ:PROC
EXTERN ?current_grid_00539db0@SessionResultTransport@network@nr2003@@QAEPAXXZ:PROC
EXTERN ?empty_00539e10@SessionResultTransport@network@nr2003@@QAEXI@Z:PROC
EXTERN ?enter_finalize_00539d60@SessionResults@network@nr2003@@QAEXXZ:PROC
EXTERN ?forward_clear_00539e00@SessionResultTransport@network@nr2003@@QAEXI@Z:PROC
EXTERN ?forward_clear_00539e20@SessionResultTransport@network@nr2003@@QAEXI@Z:PROC
EXTERN ?grid_00539d90@SessionResultTransport@network@nr2003@@QAEPAXI@Z:PROC
EXTERN ?initialize_0041ab30@DefaultSessionResults@menus@nr2003@@QAEXXZ:PROC
EXTERN ?initialize_00539bc0@SessionResults@network@nr2003@@QAEXXZ:PROC
EXTERN ?model_mode_00539640@SessionResultTransport@network@nr2003@@QAEHXZ:PROC
EXTERN ?race_mode_00539630@SessionResultTransport@network@nr2003@@QAEHXZ:PROC
EXTERN ?release_00539b70@SessionResultTransport@network@nr2003@@QAEXXZ:PROC
EXTERN ?reset_0041ab20@DefaultSessionResults@menus@nr2003@@QAEXXZ:PROC
EXTERN ?reset_00539af0@SessionResults@network@nr2003@@QAEXXZ:PROC
EXTERN ?session_count_00539680@SessionResultTransport@network@nr2003@@QAEIXZ:PROC
EXTERN ?session_index_00539610@SessionResultTransport@network@nr2003@@QAEIXZ:PROC
EXTERN ?session_laps_00539650@SessionResultTransport@network@nr2003@@QAEHXZ:PROC
EXTERN ?session_mode_00539620@SessionResultTransport@network@nr2003@@QAEIXZ:PROC
EXTERN ?session_seconds_00539660@SessionResultTransport@network@nr2003@@QAEXXZ:PROC
EXTERN ?time_00539670@SessionResultTransport@network@nr2003@@QAEXXZ:PROC
EXTERN ?update_0053b040@SessionResultTransport@network@nr2003@@QAEXXZ:PROC
EXTERN ?update_finalize_00539e30@SessionResults@network@nr2003@@QAEXXZ:PROC

.const
ALIGN 4
PUBLIC ?session_result_default_table_006ecbc0@network@nr2003@@3QBIB
?session_result_default_table_006ecbc0@network@nr2003@@3QBIB LABEL DWORD
    DD ?reset_0041ab20@DefaultSessionResults@menus@nr2003@@QAEXXZ
    DD ?release_00539b70@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?initialize_0041ab30@DefaultSessionResults@menus@nr2003@@QAEXXZ
    DD ?enter_finalize_00539d60@SessionResults@network@nr2003@@QAEXXZ
    DD ?clear_context_flags_00539dd0@SessionResultTransport@network@nr2003@@QAEPAXI@Z
    DD ?forward_clear_00539e00@SessionResultTransport@network@nr2003@@QAEXI@Z
    DD ?forward_clear_00539e20@SessionResultTransport@network@nr2003@@QAEXI@Z
    DD ?empty_00539e10@SessionResultTransport@network@nr2003@@QAEXI@Z
    DD ?update_finalize_00539e30@SessionResults@network@nr2003@@QAEXXZ
    DD ?update_0053b040@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?accept_0041b3d0@DefaultResultSink@menus@nr2003@@QAEXI@Z
    DD ?grid_00539d90@SessionResultTransport@network@nr2003@@QAEPAXI@Z
    DD ?current_grid_00539db0@SessionResultTransport@network@nr2003@@QAEPAXXZ
    DD ?session_index_00539610@SessionResultTransport@network@nr2003@@QAEIXZ
    DD ?session_mode_00539620@SessionResultTransport@network@nr2003@@QAEIXZ
    DD ?race_mode_00539630@SessionResultTransport@network@nr2003@@QAEHXZ
    DD ?model_mode_00539640@SessionResultTransport@network@nr2003@@QAEHXZ
    DD ?session_laps_00539650@SessionResultTransport@network@nr2003@@QAEHXZ
    DD ?session_seconds_00539660@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?time_00539670@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?session_count_00539680@SessionResultTransport@network@nr2003@@QAEIXZ
    DD ?configuration_00539690@SessionResultTransport@network@nr2003@@QAEPAEXZ
    DD ?allocate_0041ab90@DefaultSessionResults@menus@nr2003@@QAEIII@Z
PUBLIC ?session_result_concrete_table_006f77b8@network@nr2003@@3QBIB
?session_result_concrete_table_006f77b8@network@nr2003@@3QBIB LABEL DWORD
    DD ?reset_00539af0@SessionResults@network@nr2003@@QAEXXZ
    DD ?release_00539b70@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?initialize_00539bc0@SessionResults@network@nr2003@@QAEXXZ
    DD ?enter_finalize_00539d60@SessionResults@network@nr2003@@QAEXXZ
    DD ?clear_context_flags_00539dd0@SessionResultTransport@network@nr2003@@QAEPAXI@Z
    DD ?forward_clear_00539e00@SessionResultTransport@network@nr2003@@QAEXI@Z
    DD ?forward_clear_00539e20@SessionResultTransport@network@nr2003@@QAEXI@Z
    DD ?empty_00539e10@SessionResultTransport@network@nr2003@@QAEXI@Z
    DD ?update_finalize_00539e30@SessionResults@network@nr2003@@QAEXXZ
    DD ?update_0053b040@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?accept_0041b3d0@DefaultResultSink@menus@nr2003@@QAEXI@Z
    DD ?grid_00539d90@SessionResultTransport@network@nr2003@@QAEPAXI@Z
    DD ?current_grid_00539db0@SessionResultTransport@network@nr2003@@QAEPAXXZ
    DD ?session_index_00539610@SessionResultTransport@network@nr2003@@QAEIXZ
    DD ?session_mode_00539620@SessionResultTransport@network@nr2003@@QAEIXZ
    DD ?race_mode_00539630@SessionResultTransport@network@nr2003@@QAEHXZ
    DD ?model_mode_00539640@SessionResultTransport@network@nr2003@@QAEHXZ
    DD ?session_laps_00539650@SessionResultTransport@network@nr2003@@QAEHXZ
    DD ?session_seconds_00539660@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?time_00539670@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?session_count_00539680@SessionResultTransport@network@nr2003@@QAEIXZ
    DD ?configuration_00539690@SessionResultTransport@network@nr2003@@QAEPAEXZ
    DD ?allocate_0053a490@SessionResultRanks@core@nr2003@@QAEIII@Z
END
