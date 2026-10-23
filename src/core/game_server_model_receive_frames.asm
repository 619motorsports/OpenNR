; Main 004F8800/274B and004FA3C0/203B. Published homes and pending words retain native placement.
.686p
.model flat
option casemap:none
EXTERN ?game_server_view_active_0061f420@core@nr2003@@YA_NXZ:PROC
EXTERN ?context_index_005c2e10@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?server_view_transfer_pending_00625e40@core@nr2003@@YA_NH@Z:PROC
EXTERN ?task_rate_005f7c50@network@nr2003@@YAHXZ:PROC
EXTERN ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ:PROC
EXTERN ?queue_server_view_request_00625e90@core@nr2003@@YAEHHPBX@Z:PROC
EXTERN ?set_game_server_record_state_00544c20@core@nr2003@@YAXPAEI@Z:PROC
EXTERN ?write_game_server_report_004fabc0@core@nr2003@@YAHKPBD@Z:PROC
EXTERN ?copy_server_view_received_00625f30@core@nr2003@@YAXHIPBX@Z:PROC
EXTERN ?foreground_request_mode_005f8a20@core@nr2003@@YAJXZ:PROC
EXTERN ?server_error_code_0061cdf0@core@nr2003@@YAHH@Z:PROC
EXTERN ?report_server_model_004f9e70@core@nr2003@@YAIPAEIIPBD@Z:PROC
EXTERN ?format_network_message_00619640@network@nr2003@@YAXPADHHPBD@Z:PROC
EXTERN ?submit_context_transfer_005c38b0@network@nr2003@@YAIPAEEIPBX@Z:PROC
EXTERN ?valid_context_005c2cf0@network@nr2003@@YA_NPBE@Z:PROC
EXTERN ?context_state_005c2d40@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?model_interface_00538ab0@physics@nr@@YAPAXXZ:PROC
EXTERN ?lap_count_005443c0@ModelLapRecords@physics@nr@@QAEHH@Z:PROC
EXTERN ?game_server_records_00be11a7@core@nr2003@@3PAEA:BYTE
EXTERN ?model_records_00acca30@physics@nr@@3PAY0CCBE@EA:BYTE
EXTERN ?server_model_request_failed_007487b4@core@nr2003@@3PADA:BYTE
.code
PUBLIC ?receive_server_model_data_004f8800@core@nr2003@@YAXPAEIPAX@Z
?receive_server_model_data_004f8800@core@nr2003@@YAXPAEIPAX@Z PROC
L004f8800:
 sub esp, 050h
L004f8803:
 push esi
L004f8804:
 push edi
L004f8805:
 call ?game_server_view_active_0061f420@core@nr2003@@YA_NXZ
L004f880a:
 test al, al
L004f880c:
 je L004f88c1
L004f8812:
 mov edi, dword ptr [esp + 05ch]
L004f8816:
 push edi
L004f8817:
 call ?context_index_005c2e10@network@nr2003@@YAHPBE@Z
L004f881c:
 mov esi, eax
L004f881e:
 push esi
L004f881f:
 call ?server_view_transfer_pending_00625e40@core@nr2003@@YA_NH@Z
L004f8824:
 add esp, 08h
L004f8827:
 test al, al
L004f8829:
 jne L004f8887
L004f882b:
 push ebx
L004f882c:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L004f8831:
 lea eax, [eax + 2*eax]
L004f8834:
 lea ebx, [eax + 4*eax]
L004f8837:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L004f883c:
 mov ecx, esi
L004f883e:
 mov edx, dword ptr [esp + 068h]
L004f8842:
 shl ecx, 06h
L004f8845:
 sub ecx, esi
L004f8847:
 lea eax, [eax + 8*ebx]
L004f884a:
 shl ecx, 02h
L004f884d:
 sub ecx, esi
L004f884f:
 push edx
L004f8850:
 mov dword ptr [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA + 208], eax
L004f8857:
 mov eax, dword ptr [esp + 068h]
L004f885b:
 push eax
L004f885c:
 push esi
L004f885d:
 call ?queue_server_view_request_00625e90@core@nr2003@@YAEHHPBX@Z
L004f8862:
 add esp, 0ch
L004f8865:
 test al, al
L004f8867:
 pop ebx
L004f8868:
 jne L004f889a
L004f886a:
 push 01h
L004f886c:
 push edi
L004f886d:
 call ?set_game_server_record_state_00544c20@core@nr2003@@YAXPAEI@Z
L004f8872:
 push offset ?server_model_request_failed_007487b4@core@nr2003@@3PADA
L004f8877:
 push 01h
L004f8879:
 call ?write_game_server_report_004fabc0@core@nr2003@@YAHKPBD@Z
L004f887e:
 add esp, 010h
L004f8881:
 pop edi
L004f8882:
 pop esi
L004f8883:
 add esp, 050h
L004f8886:
 DB 0C3h
L004f8887:
 mov ecx, dword ptr [esp + 064h]
L004f888b:
 mov edx, dword ptr [esp + 060h]
L004f888f:
 push ecx
L004f8890:
 push edx
L004f8891:
 push esi
L004f8892:
 call ?copy_server_view_received_00625f30@core@nr2003@@YAXHIPBX@Z
L004f8897:
 add esp, 0ch
L004f889a:
 call ?foreground_request_mode_005f8a20@core@nr2003@@YAJXZ
L004f889f:
 test eax, eax
L004f88a1:
 je L004f890c
L004f88a3:
 push 00h
L004f88a5:
 push 026h
L004f88a7:
 call ?server_error_code_0061cdf0@core@nr2003@@YAHH@Z
L004f88ac:
 add esp, 04h
L004f88af:
 push eax
L004f88b0:
 push 02h
L004f88b2:
 push edi
L004f88b3:
 call ?report_server_model_004f9e70@core@nr2003@@YAIPAEIIPBD@Z
L004f88b8:
 add esp, 010h
L004f88bb:
 pop edi
L004f88bc:
 pop esi
L004f88bd:
 add esp, 050h
L004f88c0:
 DB 0C3h
L004f88c1:
 xor eax, eax
L004f88c3:
 mov ecx, 014h
L004f88c8:
 lea edi, [esp + 08h]
L004f88cc:
 push eax
L004f88cd:
 rep stosd
L004f88cf:
 push 012h
L004f88d1:
 call ?server_error_code_0061cdf0@core@nr2003@@YAHH@Z
L004f88d6:
 add esp, 04h
L004f88d9:
 push eax
L004f88da:
 lea eax, [esp + 010h]
L004f88de:
 push 050h
L004f88e0:
 push eax
L004f88e1:
 call ?format_network_message_00619640@network@nr2003@@YAXPADHHPBD@Z
L004f88e6:
 mov esi, dword ptr [esp + 06ch]
L004f88ea:
 lea ecx, [esp + 018h]
L004f88ee:
 push ecx
L004f88ef:
 push 050h
L004f88f1:
 push 081h
L004f88f6:
 push esi
L004f88f7:
 mov byte ptr [esp + 077h], 00h
L004f88fc:
 call ?submit_context_transfer_005c38b0@network@nr2003@@YAIPAEEIPBX@Z
L004f8901:
 push 01h
L004f8903:
 push esi
L004f8904:
 call ?set_game_server_record_state_00544c20@core@nr2003@@YAXPAEI@Z
L004f8909:
 add esp, 028h
L004f890c:
 pop edi
L004f890d:
 pop esi
L004f890e:
 add esp, 050h
L004f8911:
 DB 0C3h
?receive_server_model_data_004f8800@core@nr2003@@YAXPAEIPAX@Z ENDP
PUBLIC ?server_model_ready_004fa3c0@core@nr2003@@YA_NPAE@Z
?server_model_ready_004fa3c0@core@nr2003@@YA_NPAE@Z PROC
L004fa3c0:
 push ecx
L004fa3c1:
 mov eax, dword ptr [esp + 08h]
L004fa3c5:
 push ebx
L004fa3c6:
 push esi
L004fa3c7:
 push edi
L004fa3c8:
 push eax
L004fa3c9:
 call ?context_index_005c2e10@network@nr2003@@YAHPBE@Z
L004fa3ce:
 mov ecx, eax
L004fa3d0:
 add esp, 04h
L004fa3d3:
 shl ecx, 06h
L004fa3d6:
 sub ecx, eax
L004fa3d8:
 shl ecx, 02h
L004fa3db:
 sub ecx, eax
L004fa3dd:
 mov al, byte ptr [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA - 6]
L004fa3e4:
 test al, al
L004fa3e6:
 lea ebx, [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA - 399]
L004fa3ed:
 mov dword ptr [esp + 0ch], ebx
L004fa3f1:
 je L004fa3fa
L004fa3f3:
 pop edi
L004fa3f4:
 pop esi
L004fa3f5:
 mov al, 01h
L004fa3f7:
 pop ebx
L004fa3f8:
 pop ecx
L004fa3f9:
 DB 0C3h
L004fa3fa:
 xor edi, edi
L004fa3fc:
 mov esi, offset ?model_records_00acca30@physics@nr@@3PAY0CCBE@EA + 5007
L004fa401:
 mov dword ptr [esp + 014h], edi
L004fa405:
 add ebx, 09h
L004fa408:
 cmp dword ptr [esp + 014h], 078h
L004fa40d:
 jge L004fa484
L004fa40f:
 mov al, byte ptr [esi - 0df4h]
L004fa415:
 test al, al
L004fa417:
 jne L004fa438
L004fa419:
 mov edx, dword ptr [esi]
L004fa41b:
 push edx
L004fa41c:
 call ?valid_context_005c2cf0@network@nr2003@@YA_NPBE@Z
L004fa421:
 add esp, 04h
L004fa424:
 test al, al
L004fa426:
 je L004fa45a
L004fa428:
 mov eax, dword ptr [esi]
L004fa42a:
 push eax
L004fa42b:
 call ?context_state_005c2d40@network@nr2003@@YAHPBE@Z
L004fa430:
 add esp, 04h
L004fa433:
 cmp eax, 02h
L004fa436:
 jne L004fa45a
L004fa438:
 call ?model_interface_00538ab0@physics@nr@@YAPAXXZ
L004fa43d:
 mov edx, dword ptr [eax]
L004fa43f:
 push edi
L004fa440:
 mov ecx, eax
L004fa442:
 call dword ptr [edx + 030h]
L004fa445:
 mov ecx, eax
L004fa447:
 call ?lap_count_005443c0@ModelLapRecords@physics@nr@@QAEHH@Z
L004fa44c:
 mov edx, dword ptr [ebx]
L004fa44e:
 mov ecx, dword ptr [esp + 014h]
L004fa452:
 sub eax, edx
L004fa454:
 add ecx, eax
L004fa456:
 mov dword ptr [esp + 014h], ecx
L004fa45a:
 add esi, 02214h
L004fa460:
 inc edi
L004fa461:
 add ebx, 04h
L004fa464:
 cmp esi, offset ?model_records_00acca30@physics@nr@@3PAY0CCBE@EA + 423759
L004fa46a:
 jl L004fa408
L004fa46c:
 cmp dword ptr [esp + 014h], 078h
L004fa471:
 jge L004fa484
L004fa473:
 mov ecx, dword ptr [esp + 0ch]
L004fa477:
 mov al, 01h
L004fa479:
 pop edi
L004fa47a:
 pop esi
L004fa47b:
 mov byte ptr [ecx + 0189h], al
L004fa481:
 pop ebx
L004fa482:
 pop ecx
L004fa483:
 DB 0C3h
L004fa484:
 pop edi
L004fa485:
 pop esi
L004fa486:
 xor al, al
L004fa488:
 pop ebx
L004fa489:
 pop ecx
L004fa48a:
 DB 0C3h
?server_model_ready_004fa3c0@core@nr2003@@YA_NPAE@Z ENDP
END
