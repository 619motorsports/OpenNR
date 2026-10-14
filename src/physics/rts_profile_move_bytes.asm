.386
.model flat
option casemap:none

; rts.dll 0x1001F3A0, complete 821-byte span with original inline tables.
.code
PUBLIC ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z
?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z PROC
    PUSH EBP
    MOV EBP,ESP
    PUSH EDI
    PUSH ESI
    MOV ESI,dword ptr [EBP + 0ch]
    MOV ECX,dword ptr [EBP + 010h]
    MOV EDI,dword ptr [EBP + 08h]
    MOV EAX,ECX
    MOV EDX,ECX
    ADD EAX,ESI
    CMP EDI,ESI
    JBE L1001f3c0
    CMP EDI,EAX
    JC L1001f538
L1001f3c0:
    TEST EDI,03h
    JNZ L1001f3dc
    SHR ECX,02h
    AND EDX,03h
    CMP ECX,08h
    JC L1001f3fc
    REP MOVSD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0148h]
L1001f3dc:
    MOV EAX,EDI
    MOV EDX,03h
    SUB ECX,04h
    JC L1001f3f4
    AND EAX,03h
    ADD ECX,EAX
    JMP dword ptr [EAX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0060h]
L1001f3f4:
    JMP dword ptr [ECX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0158h]
    DB 090h
L1001f3fc:
    JMP dword ptr [ECX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 00dch]
    DB 090h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0070h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 009ch
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 00c0h
    AND EDX,ECX
    MOV AL,byte ptr [ESI]
    MOV byte ptr [EDI],AL
    MOV AL,byte ptr [ESI + 01h]
    MOV byte ptr [EDI + 01h],AL
    MOV AL,byte ptr [ESI + 02h]
    SHR ECX,02h
    MOV byte ptr [EDI + 02h],AL
    ADD ESI,03h
    ADD EDI,03h
    CMP ECX,08h
    JC L1001f3fc
    REP MOVSD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0148h]
    DB 08Dh, 049h, 000h
    AND EDX,ECX
    MOV AL,byte ptr [ESI]
    MOV byte ptr [EDI],AL
    MOV AL,byte ptr [ESI + 01h]
    SHR ECX,02h
    MOV byte ptr [EDI + 01h],AL
    ADD ESI,02h
    ADD EDI,02h
    CMP ECX,08h
    JC L1001f3fc
    REP MOVSD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0148h]
    DB 090h
    AND EDX,ECX
    MOV AL,byte ptr [ESI]
    MOV byte ptr [EDI],AL
    INC ESI
    SHR ECX,02h
    INC EDI
    CMP ECX,08h
    JC L1001f3fc
    REP MOVSD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0148h]
    DB 08Dh, 049h, 000h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 013fh
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 012ch
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0124h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 011ch
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0114h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 010ch
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0104h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 00fch
    MOV EAX,dword ptr [ESI + ECX*04h + -01ch]
    MOV dword ptr [EDI + ECX*04h + -01ch],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + -018h]
    MOV dword ptr [EDI + ECX*04h + -018h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + -014h]
    MOV dword ptr [EDI + ECX*04h + -014h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + -010h]
    MOV dword ptr [EDI + ECX*04h + -010h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + -0ch]
    MOV dword ptr [EDI + ECX*04h + -0ch],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + -08h]
    MOV dword ptr [EDI + ECX*04h + -08h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + -04h]
    MOV dword ptr [EDI + ECX*04h + -04h],EAX
    LEA EAX,[ECX*04h + 00h]
    ADD ESI,EAX
    ADD EDI,EAX
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0148h]
    DB 08Bh, 0FFh
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0158h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0160h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 016ch
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0180h
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
    DB 090h
    MOV AL,byte ptr [ESI]
    MOV byte ptr [EDI],AL
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
    DB 090h
    MOV AL,byte ptr [ESI]
    MOV byte ptr [EDI],AL
    MOV AL,byte ptr [ESI + 01h]
    MOV byte ptr [EDI + 01h],AL
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
    DB 08Dh, 049h, 000h
    MOV AL,byte ptr [ESI]
    MOV byte ptr [EDI],AL
    MOV AL,byte ptr [ESI + 01h]
    MOV byte ptr [EDI + 01h],AL
    MOV AL,byte ptr [ESI + 02h]
    MOV byte ptr [EDI + 02h],AL
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
    DB 090h
L1001f538:
    LEA ESI,[ECX + ESI*01h + -04h]
    LEA EDI,[ECX + EDI*01h + -04h]
    TEST EDI,03h
    JNZ L1001f56c
    SHR ECX,02h
    AND EDX,03h
    CMP ECX,08h
    JC L1001f560
    STD
    REP MOVSD
    CLD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02e0h]
    DB 08Bh, 0FFh
L1001f560:
    NEG ECX
    JMP dword ptr [ECX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0290h]
    DB 08Dh, 049h, 000h
L1001f56c:
    MOV EAX,EDI
    MOV EDX,03h
    CMP ECX,04h
    JC L1001f584
    AND EAX,03h
    SUB ECX,EAX
    JMP dword ptr [EAX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 01e8h]
L1001f584:
    JMP dword ptr [ECX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02e0h]
    DB 090h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 01f8h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0218h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0240h
    MOV AL,byte ptr [ESI + 03h]
    AND EDX,ECX
    MOV byte ptr [EDI + 03h],AL
    DEC ESI
    SHR ECX,02h
    DEC EDI
    CMP ECX,08h
    JC L1001f560
    STD
    REP MOVSD
    CLD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02e0h]
    DB 08Dh, 049h, 000h
    MOV AL,byte ptr [ESI + 03h]
    AND EDX,ECX
    MOV byte ptr [EDI + 03h],AL
    MOV AL,byte ptr [ESI + 02h]
    SHR ECX,02h
    MOV byte ptr [EDI + 02h],AL
    SUB ESI,02h
    SUB EDI,02h
    CMP ECX,08h
    JC L1001f560
    STD
    REP MOVSD
    CLD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02e0h]
    DB 090h
    MOV AL,byte ptr [ESI + 03h]
    AND EDX,ECX
    MOV byte ptr [EDI + 03h],AL
    MOV AL,byte ptr [ESI + 02h]
    MOV byte ptr [EDI + 02h],AL
    MOV AL,byte ptr [ESI + 01h]
    SHR ECX,02h
    MOV byte ptr [EDI + 01h],AL
    SUB ESI,03h
    SUB EDI,03h
    CMP ECX,08h
    JC L1001f560
    STD
    REP MOVSD
    CLD
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02e0h]
    DB 08Dh, 049h, 000h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0294h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 029ch
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02a4h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02ach
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02b4h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02bch
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02c4h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02d7h
    MOV EAX,dword ptr [ESI + ECX*04h + 01ch]
    MOV dword ptr [EDI + ECX*04h + 01ch],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + 018h]
    MOV dword ptr [EDI + ECX*04h + 018h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + 014h]
    MOV dword ptr [EDI + ECX*04h + 014h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + 010h]
    MOV dword ptr [EDI + ECX*04h + 010h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + 0ch]
    MOV dword ptr [EDI + ECX*04h + 0ch],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + 08h]
    MOV dword ptr [EDI + ECX*04h + 08h],EAX
    MOV EAX,dword ptr [ESI + ECX*04h + 04h]
    MOV dword ptr [EDI + ECX*04h + 04h],EAX
    LEA EAX,[ECX*04h + 00h]
    ADD ESI,EAX
    ADD EDI,EAX
    JMP dword ptr [EDX*04h + ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02e0h]
    DB 08Bh, 0FFh
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02f0h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 02f8h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 0308h
    DD OFFSET ?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z + 031ch
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
    DB 090h
    MOV AL,byte ptr [ESI + 03h]
    MOV byte ptr [EDI + 03h],AL
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
    DB 08Dh, 049h, 000h
    MOV AL,byte ptr [ESI + 03h]
    MOV byte ptr [EDI + 03h],AL
    MOV AL,byte ptr [ESI + 02h]
    MOV byte ptr [EDI + 02h],AL
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
    DB 090h
    MOV AL,byte ptr [ESI + 03h]
    MOV byte ptr [EDI + 03h],AL
    MOV AL,byte ptr [ESI + 02h]
    MOV byte ptr [EDI + 02h],AL
    MOV AL,byte ptr [ESI + 01h]
    MOV byte ptr [EDI + 01h],AL
    MOV EAX,dword ptr [EBP + 08h]
    POP ESI
    POP EDI
    LEAVE
    RET
?rts_profile_move_bytes_1001f3a0@physics@nr@@YAPAXPAXPBXI@Z ENDP
END
