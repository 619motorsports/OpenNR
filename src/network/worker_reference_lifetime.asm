.686p
.model flat
option casemap:none
EXTERN __imp__EnterCriticalSection@4:DWORD
EXTERN __imp__LeaveCriticalSection@4:DWORD
EXTERN __imp__InterlockedIncrement@4:DWORD
EXTERN __imp__InterlockedDecrement@4:DWORD
.code
PUBLIC ?acquire_worker_channel_00664af0@network@nr2003@@YIPAXPAX00@Z
?acquire_worker_channel_00664af0@network@nr2003@@YIPAXPAX00@Z PROC
L00664af0:
 push ecx
L00664af1:
 push ebx
L00664af2:
 push ebp
L00664af3:
 push esi
L00664af4:
 mov esi, ecx
L00664af6:
 push edi
L00664af7:
 mov dword ptr [esp + 010h], 00h
L00664aff:
 lea edi, [esi + 08h]
L00664b02:
 push edi
L00664b03:
 call dword ptr [__imp__EnterCriticalSection@4]
L00664b09:
 mov esi, dword ptr [esi + 05ch]
L00664b0c:
 mov ebx, 01h
L00664b11:
 test esi, esi
L00664b13:
 je L00664b21
L00664b15:
 lea eax, [esi + 04h]
L00664b18:
 push eax
L00664b19:
 call dword ptr [__imp__InterlockedIncrement@4]
L00664b1f:
 jmp L00664b23
L00664b21:
 xor esi, esi
L00664b23:
 mov ebp, dword ptr [esp + 018h]
L00664b27:
 mov dword ptr [ebp], esi
L00664b2a:
 mov esi, dword ptr [__imp__LeaveCriticalSection@4]
L00664b30:
 push edi
L00664b31:
 call esi
L00664b33:
 dec ebx
L00664b34:
 jne L00664b30
L00664b36:
 pop edi
L00664b37:
 mov eax, ebp
L00664b39:
 pop esi
L00664b3a:
 pop ebp
L00664b3b:
 pop ebx
L00664b3c:
 pop ecx
L00664b3d:
 ret 04h
?acquire_worker_channel_00664af0@network@nr2003@@YIPAXPAX00@Z ENDP
PUBLIC ?replace_worker_connection_0066bed0@network@nr2003@@YIXPAX00I@Z
?replace_worker_connection_0066bed0@network@nr2003@@YIXPAX00I@Z PROC
L0066bed0:
 push ebx
L0066bed1:
 mov ebx, dword ptr [esp + 08h]
L0066bed5:
 push esi
L0066bed6:
 push edi
L0066bed7:
 mov edi, ecx
L0066bed9:
 mov esi, dword ptr [edi]
L0066bedb:
 cmp esi, ebx
L0066bedd:
 je L0066bf47
L0066bedf:
 test esi, esi
L0066bee1:
 je L0066befd
L0066bee3:
 lea eax, [esi + 04h]
L0066bee6:
 push eax
L0066bee7:
 call dword ptr [__imp__InterlockedDecrement@4]
L0066beed:
 test eax, eax
L0066beef:
 jg L0066befd
L0066bef1:
 test esi, esi
L0066bef3:
 je L0066befd
L0066bef5:
 mov edx, dword ptr [esi]
L0066bef7:
 push 01h
L0066bef9:
 mov ecx, esi
L0066befb:
 call dword ptr [edx]
L0066befd:
 test ebx, ebx
L0066beff:
 je L0066bf29
L0066bf01:
 lea eax, [ebx + 04h]
L0066bf04:
 push eax
L0066bf05:
 call dword ptr [__imp__InterlockedIncrement@4]
L0066bf0b:
 mov cl, byte ptr [esp + 014h]
L0066bf0f:
 mov eax, ebx
L0066bf11:
 mov dword ptr [edi], eax
L0066bf13:
 mov byte ptr [edi + 02170h], cl
L0066bf19:
 mov dword ptr [edi + 02180h], 01h
L0066bf23:
 pop edi
L0066bf24:
 pop esi
L0066bf25:
 pop ebx
L0066bf26:
 ret 08h
L0066bf29:
 mov cl, byte ptr [esp + 014h]
L0066bf2d:
 xor eax, eax
L0066bf2f:
 mov dword ptr [edi], eax
L0066bf31:
 mov byte ptr [edi + 02170h], cl
L0066bf37:
 mov dword ptr [edi + 02180h], 01h
L0066bf41:
 pop edi
L0066bf42:
 pop esi
L0066bf43:
 pop ebx
L0066bf44:
 ret 08h
L0066bf47:
 mov dl, byte ptr [esp + 014h]
L0066bf4b:
 mov dword ptr [edi + 02180h], 01h
L0066bf55:
 mov byte ptr [edi + 02170h], dl
L0066bf5b:
 pop edi
L0066bf5c:
 pop esi
L0066bf5d:
 pop ebx
L0066bf5e:
 ret 08h
?replace_worker_connection_0066bed0@network@nr2003@@YIXPAX00I@Z ENDP
END
