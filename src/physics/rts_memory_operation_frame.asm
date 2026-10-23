.386
.model flat
option casemap:none

EXTERN ?rts_memory_allocate_direct_1000c050@physics@nr@@YAHPAPAXI@Z:PROC
EXTERN ?rts_memory_allocate_extended_direct_1000c310@physics@nr@@YAHPAPAXIII@Z:PROC
EXTERN ?rts_memory_free_direct_1000c200@physics@nr@@YAXPAX@Z:PROC
EXTERN ?rts_memory_initialize_direct_1000bf10@physics@nr@@YAHI@Z:PROC
EXTERN ?rts_memory_query_direct_1000c270@physics@nr@@YAXPAX@Z:PROC
EXTERN ?rts_memory_release_direct_1000c2f0@physics@nr@@YAXPAX@Z:PROC
EXTERN ?rts_memory_resize_direct_1000c290@physics@nr@@YAHPAPAXI@Z:PROC
EXTERN ?rts_memory_set_mode_direct_1000c300@physics@nr@@YAXI@Z:PROC
EXTERN ?rts_memory_shutdown_direct_1000bf40@physics@nr@@YAXXZ:PROC
EXTERN ?rts_memory_trim_direct_1000bf70@physics@nr@@YAHI@Z:PROC

.code
PUBLIC ?rts_memory_operation_1000c110@physics@nr@@YAXPAHPAI@Z
?rts_memory_operation_1000c110@physics@nr@@YAXPAHPAI@Z PROC
native_1000c110:
    mov	eax, dword ptr [esp + 8h]
native_1000c114:
    push	esi
native_1000c115:
    xor	esi, esi
native_1000c117:
    mov	ecx, dword ptr [eax]
native_1000c119:
    cmp	ecx, 9h
native_1000c11c:
    ja	native_1000c1bf
native_1000c122:
    jmp	dword ptr [4*ecx + native_1000c1cc]
native_1000c129:
    mov	edx, dword ptr [eax + 4h]
native_1000c12c:
    test	edx, edx
native_1000c12e:
    setne	al
native_1000c131:
    push	eax
native_1000c132:
    call	?rts_memory_set_mode_direct_1000c300@physics@nr@@YAXI@Z
native_1000c137:
    jmp	native_1000c1bc
native_1000c13c:
    push	0h
native_1000c13e:
    call	?rts_memory_initialize_direct_1000bf10@physics@nr@@YAHI@Z
native_1000c143:
    mov	esi, eax
native_1000c145:
    jmp	native_1000c1bc
native_1000c147:
    call	?rts_memory_shutdown_direct_1000bf40@physics@nr@@YAXXZ
native_1000c14c:
    jmp	native_1000c1bf
native_1000c14e:
    push	0fh
native_1000c150:
    call	?rts_memory_trim_direct_1000bf70@physics@nr@@YAHI@Z
native_1000c155:
    mov	esi, eax
native_1000c157:
    jmp	native_1000c1bc
native_1000c159:
    mov	ecx, dword ptr [eax + 8h]
native_1000c15c:
    mov	edx, dword ptr [eax + 4h]
native_1000c15f:
    push	ecx
native_1000c160:
    push	edx
native_1000c161:
    call	?rts_memory_allocate_direct_1000c050@physics@nr@@YAHPAPAXI@Z
native_1000c166:
    add	esp, 8h
native_1000c169:
    mov	esi, eax
native_1000c16b:
    jmp	native_1000c1bf
native_1000c16d:
    mov	eax, dword ptr [eax + 4h]
native_1000c170:
    push	eax
native_1000c171:
    call	?rts_memory_free_direct_1000c200@physics@nr@@YAXPAX@Z
native_1000c176:
    jmp	native_1000c1bc
native_1000c178:
    mov	ecx, dword ptr [eax + 8h]
native_1000c17b:
    mov	edx, dword ptr [eax + 4h]
native_1000c17e:
    push	ecx
native_1000c17f:
    push	edx
native_1000c180:
    call	?rts_memory_resize_direct_1000c290@physics@nr@@YAHPAPAXI@Z
native_1000c185:
    add	esp, 8h
native_1000c188:
    mov	esi, eax
native_1000c18a:
    jmp	native_1000c1bf
native_1000c18c:
    mov	eax, dword ptr [eax + 4h]
native_1000c18f:
    push	eax
native_1000c190:
    call	?rts_memory_query_direct_1000c270@physics@nr@@YAXPAX@Z
native_1000c195:
    jmp	native_1000c1bc
native_1000c197:
    mov	ecx, dword ptr [eax + 10h]
native_1000c19a:
    mov	edx, dword ptr [eax + 0ch]
native_1000c19d:
    push	ecx
native_1000c19e:
    mov	ecx, dword ptr [eax + 8h]
native_1000c1a1:
    push	edx
native_1000c1a2:
    mov	edx, dword ptr [eax + 4h]
native_1000c1a5:
    push	ecx
native_1000c1a6:
    push	edx
native_1000c1a7:
    call	?rts_memory_allocate_extended_direct_1000c310@physics@nr@@YAHPAPAXIII@Z
native_1000c1ac:
    add	esp, 10h
native_1000c1af:
    mov	esi, eax
native_1000c1b1:
    jmp	native_1000c1bf
native_1000c1b3:
    mov	eax, dword ptr [eax + 4h]
native_1000c1b6:
    push	eax
native_1000c1b7:
    call	?rts_memory_release_direct_1000c2f0@physics@nr@@YAXPAX@Z
native_1000c1bc:
    add	esp, 4h
native_1000c1bf:
    mov	eax, dword ptr [esp + 8h]
native_1000c1c3:
    test	eax, eax
native_1000c1c5:
    je	native_1000c1c9
native_1000c1c7:
    mov	dword ptr [eax], esi
native_1000c1c9:
    pop	esi
native_1000c1ca:
    ret
    DB 90h
native_1000c1cc LABEL DWORD
    DD native_1000c129
    DD native_1000c13c
    DD native_1000c147
    DD native_1000c14e
    DD native_1000c159
    DD native_1000c16d
    DD native_1000c178
    DD native_1000c18c
    DD native_1000c197
    DD native_1000c1b3
?rts_memory_operation_1000c110@physics@nr@@YAXPAHPAI@Z ENDP
END
