.386
.model flat
.code

; Register comparisons retain the original 38h opcodes.

; Original shared return at 1005c630, followed by eleven original padding bytes.
PUBLIC ogl_character_return_1005c630
ogl_character_return_1005c630 LABEL NEAR
    LEA EAX,[EDX - 1]
    POP EBX
    RET
    DB 08Dh,0A4h,024h,0,0,0,0,08Dh,064h,024h,0

PUBLIC ?find_ogl_character_1005c640@graphics@nr@@YAPBDPBDH@Z
?find_ogl_character_1005c640@graphics@nr@@YAPBDPBDH@Z PROC
    XOR EAX,EAX
    MOV AL,byte ptr [ESP + 8]
loc_1005c646:
    PUSH EBX
    MOV EBX,EAX
    SHL EAX,8
    MOV EDX,dword ptr [ESP + 8]
    TEST EDX,3
    JZ SHORT loc_1005c66b
loc_1005c658:
    MOV CL,byte ptr [EDX]
    INC EDX
    DB 038h,0D9h
    JZ SHORT ogl_character_return_1005c630
    TEST CL,CL
    JZ SHORT loc_1005c6b4
    TEST EDX,3
    JNZ SHORT loc_1005c658
loc_1005c66b:
    OR EBX,EAX
    PUSH EDI
    MOV EAX,EBX
    SHL EBX,16
    PUSH ESI
    OR EBX,EAX
loc_1005c676:
    MOV ECX,dword ptr [EDX]
    MOV EDI,07EFEFEFFh
    MOV EAX,ECX
    MOV ESI,EDI
    XOR ECX,EBX
    ADD ESI,EAX
    ADD EDI,ECX
    XOR ECX,-1
    XOR EAX,-1
    XOR ECX,EDI
    XOR EAX,ESI
    ADD EDX,4
    AND ECX,081010100h
    JNZ SHORT loc_1005c6b8
    AND EAX,081010100h
    JZ SHORT loc_1005c676
    AND EAX,01010100h
    JNZ SHORT loc_1005c6b2
    AND ESI,080000000h
    JNZ SHORT loc_1005c676
loc_1005c6b2:
    POP ESI
    POP EDI
loc_1005c6b4:
    POP EBX
    XOR EAX,EAX
    RET
loc_1005c6b8:
    MOV EAX,dword ptr [EDX - 4]
    DB 038h,0D8h
    JZ SHORT loc_1005c6f5
    TEST AL,AL
    JZ SHORT loc_1005c6b2
    DB 038h,0DCh
    JZ SHORT loc_1005c6ee
    TEST AH,AH
    JZ SHORT loc_1005c6b2
    SHR EAX,16
    DB 038h,0D8h
    JZ SHORT loc_1005c6e7
    TEST AL,AL
    JZ SHORT loc_1005c6b2
    DB 038h,0DCh
    JZ SHORT loc_1005c6e0
    TEST AH,AH
    JZ SHORT loc_1005c6b2
    JMP SHORT loc_1005c676
loc_1005c6e0:
    POP ESI
    POP EDI
    LEA EAX,[EDX - 1]
    POP EBX
    RET
loc_1005c6e7:
    LEA EAX,[EDX - 2]
    POP ESI
    POP EDI
    POP EBX
    RET
loc_1005c6ee:
    LEA EAX,[EDX - 3]
    POP ESI
    POP EDI
    POP EBX
    RET
loc_1005c6f5:
    LEA EAX,[EDX - 4]
    POP ESI
    POP EDI
    POP EBX
    RET
?find_ogl_character_1005c640@graphics@nr@@YAPBDPBDH@Z ENDP
END
