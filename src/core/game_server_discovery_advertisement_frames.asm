; Original advertisement scratch, pending words, x87 stores and protocol snapshot order.
.686p
.model flat
option casemap:none
EXTERN ?set_discovery_payload_005cd240@network@nr2003@@YAIPBXI@Z:PROC
EXTERN ?discovery_socket_count_005cc7e0@network@nr2003@@YAHXZ:PROC
EXTERN ?game_server_view_ready_0061d950@core@nr2003@@YAEXZ:PROC
EXTERN ?next_socket_context_005c2d60@network@nr2003@@YA_NPAPAE@Z:PROC
EXTERN ?context_mode_005c2d20@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?context_state_005c2d40@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?mode_0056e2b0@core@nr2003@@YAIXZ:PROC
EXTERN ?socket_port_005c7ff0@network@nr2003@@YAGXZ:PROC
EXTERN ?discovery_port_005c6b20@network@nr2003@@YAGXZ:PROC
EXTERN ?race_result_limits_004f8f50@core@nr2003@@YAPAXXZ:PROC
EXTERN ?game_server_phase_00544e60@core@nr2003@@YAHXZ:PROC
EXTERN ?game_server_phase_count_00544e90@core@nr2003@@YAHXZ:PROC
EXTERN ?game_server_session_index_00509990@core@nr2003@@YAIXZ:PROC
EXTERN ?model_interface_00538ab0@physics@nr@@YAPAXXZ:PROC
EXTERN ?session_seconds_005099e0@core@nr2003@@YAXXZ:PROC
EXTERN ?model_time_00509a20@physics@nr@@YAXXZ:PROC
EXTERN ?context_index_005c2e10@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?server_configuration_limits_enabled_0056e130@core@nr2003@@YAIXZ:PROC
EXTERN ?product_version_005cfd92@core@nr2003@@YAPBDXZ:PROC
EXTERN ?format_006c4f81@core@nr2003@@YAHPADPBDZZ:PROC
EXTERN ?race_mode_005099b0@physics@nr@@YAHXZ:PROC
EXTERN ?acquire_task_signal_005f8f3e@core@nr2003@@YAHPCJ@Z:PROC
EXTERN ?release_task_signal_005f8f51@core@nr2003@@YAXPCJ@Z:PROC
EXTERN _ftol_006c5018:PROC
EXTERN ?read_model_lap_value_005443e0@physics@nr@@YIIPAX00@Z:PROC
EXTERN ?advertisement_format_0074c8a4@core@nr2003@@3PADA:BYTE
EXTERN ?advertisement_format_0074c8a8@core@nr2003@@3PADA:BYTE
EXTERN ?advertisement_format_0074c8b0@core@nr2003@@3PADA:BYTE
EXTERN ?advertisement_format_0074c8b8@core@nr2003@@3PADA:BYTE
EXTERN ?advertisement_format_0074c8d4@core@nr2003@@3PADA:BYTE
EXTERN ?advertisement_format_0074c8e0@core@nr2003@@3PADA:BYTE
EXTERN ?advertisement_format_0074c908@core@nr2003@@3PADA:BYTE
EXTERN ?game_server_context_00bef36c@core@nr2003@@3RAEA:BYTE
EXTERN ?game_server_counter_00bef370@core@nr2003@@3PAEA:BYTE
EXTERN ?game_server_records_00be11a7@core@nr2003@@3PAEA:BYTE
EXTERN ?game_server_session_00bebd38@core@nr2003@@3PAEA:BYTE
EXTERN ?preparation_literal_006f0e78@network@nr2003@@3QBEB:BYTE
EXTERN ?race_result_limits_00bebdf9@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_mode_00f9cd8c@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_payload_00f786d8@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_payload_size_00f9cd88@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA:BYTE
EXTERN ?server_discovery_snapshot_pending_00f9cd86@core@nr2003@@3PAEA:BYTE
EXTERN ?server_model_options_00bebcc8@core@nr2003@@3PAEA:BYTE
EXTERN ?startup_log_signal_007566fc@core@nr2003@@3RCJC:BYTE
EXTERN ?track_pair_grip_006f4164@core@nr2003@@3QBEB:BYTE
EXTERN ?track_reference_00b8fa5c@core@nr2003@@3PAEA:BYTE
.code
PUBLIC ?prepare_game_server_discovery_00547350@core@nr2003@@YAXXZ
?prepare_game_server_discovery_00547350@core@nr2003@@YAXXZ PROC
L00547350:
 push 00h
L00547352:
 push 00h
L00547354:
 call ?set_discovery_payload_005cd240@network@nr2003@@YAIPBXI@Z
L00547359:
 add esp, 08h
L0054735c:
 DB 0C3h
?prepare_game_server_discovery_00547350@core@nr2003@@YAXXZ ENDP
PUBLIC ?update_game_server_discovery_00547360@core@nr2003@@YAXXZ
?update_game_server_discovery_00547360@core@nr2003@@YAXXZ PROC
L00547360:
 sub esp, 01a0h
L00547366:
 push ebx
L00547367:
 push ebp
L00547368:
 push esi
L00547369:
 push edi
L0054736a:
 call ?discovery_socket_count_005cc7e0@network@nr2003@@YAHXZ
L0054736f:
 test eax, eax
L00547371:
 jg L00547380
L00547373:
 call ?game_server_view_ready_0061d950@core@nr2003@@YAEXZ
L00547378:
 test al, al
L0054737a:
 je L00547738
L00547380:
 lea eax, [esp + 018h]
L00547384:
 xor ebp, ebp
L00547386:
 xor edi, edi
L00547388:
 xor ebx, ebx
L0054738a:
 push eax
L0054738b:
 mov dword ptr [esp + 034h], edi
L0054738f:
 mov dword ptr [esp + 020h], ebx
L00547393:
 mov dword ptr [esp + 01ch], ebp
L00547397:
 call ?next_socket_context_005c2d60@network@nr2003@@YA_NPAPAE@Z
L0054739c:
 add esp, 04h
L0054739f:
 test al, al
L005473a1:
 je L005473e3
L005473a3:
 mov ecx, dword ptr [esp + 018h]
L005473a7:
 inc edi
L005473a8:
 push ecx
L005473a9:
 call ?context_mode_005c2d20@network@nr2003@@YAHPBE@Z
L005473ae:
 add esp, 04h
L005473b1:
 cmp eax, 02h
L005473b4:
 jne L005473b7
L005473b6:
 inc ebp
L005473b7:
 mov edx, dword ptr [esp + 018h]
L005473bb:
 push edx
L005473bc:
 call ?context_state_005c2d40@network@nr2003@@YAHPBE@Z
L005473c1:
 add esp, 04h
L005473c4:
 cmp eax, 02h
L005473c7:
 jne L005473ca
L005473c9:
 inc ebx
L005473ca:
 lea eax, [esp + 018h]
L005473ce:
 push eax
L005473cf:
 call ?next_socket_context_005c2d60@network@nr2003@@YA_NPAPAE@Z
L005473d4:
 add esp, 04h
L005473d7:
 test al, al
L005473d9:
 jne L005473a3
L005473db:
 mov dword ptr [esp + 01ch], ebx
L005473df:
 mov dword ptr [esp + 030h], edi
L005473e3:
 call ?mode_0056e2b0@core@nr2003@@YAIXZ
L005473e8:
 test al, al
L005473ea:
 je L005473fe
L005473ec:
 test edi, edi
L005473ee:
 jle L005473f5
L005473f0:
 dec edi
L005473f1:
 mov dword ptr [esp + 030h], edi
L005473f5:
 test ebx, ebx
L005473f7:
 jle L005473fe
L005473f9:
 dec ebx
L005473fa:
 mov dword ptr [esp + 01ch], ebx
L005473fe:
 xor esi, esi
L00547400:
 cmp ebp, esi
L00547402:
 jle L00547738
L00547408:
 call ?socket_port_005c7ff0@network@nr2003@@YAGXZ
L0054740d:
 mov edi, eax
L0054740f:
 call ?discovery_port_005c6b20@network@nr2003@@YAGXZ
L00547414:
 mov ebp, eax
L00547416:
 call ?race_result_limits_004f8f50@core@nr2003@@YAPAXXZ
L0054741b:
 mov cl, byte ptr [eax]
L0054741d:
 test cl, cl
L0054741f:
 je L0054742f
L00547421:
 cmp cl, 02fh
L00547424:
 je L0054742f
L00547426:
 cmp cl, 03dh
L00547429:
 je L0054742f
L0054742b:
 mov bl, 01h
L0054742d:
 jmp L00547431
L0054742f:
 xor bl, bl
L00547431:
 fld dword ptr [eax + 040h]
L00547434:
 fmul dword ptr [?preparation_literal_006f0e78@network@nr2003@@3QBEB]
L0054743a:
 call _ftol_006c5018
L0054743f:
 mov dword ptr [esp + 038h], eax
L00547443:
 call ?game_server_phase_00544e60@core@nr2003@@YAHXZ
L00547448:
 cmp eax, 02h
L0054744b:
 jne L0054745c
L0054744d:
 call ?game_server_phase_count_00544e90@core@nr2003@@YAHXZ
L00547452:
 cmp eax, 01h
L00547455:
 mov byte ptr [esp + 013h], 01h
L0054745a:
 jge L00547461
L0054745c:
 mov byte ptr [esp + 013h], 00h
L00547461:
 cmp dword ptr [?game_server_session_00bebd38@core@nr2003@@3PAEA + 64], esi
L00547467:
 je L00547535
L0054746d:
 mov ecx, dword ptr [?game_server_session_00bebd38@core@nr2003@@3PAEA + 103]
L00547473:
 push offset ?game_server_session_00bebd38@core@nr2003@@3PAEA + 107
L00547478:
 push ecx
L00547479:
 lea edx, [esp + 078h]
L0054747d:
 push 040h
L0054747f:
 push edx
L00547480:
 mov dword ptr [esp + 024h], offset ?game_server_session_00bebd38@core@nr2003@@3PAEA
L00547488:
 mov dword ptr [esp + 044h], offset ?game_server_session_00bebd38@core@nr2003@@3PAEA + 32
L00547490:
 call ?format_server_discovery_sessions_005469c0@core@nr2003@@YAXPADHHPBX@Z
L00547495:
 push offset ?game_server_session_00bebd38@core@nr2003@@3PAEA + 68
L0054749a:
 lea eax, [esp + 064h]
L0054749e:
 push 020h
L005474a0:
 push eax
L005474a1:
 call ?format_server_discovery_options_00546c20@core@nr2003@@YAXPADHPBX@Z
L005474a6:
 mov al, byte ptr [esp + 02fh]
L005474aa:
 add esp, 01ch
L005474ad:
 test al, al
L005474af:
 je L0054754f
L005474b5:
 call ?game_server_session_index_00509990@core@nr2003@@YAIXZ
L005474ba:
 mov esi, eax
L005474bc:
 mov dword ptr [esp + 020h], esi
L005474c0:
 cmp word ptr [8*esi + ?game_server_session_00bebd38@core@nr2003@@3PAEA + 109], 07fffh
L005474ca:
 je L0054750f
L005474cc:
 call ?model_interface_00538ab0@physics@nr@@YAPAXXZ
L005474d1:
 mov edx, dword ptr [eax]
L005474d3:
 mov ecx, eax
L005474d5:
 call dword ptr [edx + 030h]
L005474d8:
 test eax, eax
L005474da:
 je L0054750f
L005474dc:
 mov byte ptr [esp + 012h], 04ch
L005474e1:
 call ?model_interface_00538ab0@physics@nr@@YAPAXXZ
L005474e6:
 mov edx, dword ptr [eax]
L005474e8:
 lea ecx, [esp + 024h]
L005474ec:
 push ecx
L005474ed:
 mov ecx, eax
L005474ef:
 call dword ptr [edx + 030h]
L005474f2:
 mov ecx, eax
L005474f4:
 call ?read_model_lap_value_005443e0@physics@nr@@YIIPAX00@Z
L005474f9:
 movsx esi, word ptr [8*esi + ?game_server_session_00bebd38@core@nr2003@@3PAEA + 109]
L00547501:
 xor ecx, ecx
L00547503:
 test eax, eax
L00547505:
 setl cl
L00547508:
 dec ecx
L00547509:
 and ecx, eax
L0054750b:
 sub esi, ecx
L0054750d:
 jmp L00547558
L0054750f:
 mov byte ptr [esp + 012h], 053h
L00547514:
 call ?session_seconds_005099e0@core@nr2003@@YAXXZ
L00547519:
 fstp qword ptr [esp + 024h]
L0054751d:
 call ?model_time_00509a20@physics@nr@@YAXXZ
L00547522:
 fsubr qword ptr [esp + 024h]
L00547526:
 call _ftol_006c5018
L0054752b:
 mov esi, eax
L0054752d:
 test esi, esi
L0054752f:
 jge L00547558
L00547531:
 xor esi, esi
L00547533:
 jmp L00547558
L00547535:
 mov dword ptr [esp + 014h], offset ?game_server_counter_00bef370@core@nr2003@@3PAEA + 4
L0054753d:
 mov dword ptr [esp + 034h], offset ?game_server_counter_00bef370@core@nr2003@@3PAEA + 5
L00547545:
 mov byte ptr [esp + 070h], 00h
L0054754a:
 mov byte ptr [esp + 050h], 00h
L0054754f:
 mov dword ptr [esp + 020h], esi
L00547553:
 mov byte ptr [esp + 012h], 020h
L00547558:
 mov dl, byte ptr [?race_result_limits_00bebdf9@core@nr2003@@3PAEA + 76]
L0054755e:
 lea eax, [esp + 03ch]
L00547562:
 push edx
L00547563:
 push offset ?race_result_limits_00bebdf9@core@nr2003@@3PAEA + 72
L00547568:
 push offset ?race_result_limits_00bebdf9@core@nr2003@@3PAEA + 68
L0054756d:
 push 013h
L0054756f:
 push eax
L00547570:
 call ?format_server_discovery_limits_00546ea0@core@nr2003@@YAXPADHPBE1I@Z
L00547575:
 mov ecx, dword ptr [?game_server_context_00bef36c@core@nr2003@@3RAEA]
L0054757b:
 mov dword ptr [esp + 038h], offset ?server_model_options_00bebcc8@core@nr2003@@3PAEA
L00547583:
 push ecx
L00547584:
 call ?context_index_005c2e10@network@nr2003@@YAHPBE@Z
L00547589:
 mov edx, eax
L0054758b:
 mov cl, byte ptr [?server_model_options_00bebcc8@core@nr2003@@3PAEA]
L00547591:
 shl edx, 06h
L00547594:
 sub edx, eax
L00547596:
 add esp, 018h
L00547599:
 shl edx, 02h
L0054759c:
 sub edx, eax
L0054759e:
 test cl, cl
L005475a0:
 mov eax, dword ptr [4*edx + ?game_server_records_00be11a7@core@nr2003@@3PAEA]
L005475a7:
 jne L005475cc
L005475a9:
 test eax, eax
L005475ab:
 je L005475cc
L005475ad:
 mov dl, byte ptr [eax + 011aah]
L005475b3:
 lea ecx, [eax + 011aah]
L005475b9:
 test dl, dl
L005475bb:
 je L005475c3
L005475bd:
 mov dword ptr [esp + 024h], ecx
L005475c1:
 jmp L005475cc
L005475c3:
 add eax, 01196h
L005475c8:
 mov dword ptr [esp + 024h], eax
L005475cc:
 fld dword ptr [?track_reference_00b8fa5c@core@nr2003@@3PAEA]
L005475d2:
 fmul dword ptr [?track_pair_grip_006f4164@core@nr2003@@3QBEB]
L005475d8:
 call _ftol_006c5018
L005475dd:
 neg bl
L005475df:
 mov ecx, dword ptr [esp + 038h]
L005475e3:
 push eax
L005475e4:
 sbb bl, bl
L005475e6:
 lea eax, [esp + 040h]
L005475ea:
 and bl, 0bh
L005475ed:
 push eax
L005475ee:
 add bl, 06eh
L005475f1:
 push ecx
L005475f2:
 movsx edx, bl
L005475f5:
 push edx
L005475f6:
 call ?server_configuration_limits_enabled_0056e130@core@nr2003@@YAIXZ
L005475fb:
 neg al
L005475fd:
 sbb al, al
L005475ff:
 and al, 0bh
L00547601:
 add al, 06eh
L00547603:
 movsx eax, al
L00547606:
 push eax
L00547607:
 call ?mode_0056e2b0@core@nr2003@@YAIXZ
L0054760c:
 neg al
L0054760e:
 sbb al, al
L00547610:
 mov bl, byte ptr [esp + 027h]
L00547614:
 and al, 0bh
L00547616:
 add al, 06eh
L00547618:
 movsx ecx, al
L0054761b:
 movsx edx, byte ptr [esp + 026h]
L00547620:
 push ecx
L00547621:
 mov cl, bl
L00547623:
 mov eax, dword ptr [esp + 038h]
L00547627:
 push esi
L00547628:
 neg cl
L0054762a:
 sbb cl, cl
L0054762c:
 push edx
L0054762d:
 and cl, 0bh
L00547630:
 push eax
L00547631:
 add cl, 06eh
L00547634:
 lea eax, [esp + 074h]
L00547638:
 movsx edx, cl
L0054763b:
 push edx
L0054763c:
 mov edx, dword ptr [esp + 058h]
L00547640:
 lea ecx, [esp + 098h]
L00547647:
 push eax
L00547648:
 mov eax, dword ptr [esp + 048h]
L0054764c:
 push ecx
L0054764d:
 mov ecx, dword ptr [esp + 064h]
L00547651:
 push edx
L00547652:
 mov edx, dword ptr [esp + 048h]
L00547656:
 push eax
L00547657:
 mov eax, dword ptr [esp + 05ch]
L0054765b:
 push ecx
L0054765c:
 push edx
L0054765d:
 push offset ?server_model_options_00bebcc8@core@nr2003@@3PAEA + 16
L00547662:
 push offset ?server_model_options_00bebcc8@core@nr2003@@3PAEA + 32
L00547667:
 and ebp, 0ffffh
L0054766d:
 push eax
L0054766e:
 and edi, 0ffffh
L00547674:
 push ebp
L00547675:
 push edi
L00547676:
 call ?product_version_005cfd92@core@nr2003@@YAPBDXZ
L0054767b:
 push eax
L0054767c:
 lea ecx, [esp + 0108h]
L00547683:
 push offset ?advertisement_format_0074c908@core@nr2003@@3PADA
L00547688:
 push ecx
L00547689:
 call ?format_006c4f81@core@nr2003@@YAHPADPBDZZ
L0054768e:
 lea edi, [esp + 0110h]
L00547695:
 or ecx, -01h
L00547698:
 xor eax, eax
L0054769a:
 add esp, 060h
L0054769d:
 repne scasb
L0054769f:
 not ecx
L005476a1:
 dec ecx
L005476a2:
 mov esi, ecx
L005476a4:
 inc esi
L005476a5:
 call ?discovery_socket_count_005cc7e0@network@nr2003@@YAHXZ
L005476aa:
 test eax, eax
L005476ac:
 jle L005476bf
L005476ae:
 lea edx, [esp + 0b0h]
L005476b5:
 push esi
L005476b6:
 push edx
L005476b7:
 call ?set_discovery_payload_005cd240@network@nr2003@@YAIPBXI@Z
L005476bc:
 add esp, 08h
L005476bf:
 call ?game_server_view_ready_0061d950@core@nr2003@@YAEXZ
L005476c4:
 test al, al
L005476c6:
 je L00547738
L005476c8:
 mov eax, dword ptr [?game_server_session_00bebd38@core@nr2003@@3PAEA + 64]
L005476cd:
 test bl, bl
L005476cf:
 mov dword ptr [esp + 024h], eax
L005476d3:
 je L005476df
L005476d5:
 mov ecx, dword ptr [esp + 020h]
L005476d9:
 mov dword ptr [esp + 028h], ecx
L005476dd:
 jmp L005476e7
L005476df:
 mov dword ptr [esp + 028h], 0ffffffffh
L005476e7:
 mov edx, dword ptr [esp + 01ch]
L005476eb:
 test bl, bl
L005476ed:
 mov dword ptr [esp + 02ch], edx
L005476f1:
 je L00547718
L005476f3:
 call ?race_mode_005099b0@physics@nr@@YAHXZ
L005476f8:
 cmp eax, 07h
L005476fb:
 je L00547711
L005476fd:
 call ?race_mode_005099b0@physics@nr@@YAHXZ
L00547702:
 cmp eax, 05h
L00547705:
 je L00547711
L00547707:
 call ?race_mode_005099b0@physics@nr@@YAHXZ
L0054770c:
 cmp eax, 06h
L0054770f:
 jne L00547718
L00547711:
 mov byte ptr [esp + 014h], 01h
L00547716:
 jmp L0054771d
L00547718:
 mov byte ptr [esp + 014h], 00h
L0054771d:
 mov eax, dword ptr [esp + 014h]
L00547721:
 lea ecx, [esp + 0b0h]
L00547728:
 push eax
L00547729:
 push esi
L0054772a:
 lea edx, [esp + 02ch]
L0054772e:
 push ecx
L0054772f:
 push edx
L00547730:
 call ?publish_server_discovery_00624940@core@nr2003@@YAEPBX0II@Z
L00547735:
 add esp, 010h
L00547738:
 pop edi
L00547739:
 pop esi
L0054773a:
 pop ebp
L0054773b:
 pop ebx
L0054773c:
 add esp, 01a0h
L00547742:
 DB 0C3h
?update_game_server_discovery_00547360@core@nr2003@@YAXXZ ENDP
PUBLIC ?format_server_discovery_sessions_005469c0@core@nr2003@@YAXPADHHPBX@Z
?format_server_discovery_sessions_005469c0@core@nr2003@@YAXPADHHPBX@Z PROC
L005469c0:
 mov eax, dword ptr [esp + 04h]
L005469c4:
 sub esp, 010h
L005469c7:
 push esi
L005469c8:
 mov esi, dword ptr [esp + 020h]
L005469cc:
 push esi
L005469cd:
 push offset ?advertisement_format_0074c8a4@core@nr2003@@3PADA
L005469d2:
 push eax
L005469d3:
 call ?format_006c4f81@core@nr2003@@YAHPADPBDZZ
L005469d8:
 add esp, 0ch
L005469db:
 test esi, esi
L005469dd:
 jle L00546a9b
L005469e3:
 mov ecx, dword ptr [esp + 024h]
L005469e7:
 push ebx
L005469e8:
 push ebp
L005469e9:
 push edi
L005469ea:
 lea ebp, [ecx + 02h]
L005469ed:
 mov dword ptr [esp + 02ch], esi
L005469f1:
 movsx eax, word ptr [ebp - 02h]
L005469f5:
 add eax, -02h
L005469f8:
 cmp eax, 05h
L005469fb:
 ja L00546a1c
L005469fd:
 jmp dword ptr [4*eax + $discovery_phase_switch_00546aa0]
L00546a04::
 mov bl, 054h
L00546a06:
 jmp L00546a1e
L00546a08::
 mov bl, 043h
L00546a0a:
 jmp L00546a1e
L00546a0c::
 mov bl, 050h
L00546a0e:
 jmp L00546a1e
L00546a10::
 mov bl, 051h
L00546a12:
 jmp L00546a1e
L00546a14::
 mov bl, 04fh
L00546a16:
 jmp L00546a1e
L00546a18::
 mov bl, 052h
L00546a1a:
 jmp L00546a1e
L00546a1c:
 mov bl, 03fh
L00546a1e:
 mov ax, word ptr [ebp]
L00546a22:
 cmp ax, 07fffh
L00546a26:
 je L00546a3c
L00546a28:
 movsx edx, ax
L00546a2b:
 movsx eax, bl
L00546a2e:
 push edx
L00546a2f:
 push eax
L00546a30:
 lea ecx, [esp + 018h]
L00546a34:
 push offset ?advertisement_format_0074c8a8@core@nr2003@@3PADA
L00546a39:
 push ecx
L00546a3a:
 jmp L00546a53
L00546a3c:
 fld dword ptr [ebp + 02h]
L00546a3f:
 call _ftol_006c5018
L00546a44:
 movsx edx, bl
L00546a47:
 push eax
L00546a48:
 push edx
L00546a49:
 lea eax, [esp + 018h]
L00546a4d:
 push offset ?advertisement_format_0074c8b0@core@nr2003@@3PADA
L00546a52:
 push eax
L00546a53:
 call ?format_006c4f81@core@nr2003@@YAHPADPBDZZ
L00546a58:
 lea edi, [esp + 020h]
L00546a5c:
 or ecx, -01h
L00546a5f:
 xor eax, eax
L00546a61:
 add esp, 010h
L00546a64:
 repne scasb
L00546a66:
 not ecx
L00546a68:
 sub edi, ecx
L00546a6a:
 add ebp, 08h
L00546a6d:
 mov esi, edi
L00546a6f:
 mov edi, dword ptr [esp + 024h]
L00546a73:
 mov edx, ecx
L00546a75:
 or ecx, -01h
L00546a78:
 repne scasb
L00546a7a:
 mov ecx, edx
L00546a7c:
 dec edi
L00546a7d:
 shr ecx, 02h
L00546a80:
 rep movsd dword ptr es:[edi], dword ptr [esi]
L00546a82:
 mov eax, dword ptr [esp + 02ch]
L00546a86:
 mov ecx, edx
L00546a88:
 and ecx, 03h
L00546a8b:
 dec eax
L00546a8c:
 rep movsb byte ptr es:[edi], byte ptr [esi]
L00546a8e:
 mov dword ptr [esp + 02ch], eax
L00546a92:
 jne L005469f1
L00546a98:
 pop edi
L00546a99:
 pop ebp
L00546a9a:
 pop ebx
L00546a9b:
 pop esi
L00546a9c:
 add esp, 010h
L00546a9f:
 DB 0C3h
?format_server_discovery_sessions_005469c0@core@nr2003@@YAXPADHHPBX@Z ENDP
PUBLIC ?format_server_discovery_options_00546c20@core@nr2003@@YAXPADHPBX@Z
?format_server_discovery_options_00546c20@core@nr2003@@YAXPADHPBX@Z PROC
L00546c20:
 push esi
L00546c21:
 mov esi, dword ptr [esp + 010h]
L00546c25:
 mov eax, dword ptr [esi + 08h]
L00546c28:
 mov ecx, eax
L00546c2a:
 and ecx, 020000000h
L00546c30:
 test eax, 080000h
L00546c35:
 je L00546c43
L00546c37:
 neg ecx
L00546c39:
 sbb cl, cl
L00546c3b:
 and cl, -014h
L00546c3e:
 add cl, 056h
L00546c41:
 jmp L00546c4d
L00546c43:
 neg ecx
L00546c45:
 sbb cl, cl
L00546c47:
 and cl, 017h
L00546c4a:
 add cl, 02dh
L00546c4d:
 mov edx, dword ptr [esi + 0ch]
L00546c50:
 and edx, 03h
L00546c53:
 add edx, 031h
L00546c56:
 push edx
L00546c57:
 mov edx, dword ptr [esi + 010h]
L00546c5a:
 neg edx
L00546c5c:
 sbb dl, dl
L00546c5e:
 and dl, -02ah
L00546c61:
 add dl, 057h
L00546c64:
 movsx edx, dl
L00546c67:
 push edx
L00546c68:
 mov dl, byte ptr [esi + 0bh]
L00546c6b:
 and dl, 01h
L00546c6e:
 neg dl
L00546c70:
 sbb dl, dl
L00546c72:
 and dl, 01fh
L00546c75:
 add dl, 02dh
L00546c78:
 movsx edx, dl
L00546c7b:
 push edx
L00546c7c:
 mov edx, eax
L00546c7e:
 and edx, 0200000h
L00546c84:
 neg edx
L00546c86:
 sbb dl, dl
L00546c88:
 and dl, 020h
L00546c8b:
 add dl, 02dh
L00546c8e:
 movsx edx, dl
L00546c91:
 push edx
L00546c92:
 mov edx, eax
L00546c94:
 and edx, 060000h
L00546c9a:
 neg edx
L00546c9c:
 sbb dl, dl
L00546c9e:
 movsx ecx, cl
L00546ca1:
 and dl, 017h
L00546ca4:
 push ecx
L00546ca5:
 add dl, 02dh
L00546ca8:
 movsx ecx, dl
L00546cab:
 mov edx, eax
L00546cad:
 push ecx
L00546cae:
 and edx, 040000000h
L00546cb4:
 neg edx
L00546cb6:
 sbb dl, dl
L00546cb8:
 and dl, 026h
L00546cbb:
 add dl, 02dh
L00546cbe:
 movsx ecx, dl
L00546cc1:
 mov dl, byte ptr [esi + 022h]
L00546cc4:
 push ecx
L00546cc5:
 neg dl
L00546cc7:
 sbb dl, dl
L00546cc9:
 and dl, 01ch
L00546ccc:
 add dl, 02dh
L00546ccf:
 movsx ecx, dl
L00546cd2:
 mov edx, eax
L00546cd4:
 push ecx
L00546cd5:
 and edx, 02000000h
L00546cdb:
 neg edx
L00546cdd:
 sbb dl, dl
L00546cdf:
 and dl, 014h
L00546ce2:
 add dl, 02dh
L00546ce5:
 movsx ecx, dl
L00546ce8:
 mov dl, byte ptr [esi + 020h]
L00546ceb:
 push ecx
L00546cec:
 and dl, 01h
L00546cef:
 neg dl
L00546cf1:
 sbb dl, dl
L00546cf3:
 and dl, 019h
L00546cf6:
 add dl, 02dh
L00546cf9:
 movsx ecx, dl
L00546cfc:
 mov edx, eax
L00546cfe:
 push ecx
L00546cff:
 and edx, 0100000h
L00546d05:
 neg edx
L00546d07:
 sbb dl, dl
L00546d09:
 and dl, 02ch
L00546d0c:
 add dl, 02dh
L00546d0f:
 movsx ecx, dl
L00546d12:
 mov edx, dword ptr [esp + 030h]
L00546d16:
 push ecx
L00546d17:
 shr eax, 016h
L00546d1a:
 and eax, 03h
L00546d1d:
 push eax
L00546d1e:
 push offset ?advertisement_format_0074c8b8@core@nr2003@@3PADA
L00546d23:
 push edx
L00546d24:
 call ?format_006c4f81@core@nr2003@@YAHPADPBDZZ
L00546d29:
 add esp, 038h
L00546d2c:
 pop esi
L00546d2d:
 DB 0C3h
?format_server_discovery_options_00546c20@core@nr2003@@YAXPADHPBX@Z ENDP
PUBLIC ?format_server_discovery_limits_00546ea0@core@nr2003@@YAXPADHPBE1I@Z
?format_server_discovery_limits_00546ea0@core@nr2003@@YAXPADHPBE1I@Z PROC
L00546ea0:
 push ebx
L00546ea1:
 mov ebx, dword ptr [esp + 014h]
L00546ea5:
 push ebp
L00546ea6:
 push esi
L00546ea7:
 mov esi, dword ptr [esp + 018h]
L00546eab:
 push edi
L00546eac:
 mov edi, dword ptr [esp + 014h]
L00546eb0:
 sub ebx, esi
L00546eb2:
 mov ebp, 04h
L00546eb7:
 xor eax, eax
L00546eb9:
 xor ecx, ecx
L00546ebb:
 mov al, byte ptr [ebx + esi]
L00546ebe:
 mov cl, byte ptr [esi]
L00546ec0:
 push eax
L00546ec1:
 push ecx
L00546ec2:
 push offset ?advertisement_format_0074c8d4@core@nr2003@@3PADA
L00546ec7:
 push edi
L00546ec8:
 call ?format_006c4f81@core@nr2003@@YAHPADPBDZZ
L00546ecd:
 add esp, 010h
L00546ed0:
 add edi, 04h
L00546ed3:
 inc esi
L00546ed4:
 dec ebp
L00546ed5:
 jne L00546eb7
L00546ed7:
 mov edx, dword ptr [esp + 024h]
L00546edb:
 and edx, 0ffh
L00546ee1:
 push edx
L00546ee2:
 push offset ?advertisement_format_0074c8e0@core@nr2003@@3PADA
L00546ee7:
 push edi
L00546ee8:
 call ?format_006c4f81@core@nr2003@@YAHPADPBDZZ
L00546eed:
 add esp, 0ch
L00546ef0:
 pop edi
L00546ef1:
 pop esi
L00546ef2:
 pop ebp
L00546ef3:
 pop ebx
L00546ef4:
 DB 0C3h
?format_server_discovery_limits_00546ea0@core@nr2003@@YAXPADHPBE1I@Z ENDP
PUBLIC ?publish_server_discovery_00624940@core@nr2003@@YAEPBX0II@Z
?publish_server_discovery_00624940@core@nr2003@@YAEPBX0II@Z PROC
L00624940:
 push ebx
L00624941:
 push offset ?startup_log_signal_007566fc@core@nr2003@@3RCJC
L00624946:
 xor bl, bl
L00624948:
 call ?acquire_task_signal_005f8f3e@core@nr2003@@YAHPCJ@Z
L0062494d:
 add esp, 04h
L00624950:
 test eax, eax
L00624952:
 je L006249cb
L00624954:
 mov eax, dword ptr [esp + 010h]
L00624958:
 cmp eax, 0180h
L0062495d:
 jg L006249cb
L0062495f:
 mov ecx, eax
L00624961:
 push esi
L00624962:
 mov esi, dword ptr [esp + 010h]
L00624966:
 mov edx, ecx
L00624968:
 push edi
L00624969:
 mov edi, offset ?server_discovery_payload_00f786d8@core@nr2003@@3PAEA
L0062496e:
 shr ecx, 02h
L00624971:
 rep movsd dword ptr es:[edi], dword ptr [esi]
L00624973:
 mov ecx, edx
L00624975:
 mov dword ptr [?server_discovery_payload_size_00f9cd88@core@nr2003@@3PAEA], eax
L0062497a:
 mov eax, dword ptr [esp + 010h]
L0062497e:
 and ecx, 03h
L00624981:
 rep movsb byte ptr es:[edi], byte ptr [esi]
L00624983:
 mov ecx, 04h
L00624988:
 mov edi, eax
L0062498a:
 mov esi, offset ?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA
L0062498f:
 xor edx, edx
L00624991:
 repe cmpsd
L00624993:
 pop edi
L00624994:
 mov bl, 01h
L00624996:
 pop esi
L00624997:
 je L006249c2
L00624999:
 mov ecx, dword ptr [eax]
L0062499b:
 mov edx, dword ptr [eax + 04h]
L0062499e:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA], ecx
L006249a4:
 mov ecx, dword ptr [eax + 08h]
L006249a7:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA + 4], edx
L006249ad:
 mov edx, dword ptr [eax + 0ch]
L006249b0:
 mov byte ptr [?server_discovery_snapshot_pending_00f9cd86@core@nr2003@@3PAEA], bl
L006249b6:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA + 8], ecx
L006249bc:
 mov dword ptr [?server_discovery_snapshot_00f78858@core@nr2003@@3PAEA + 12], edx
L006249c2:
 mov al, byte ptr [esp + 014h]
L006249c6:
 mov byte ptr [?server_discovery_mode_00f9cd8c@core@nr2003@@3PAEA], al
L006249cb:
 push offset ?startup_log_signal_007566fc@core@nr2003@@3RCJC
L006249d0:
 call ?release_task_signal_005f8f51@core@nr2003@@YAXPCJ@Z
L006249d5:
 add esp, 04h
L006249d8:
 mov al, bl
L006249da:
 pop ebx
L006249db:
 DB 0C3h
?publish_server_discovery_00624940@core@nr2003@@YAEPBX0II@Z ENDP
.const
$discovery_phase_switch_00546aa0 LABEL DWORD
 DD L00546a04
 DD L00546a08
 DD L00546a0c
 DD L00546a10
 DD L00546a14
 DD L00546a18
END
