.686p
.model flat
option casemap:none

EXTERN ?car_packet_flag_00555120@core@nr2003@@YAIXZ:PROC
EXTERN ?car_packet_motion_00551950@core@nr2003@@YAXI@Z:PROC
EXTERN ?car_query_flag_mode_00bf6ea0@core@nr2003@@3PAEA:BYTE
EXTERN ?car_query_mode_0074c97c@core@nr2003@@3PAEA:BYTE
EXTERN ?lock_protected_005f5890@network@nr2003@@YAXPAX@Z:PROC
EXTERN ?model_frame_view_006f64b8@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_0074c978@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_007636e4@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf3a00@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf3d00@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6384@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6398@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6d74@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6d7c@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6d84@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6d8c@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6d94@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6d9c@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6da4@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6dac@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6db4@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6dbc@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6ddc@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6de4@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6dec@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6df4@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6e0c@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6e10@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6e60@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6e64@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6e98@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00bf6ea8@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00c08254@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00c08310@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00c0839c@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00c084b4@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00c084b8@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00c084c0@network@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_view_00c0869c@network@nr2003@@3PAEA:BYTE
EXTERN ?model_render_configuration_004284f0@network@nr2003@@YAPAXPAX@Z:PROC
EXTERN ?model_render_configuration_bank_008726f8@network@nr2003@@3PAEA:BYTE
EXTERN ?model_render_offset_00562f50@network@nr2003@@YIPAXPAX@Z:PROC
EXTERN ?model_render_style_pair_00565840@network@nr2003@@YAXPAX0II@Z:PROC
EXTERN ?preparation_literal_006f6520@network@nr2003@@3QBEB:BYTE
EXTERN ?refresh_0054d610@ModelFrameCarRow@network@nr2003@@QAEXXZ:PROC
EXTERN ?selected_server_model_0055ab00@core@nr2003@@YAHXZ:PROC
EXTERN ?server_background_pending_00bf6e04@core@nr2003@@3PAEA:BYTE
EXTERN ?server_model_interface_00562f70@core@nr2003@@YAPAEI@Z:PROC
EXTERN ?track_half_006ea44c@physics@nr@@3MB:BYTE
EXTERN ?track_response_positive_scale_006f52cc@core@nr2003@@3QBEB:BYTE
EXTERN ?track_zero_006ea454@physics@nr@@3MB:BYTE
EXTERN ?unlock_protected_005f58a0@network@nr2003@@YAXPAX@Z:PROC
EXTERN ?update_model_render_offsets_00565c30@network@nr2003@@YAXPAX@Z:PROC
EXTERN ?update_model_render_surface_coefficients_00556e30@network@nr2003@@YAXPAXIIIII@Z:PROC
EXTERN ?xor_bytes_00425e80@network@nr2003@@YIXPAX00PBX1I@Z:PROC

.code

; Main 00551880, 6 code bytes. Preserve the original public frame.
PUBLIC ?model_frame_enabled_00551880@network@nr2003@@YAEXZ
?model_frame_enabled_00551880@network@nr2003@@YAEXZ PROC
native_00551880:
    mov al, byte ptr [?server_background_pending_00bf6e04@core@nr2003@@3PAEA]
native_00551885:
    DB 0C3h ; Native RET without an immediate.
?model_frame_enabled_00551880@network@nr2003@@YAEXZ ENDP

; Main 00551890, 135 code bytes. Preserve the original public frame.
PUBLIC ?model_frame_height_00551890@network@nr2003@@YAXI@Z
?model_frame_height_00551890@network@nr2003@@YAXI@Z PROC
native_00551890:
    mov ecx, dword ptr [esp + 04h]
native_00551894:
    mov eax, ecx
native_00551896:
    sub eax, 00h
native_00551899:
    je native_005518d2
native_0055189b:
    dec eax
native_0055189c:
    je native_005518c7
native_0055189e:
    fld dword ptr [?model_frame_view_00bf6dac@network@nr2003@@3PAEA]
native_005518a4:
    fsin
native_005518a6:
    dec eax
native_005518a7:
    fmul dword ptr [?model_frame_view_00c0839c@network@nr2003@@3PAEA]
native_005518ad:
    je native_005518bb
native_005518af:
    fsubr dword ptr [?model_frame_view_00bf6da4@network@nr2003@@3PAEA]
native_005518b5:
    fstp dword ptr [esp + 04h]
native_005518b9:
    jmp native_005518dc
native_005518bb:
    fadd dword ptr [?model_frame_view_00bf6da4@network@nr2003@@3PAEA]
native_005518c1:
    fstp dword ptr [esp + 04h]
native_005518c5:
    jmp native_005518dc
native_005518c7:
    mov eax, dword ptr [?model_frame_view_00bf6d8c@network@nr2003@@3PAEA]
native_005518cc:
    mov dword ptr [esp + 04h], eax
native_005518d0:
    jmp native_005518dc
native_005518d2:
    mov edx, dword ptr [?model_frame_view_00bf6d74@network@nr2003@@3PAEA]
native_005518d8:
    mov dword ptr [esp + 04h], edx
native_005518dc:
    push ecx
native_005518dd:
    call ?model_frame_suspension_00560550@network@nr2003@@YAXI@Z
native_005518e2:
    fadd dword ptr [esp + 08h]
native_005518e6:
    add esp, 04h
native_005518e9:
    fcom dword ptr [?track_zero_006ea454@physics@nr@@3MB]
native_005518ef:
    fnstsw ax
native_005518f1:
    and eax, 04100h
native_005518f6:
    jne native_00551901
native_005518f8:
    fstp st(0)
native_005518fa:
    fld dword ptr [?track_zero_006ea454@physics@nr@@3MB]
native_00551900:
    DB 0C3h ; Native RET without an immediate.
native_00551901:
    fcom dword ptr [?track_response_positive_scale_006f52cc@core@nr2003@@3QBEB]
native_00551907:
    fnstsw ax
native_00551909:
    test ah, 05h
native_0055190c:
    jp native_00551916
native_0055190e:
    fstp st(0)
native_00551910:
    fld dword ptr [?track_response_positive_scale_006f52cc@core@nr2003@@3QBEB]
native_00551916:
    DB 0C3h ; Native RET without an immediate.
?model_frame_height_00551890@network@nr2003@@YAXI@Z ENDP

; Main 00551920, 43 code bytes. Preserve the original public frame.
PUBLIC ?model_frame_lateral_00551920@network@nr2003@@YAXI@Z
?model_frame_lateral_00551920@network@nr2003@@YAXI@Z PROC
native_00551920:
    mov eax, dword ptr [esp + 04h]
native_00551924:
    sub eax, 00h
native_00551927:
    je native_00551944
native_00551929:
    dec eax
native_0055192a:
    je native_0055193d
native_0055192c:
    dec eax
native_0055192d:
    je native_00551936
native_0055192f:
    fld dword ptr [?model_frame_view_00bf6dbc@network@nr2003@@3PAEA]
native_00551935:
    DB 0C3h ; Native RET without an immediate.
native_00551936:
    fld dword ptr [?model_frame_view_00bf6db4@network@nr2003@@3PAEA]
native_0055193c:
    DB 0C3h ; Native RET without an immediate.
native_0055193d:
    fld dword ptr [?model_frame_view_00bf6d9c@network@nr2003@@3PAEA]
native_00551943:
    DB 0C3h ; Native RET without an immediate.
native_00551944:
    fld dword ptr [?model_frame_view_00bf6d84@network@nr2003@@3PAEA]
native_0055194a:
    DB 0C3h ; Native RET without an immediate.
?model_frame_lateral_00551920@network@nr2003@@YAXI@Z ENDP

; Main 00551990, 801 code bytes. Preserve the original public frame.
PUBLIC ?select_model_render_frame_00551990@network@nr2003@@YAXPAX@Z
?select_model_render_frame_00551990@network@nr2003@@YAXPAX@Z PROC
native_00551990:
    push ebx
native_00551991:
    push esi
native_00551992:
    mov esi, dword ptr [esp + 0ch]
native_00551996:
    push edi
native_00551997:
    xor edi, edi
native_00551999:
    lea ebx, [esi + 01568h]
native_0055199f:
    push edi
native_005519a0:
    call ?model_frame_height_00551890@network@nr2003@@YAXI@Z
native_005519a5:
    fstp dword ptr [ebx - 010h]
native_005519a8:
    push edi
native_005519a9:
    call ?model_frame_lateral_00551920@network@nr2003@@YAXI@Z
native_005519ae:
    fstp dword ptr [ebx]
native_005519b0:
    push edi
native_005519b1:
    call ?car_packet_motion_00551950@core@nr2003@@YAXI@Z
native_005519b6:
    fstp dword ptr [ebx + 010h]
native_005519b9:
    add esp, 0ch
native_005519bc:
    inc edi
native_005519bd:
    add ebx, 04h
native_005519c0:
    cmp edi, 04h
native_005519c3:
    jl native_0055199f
native_005519c5:
    fld dword ptr [?model_frame_view_00bf6d7c@network@nr2003@@3PAEA]
native_005519cb:
    fadd dword ptr [?model_frame_view_00bf6d94@network@nr2003@@3PAEA]
native_005519d1:
    mov ecx, esi
native_005519d3:
    fmul dword ptr [?track_half_006ea44c@physics@nr@@3MB]
native_005519d9:
    fstp dword ptr [esi + 01554h]
native_005519df:
    call ?model_render_offset_00562f50@network@nr2003@@YIPAXPAX@Z
native_005519e4:
    fld dword ptr [?model_frame_view_00bf6ddc@network@nr2003@@3PAEA]
native_005519ea:
    fadd dword ptr [eax]
native_005519ec:
    lea edi, [esi + 04b0h]
native_005519f2:
    lea ebx, [edi + 0ch]
native_005519f5:
    fstp dword ptr [esi + 0153ch]
native_005519fb:
    fld dword ptr [?model_frame_view_00bf6de4@network@nr2003@@3PAEA]
native_00551a01:
    fmul dword ptr [?track_half_006ea44c@physics@nr@@3MB]
native_00551a07:
    push ebx
native_00551a08:
    fadd dword ptr [eax + 04h]
native_00551a0b:
    fstp dword ptr [esi + 01540h]
native_00551a11:
    fld dword ptr [?model_frame_view_00bf6dec@network@nr2003@@3PAEA]
native_00551a17:
    fadd dword ptr [eax + 08h]
native_00551a1a:
    fstp dword ptr [esi + 01544h]
native_00551a20:
    mov eax, dword ptr [?model_frame_view_00bf6ea8@network@nr2003@@3PAEA]
native_00551a25:
    fld dword ptr [esi + 0490h]
native_00551a2b:
    mov dword ptr [esi + 0154ch], eax
native_00551a31:
    mov ecx, dword ptr [?model_frame_view_00bf6384@network@nr2003@@3PAEA]
native_00551a37:
    mov dword ptr [esi + 01550h], ecx
native_00551a3d:
    mov edx, dword ptr [?model_frame_view_00bf6398@network@nr2003@@3PAEA]
native_00551a43:
    fstp dword ptr [esi + 01508h]
native_00551a49:
    fld dword ptr [esi + 04dch]
native_00551a4f:
    fstp dword ptr [esi + 0151ch]
native_00551a55:
    mov dword ptr [esi + 01548h], edx
native_00551a5b:
    call ?lock_protected_005f5890@network@nr2003@@YAXPAX@Z
native_00551a60:
    mov eax, dword ptr [edi + 08h]
native_00551a63:
    mov ecx, dword ptr [edi]
native_00551a65:
    add esp, 04h
native_00551a68:
    lea edx, [esp + 010h]
native_00551a6c:
    push 04h
native_00551a6e:
    push eax
native_00551a6f:
    push ecx
native_00551a70:
    push edx
native_00551a71:
    mov ecx, edi
native_00551a73:
    call ?xor_bytes_00425e80@network@nr2003@@YIXPAX00PBX1I@Z
native_00551a78:
    push ebx
native_00551a79:
    call ?unlock_protected_005f58a0@network@nr2003@@YAXPAX@Z
native_00551a7e:
    mov eax, dword ptr [esp + 014h]
native_00551a82:
    lea edi, [esi + 04ech]
native_00551a88:
    push edi
native_00551a89:
    mov dword ptr [esi + 01520h], eax
native_00551a8f:
    call ?lock_protected_005f5890@network@nr2003@@YAXPAX@Z
native_00551a94:
    mov eax, dword ptr [esi + 04e8h]
native_00551a9a:
    mov ecx, dword ptr [esi + 04e0h]
native_00551aa0:
    push edi
native_00551aa1:
    mov edx, dword ptr [eax]
native_00551aa3:
    mov ebx, dword ptr [ecx]
native_00551aa5:
    xor edx, ebx
native_00551aa7:
    mov dword ptr [esp + 01ch], edx
native_00551aab:
    call ?unlock_protected_005f58a0@network@nr2003@@YAXPAX@Z
native_00551ab0:
    fld dword ptr [esi + 050ch]
native_00551ab6:
    mov eax, dword ptr [esp + 01ch]
native_00551aba:
    fstp dword ptr [esi + 01528h]
native_00551ac0:
    fld dword ptr [esi + 0510h]
native_00551ac6:
    mov dword ptr [esi + 01524h], eax
native_00551acc:
    mov eax, dword ptr [esi + 014fch]
native_00551ad2:
    fstp dword ptr [esi + 0152ch]
native_00551ad8:
    mov ebx, dword ptr [?car_query_mode_0074c97c@core@nr2003@@3PAEA]
native_00551ade:
    mov ecx, eax
native_00551ae0:
    xor ecx, ebx
native_00551ae2:
    and ecx, 07h
native_00551ae5:
    xor ecx, eax
native_00551ae7:
    mov dword ptr [esi + 014fch], ecx
native_00551aed:
    mov edx, dword ptr [?model_frame_view_00bf6e60@network@nr2003@@3PAEA]
native_00551af3:
    mov dword ptr [esi + 01500h], edx
native_00551af9:
    mov eax, dword ptr [?model_frame_view_00bf6e64@network@nr2003@@3PAEA]
native_00551afe:
    mov dword ptr [esi + 01504h], eax
native_00551b04:
    mov byte ptr [esi + 014fbh], 01h
native_00551b0b:
    mov ecx, dword ptr [?model_frame_view_007636e4@network@nr2003@@3PAEA]
native_00551b11:
    lea edx, [esi + 058eh]
native_00551b17:
    mov dword ptr [esi + 015ach], ecx
native_00551b1d:
    push edx
native_00551b1e:
    call ?model_render_configuration_004284f0@network@nr2003@@YAPAXPAX@Z
native_00551b23:
    mov ecx, dword ptr [?car_query_mode_0074c97c@core@nr2003@@3PAEA]
native_00551b29:
    push eax
native_00551b2a:
    mov eax, dword ptr [?model_frame_view_0074c978@network@nr2003@@3PAEA]
native_00551b2f:
    lea edx, [esi + 0158ch]
native_00551b35:
    push eax
native_00551b36:
    push ecx
native_00551b37:
    lea eax, [esi + 01588h]
native_00551b3d:
    push edx
native_00551b3e:
    push eax
native_00551b3f:
    call ?model_render_style_pair_00565840@network@nr2003@@YAXPAX0II@Z
native_00551b44:
    mov eax, dword ptr [?car_query_flag_mode_00bf6ea0@core@nr2003@@3PAEA]
native_00551b49:
    add esp, 024h
native_00551b4c:
    cmp eax, 07h
native_00551b4f:
    ja native_00551c10
native_00551b55:
    jmp dword ptr [4*eax + native_00551c40]
native_00551b5c:
    mov dword ptr [esi + 01590h], 00h
native_00551b66:
    jmp NEAR PTR native_00551c10
native_00551b6b:
    push esi
native_00551b6c:
    call ?update_model_render_steering_00565b70@network@nr2003@@YAXPAX@Z
native_00551b71:
    mov ecx, dword ptr [?model_frame_view_00bf6df4@network@nr2003@@3PAEA]
native_00551b77:
    mov eax, dword ptr [?model_frame_view_00bf6e98@network@nr2003@@3PAEA]
native_00551b7c:
    add esp, 04h
native_00551b7f:
    sub ecx, eax
native_00551b81:
    mov dword ptr [esp + 010h], ecx
native_00551b85:
    fild dword ptr [esp + 010h]
native_00551b89:
    fidiv dword ptr [?model_frame_view_00bf6df4@network@nr2003@@3PAEA]
native_00551b8f:
    jmp native_00551c0a
native_00551b91:
    push esi
native_00551b92:
    call ?update_model_render_steering_00565b70@network@nr2003@@YAXPAX@Z
native_00551b97:
    add esp, 04h
native_00551b9a:
    mov dword ptr [esi + 01590h], 03f800000h
native_00551ba4:
    jmp native_00551c10
native_00551ba6:
    push esi
native_00551ba7:
    call ?update_model_render_steering_00565b70@network@nr2003@@YAXPAX@Z
native_00551bac:
    fild dword ptr [?model_frame_view_00bf6e98@network@nr2003@@3PAEA]
native_00551bb2:
    fidiv dword ptr [?model_frame_view_00bf6df4@network@nr2003@@3PAEA]
native_00551bb8:
    jmp native_00551c07
native_00551bba:
    push esi
native_00551bbb:
    call ?update_model_render_offsets_00565c30@network@nr2003@@YAXPAX@Z
native_00551bc0:
    mov edx, dword ptr [?model_frame_view_00bf6e10@network@nr2003@@3PAEA]
native_00551bc6:
    mov eax, dword ptr [?model_frame_view_00bf6e0c@network@nr2003@@3PAEA]
native_00551bcb:
    add esp, 04h
native_00551bce:
    sub edx, eax
native_00551bd0:
    mov dword ptr [esp + 010h], edx
native_00551bd4:
    fild dword ptr [esp + 010h]
native_00551bd8:
    fidiv dword ptr [?model_frame_view_00bf6e10@network@nr2003@@3PAEA]
native_00551bde:
    jmp native_00551c0a
native_00551be0:
    push esi
native_00551be1:
    call ?update_model_render_offsets_00565c30@network@nr2003@@YAXPAX@Z
native_00551be6:
    add esp, 04h
native_00551be9:
    mov dword ptr [esi + 01590h], 03f800000h
native_00551bf3:
    jmp native_00551c10
native_00551bf5:
    push esi
native_00551bf6:
    call ?update_model_render_offsets_00565c30@network@nr2003@@YAXPAX@Z
native_00551bfb:
    fild dword ptr [?model_frame_view_00bf6e0c@network@nr2003@@3PAEA]
native_00551c01:
    fidiv dword ptr [?model_frame_view_00bf6e10@network@nr2003@@3PAEA]
native_00551c07:
    add esp, 04h
native_00551c0a:
    fstp dword ptr [esi + 01590h]
native_00551c10:
    call ?car_packet_flag_00555120@core@nr2003@@YAIXZ
native_00551c15:
    mov ecx, dword ptr [esi + 014fch]
native_00551c1b:
    shl eax, 03h
native_00551c1e:
    xor eax, ecx
native_00551c20:
    and eax, 018h
native_00551c23:
    xor eax, ecx
native_00551c25:
    mov dword ptr [esi + 014fch], eax
native_00551c2b:
    call ?model_frame_enabled_00551880@network@nr2003@@YAEXZ
native_00551c30:
    pop edi
native_00551c31:
    pop esi
native_00551c32:
    test al, al
native_00551c34:
    pop ebx
native_00551c35:
    je native_00551c3c
native_00551c37:
    jmp NEAR PTR native_00551c60
native_00551c3c:
    DB 0C3h ; Native RET without an immediate.
    DB 090h,090h,090h
native_00551c40 LABEL DWORD
    DD native_00551b5c,native_00551b6b,native_00551b91,native_00551b91,native_00551ba6,native_00551bba,native_00551be0,native_00551bf5
native_00551c60:
    push ebx
native_00551c61:
    push ebp
native_00551c62:
    push esi
native_00551c63:
    push edi
native_00551c64:
    call ?selected_server_model_0055ab00@core@nr2003@@YAHXZ
native_00551c69:
    push eax
native_00551c6a:
    call ?server_model_interface_00562f70@core@nr2003@@YAPAEI@Z
native_00551c6f:
    mov ebp, eax
native_00551c71:
    add esp, 04h
native_00551c74:
    xor ebx, ebx
native_00551c76:
    mov esi, OFFSET ?model_frame_view_00bf3d00@network@nr2003@@3PAEA
native_00551c7b:
    mov eax, dword ptr [ebp + 05aah]
native_00551c81:
    mov dword ptr [?model_frame_view_00bf3a00@network@nr2003@@3PAEA], eax
native_00551c86:
    mov edi, dword ptr [esi - 020h]
native_00551c89:
    lea ecx, [esi - 02e0h]
native_00551c8f:
    call ?refresh_0054d610@ModelFrameCarRow@network@nr2003@@QAEXXZ
native_00551c94:
    mov ecx, dword ptr [esi]
native_00551c96:
    mov edx, dword ptr [4*edi + ?preparation_literal_006f6520@network@nr2003@@3QBEB]
native_00551c9d:
    fld dword ptr [esi - 010h]
native_00551ca0:
    push ecx
native_00551ca1:
    sub esp, 08h
native_00551ca4:
    fstp dword ptr [esp + 04h]
native_00551ca8:
    fld dword ptr [esi - 0ch]
native_00551cab:
    fmul dword ptr [4*edi + ?model_frame_view_006f64b8@network@nr2003@@3PAEA]
native_00551cb2:
    fstp dword ptr [esp]
native_00551cb5:
    push edx
native_00551cb6:
    push ebx
native_00551cb7:
    push ebp
native_00551cb8:
    call ?update_model_render_surface_coefficients_00556e30@network@nr2003@@YAXPAXIIIII@Z
native_00551cbd:
    add esp, 018h
native_00551cc0:
    add esi, 0a39h
native_00551cc6:
    inc ebx
native_00551cc7:
    cmp esi, OFFSET ?model_frame_view_00bf3d00@network@nr2003@@3PAEA + 028e4h
native_00551ccd:
    jl native_00551c86
native_00551ccf:
    pop edi
native_00551cd0:
    pop esi
native_00551cd1:
    pop ebp
native_00551cd2:
    pop ebx
native_00551cd3:
    DB 0C3h ; Native RET without an immediate.
?select_model_render_frame_00551990@network@nr2003@@YAXPAX@Z ENDP

; Main 00560550, 91 code bytes. Preserve the original public frame.
PUBLIC ?model_frame_suspension_00560550@network@nr2003@@YAXI@Z
?model_frame_suspension_00560550@network@nr2003@@YAXI@Z PROC
native_00560550:
    mov eax, dword ptr [esp + 04h]
native_00560554:
    cmp eax, 03h
native_00560557:
    ja native_005605a4
native_00560559:
    jmp dword ptr [4*eax + native_005605ac]
native_00560560:
    mov eax, dword ptr [?model_frame_view_00c084c0@network@nr2003@@3PAEA]
native_00560565:
    fld dword ptr [eax + 04ch]
native_00560568:
    DB 0C3h ; Native RET without an immediate.
native_00560569:
    mov ecx, dword ptr [?model_frame_view_00c08310@network@nr2003@@3PAEA]
native_0056056f:
    fld dword ptr [ecx + 04ch]
native_00560572:
    DB 0C3h ; Native RET without an immediate.
native_00560573:
    mov edx, dword ptr [?model_frame_view_00c084b4@network@nr2003@@3PAEA]
native_00560579:
    mov eax, dword ptr [?model_frame_view_00c08254@network@nr2003@@3PAEA]
native_0056057e:
    fld dword ptr [edx + 04ch]
native_00560581:
    fadd dword ptr [eax + 04ch]
native_00560584:
    fadd dword ptr [?model_frame_view_00c0869c@network@nr2003@@3PAEA]
native_0056058a:
    DB 0C3h ; Native RET without an immediate.
native_0056058b:
    mov ecx, dword ptr [?model_frame_view_00c084b8@network@nr2003@@3PAEA]
native_00560591:
    mov edx, dword ptr [?model_frame_view_00c08254@network@nr2003@@3PAEA]
native_00560597:
    fld dword ptr [ecx + 04ch]
native_0056059a:
    fadd dword ptr [edx + 04ch]
native_0056059d:
    fsub dword ptr [?model_frame_view_00c0869c@network@nr2003@@3PAEA]
native_005605a3:
    DB 0C3h ; Native RET without an immediate.
native_005605a4:
    fld dword ptr [?track_zero_006ea454@physics@nr@@3MB]
native_005605aa:
    DB 0C3h ; Native RET without an immediate.
    DB 090h
native_005605ac LABEL DWORD
    DD native_00560560,native_00560569,native_00560573,native_0056058b
?model_frame_suspension_00560550@network@nr2003@@YAXI@Z ENDP

; Main 00565B70, 181 code bytes. Preserve the original public frame.
PUBLIC ?update_model_render_steering_00565b70@network@nr2003@@YAXPAX@Z
?update_model_render_steering_00565b70@network@nr2003@@YAXPAX@Z PROC
native_00565b70:
    push esi
native_00565b71:
    mov esi, dword ptr [esp + 08h]
native_00565b75:
    lea eax, [esi + 058eh]
native_00565b7b:
    push eax
native_00565b7c:
    call ?model_render_configuration_004284f0@network@nr2003@@YAPAXPAX@Z
native_00565b81:
    fld dword ptr [esi + 0158ch]
native_00565b87:
    fsin
native_00565b89:
    add esp, 04h
native_00565b8c:
    fmul dword ptr [eax + 01bch]
native_00565b92:
    fchs
native_00565b94:
    fld dword ptr [esi + 01588h]
native_00565b9a:
    fsin
native_00565b9c:
    fmul st(0), st(1)
native_00565b9e:
    fsubr dword ptr [eax + 01b0h]
native_00565ba4:
    fstp dword ptr [esi + 01594h]
native_00565baa:
    fld dword ptr [esi + 01588h]
native_00565bb0:
    fcos
native_00565bb2:
    fmul st(0), st(1)
native_00565bb4:
    fadd dword ptr [eax + 01b4h]
native_00565bba:
    fstp dword ptr [esi + 01598h]
native_00565bc0:
    fstp st(0)
native_00565bc2:
    fld dword ptr [esi + 0158ch]
native_00565bc8:
    fcos
native_00565bca:
    fmul dword ptr [eax + 01bch]
native_00565bd0:
    fadd dword ptr [eax + 01b8h]
native_00565bd6:
    fstp dword ptr [esi + 0159ch]
native_00565bdc:
    fld dword ptr [eax + 01b4h]
native_00565be2:
    fcomp dword ptr [?track_zero_006ea454@physics@nr@@3MB]
native_00565be8:
    mov dword ptr [esi + 015a4h], 00h
native_00565bf2:
    fnstsw ax
native_00565bf4:
    test ah, 05h
native_00565bf7:
    jp native_00565c0f
native_00565bf9:
    mov dword ptr [esi + 015a0h], 0be19999ah
native_00565c03:
    mov dword ptr [esi + 015a8h], 0bf333333h
native_00565c0d:
    pop esi
native_00565c0e:
    DB 0C3h ; Native RET without an immediate.
native_00565c0f:
    mov dword ptr [esi + 015a0h], 03e19999ah
native_00565c19:
    mov dword ptr [esi + 015a8h], 03f333333h
native_00565c23:
    pop esi
native_00565c24:
    DB 0C3h ; Native RET without an immediate.
?update_model_render_steering_00565b70@network@nr2003@@YAXPAX@Z ENDP
END
