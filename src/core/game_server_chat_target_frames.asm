; Main full chat target parser and interceptor; retain public and pending argument words.
.686p
.model flat
option casemap:none
EXTERN ?format_006c4f81@core@nr2003@@YAHPADPBDZZ:PROC
EXTERN ?copy_n_006c4b00@core@nr2003@@YAPADPADPBDI@Z:PROC
EXTERN ?next_enabled_model_004f5f70@physics@nr@@YA_NPAPAX@Z:PROC
EXTERN ?compare_packet_text_006d8090@network@nr2003@@YAHPBEPBDI@Z:PROC
EXTERN ?session_input_token_005cff54@core@nr2003@@YAPADPBDPADPAPAD@Z:PROC
EXTERN ?client_timestamp_format_0072352c@network@nr2003@@3PADA:BYTE
EXTERN ?client_timestamp_format_00723534@network@nr2003@@3PADA:BYTE
EXTERN ?client_timestamp_format_0072353c@network@nr2003@@3PADA:BYTE
EXTERN ?client_timestamp_format_00723544@network@nr2003@@3PADA:BYTE
EXTERN ?server_chat_first_initial_00b6e954@core@nr2003@@3PAEA:BYTE
EXTERN ?server_chat_intercept_token_006f71e8@core@nr2003@@3QBDB:BYTE
EXTERN ?server_chat_last_initial_00b6e955@core@nr2003@@3PAEA:BYTE
EXTERN ?session_input_delimiters_006f71f0@core@nr2003@@3PADA:BYTE
EXTERN ?session_input_text_00e7d100@core@nr2003@@3PADA:BYTE
EXTERN ?track_input_mode_00751fe0@core@nr2003@@3PAEA:BYTE
.code
PUBLIC ?find_server_chat_target_004fb0a0@core@nr2003@@YAIPAX00PADI@Z
?find_server_chat_target_004fb0a0@core@nr2003@@YAIPAX00PADI@Z PROC
L004fb0a0:
 sub esp, 040h
L004fb0a3:
 mov al, byte ptr [?server_chat_first_initial_00b6e954@core@nr2003@@3PAEA]
L004fb0a8:
 xor ecx, ecx
L004fb0aa:
 mov byte ptr [esp + 0ch], al
L004fb0ae:
 mov dl, byte ptr [?server_chat_last_initial_00b6e955@core@nr2003@@3PAEA]
L004fb0b4:
 xor eax, eax
L004fb0b6:
 mov dword ptr [esp + 0dh], ecx
L004fb0ba:
 mov dword ptr [esp + 02dh], eax
L004fb0be:
 mov dword ptr [esp + 011h], ecx
L004fb0c2:
 mov dword ptr [esp + 031h], eax
L004fb0c6:
 mov dword ptr [esp + 015h], ecx
L004fb0ca:
 mov dword ptr [esp + 035h], eax
L004fb0ce:
 mov byte ptr [esp + 02ch], dl
L004fb0d2:
 mov edx, dword ptr [esp + 044h]
L004fb0d6:
 mov dword ptr [esp + 039h], eax
L004fb0da:
 mov word ptr [esp + 03dh], ax
L004fb0df:
 mov word ptr [esp + 019h], cx
L004fb0e4:
 mov byte ptr [esp + 03fh], al
L004fb0e8:
 mov eax, dword ptr [esp + 048h]
L004fb0ec:
 mov dword ptr [edx], ecx
L004fb0ee:
 mov edx, dword ptr [esp + 04ch]
L004fb0f2:
 push ebx
L004fb0f3:
 push ebp
L004fb0f4:
 push esi
L004fb0f5:
 mov esi, dword ptr [esp + 05ch]
L004fb0f9:
 mov dword ptr [eax], ecx
L004fb0fb:
 push edi
L004fb0fc:
 mov byte ptr [esp + 02bh], cl
L004fb100:
 mov dword ptr [esp + 010h], ecx
L004fb104:
 mov dword ptr [esp + 014h], 0ffffffffh
L004fb10c:
 mov dword ptr [edx], 03eeh
L004fb112:
 mov al, byte ptr [esi]
L004fb114:
 cmp al, 020h
L004fb116:
 je L004fb11c
L004fb118:
 cmp al, 09h
L004fb11a:
 jne L004fb11f
L004fb11c:
 inc esi
L004fb11d:
 jmp L004fb112
L004fb11f:
 mov al, byte ptr [esi]
L004fb121:
 cmp al, 023h
L004fb123:
 jne L004fb21e
L004fb129:
 mov al, byte ptr [esi + 01h]
L004fb12c:
 inc esi
L004fb12d:
 cmp al, 020h
L004fb12f:
 je L004fb129
L004fb131:
 cmp al, 09h
L004fb133:
 je L004fb129
L004fb135:
 mov al, byte ptr [esi]
L004fb137:
 cmp al, 030h
L004fb139:
 jl L004fb14a
L004fb13b:
 cmp al, 039h
L004fb13d:
 jg L004fb14a
L004fb13f:
 mov byte ptr [esp + ecx + 014h], al
L004fb143:
 inc esi
L004fb144:
 inc ecx
L004fb145:
 cmp ecx, 07h
L004fb148:
 jb L004fb135
L004fb14a:
 mov byte ptr [esp + ecx + 014h], 00h
L004fb14f:
 mov al, byte ptr [esp + 014h]
L004fb153:
 test al, al
L004fb155:
 mov dword ptr [esp + 02ch], offset ?client_timestamp_format_00723544@network@nr2003@@3PADA
L004fb15d:
 mov dword ptr [esp + 030h], offset ?client_timestamp_format_0072353c@network@nr2003@@3PADA
L004fb165:
 mov dword ptr [esp + 034h], offset ?client_timestamp_format_00723534@network@nr2003@@3PADA
L004fb16d:
 mov dword ptr [esp + 038h], offset ?client_timestamp_format_0072352c@network@nr2003@@3PADA
L004fb175:
 lea edi, [esp + 014h]
L004fb179:
 je L004fb18b
L004fb17b:
 cmp al, 030h
L004fb17d:
 jl L004fb183
L004fb17f:
 cmp al, 039h
L004fb181:
 jle L004fb18b
L004fb183:
 mov al, byte ptr [edi + 01h]
L004fb186:
 inc edi
L004fb187:
 test al, al
L004fb189:
 jne L004fb17b
L004fb18b:
 mov al, byte ptr [edi]
L004fb18d:
 xor ebx, ebx
L004fb18f:
 xor edx, edx
L004fb191:
 xor ecx, ecx
L004fb193:
 test al, al
L004fb195:
 je L004fb211
L004fb197:
 cmp al, 030h
L004fb199:
 jl L004fb1b3
L004fb19b:
 cmp al, 039h
L004fb19d:
 jg L004fb1b3
L004fb19f:
 movsx eax, al
L004fb1a2:
 lea ecx, [ecx + 4*ecx]
L004fb1a5:
 inc edi
L004fb1a6:
 inc edx
L004fb1a7:
 lea ecx, [eax + 2*ecx - 030h]
L004fb1ab:
 mov al, byte ptr [edi]
L004fb1ad:
 test al, al
L004fb1af:
 jne L004fb197
L004fb1b1:
 jmp L004fb1b8
L004fb1b3:
 cmp byte ptr [edi], 00h
L004fb1b6:
 jne L004fb211
L004fb1b8:
 cmp edx, 01h
L004fb1bb:
 jl L004fb211
L004fb1bd:
 cmp edx, 03h
L004fb1c0:
 jg L004fb211
L004fb1c2:
 cmp edx, 01h
L004fb1c5:
 je L004fb1db
L004fb1c7:
 cmp ecx, 09h
L004fb1ca:
 jle L004fb1d1
L004fb1cc:
 cmp edx, 02h
L004fb1cf:
 je L004fb1db
L004fb1d1:
 cmp ecx, 063h
L004fb1d4:
 jle L004fb1dd
L004fb1d6:
 cmp edx, 03h
L004fb1d9:
 jne L004fb1dd
L004fb1db:
 xor edx, edx
L004fb1dd:
 lea eax, [edx + 4*edx]
L004fb1e0:
 push ecx
L004fb1e1:
 mov dword ptr [esp + 018h], ebx
L004fb1e5:
 lea eax, [eax + 4*eax]
L004fb1e8:
 lea eax, [eax + 4*eax]
L004fb1eb:
 lea eax, [ecx + 8*eax]
L004fb1ee:
 mov ecx, dword ptr [esp + 4*edx + 030h]
L004fb1f2:
 lea edx, [esp + 018h]
L004fb1f6:
 push ecx
L004fb1f7:
 push edx
L004fb1f8:
 mov dword ptr [esp + 024h], eax
L004fb1fc:
 call ?format_006c4f81@core@nr2003@@YAHPADPBDZZ
L004fb201:
 mov eax, dword ptr [esp + 024h]
L004fb205:
 add esp, 0ch
L004fb208:
 mov dword ptr [esp + 014h], eax
L004fb20c:
 jmp L004fb296
L004fb211:
 or eax, -01h
L004fb214:
 mov dword ptr [esp + 014h], ebx
L004fb218:
 mov dword ptr [esp + 014h], eax
L004fb21c:
 jmp L004fb296
L004fb21e:
 test al, al
L004fb220:
 mov dword ptr [esp + 010h], esi
L004fb224:
 lea ecx, [esp + 01ch]
L004fb228:
 je L004fb248
L004fb22a:
 cmp al, 02eh
L004fb22c:
 je L004fb248
L004fb22e:
 cmp al, 020h
L004fb230:
 je L004fb248
L004fb232:
 cmp al, 09h
L004fb234:
 je L004fb248
L004fb236:
 lea edx, [esp + 02bh]
L004fb23a:
 cmp ecx, edx
L004fb23c:
 je L004fb248
L004fb23e:
 inc esi
L004fb23f:
 mov byte ptr [ecx], al
L004fb241:
 inc ecx
L004fb242:
 mov al, byte ptr [esi]
L004fb244:
 test al, al
L004fb246:
 jne L004fb22a
L004fb248:
 mov al, byte ptr [esi]
L004fb24a:
 mov byte ptr [ecx], 00h
L004fb24d:
 cmp al, 02eh
L004fb24f:
 lea ecx, [esp + 03ch]
L004fb253:
 je L004fb271
L004fb255:
 lea eax, [esp + 01ch]
L004fb259:
 push 014h
L004fb25b:
 push eax
L004fb25c:
 push ecx
L004fb25d:
 call ?copy_n_006c4b00@core@nr2003@@YAPADPADPBDI@Z
L004fb262:
 add esp, 0ch
L004fb265:
 mov byte ptr [esp + 04fh], 00h
L004fb26a:
 mov byte ptr [esp + 01ch], 00h
L004fb26f:
 jmp L004fb296
L004fb271:
 mov al, byte ptr [esi + 01h]
L004fb274:
 inc esi
L004fb275:
 test al, al
L004fb277:
 je L004fb293
L004fb279:
 cmp al, 020h
L004fb27b:
 je L004fb293
L004fb27d:
 cmp al, 09h
L004fb27f:
 je L004fb293
L004fb281:
 lea edx, [esp + 04fh]
L004fb285:
 cmp ecx, edx
L004fb287:
 je L004fb293
L004fb289:
 inc esi
L004fb28a:
 mov byte ptr [ecx], al
L004fb28c:
 inc ecx
L004fb28d:
 mov al, byte ptr [esi]
L004fb28f:
 test al, al
L004fb291:
 jne L004fb279
L004fb293:
 mov byte ptr [ecx], 00h
L004fb296:
 lea eax, [esp + 060h]
L004fb29a:
 xor ebx, ebx
L004fb29c:
 push eax
L004fb29d:
 mov dword ptr [esp + 064h], ebx
L004fb2a1:
 call ?next_enabled_model_004f5f70@physics@nr@@YA_NPAPAX@Z
L004fb2a6:
 add esp, 04h
L004fb2a9:
 test al, al
L004fb2ab:
 je L004fb3ea
L004fb2b1:
 mov eax, dword ptr [esp + 014h]
L004fb2b5:
 mov edx, dword ptr [esp + 060h]
L004fb2b9:
 cmp eax, -01h
L004fb2bc:
 mov ebp, esi
L004fb2be:
 je L004fb2cc
L004fb2c0:
 cmp eax, dword ptr [edx + 01222h]
L004fb2c6:
 je L004fb37d
L004fb2cc:
 mov al, byte ptr [esp + 03ch]
L004fb2d0:
 test al, al
L004fb2d2:
 je L004fb328
L004fb2d4:
 lea edi, [esp + 01ch]
L004fb2d8:
 or ecx, -01h
L004fb2db:
 xor eax, eax
L004fb2dd:
 add edx, 01186h
L004fb2e3:
 repne scasb
L004fb2e5:
 not ecx
L004fb2e7:
 dec ecx
L004fb2e8:
 push ecx
L004fb2e9:
 lea ecx, [esp + 020h]
L004fb2ed:
 push edx
L004fb2ee:
 push ecx
L004fb2ef:
 call ?compare_packet_text_006d8090@network@nr2003@@YAHPBEPBDI@Z
L004fb2f4:
 add esp, 0ch
L004fb2f7:
 test eax, eax
L004fb2f9:
 jne L004fb324
L004fb2fb:
 lea edi, [esp + 03ch]
L004fb2ff:
 or ecx, -01h
L004fb302:
 repne scasb
L004fb304:
 mov edx, dword ptr [esp + 060h]
L004fb308:
 lea eax, [esp + 03ch]
L004fb30c:
 not ecx
L004fb30e:
 dec ecx
L004fb30f:
 add edx, 01196h
L004fb315:
 push ecx
L004fb316:
 push edx
L004fb317:
 push eax
L004fb318:
 call ?compare_packet_text_006d8090@network@nr2003@@YAHPBEPBDI@Z
L004fb31d:
 add esp, 0ch
L004fb320:
 test eax, eax
L004fb322:
 je L004fb379
L004fb324:
 mov edx, dword ptr [esp + 060h]
L004fb328:
 mov al, byte ptr [edx + 011aah]
L004fb32e:
 add edx, 011aah
L004fb334:
 test al, al
L004fb336:
 je L004fb385
L004fb338:
 mov ebp, dword ptr [esp + 010h]
L004fb33c:
 test ebp, ebp
L004fb33e:
 je L004fb385
L004fb340:
 mov edi, edx
L004fb342:
 or ecx, -01h
L004fb345:
 xor eax, eax
L004fb347:
 repne scasb
L004fb349:
 not ecx
L004fb34b:
 dec ecx
L004fb34c:
 push ecx
L004fb34d:
 push edx
L004fb34e:
 push ebp
L004fb34f:
 call ?compare_packet_text_006d8090@network@nr2003@@YAHPBEPBDI@Z
L004fb354:
 add esp, 0ch
L004fb357:
 test eax, eax
L004fb359:
 jne L004fb385
L004fb35b:
 mov edx, dword ptr [esp + 060h]
L004fb35f:
 or ecx, -01h
L004fb362:
 lea edi, [edx + 011aah]
L004fb368:
 repne scasb
L004fb36a:
 mov eax, dword ptr [esp + 010h]
L004fb36e:
 not ecx
L004fb370:
 dec ecx
L004fb371:
 mov ebp, ecx
L004fb373:
 add ebp, eax
L004fb375:
 je L004fb385
L004fb377:
 jmp L004fb37d
L004fb379:
 mov edx, dword ptr [esp + 060h]
L004fb37d:
 test ebx, ebx
L004fb37f:
 jne L004fb3c3
L004fb381:
 mov esi, ebp
L004fb383:
 mov ebx, edx
L004fb385:
 lea ecx, [esp + 060h]
L004fb389:
 push ecx
L004fb38a:
 call ?next_enabled_model_004f5f70@physics@nr@@YA_NPAPAX@Z
L004fb38f:
 add esp, 04h
L004fb392:
 test al, al
L004fb394:
 jne L004fb2b1
L004fb39a:
 test ebx, ebx
L004fb39c:
 je L004fb3ea
L004fb39e:
 mov al, byte ptr [esp + 064h]
L004fb3a2:
 test al, al
L004fb3a4:
 je L004fb3b0
L004fb3a6:
 mov eax, dword ptr [ebx + 0138fh]
L004fb3ac:
 test eax, eax
L004fb3ae:
 je L004fb3ea
L004fb3b0:
 mov eax, dword ptr [esp + 054h]
L004fb3b4:
 mov dword ptr [eax], ebx
L004fb3b6:
 mov al, byte ptr [esi]
L004fb3b8:
 cmp al, 020h
L004fb3ba:
 je L004fb3c0
L004fb3bc:
 cmp al, 09h
L004fb3be:
 jne L004fb3d7
L004fb3c0:
 inc esi
L004fb3c1:
 jmp L004fb3b6
L004fb3c3:
 mov edx, dword ptr [esp + 05ch]
L004fb3c7:
 pop edi
L004fb3c8:
 pop esi
L004fb3c9:
 pop ebp
L004fb3ca:
 mov dword ptr [edx], 082bh
L004fb3d0:
 xor eax, eax
L004fb3d2:
 pop ebx
L004fb3d3:
 add esp, 040h
L004fb3d6:
 DB 0C3h
L004fb3d7:
 mov ecx, dword ptr [esp + 058h]
L004fb3db:
 pop edi
L004fb3dc:
 mov eax, 01h
L004fb3e1:
 mov dword ptr [ecx], esi
L004fb3e3:
 pop esi
L004fb3e4:
 pop ebp
L004fb3e5:
 pop ebx
L004fb3e6:
 add esp, 040h
L004fb3e9:
 DB 0C3h
L004fb3ea:
 mov edx, dword ptr [esp + 05ch]
L004fb3ee:
 pop edi
L004fb3ef:
 pop esi
L004fb3f0:
 pop ebp
L004fb3f1:
 mov dword ptr [edx], 082eh
L004fb3f7:
 xor eax, eax
L004fb3f9:
 pop ebx
L004fb3fa:
 add esp, 040h
L004fb3fd:
 DB 0C3h
?find_server_chat_target_004fb0a0@core@nr2003@@YAIPAX00PADI@Z ENDP
PUBLIC ?intercept_server_chat_005af770@core@nr2003@@YAIIPBX@Z
?intercept_server_chat_005af770@core@nr2003@@YAIIPBX@Z PROC
L005af770:
 mov eax, dword ptr [esp + 04h]
L005af774:
 push esi
L005af775:
 cmp eax, 050h
L005af778:
 ja L005af82d
L005af77e:
 mov al, byte ptr [?session_input_text_00e7d100@core@nr2003@@3PADA]
L005af783:
 test al, al
L005af785:
 jne L005af82d
L005af78b:
 mov eax, dword ptr [esp + 0ch]
L005af78f:
 mov edx, offset ?session_input_text_00e7d100@core@nr2003@@3PADA
L005af794:
 sub edx, eax
L005af796:
 mov cl, byte ptr [eax]
L005af798:
 mov byte ptr [edx + eax], cl
L005af79b:
 inc eax
L005af79c:
 test cl, cl
L005af79e:
 jne L005af796
L005af7a0:
 mov dword ptr [esp + 08h], offset ?session_input_text_00e7d100@core@nr2003@@3PADA
L005af7a8:
 mov esi, 02h
L005af7ad:
 mov ecx, dword ptr [esp + 08h]
L005af7b1:
 lea eax, [esp + 08h]
L005af7b5:
 push eax
L005af7b6:
 push ecx
L005af7b7:
 push offset ?session_input_delimiters_006f71f0@core@nr2003@@3PADA
L005af7bc:
 call ?session_input_token_005cff54@core@nr2003@@YAPADPBDPADPAPAD@Z
L005af7c1:
 add esp, 0ch
L005af7c4:
 dec esi
L005af7c5:
 jne L005af7ad
L005af7c7:
 test eax, eax
L005af7c9:
 je L005af826
L005af7cb:
 mov esi, offset ?server_chat_intercept_token_006f71e8@core@nr2003@@3QBDB
L005af7d0:
 push ebx
L005af7d1:
 mov dl, byte ptr [eax]
L005af7d3:
 mov bl, byte ptr [esi]
L005af7d5:
 mov cl, dl
L005af7d7:
 cmp dl, bl
L005af7d9:
 jne L005af7f9
L005af7db:
 test cl, cl
L005af7dd:
 je L005af7f5
L005af7df:
 mov dl, byte ptr [eax + 01h]
L005af7e2:
 mov bl, byte ptr [esi + 01h]
L005af7e5:
 mov cl, dl
L005af7e7:
 cmp dl, bl
L005af7e9:
 jne L005af7f9
L005af7eb:
 add eax, 02h
L005af7ee:
 add esi, 02h
L005af7f1:
 test cl, cl
L005af7f3:
 jne L005af7d1
L005af7f5:
 xor eax, eax
L005af7f7:
 jmp L005af7fe
L005af7f9:
 sbb eax, eax
L005af7fb:
 sbb eax, -01h
L005af7fe:
 test eax, eax
L005af800:
 pop ebx
L005af801:
 jne L005af826
L005af803:
 mov eax, dword ptr [esp + 08h]
L005af807:
 mov edx, offset ?session_input_text_00e7d100@core@nr2003@@3PADA
L005af80c:
 sub edx, eax
L005af80e:
 mov cl, byte ptr [eax]
L005af810:
 mov byte ptr [edx + eax], cl
L005af813:
 inc eax
L005af814:
 test cl, cl
L005af816:
 jne L005af80e
L005af818:
 mov dword ptr [?track_input_mode_00751fe0@core@nr2003@@3PAEA], 0ffffff80h
L005af822:
 mov al, 01h
L005af824:
 pop esi
L005af825:
 DB 0C3h
L005af826:
 mov byte ptr [?session_input_text_00e7d100@core@nr2003@@3PADA], 00h
L005af82d:
 xor al, al
L005af82f:
 pop esi
L005af830:
 DB 0C3h
?intercept_server_chat_005af770@core@nr2003@@YAIIPBX@Z ENDP
END
