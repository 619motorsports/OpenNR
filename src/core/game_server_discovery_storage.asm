.686p
.model flat
option casemap:none
EXTERN ?acquire_task_signal_005f8f3e@core@nr2003@@YAHPCJ@Z:PROC
EXTERN ?game_view_deadline_00f99a7c@core@nr2003@@3IA:BYTE
EXTERN ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ:PROC
EXTERN ?race_result_limits_00bebdf9@core@nr2003@@3PAEA:BYTE
EXTERN ?release_task_signal_005f8f51@core@nr2003@@YAXPCJ@Z:PROC
EXTERN ?server_discovery_initial_00f9cd8d@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_mode_00f9cd8c@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_payload_00f786d8@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_payload_size_00f9cd88@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_pending_00f9cd8e@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_snapshot_pending_00f9cd86@core@nr2003@@3PAEA:BYTE
EXTERN ?server_messages_enabled_00f9cd85@core@nr2003@@3PAEA:BYTE
EXTERN ?startup_log_signal_007566fc@core@nr2003@@3RCJC:BYTE
EXTERN ?task_rate_005f7c50@network@nr2003@@YAHXZ:PROC
.code
PUBLIC ?prepare_game_server_004f8d90@core@nr2003@@YAXXZ
?prepare_game_server_004f8d90@core@nr2003@@YAXXZ PROC
L004f8d90:
 xor edx, edx
L004f8d92:
 xor eax, eax
L004f8d94:
 mov byte ptr [?race_result_limits_00bebdf9@core@nr2003@@3PAEA], dl
L004f8d9a:
 mov dword ptr [?race_result_limits_00bebdf9@core@nr2003@@3PAEA + 64], edx
L004f8da0:
 mov cl, -01h
L004f8da2:
 mov byte ptr [eax + ?race_result_limits_00bebdf9@core@nr2003@@3PAEA + 68], cl
L004f8da8:
 mov byte ptr [eax + ?race_result_limits_00bebdf9@core@nr2003@@3PAEA + 72], cl
L004f8dae:
 inc eax
L004f8daf:
 cmp eax, 04h
L004f8db2:
 jl L004f8da2
L004f8db4:
 mov byte ptr [?race_result_limits_00bebdf9@core@nr2003@@3PAEA + 76], dl
L004f8dba:
 ret
?prepare_game_server_004f8d90@core@nr2003@@YAXXZ ENDP
PUBLIC ?end_game_server_view_006248e0@core@nr2003@@YAXXZ
?end_game_server_view_006248e0@core@nr2003@@YAXXZ PROC
L006248e0:
 xor ecx, ecx
L006248e2:
 xor eax, eax
L006248e4:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA], ecx
L006248ea:
 push esi
L006248eb:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA + 4], ecx
L006248f1:
 mov byte ptr [?server_discovery_snapshot_pending_00f9cd86@core@nr2003@@3PAEA], al
L006248f6:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA + 8], ecx
L006248fc:
 mov dword ptr [?server_discovery_payload_size_00f9cd88@core@nr2003@@3PAEA], eax
L00624901:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA + 12], ecx
L00624907:
 mov byte ptr [?server_discovery_mode_00f9cd8c@core@nr2003@@3PAEA], al
L0062490c:
 mov byte ptr [?server_messages_enabled_00f9cd85@core@nr2003@@3PAEA], al
L00624911:
 mov byte ptr [?server_discovery_initial_00f9cd8d@core@nr2003@@3PAEA], 01h
L00624918:
 mov byte ptr [?server_discovery_pending_00f9cd8e@core@nr2003@@3PAEA], al
L0062491d:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L00624922:
 mov esi, eax
L00624924:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L00624929:
 lea edx, [eax + 8*esi]
L0062492c:
 pop esi
L0062492d:
 mov dword ptr [?game_view_deadline_00f99a7c@core@nr2003@@3IA], edx
L00624933:
 ret
?end_game_server_view_006248e0@core@nr2003@@YAXXZ ENDP
PUBLIC ?acquire_server_discovery_00625dc0@core@nr2003@@YAEPAPAXPAHPAE@Z
?acquire_server_discovery_00625dc0@core@nr2003@@YAEPAPAXPAHPAE@Z PROC
L00625dc0:
 mov al, byte ptr [?server_messages_enabled_00f9cd85@core@nr2003@@3PAEA]
L00625dc5:
 test al, al
L00625dc7:
 je L00625e0f
L00625dc9:
 push offset ?startup_log_signal_007566fc@core@nr2003@@3RCJC
L00625dce:
 call ?acquire_task_signal_005f8f3e@core@nr2003@@YAHPCJ@Z
L00625dd3:
 add esp, 04h
L00625dd6:
 test eax, eax
L00625dd8:
 je L00625e02
L00625dda:
 mov eax, dword ptr [?server_discovery_payload_size_00f9cd88@core@nr2003@@3PAEA]
L00625ddf:
 test eax, eax
L00625de1:
 jle L00625e02
L00625de3:
 mov edx, dword ptr [esp + 08h]
L00625de7:
 mov ecx, dword ptr [esp + 04h]
L00625deb:
 mov dword ptr [edx], eax
L00625ded:
 mov eax, dword ptr [esp + 0ch]
L00625df1:
 mov dword ptr [ecx], offset ?server_discovery_payload_00f786d8@core@nr2003@@3PAEA
L00625df7:
 mov cl, byte ptr [?server_discovery_snapshot_pending_00f9cd86@core@nr2003@@3PAEA]
L00625dfd:
 mov byte ptr [eax], cl
L00625dff:
 mov al, 01h
L00625e01:
 ret
L00625e02:
 push offset ?startup_log_signal_007566fc@core@nr2003@@3RCJC
L00625e07:
 call ?release_task_signal_005f8f51@core@nr2003@@YAXPCJ@Z
L00625e0c:
 add esp, 04h
L00625e0f:
 xor al, al
L00625e11:
 ret
?acquire_server_discovery_00625dc0@core@nr2003@@YAEPAPAXPAHPAE@Z ENDP
PUBLIC ?release_server_discovery_00625e20@core@nr2003@@YAXI@Z
?release_server_discovery_00625e20@core@nr2003@@YAXI@Z PROC
L00625e20:
 mov al, byte ptr [esp + 04h]
L00625e24:
 test al, al
L00625e26:
 je L00625e2f
L00625e28:
 mov byte ptr [?server_discovery_snapshot_pending_00f9cd86@core@nr2003@@3PAEA], 00h
L00625e2f:
 mov dword ptr [esp + 04h], offset ?startup_log_signal_007566fc@core@nr2003@@3RCJC
L00625e37:
 jmp ?release_task_signal_005f8f51@core@nr2003@@YAXPCJ@Z
?release_server_discovery_00625e20@core@nr2003@@YAXI@Z ENDP
END
