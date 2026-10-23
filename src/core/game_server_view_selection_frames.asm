; Original iterator/array frames, pending packets and x87-to-FTOL boundary.
.686p
.model flat
option casemap:none
EXTERN ?server_configuration_limits_enabled_0056e130@core@nr2003@@YAIXZ:PROC
EXTERN ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ:PROC
EXTERN ?task_rate_005f7c50@network@nr2003@@YAHXZ:PROC
EXTERN ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z:PROC
EXTERN ?context_index_005c2e10@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?context_state_005c2d40@network@nr2003@@YAHPBE@Z:PROC
EXTERN ?game_server_phase_00544e60@core@nr2003@@YAHXZ:PROC
EXTERN ?refresh_server_selection_limits_004f8dc0@core@nr2003@@YAXXZ:PROC
EXTERN ?random_uniform_005f56b0@core@nr2003@@YAXI@Z:PROC
EXTERN _crt_move_006c5390:PROC
EXTERN _ftol_006c5018:PROC
EXTERN ?server_selection_wait_0056e170@core@nr2003@@YAHXZ:PROC
EXTERN ?game_server_records_00be11a7@core@nr2003@@3PAEA:BYTE
EXTERN ?server_selection_cooldown_00b6e950@core@nr2003@@3PAEA:BYTE
EXTERN ?server_selection_wait_0074ee8c@core@nr2003@@3PAEA:BYTE
.code
PUBLIC ?update_game_server_views_004fadd0@core@nr2003@@YAXXZ
?update_game_server_views_004fadd0@core@nr2003@@YAXXZ PROC
L004fadd0:
 sub esp, 0174h
L004fadd6:
 push ebx
L004fadd7:
 push ebp
L004fadd8:
 push esi
L004fadd9:
 push edi
L004fadda:
 call ?server_configuration_limits_enabled_0056e130@core@nr2003@@YAIXZ
L004faddf:
 test al, al
L004fade1:
 je L004fb092
L004fade7:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L004fadec:
 cmp dword ptr [?server_selection_cooldown_00b6e950@core@nr2003@@3PAEA], eax
L004fadf2:
 jg L004fb092
L004fadf8:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L004fadfd:
 lea esi, [eax + 2*eax]
L004fae00:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L004fae05:
 add esi, eax
L004fae07:
 lea eax, [esp + 014h]
L004fae0b:
 xor ebp, ebp
L004fae0d:
 xor ebx, ebx
L004fae0f:
 push eax
L004fae10:
 mov dword ptr [?server_selection_cooldown_00b6e950@core@nr2003@@3PAEA], esi
L004fae16:
 xor edi, edi
L004fae18:
 mov dword ptr [esp + 014h], ebx
L004fae1c:
 mov dword ptr [esp + 01ch], ebp
L004fae20:
 mov dword ptr [esp + 018h], ebp
L004fae24:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L004fae29:
 add esp, 04h
L004fae2c:
 test al, al
L004fae2e:
 je L004faec1
L004fae34:
 mov ecx, dword ptr [esp + 014h]
L004fae38:
 push ecx
L004fae39:
 call ?context_index_005c2e10@network@nr2003@@YAHPBE@Z
L004fae3e:
 mov edx, dword ptr [esp + 018h]
L004fae42:
 mov esi, eax
L004fae44:
 push edx
L004fae45:
 call ?context_state_005c2d40@network@nr2003@@YAHPBE@Z
L004fae4a:
 add esp, 08h
L004fae4d:
 cmp eax, 02h
L004fae50:
 jne L004fae9f
L004fae52:
 mov eax, esi
L004fae54:
 shl eax, 06h
L004fae57:
 sub eax, esi
L004fae59:
 shl eax, 02h
L004fae5c:
 sub eax, esi
L004fae5e:
 shl eax, 02h
L004fae61:
 mov ecx, dword ptr [eax + ?game_server_records_00be11a7@core@nr2003@@3PAEA]
L004fae67:
 test ecx, ecx
L004fae69:
 je L004fae9f
L004fae6b:
 mov dl, byte ptr [ecx + 01232h]
L004fae71:
 test dl, dl
L004fae73:
 jne L004fae9f
L004fae75:
 mov cl, byte ptr [ecx + 01234h]
L004fae7b:
 test cl, 02h
L004fae7e:
 je L004fae81
L004fae80:
 inc edi
L004fae81:
 test cl, 01h
L004fae84:
 je L004fae90
L004fae86:
 mov dword ptr [esp + 4*ebx + 0d4h], esi
L004fae8d:
 inc ebx
L004fae8e:
 jmp L004fae9f
L004fae90:
 mov cl, byte ptr [eax + ?game_server_records_00be11a7@core@nr2003@@3PAEA + 7]
L004fae96:
 test cl, cl
L004fae98:
 jne L004fae9f
L004fae9a:
 mov dword ptr [esp + 4*ebp + 024h], esi
L004fae9e:
 inc ebp
L004fae9f:
 lea eax, [esp + 014h]
L004faea3:
 push eax
L004faea4:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L004faea9:
 add esp, 04h
L004faeac:
 test al, al
L004faeae:
 jne L004fae34
L004faeb0:
 cmp edi, 01h
L004faeb3:
 mov dword ptr [esp + 018h], ebp
L004faeb7:
 mov dword ptr [esp + 010h], ebx
L004faebb:
 jg L004fb092
L004faec1:
 call ?server_selection_wait_0056e170@core@nr2003@@YAHXZ
L004faec6:
 test eax, eax
L004faec8:
 mov dword ptr [esp + 020h], eax
L004faecc:
 jne L004faedc
L004faece:
 cmp ebx, 01h
L004faed1:
 jg L004fb092
L004faed7:
 jmp L004fafd4
L004faedc:
 jle L004fafd4
L004faee2:
 mov ecx, ebx
L004faee4:
 sub ecx, edi
L004faee6:
 test ecx, ecx
L004faee8:
 jle L004fafd4
L004faeee:
 call ?game_server_phase_00544e60@core@nr2003@@YAHXZ
L004faef3:
 cmp eax, 01h
L004faef6:
 jne L004fafd4
L004faefc:
 xor edi, edi
L004faefe:
 test ebx, ebx
L004faf00:
 jle L004fafd4
L004faf06:
 lea edx, [ebx - 01h]
L004faf09:
 lea ebp, [esp + 0d4h]
L004faf10:
 mov dword ptr [esp + 01ch], edx
L004faf14:
 mov eax, dword ptr [ebp]
L004faf17:
 mov ecx, eax
L004faf19:
 shl ecx, 06h
L004faf1c:
 sub ecx, eax
L004faf1e:
 shl ecx, 02h
L004faf21:
 sub ecx, eax
L004faf23:
 mov edx, dword ptr [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA]
L004faf2a:
 lea esi, [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA - 399]
L004faf31:
 test byte ptr [edx + 01234h], 02h
L004faf38:
 jne L004fafc4
L004faf3e:
 call ?task_rate_005f7c50@network@nr2003@@YAHXZ
L004faf43:
 imul eax, dword ptr [esp + 020h]
L004faf48:
 mov ecx, dword ptr [esi + 0197h]
L004faf4e:
 lea eax, [eax + 2*eax]
L004faf51:
 lea eax, [eax + 4*eax]
L004faf54:
 lea ebx, [ecx + 4*eax]
L004faf57:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L004faf5c:
 cmp eax, ebx
L004faf5e:
 jle L004fafc0
L004faf60:
 mov eax, dword ptr [esi + 018fh]
L004faf66:
 mov bl, byte ptr [eax + 01234h]
L004faf6c:
 and bl, -02h
L004faf6f:
 mov byte ptr [eax + 01234h], bl
L004faf75:
 mov edx, dword ptr [esi + 018fh]
L004faf7b:
 mov eax, dword ptr [edx + 05b2h]
L004faf81:
 push eax
L004faf82:
 push 00h
L004faf84:
 call ?mark_server_model_updated_004f7f20@core@nr2003@@YAXPAEI@Z
L004faf89:
 mov eax, dword ptr [esp + 024h]
L004faf8d:
 mov ebx, dword ptr [esp + 018h]
L004faf91:
 add esp, 08h
L004faf94:
 cmp edi, eax
L004faf96:
 jge L004fafb0
L004faf98:
 lea ecx, [edi + 01h]
L004faf9b:
 mov edx, ebx
L004faf9d:
 sub edx, ecx
L004faf9f:
 lea eax, [ebp + 04h]
L004fafa2:
 shl edx, 02h
L004fafa5:
 push edx
L004fafa6:
 push eax
L004fafa7:
 push ebp
L004fafa8:
 call _crt_move_006c5390
L004fafad:
 add esp, 0ch
L004fafb0:
 mov eax, dword ptr [esp + 01ch]
L004fafb4:
 dec ebx
L004fafb5:
 dec eax
L004fafb6:
 mov dword ptr [esp + 010h], ebx
L004fafba:
 mov dword ptr [esp + 01ch], eax
L004fafbe:
 jmp L004fafc4
L004fafc0:
 mov ebx, dword ptr [esp + 010h]
L004fafc4:
 inc edi
L004fafc5:
 add ebp, 04h
L004fafc8:
 cmp edi, ebx
L004fafca:
 jl L004faf14
L004fafd0:
 mov ebp, dword ptr [esp + 018h]
L004fafd4:
 cmp ebx, 01h
L004fafd7:
 jne L004fafe0
L004fafd9:
 call ?refresh_server_selection_limits_004f8dc0@core@nr2003@@YAXXZ
L004fafde:
 jmp L004fafe6
L004fafe0:
 jg L004fb092
L004fafe6:
 test ebp, ebp
L004fafe8:
 je L004fb092
L004fafee:
 push 00h
L004faff0:
 call ?random_uniform_005f56b0@core@nr2003@@YAXI@Z
L004faff5:
 fimul dword ptr [esp + 01ch]
L004faff9:
 add esp, 04h
L004faffc:
 call _ftol_006c5018
L004fb001:
 mov ecx, eax
L004fb003:
 lea eax, [ecx + 01h]
L004fb006:
 cdq
L004fb007:
 idiv ebp
L004fb009:
 cmp edx, ecx
L004fb00b:
 je L004fb032
L004fb00d:
 mov eax, dword ptr [esp + 4*edx + 024h]
L004fb011:
 mov esi, eax
L004fb013:
 shl esi, 06h
L004fb016:
 sub esi, eax
L004fb018:
 shl esi, 02h
L004fb01b:
 sub esi, eax
L004fb01d:
 mov al, byte ptr [4*esi + ?game_server_records_00be11a7@core@nr2003@@3PAEA + 7]
L004fb024:
 test al, al
L004fb026:
 je L004fb032
L004fb028:
 lea eax, [edx + 01h]
L004fb02b:
 cdq
L004fb02c:
 idiv ebp
L004fb02e:
 cmp edx, ecx
L004fb030:
 jne L004fb00d
L004fb032:
 mov edx, dword ptr [esp + 4*edx + 024h]
L004fb036:
 mov ecx, edx
L004fb038:
 shl ecx, 06h
L004fb03b:
 sub ecx, edx
L004fb03d:
 shl ecx, 02h
L004fb040:
 sub ecx, edx
L004fb042:
 mov al, byte ptr [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA + 7]
L004fb049:
 lea esi, [4*ecx + ?game_server_records_00be11a7@core@nr2003@@3PAEA - 399]
L004fb050:
 test al, al
L004fb052:
 jne L004fb092
L004fb054:
 mov eax, dword ptr [esi + 018fh]
L004fb05a:
 mov bl, byte ptr [eax + 01234h]
L004fb060:
 or bl, 01h
L004fb063:
 mov byte ptr [eax + 01234h], bl
L004fb069:
 mov byte ptr [esi + 0196h], 01h
L004fb070:
 call ?interrupt_count_005f7cd0@network@nr2003@@YAHXZ
L004fb075:
 mov edx, dword ptr [esi + 018fh]
L004fb07b:
 mov dword ptr [esi + 0197h], eax
L004fb081:
 mov eax, dword ptr [edx + 05b2h]
L004fb087:
 push eax
L004fb088:
 push 00h
L004fb08a:
 call ?mark_server_model_updated_004f7f20@core@nr2003@@YAXPAEI@Z
L004fb08f:
 add esp, 08h
L004fb092:
 pop edi
L004fb093:
 pop esi
L004fb094:
 pop ebp
L004fb095:
 pop ebx
L004fb096:
 add esp, 0174h
L004fb09c:
 DB 0C3h
?update_game_server_views_004fadd0@core@nr2003@@YAXXZ ENDP
PUBLIC ?mark_server_model_updated_004f7f20@core@nr2003@@YAXPAEI@Z
?mark_server_model_updated_004f7f20@core@nr2003@@YAXPAEI@Z PROC
L004f7f20:
 push ecx
L004f7f21:
 DB 08dh,044h,024h,000h ; lea eax,[esp+0]
L004f7f25:
 DB 0c7h,044h,024h,000h,000h,000h,000h,000h ; mov DWORD PTR[esp+0],0
L004f7f2d:
 push eax
L004f7f2e:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L004f7f33:
 add esp, 04h
L004f7f36:
 test al, al
L004f7f38:
 je L004f7fdc
L004f7f3e:
 push ebp
L004f7f3f:
 mov ebp, dword ptr [esp + 0ch]
L004f7f43:
 push esi
L004f7f44:
 push edi
L004f7f45:
 mov edi, dword ptr [esp + 018h]
L004f7f49:
 mov eax, dword ptr [esp + 0ch]
L004f7f4d:
 cmp ebp, eax
L004f7f4f:
 je L004f7fc4
L004f7f51:
 push eax
L004f7f52:
 call ?context_state_005c2d40@network@nr2003@@YAHPBE@Z
L004f7f57:
 add esp, 04h
L004f7f5a:
 cmp eax, 02h
L004f7f5d:
 jne L004f7fc4
L004f7f5f:
 mov ecx, dword ptr [esp + 0ch]
L004f7f63:
 push ecx
L004f7f64:
 call ?context_index_005c2e10@network@nr2003@@YAHPBE@Z
L004f7f69:
 mov edx, eax
L004f7f6b:
 mov ecx, edi
L004f7f6d:
 shl edx, 06h
L004f7f70:
 sub edx, eax
L004f7f72:
 and ecx, 01fh
L004f7f75:
 mov esi, 01h
L004f7f7a:
 add esp, 04h
L004f7f7d:
 shl edx, 02h
L004f7f80:
 shl esi, cl
L004f7f82:
 sub edx, eax
L004f7f84:
 mov eax, edi
L004f7f86:
 shr eax, 05h
L004f7f89:
 lea edx, [4*edx + ?game_server_records_00be11a7@core@nr2003@@3PAEA - 399]
L004f7f90:
 mov ecx, esi
L004f7f92:
 shl eax, 02h
L004f7f95:
 not ecx
L004f7f97:
 and dword ptr [eax + edx + 019bh], ecx
L004f7f9e:
 mov ecx, dword ptr [edx + 019fh]
L004f7fa4:
 and ecx, 0fffeffffh
L004f7faa:
 mov dword ptr [edx + 019fh], ecx
L004f7fb0:
 mov ecx, dword ptr [eax + edx + 01a3h]
L004f7fb7:
 DB 085h,0f1h ; test ecx,esi
L004f7fb9:
 jne L004f7fc4
L004f7fbb:
 or ecx, esi
L004f7fbd:
 mov dword ptr [eax + edx + 01a3h], ecx
L004f7fc4:
 lea edx, [esp + 0ch]
L004f7fc8:
 push edx
L004f7fc9:
 call ?next_state_context_005c2db0@network@nr2003@@YA_NPAPAE@Z
L004f7fce:
 add esp, 04h
L004f7fd1:
 test al, al
L004f7fd3:
 jne L004f7f49
L004f7fd9:
 pop edi
L004f7fda:
 pop esi
L004f7fdb:
 pop ebp
L004f7fdc:
 pop ecx
L004f7fdd:
 DB 0C3h
?mark_server_model_updated_004f7f20@core@nr2003@@YAXPAEI@Z ENDP
END
