; Main005443E0. The output store precedes the fresh receiver value read.
.686p
.model flat
option casemap:none
.code
PUBLIC ?read_model_lap_value_005443e0@physics@nr@@YIIPAX00@Z
?read_model_lap_value_005443e0@physics@nr@@YIIPAX00@Z PROC
L005443e0:
 mov edx, dword ptr [esp + 04h]
L005443e4:
 mov eax, dword ptr [ecx + 024h]
L005443e7:
 mov dword ptr [edx], eax
L005443e9:
 mov eax, dword ptr [ecx + 020h]
L005443ec:
 ret 04h
?read_model_lap_value_005443e0@physics@nr@@YIIPAX00@Z ENDP
END
