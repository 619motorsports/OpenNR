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
EXTERN ?audio_percent_scale_006ea4a4@menus@nr2003@@3IB:BYTE
EXTERN ?discovery_minimum_interval_006e9804@network@nr2003@@3MB:BYTE
EXTERN ?game_server_records_00be11a7@core@nr2003@@3PAEA:BYTE
EXTERN ?game_server_statistics_00bef2ea@core@nr2003@@3PAEA:BYTE
EXTERN ?track_constant_006ed00c@physics@nr@@3QBIB:BYTE
EXTERN ?track_one_006e97d8@physics@nr@@3MB:BYTE
EXTERN ?track_zero_006ea454@physics@nr@@3MB:BYTE
.code
PUBLIC ?context_status_ratio_005c3320@network@nr2003@@YAXPAE@Z
?context_status_ratio_005c3320@network@nr2003@@YAXPAE@Z PROC
L005c3320:
 push ecx
L005c3321:
 push esi
L005c3322:
 mov esi, dword ptr [esp + 0ch]
L005c3326:
 push esi
L005c3327:
 call ?context_state_005c2d40@network@nr2003@@YAHPBE@Z
L005c332c:
 add esp, 04h
L005c332f:
 cmp eax, 02h
L005c3332:
 jne L005c3398
L005c3334:
 fld dword ptr [esi + 04ah]
L005c3337:
 fcomp dword ptr [?track_zero_006ea454@physics@nr@@3MB]
L005c333d:
 fnstsw ax
L005c333f:
 test ah, 044h
L005c3342:
 jnp L005c3398
L005c3344:
 mov eax, dword ptr [esi + 09h]
L005c3347:
 push eax
L005c3348:
 mov ecx, dword ptr [eax + 04h]
L005c334b:
 call dword ptr [ecx + 01ch]
L005c334e:
 mov dword ptr [esp + 010h], eax
L005c3352:
 add esp, 04h
L005c3355:
 fild dword ptr [esp + 0ch]
L005c3359:
 fstp dword ptr [esp + 04h]
L005c335d:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L005c3362:
 lea eax, [eax + 4*eax]
L005c3365:
 add eax, eax
L005c3367:
 cdq
L005c3368:
 sub eax, edx
L005c336a:
 sar eax, 1
L005c336c:
 mov dword ptr [esp + 0ch], eax
L005c3370:
 fild dword ptr [esp + 0ch]
L005c3374:
 fmul dword ptr [esp + 04h]
L005c3378:
 fild dword ptr [esi + 04eh]
L005c337b:
 fadd dword ptr [esi + 04ah]
L005c337e:
 fdivp st(1), st(0)
L005c3380:
 fcom dword ptr [?track_zero_006ea454@physics@nr@@3MB]
L005c3386:
 fnstsw ax
L005c3388:
 test ah, 05h
L005c338b:
 jp L005c339e
L005c338d:
 fstp st(0)
L005c338f:
 fld dword ptr [?track_zero_006ea454@physics@nr@@3MB]
L005c3395:
 pop esi
L005c3396:
 pop ecx
L005c3397:
 DB 0C3h
L005c3398:
 fld dword ptr [?track_one_006e97d8@physics@nr@@3MB]
L005c339e:
 pop esi
L005c339f:
 pop ecx
L005c33a0:
 DB 0C3h
?context_status_ratio_005c3320@network@nr2003@@YAXPAE@Z ENDP
END
