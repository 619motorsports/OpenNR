.386
.model flat
option casemap:none
EXTERN ?rts_change_directory_direct_10007bb0@physics@nr@@YAHPBD@Z:PROC
EXTERN ?rts_directory_raw_10005660@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005670@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005690@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_100056b0@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005800@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005830@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_10005850@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_10005870@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_100058a0@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_100058c0@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_10005a60@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005a80@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005a90@physics@nr@@YAIIIII@Z:PROC
EXTERN ?rts_directory_raw_10005ad0@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005ae0@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10005b30@physics@nr@@YAIIII@Z:PROC
EXTERN ?rts_directory_raw_10005e50@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_10006330@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_10008360@physics@nr@@YAIII@Z:PROC
EXTERN ?rts_directory_raw_10008420@physics@nr@@YAII@Z:PROC
EXTERN ?rts_directory_raw_10008430@physics@nr@@YAIXZ:PROC
EXTERN ?rts_file_get_directory_direct_10005880@physics@nr@@YAIPAD@Z:PROC
EXTERN ?rts_file_get_drive_direct_10005a40@physics@nr@@YAIPAI@Z:PROC
EXTERN ?rts_file_get_failed_callback_direct_10006340@physics@nr@@YAIPAP6AII@Z@Z:PROC
EXTERN ?rts_file_open_direct_10005a70@physics@nr@@YAIPAPAXPBD@Z:PROC
EXTERN ?rts_file_pop_directory_direct_10007ea0@physics@nr@@YAIXZ:PROC
EXTERN ?rts_file_push_directory_direct_10007e60@physics@nr@@YAIXZ:PROC
EXTERN ?rts_file_set_drive_direct_10005b00@physics@nr@@YAII@Z:PROC
EXTERN ?rts_memory_direct_enabled_1002bb9c@physics@nr@@3P6AEXZA:DWORD
EXTERN ?rts_memory_dispatch_1002bba0@physics@nr@@3P6AXP6AXPAHPAI@ZPAPAX1@ZA:DWORD
EXTERN ?rts_memory_dispatch_enabled_1002bb98@physics@nr@@3P6AEXZA:DWORD
EXTERN ?rts_memory_unavailable_1002bb94@physics@nr@@3P6AEXZA:DWORD
EXTERN ?rts_profile_close_direct_10005640@physics@nr@@YAIPAX@Z:PROC
EXTERN ?rts_profile_read_direct_10005ab0@physics@nr@@YAIPAX0I@Z:PROC
EXTERN ?rts_profile_size_direct_10005b20@physics@nr@@YAIPAX@Z:PROC
EXTERN ?seek_stream_file_direct_10005af0@menus@nr2003@@YAIPAXI@Z:PROC
.code
; RTS 10006900, 105 code bytes. Native public homes and pending packets.
PUBLIC ?seek_stream_file_10006900@menus@nr2003@@YAIPAXI@Z
?seek_stream_file_10006900@menus@nr2003@@YAIPAXI@Z PROC
 call dword ptr [?rts_memory_direct_enabled_1002bb9c@physics@nr@@3P6AEXZA]
 cmp al, 01h
 jne short native_1000690f
 jmp ?seek_stream_file_direct_10005af0@menus@nr2003@@YAIPAXI@Z
native_1000690f:
 call dword ptr [?rts_memory_dispatch_enabled_1002bb98@physics@nr@@3P6AEXZA]
 cmp al, 01h
 jne short native_1000691e
 jmp near ptr native_10006930
native_1000691e:
 call dword ptr [?rts_memory_unavailable_1002bb94@physics@nr@@3P6AEXZA]
 xor eax, eax
 ret
 db 9 dup (090h) ; native alignment gap
native_10006930:
 sub esp, 018h
 lea eax, [esp + 01ch]
 lea edx, [esp + 04h]
 mov dword ptr [esp + 04h], eax
 xor eax, eax
 mov dword ptr [esp + 0ch], eax
 mov dword ptr [esp + 010h], eax
 db 08dh,044h,024h,000h ; lea eax, [esp]
 push edx
 lea ecx, [esp + 024h]
 push eax
 push offset ?rts_directory_operation_10005290@physics@nr@@YAXPAHPAI@Z
 mov dword ptr [esp + 020h], 01ah
 mov dword ptr [esp + 014h], ecx
 call dword ptr [?rts_memory_dispatch_1002bba0@physics@nr@@3P6AXP6AXPAHPAI@ZPAPAX1@ZA]
 mov eax, dword ptr [esp + 0ch]
 add esp, 024h
 ret
?seek_stream_file_10006900@menus@nr2003@@YAIPAXI@Z ENDP
; RTS 100060D0, 101 code bytes. Native public homes and pending packets.
PUBLIC ?rts_archive_file_position_100060d0@physics@nr@@YAIPAX@Z
?rts_archive_file_position_100060d0@physics@nr@@YAIPAX@Z PROC
 call dword ptr [?rts_memory_direct_enabled_1002bb9c@physics@nr@@3P6AEXZA]
 cmp al, 01h
 jne short native_100060df
 jmp ?rts_directory_raw_10005870@physics@nr@@YAII@Z
native_100060df:
 call dword ptr [?rts_memory_dispatch_enabled_1002bb98@physics@nr@@3P6AEXZA]
 cmp al, 01h
 jne short native_100060ee
 jmp near ptr native_10006100
native_100060ee:
 call dword ptr [?rts_memory_unavailable_1002bb94@physics@nr@@3P6AEXZA]
 xor eax, eax
 ret
 db 9 dup (090h) ; native alignment gap
native_10006100:
 sub esp, 018h
 lea eax, [esp + 01ch]
 lea ecx, [esp + 04h]
 db 08dh,054h,024h,000h ; lea edx, [esp]
 mov dword ptr [esp + 04h], eax
 push ecx
 xor eax, eax
 push edx
 push offset ?rts_directory_operation_10005290@physics@nr@@YAXPAHPAI@Z
 mov dword ptr [esp + 020h], 0eh
 mov dword ptr [esp + 014h], eax
 mov dword ptr [esp + 018h], eax
 mov dword ptr [esp + 01ch], eax
 call dword ptr [?rts_memory_dispatch_1002bba0@physics@nr@@3P6AXP6AXPAHPAI@ZPAPAX1@ZA]
 mov eax, dword ptr [esp + 0ch]
 add esp, 024h
 ret
?rts_archive_file_position_100060d0@physics@nr@@YAIPAX@Z ENDP
; RTS 10005290, 804 code bytes. Native public homes and pending packets.
PUBLIC ?rts_directory_operation_10005290@physics@nr@@YAXPAHPAI@Z
?rts_directory_operation_10005290@physics@nr@@YAXPAHPAI@Z PROC
 mov eax, dword ptr [esp + 08h]
 push ebx
 push ebp
 push esi
 push edi
 mov edi, dword ptr [eax + 010h]
 xor esi, esi
 xor ebp, ebp
 xor bl, bl
 cmp edi, 020h
 ja near ptr native_10005585
 jmp dword ptr [4*edi + native_operation_switch]
native_100052b1:
 mov eax, dword ptr [eax]
 mov ecx, dword ptr [eax]
 push ecx
 call ?rts_directory_raw_10005e50@physics@nr@@YAII@Z
 add esp, 04h
 mov bl, al
 jmp near ptr native_10005585
native_100052c5:
 mov edx, dword ptr [eax]
 mov eax, dword ptr [edx]
 push eax
 call ?rts_change_directory_direct_10007bb0@physics@nr@@YAHPBD@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_100052d9:
 call ?rts_file_push_directory_direct_10007e60@physics@nr@@YAIXZ
 mov esi, eax
 jmp near ptr native_10005585
native_100052e5:
 call ?rts_file_pop_directory_direct_10007ea0@physics@nr@@YAIXZ
 mov esi, eax
 jmp near ptr native_10005585
native_100052f1:
 mov ecx, dword ptr [eax]
 mov edx, dword ptr [ecx]
 push edx
 call ?rts_directory_raw_10006330@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_10005305:
 mov eax, dword ptr [eax]
 mov ecx, dword ptr [eax]
 push ecx
 call ?rts_file_get_failed_callback_direct_10006340@physics@nr@@YAIPAP6AII@Z@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_10005319:
 mov edx, dword ptr [eax]
 mov eax, dword ptr [edx]
 push eax
 call ?rts_profile_close_direct_10005640@physics@nr@@YAIPAX@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_1000532d:
 mov ecx, dword ptr [eax + 04h]
 mov eax, dword ptr [eax]
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax]
 push edx
 push ecx
 call ?rts_directory_raw_10005660@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_10005347:
 mov edx, dword ptr [eax + 04h]
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax]
 push ecx
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_10005670@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_10005361:
 mov ecx, dword ptr [eax]
 mov edx, dword ptr [ecx]
 push edx
 call ?rts_directory_raw_10005690@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_10005375:
 mov ecx, dword ptr [eax + 04h]
 mov eax, dword ptr [eax]
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax]
 push edx
 push ecx
 call ?rts_directory_raw_100056b0@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_1000538f:
 mov edx, dword ptr [eax + 04h]
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax]
 push ecx
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_10005800@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_100053a9:
 mov ecx, dword ptr [eax]
 mov edx, dword ptr [ecx]
 push edx
 call ?rts_directory_raw_10005830@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_100053bd:
 mov eax, dword ptr [eax]
 mov ecx, dword ptr [eax]
 push ecx
 call ?rts_directory_raw_10005850@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_100053d1:
 mov edx, dword ptr [eax]
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_10005870@physics@nr@@YAII@Z
 add esp, 04h
 mov ebp, eax
 jmp near ptr native_10005585
native_100053e5:
 mov ecx, dword ptr [eax]
 mov edx, dword ptr [ecx]
 push edx
 call ?rts_file_get_directory_direct_10005880@physics@nr@@YAIPAD@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_100053f9:
 mov eax, dword ptr [eax]
 mov ecx, dword ptr [eax]
 push ecx
 call ?rts_directory_raw_100058a0@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_1000540d:
 mov edx, dword ptr [eax]
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_100058c0@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_10005421:
 mov ecx, dword ptr [eax]
 mov edx, dword ptr [ecx]
 push edx
 call ?rts_file_get_drive_direct_10005a40@physics@nr@@YAIPAI@Z
 add esp, 04h
 mov esi, eax
 jmp near ptr native_10005585
native_10005435:
 mov ecx, dword ptr [eax + 04h]
 mov eax, dword ptr [eax]
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax]
 push edx
 push ecx
 call ?rts_directory_raw_10005a60@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_1000544f:
 mov edx, dword ptr [eax + 04h]
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax]
 push ecx
 mov eax, dword ptr [edx]
 push eax
 call ?rts_file_open_direct_10005a70@physics@nr@@YAIPAPAXPBD@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_10005469:
 mov ecx, dword ptr [eax + 04h]
 mov eax, dword ptr [eax]
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax]
 push edx
 push ecx
 call ?rts_directory_raw_10005a80@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_10005483:
 mov edx, dword ptr [eax + 0ch]
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax + 08h]
 push ecx
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax + 04h]
 push ecx
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax]
 push ecx
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_10005a90@physics@nr@@YAIIIII@Z
 add esp, 010h
 mov esi, eax
 jmp near ptr native_10005585
native_100054a9:
 mov ecx, dword ptr [eax + 08h]
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax + 04h]
 mov eax, dword ptr [eax]
 push edx
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax]
 push edx
 push ecx
 call ?rts_profile_read_direct_10005ab0@physics@nr@@YAIPAX0I@Z
 add esp, 0ch
 mov esi, eax
 jmp near ptr native_10005585
native_100054c9:
 mov edx, dword ptr [eax + 04h]
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax]
 push ecx
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_10005ad0@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_100054e3:
 mov ecx, dword ptr [eax + 04h]
 mov eax, dword ptr [eax]
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax]
 push edx
 push ecx
 call ?rts_directory_raw_10005ae0@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp near ptr native_10005585
native_100054fd:
 mov edx, dword ptr [eax + 04h]
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax]
 push ecx
 mov eax, dword ptr [edx]
 push eax
 call ?seek_stream_file_direct_10005af0@menus@nr2003@@YAIPAXI@Z
 add esp, 08h
 mov esi, eax
 jmp short native_10005585
native_10005514:
 mov ecx, dword ptr [eax]
 mov edx, dword ptr [ecx]
 push edx
 call ?rts_file_set_drive_direct_10005b00@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp short native_10005585
native_10005525:
 mov eax, dword ptr [eax]
 mov ecx, dword ptr [eax]
 push ecx
 call ?rts_profile_size_direct_10005b20@physics@nr@@YAIPAX@Z
 add esp, 04h
 mov ebp, eax
 jmp short native_10005585
native_10005536:
 mov edx, dword ptr [eax + 08h]
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax + 04h]
 push ecx
 mov ecx, dword ptr [edx]
 mov edx, dword ptr [eax]
 push ecx
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_10005b30@physics@nr@@YAIIII@Z
 add esp, 0ch
 mov esi, eax
 jmp short native_10005585
native_10005553:
 mov ecx, dword ptr [eax + 04h]
 mov eax, dword ptr [eax]
 mov edx, dword ptr [ecx]
 mov ecx, dword ptr [eax]
 push edx
 push ecx
 call ?rts_directory_raw_10008360@physics@nr@@YAIII@Z
 add esp, 08h
 mov esi, eax
 jmp short native_10005585
native_1000556a:
 mov edx, dword ptr [eax]
 mov eax, dword ptr [edx]
 push eax
 call ?rts_directory_raw_10008420@physics@nr@@YAII@Z
 add esp, 04h
 mov esi, eax
 jmp short native_10005585
native_1000557b:
 call ?rts_directory_raw_10008430@physics@nr@@YAIXZ
 mov esi, 01h
native_10005585:
 cmp edi, 01ch
 je short native_100055a9
 cmp edi, 0eh
 je short native_100055a9
 test edi, edi
 jne short native_1000559e
 mov ecx, dword ptr [esp + 014h]
 pop edi
 pop esi
 pop ebp
 mov byte ptr [ecx], bl
 pop ebx
 ret
native_1000559e:
 mov edx, dword ptr [esp + 014h]
 pop edi
 mov dword ptr [edx], esi
 pop esi
 pop ebp
 pop ebx
 ret
native_100055a9:
 mov eax, dword ptr [esp + 014h]
 pop edi
 pop esi
 mov dword ptr [eax], ebp
 pop ebp
 pop ebx
 ret
native_operation_switch LABEL DWORD
 dd native_100052b1
 dd native_100052c5
 dd native_100052d9
 dd native_100052e5
 dd native_100052f1
 dd native_10005305
 dd native_10005319
 dd native_1000532d
 dd native_10005347
 dd native_10005361
 dd native_10005375
 dd native_1000538f
 dd native_100053a9
 dd native_100053bd
 dd native_100053d1
 dd native_100053e5
 dd native_100053f9
 dd native_1000540d
 dd native_10005421
 dd native_10005435
 dd native_1000544f
 dd native_10005469
 dd native_10005483
 dd native_100054a9
 dd native_100054c9
 dd native_100054e3
 dd native_100054fd
 dd native_10005514
 dd native_10005525
 dd native_10005536
 dd native_10005553
 dd native_1000556a
 dd native_1000557b
?rts_directory_operation_10005290@physics@nr@@YAXPAHPAI@Z ENDP
END
