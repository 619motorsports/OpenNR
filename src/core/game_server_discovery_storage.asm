.686p
.model flat
option casemap:none
EXTERN ?acquire_task_signal_005f8f3e@core@nr2003@@YAHPCJ@Z:PROC
EXTERN ?release_task_signal_005f8f51@core@nr2003@@YAXPCJ@Z:PROC
EXTERN ?server_discovery_payload_00f786d8@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_payload_size_00f9cd88@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_snapshot_pending_00f9cd86@core@nr2003@@3PAEA:BYTE
EXTERN ?server_messages_enabled_00f9cd85@core@nr2003@@3PAEA:BYTE
EXTERN ?startup_log_signal_007566fc@core@nr2003@@3RCJC:BYTE
.code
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
