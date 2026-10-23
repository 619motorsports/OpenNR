.686
.model flat
option casemap:none
; Full native base table, including eleven canonical pure-call slots.
EXTERN ?accept_0041b3d0@DefaultResultSink@menus@nr2003@@QAEXI@Z:PROC
EXTERN ?clear_mode_flags_005397d0@SessionResultTransport@network@nr2003@@QAEXXZ:PROC
EXTERN ?empty_0041b370@BaseResultSink@menus@nr2003@@QAEXI@Z:PROC
EXTERN ?empty_0041b380@BaseResultSink@menus@nr2003@@QAEXI@Z:PROC
EXTERN ?empty_0041b390@BaseResultSink@menus@nr2003@@QAEXI@Z:PROC
EXTERN ?empty_0041b3a0@BaseResultSink@menus@nr2003@@QAEXI@Z:PROC
EXTERN ?empty_0041b3b0@BaseResultSink@menus@nr2003@@QAEXXZ:PROC
EXTERN ?empty_0041b3c0@BaseResultSink@menus@nr2003@@QAEXXZ:PROC
EXTERN ?empty_result_phase_00539830@network@nr2003@@YAXXZ:PROC
EXTERN ?pure_call_006c4ac0@menus@nr2003@@YAXXZ:PROC
EXTERN ?reset_clocks_005397e0@SessionResults@network@nr2003@@QAEXXZ:PROC
EXTERN ?reset_results_00539730@SessionResults@network@nr2003@@QAEXXZ:PROC
.const
ALIGN 4
PUBLIC ?session_result_base_table_006ecc20@network@nr2003@@3QBIB
?session_result_base_table_006ecc20@network@nr2003@@3QBIB LABEL DWORD
    DD ?reset_results_00539730@SessionResults@network@nr2003@@QAEXXZ
    DD ?clear_mode_flags_005397d0@SessionResultTransport@network@nr2003@@QAEXXZ
    DD ?reset_clocks_005397e0@SessionResults@network@nr2003@@QAEXXZ
    DD ?empty_result_phase_00539830@network@nr2003@@YAXXZ
    DD ?empty_0041b370@BaseResultSink@menus@nr2003@@QAEXI@Z
    DD ?empty_0041b380@BaseResultSink@menus@nr2003@@QAEXI@Z
    DD ?empty_0041b390@BaseResultSink@menus@nr2003@@QAEXI@Z
    DD ?empty_0041b3a0@BaseResultSink@menus@nr2003@@QAEXI@Z
    DD ?empty_0041b3b0@BaseResultSink@menus@nr2003@@QAEXXZ
    DD ?empty_0041b3c0@BaseResultSink@menus@nr2003@@QAEXXZ
    DD ?accept_0041b3d0@DefaultResultSink@menus@nr2003@@QAEXI@Z
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
    DD ?pure_call_006c4ac0@menus@nr2003@@YAXXZ
END
