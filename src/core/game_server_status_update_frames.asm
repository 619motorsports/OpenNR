; Original iterator/public homes and x87 store boundaries are observable.
.686p
.model flat
option casemap:none
EXTERN ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z:PROC
EXTERN ?context_state_005c2d40@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?context_index_005c2e10@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?task_rate_005f7c50@network@nr2003@@YAHXZ:PROC
EXTERN ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ:PROC
EXTERN ?context_has_transfers_005c3850@network@nr2003@@YAIPAE@Z:PROC
EXTERN ?context_latency_005c32d0@network@nr2003@@YANPAE@Z:PROC
EXTERN ?submit_context_transfer_005c38b0@network@nr2003@@YAIPAEEIPBX@Z:PROC
EXTERN _ftol_006c5018:PROC
EXTERN ?context_status_ratio_005c3320@network@nr2003@@YAXPAE@Z:PROC
EXTERN ?audio_percent_scale_006ea4a4@menus@nr2003@@3IB:BYTE
EXTERN ?discovery_minimum_interval_006e9804@network@nr2003@@3MB:BYTE
EXTERN ?game_server_records_00be11a7@core@nr2003@@3PAEA:BYTE
EXTERN ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA:BYTE
EXTERN ?track_constant_006ed00c@physics@nr@@3QBIB:BYTE
EXTERN ?track_one_006e97d8@physics@nr@@3MB:BYTE
EXTERN ?track_zero_006ea454@physics@nr@@3MB:BYTE
.code
PUBLIC ?update_game_server_00547750@core@nr2003@@YAXXZ
?update_game_server_00547750@core@nr2003@@YAXXZ PROC
L00547750:
 sub esp, 010h
L00547753:
 lea eax, [esp + 04h]
L00547757:
 mov dword ptr [esp + 04h], 00h
L0054775f:
 push eax
L00547760:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L00547765:
 add esp, 04h
L00547768:
 test al, al
L0054776a:
 je L005479d4
L00547770:
 push ebx
L00547771:
 push esi
L00547772:
 push edi
L00547773:
 mov ecx, dword ptr [esp + 010h]
L00547777:
 push ecx
L00547778:
 call ?context_state_005c2d40@network@nr2003@@YAHPBE@Z
L0054777d:
 add esp, 04h
L00547780:
 cmp eax, 02h
L00547783:
 jne L005479bc
L00547789:
 mov edx, dword ptr [esp + 010h]
L0054778d:
 push edx
L0054778e:
 call ?context_index_005c2e10@network@nr2003@@YAHPBE@Z
L00547793:
 mov ecx, eax
L00547795:
 add esp, 04h
L00547798:
 shl ecx, 06h
L0054779b:
 sub ecx, eax
L0054779d:
 shl ecx, 02h
L005477a0:
 sub ecx, eax
L005477a2:
 mov eax, dword ptr [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA]
L005477a9:
 test eax, eax
L005477ab:
 lea ebx, [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA - 399]
L005477b2:
 je L005477c0
L005477b4:
 mov ecx, dword ptr [eax + 04h]
L005477b7:
 mov esi, 01eh
L005477bc:
 test ecx, ecx
L005477be:
 jne L005477c5
L005477c0:
 mov esi, 05h
L005477c5:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L005477ca:
 mov edi, eax
L005477cc:
 mov edx, dword ptr [ebx + 025bh]
L005477d2:
 imul edi, esi
L005477d5:
 add edi, edx
L005477d7:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L005477dc:
 cmp eax, edi
L005477de:
 jle L005479bc
L005477e4:
 mov edx, dword ptr [esp + 010h]
L005477e8:
 push edx
L005477e9:
 call ?context_has_transfers_005c3850@network@nr2003@@YAIPAE@Z
L005477ee:
 add esp, 04h
L005477f1:
 test al, al
L005477f3:
 jne L005479bc
L005477f9:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L005477fe:
 mov ecx, dword ptr [?game_server_statistics_00bef2ea@core@nr2003@@3PAEA]
L00547804:
 lea edx, [ecx + 2*eax]
L00547807:
 lea esi, [eax + edx]
L0054780a:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L0054780f:
 cmp eax, esi
L00547811:
 jle L00547982
L00547817:
 mov ecx, 018h
L0054781c:
 xor eax, eax
L0054781e:
 mov edi, offset ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 12
L00547823:
 mov dword ptr [esp + 0ch], eax
L00547827:
 rep stosd
L00547829:
 lea eax, [esp + 0ch]
L0054782d:
 or edi, -01h
L00547830:
 push eax
L00547831:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L00547836:
 add esp, 04h
L00547839:
 test al, al
L0054783b:
 je L00547972
L00547841:
 mov ecx, dword ptr [esp + 0ch]
L00547845:
 push ecx
L00547846:
 call ?context_index_005c2e10@network@nr2003@@YAHPBE@Z
L0054784b:
 mov edx, eax
L0054784d:
 shl edx, 06h
L00547850:
 sub edx, eax
L00547852:
 shl edx, 02h
L00547855:
 sub edx, eax
L00547857:
 mov eax, dword ptr [esp + 010h]
L0054785b:
 push eax
L0054785c:
 lea esi, [4*edx + ?game_server_records_00be11a7@core@nr2003@@3PAEA - 399]
L00547863:
 call ?context_state_005c2d40@network@nr2003@@YAHPBE@Z
L00547868:
 add esp, 08h
L0054786b:
 cmp eax, 02h
L0054786e:
 jne L0054795d
L00547874:
 mov eax, dword ptr [esi + 018fh]
L0054787a:
 test eax, eax
L0054787c:
 je L0054795d
L00547882:
 mov esi, dword ptr [eax + 05b2h]
L00547888:
 test esi, esi
L0054788a:
 jl L0054795d
L00547890:
 cmp esi, 030h
L00547893:
 jge L0054795d
L00547899:
 mov ecx, dword ptr [esp + 0ch]
L0054789d:
 or byte ptr [2*esi + ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 12], 01h
L005478a5:
 push ecx
L005478a6:
 call ?context_status_ratio_005c3320@network@nr2003@@YAXPAE@Z
L005478ab:
 fmul dword ptr [?track_constant_006ed00c@physics@nr@@3QBIB]
L005478b1:
 add esp, 04h
L005478b4:
 fadd dword ptr [?audio_percent_scale_006ea4a4@menus@nr2003@@3IB]
L005478ba:
 call _ftol_006c5018
L005478bf:
 test eax, eax
L005478c1:
 jge L005478c7
L005478c3:
 xor eax, eax
L005478c5:
 jmp L005478d1
L005478c7:
 cmp eax, 07fh
L005478ca:
 jle L005478d1
L005478cc:
 mov eax, 07fh
L005478d1:
 mov cx, word ptr [2*esi + ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 12]
L005478d9:
 lea edx, [eax + eax]
L005478dc:
 mov eax, dword ptr [esp + 0ch]
L005478e0:
 xor dl, cl
L005478e2:
 and edx, 0feh
L005478e8:
 push eax
L005478e9:
 xor edx, ecx
L005478eb:
 mov word ptr [2*esi + ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 12], dx
L005478f3:
 call ?context_latency_005c32d0@network@nr2003@@YANPAE@Z
L005478f8:
 fstp dword ptr [esp + 01ch]
L005478fc:
 add esp, 04h
L005478ff:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L00547904:
 mov dword ptr [esp + 014h], eax
L00547908:
 fild dword ptr [esp + 014h]
L0054790c:
 fmul dword ptr [esp + 018h]
L00547910:
 fmul dword ptr [?discovery_minimum_interval_006e9804@network@nr2003@@3MB]
L00547916:
 fadd dword ptr [?audio_percent_scale_006ea4a4@menus@nr2003@@3IB]
L0054791c:
 call _ftol_006c5018
L00547921:
 test eax, eax
L00547923:
 jge L00547929
L00547925:
 xor eax, eax
L00547927:
 jmp L00547933
L00547929:
 cmp eax, 07fh
L0054792c:
 jle L00547933
L0054792e:
 mov eax, 07fh
L00547933:
 mov cx, word ptr [2*esi + ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 12]
L0054793b:
 xor edx, edx
L0054793d:
 mov dh, al
L0054793f:
 xor edx, ecx
L00547941:
 and edx, 07f00h
L00547947:
 xor edx, ecx
L00547949:
 cmp esi, edi
L0054794b:
 mov word ptr [2*esi + ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 12], dx
L00547953:
 jle L00547957
L00547955:
 mov edi, esi
L00547957:
 inc dword ptr [?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 4]
L0054795d:
 lea eax, [esp + 0ch]
L00547961:
 push eax
L00547962:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L00547967:
 add esp, 04h
L0054796a:
 test al, al
L0054796c:
 jne L00547841
L00547972:
 mov dword ptr [?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 8], edi
L00547978:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L0054797d:
 mov dword ptr [?game_server_statistics_00bef2ea@core@nr2003@@3PAEA], eax
L00547982:
 mov eax, dword ptr [?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 4]
L00547987:
 test eax, eax
L00547989:
 jle L005479bc
L0054798b:
 mov ecx, dword ptr [?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 8]
L00547991:
 mov eax, dword ptr [esp + 010h]
L00547995:
 push offset ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA + 12
L0054799a:
 lea edx, [ecx + ecx + 02h]
L0054799e:
 push edx
L0054799f:
 push 087h
L005479a4:
 push eax
L005479a5:
 call ?submit_context_transfer_005c38b0@network@nr2003@@YAIPAEEIPBX@Z
L005479aa:
 add esp, 010h
L005479ad:
 test eax, eax
L005479af:
 je L005479bc
L005479b1:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L005479b6:
 mov dword ptr [ebx + 025bh], eax
L005479bc:
 lea ecx, [esp + 010h]
L005479c0:
 push ecx
L005479c1:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L005479c6:
 add esp, 04h
L005479c9:
 test al, al
L005479cb:
 jne L00547773
L005479d1:
 pop edi
L005479d2:
 pop esi
L005479d3:
 pop ebx
L005479d4:
 add esp, 010h
L005479d7:
 DB 0C3h
?update_game_server_00547750@core@nr2003@@YAXXZ ENDP
END
