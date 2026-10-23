#include "core/background_configuration_file.h"
#include "core/game_background.h"
#include "core/game_server_configuration.h"
#include "core/game_server_model_updates.h"
#include "core/game_server_session_configure.h"
#include "core/game_server_session_step.h"
#include "core/player_directory.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/task_scheduler.h"
#include "graphics/main_model_render_update.h"
#include "network/communication.h"
#include "network/recording_playback_reset.h"
#include "network/recording_result_state.h"
#include "network/record_controller_finish.h"
#include "network/session_activation.h"
#include "network/session_transfer_external.h"
#include "physics/rts_piff_read.h"
#include "physics/rts_piff_read_chunk.h"
#include "physics/track_path_file.h"
#include "physics/model_damage_totals.h"

#pragma runtime_checks("", off)

// Main 005BC0F0, 162 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl prepare_background_transfer_005bc0f0(void*) {
 __asm {
 L005bc0f0:
  mov eax, dword ptr [esp + 04h]
 L005bc0f4:
  sub esp, 08h
 L005bc0f7:
  mov cl, byte ptr [eax + 0100h]
 L005bc0fd:
  push esi
 L005bc0fe:
  test cl, cl
 L005bc100:
  push eax
 L005bc101:
  je L005bc10a
 L005bc103:
  call nr2003::core::prepare_named_background_file_0059c7d0
 L005bc108:
  jmp L005bc10f
 L005bc10a:
  call nr2003::core::prepare_named_background_replay_0059c820
 L005bc10f:
  add esp, 04h
 L005bc112:
  mov esi, eax
 L005bc114:
  call nr2003::core::refresh_background_driver_records_0059ce80
 L005bc119:
  cmp esi, 01h
 L005bc11c:
  pop esi
 L005bc11d:
  jne L005bc18e
 L005bc11f:
  mov eax, dword ptr [nr2003::core::game_background_context_00c08194]
 L005bc124:
  push eax
 L005bc125:
  call nr2003::network::context_mode_005c2d20
 L005bc12a:
  add esp, 04h
 L005bc12d:
  cmp eax, 01h
 L005bc130:
  jne L005bc162
 L005bc132:
  lea ecx, [esp + 0ch]
 L005bc136:
  _emit 08dh
  _emit 054h
  _emit 024h
  _emit 000h
 L005bc13a:
  push ecx
 L005bc13b:
  push edx
 L005bc13c:
  call nr2003::core::publish_local_background_header_0059cdd0
 L005bc141:
  mov eax, dword ptr [esp + 08h]
 L005bc145:
  mov ecx, dword ptr [esp + 014h]
 L005bc149:
  mov edx, dword ptr [nr2003::core::game_background_context_00c08194]
 L005bc14f:
  push 00h
 L005bc151:
  push eax
 L005bc152:
  push ecx
 L005bc153:
  push 0bh
 L005bc155:
  push edx
 L005bc156:
  call nr2003::network::submit_external_transfer_005c3760
 L005bc15b:
  add esp, 01ch
 L005bc15e:
  add esp, 08h
 L005bc161:
  ret
 L005bc162:
  lea eax, [esp + 0ch]
 L005bc166:
  lea ecx, [esp + 04h]
 L005bc16a:
  push eax
 L005bc16b:
  push ecx
 L005bc16c:
  call nr2003::core::publish_remote_background_payload_0059ce40
 L005bc171:
  mov edx, dword ptr [esp + 0ch]
 L005bc175:
  mov eax, dword ptr [esp + 014h]
 L005bc179:
  mov ecx, dword ptr [nr2003::core::game_background_context_00c08194]
 L005bc17f:
  push 00h
 L005bc181:
  push edx
 L005bc182:
  push eax
 L005bc183:
  push 0ch
 L005bc185:
  push ecx
 L005bc186:
  call nr2003::network::submit_external_transfer_005c3760
 L005bc18b:
  add esp, 01ch
 L005bc18e:
  add esp, 08h
 L005bc191:
  ret
 }
}
}

// Main 0059C7D0, 75 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl prepare_named_background_file_0059c7d0(const char*) {
 __asm {
 L0059c7d0:
  sub esp, 088h
 L0059c7d6:
  mov eax, dword ptr [esp + 08ch]
 L0059c7dd:
  lea ecx, [esp + 044h]
 L0059c7e1:
  push eax
 L0059c7e2:
  push 040h
 L0059c7e4:
  push 040h
 L0059c7e6:
  lea edx, [esp + 010h]
 L0059c7ea:
  push ecx
 L0059c7eb:
  push edx
 L0059c7ec:
  call nr2003::core::build_background_file_names_0059c990
 L0059c7f1:
  lea eax, [esp + 018h]
 L0059c7f5:
  lea ecx, [esp + 014h]
 L0059c7f9:
  push eax
 L0059c7fa:
  push ecx
 L0059c7fb:
  push offset nr2003::core::read_background_file_action_0059c630
 L0059c800:
  mov dword ptr [esp + 0a4h], offset nr2003::core::background_configuration_view_00da38a8
 L0059c80b:
  call nr2003::core::request_foreground_action_005f79a0
 L0059c810:
  mov eax, dword ptr [esp + 020h]
 L0059c814:
  add esp, 0a8h
 L0059c81a:
  ret
 }
}
}

// Main 0059C820, 75 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl prepare_named_background_replay_0059c820(const char*) {
 __asm {
 L0059c820:
  sub esp, 088h
 L0059c826:
  mov eax, dword ptr [esp + 08ch]
 L0059c82d:
  lea ecx, [esp + 044h]
 L0059c831:
  push eax
 L0059c832:
  push 040h
 L0059c834:
  push 040h
 L0059c836:
  lea edx, [esp + 010h]
 L0059c83a:
  push ecx
 L0059c83b:
  push edx
 L0059c83c:
  call nr2003::core::build_background_replay_names_0059ca90
 L0059c841:
  lea eax, [esp + 018h]
 L0059c845:
  lea ecx, [esp + 014h]
 L0059c849:
  push eax
 L0059c84a:
  push ecx
 L0059c84b:
  push offset nr2003::core::read_background_file_action_0059c630
 L0059c850:
  mov dword ptr [esp + 0a4h], offset nr2003::core::background_configuration_view_00da38a8
 L0059c85b:
  call nr2003::core::request_foreground_action_005f79a0
 L0059c860:
  mov eax, dword ptr [esp + 020h]
 L0059c864:
  add esp, 0a8h
 L0059c86a:
  ret
 }
}
}

// Main 0059C630, 408 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl read_background_file_action_0059c630(void*,void*) {
 __asm {
 L0059c630:
  push ecx
 L0059c631:
  push esi
 L0059c632:
  call nr2003::core::file_home_directory_005cfd1a
 L0059c637:
  push eax
 L0059c638:
  call nr2003::core::file_change_directory_005cfd14
 L0059c63d:
  add esp, 04h
 L0059c640:
  test eax, eax
 L0059c642:
  je L0059c7bb
 L0059c648:
  mov esi, dword ptr [esp + 010h]
 L0059c64c:
  push esi
 L0059c64d:
  call nr2003::core::file_change_directory_005cfd14
 L0059c652:
  add esp, 04h
 L0059c655:
  test eax, eax
 L0059c657:
  je L0059c7bb
 L0059c65d:
  push offset nr2003::core::background_configuration_view_00751380
 L0059c662:
  call nr2003::core::file_change_directory_005cfd14
 L0059c667:
  add esp, 04h
 L0059c66a:
  test eax, eax
 L0059c66c:
  je L0059c7bb
 L0059c672:
  lea eax, [esi + 040h]
 L0059c675:
  lea ecx, [esp + 04h]
 L0059c679:
  push eax
 L0059c67a:
  push ecx
 L0059c67b:
  call nr2003::core::file_open_read_005cfd0e
 L0059c680:
  add esp, 08h
 L0059c683:
  test eax, eax
 L0059c685:
  je L0059c7bb
 L0059c68b:
  mov edx, dword ptr [esp + 04h]
 L0059c68f:
  push edx
 L0059c690:
  push offset nr2003::core::background_configuration_view_00da386c
 L0059c695:
  call nr2003::core::read_background_header_0059cbc0
 L0059c69a:
  add esp, 08h
 L0059c69d:
  test eax, eax
 L0059c69f:
  je L0059c7ae
 L0059c6a5:
  mov eax, dword ptr [esp + 04h]
 L0059c6a9:
  push eax
 L0059c6aa:
  push offset nr2003::core::background_configuration_view_00da9ae8
 L0059c6af:
  call nr2003::core::read_weekend_configuration_0056e700
 L0059c6b4:
  add esp, 08h
 L0059c6b7:
  test eax, eax
 L0059c6b9:
  je L0059c7ae
 L0059c6bf:
  mov ecx, dword ptr [esp + 04h]
 L0059c6c3:
  push ecx
 L0059c6c4:
  push 03318h
 L0059c6c9:
  push offset nr2003::core::background_configuration_view_00da9b95
 L0059c6ce:
  push offset nr2003::core::background_configuration_view_00da9ae4
 L0059c6d3:
  call nr2003::core::read_background_driver_list_00575050
 L0059c6d8:
  add esp, 010h
 L0059c6db:
  test eax, eax
 L0059c6dd:
  je L0059c7ae
 L0059c6e3:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00da9ae4]
 L0059c6e9:
  mov edx, dword ptr [esp + 04h]
 L0059c6ed:
  push edx
 L0059c6ee:
  push offset nr2003::core::background_configuration_view_00da386c
 L0059c6f3:
  lea eax, [8*ecx]
 L0059c6fa:
  push 09h
 L0059c6fc:
  sub eax, ecx
 L0059c6fe:
  lea eax, [eax + 4*eax]
 L0059c701:
  lea eax, [eax + 4*eax + nr2003::core::background_configuration_view_00da9b95]
 L0059c708:
  push eax
 L0059c709:
  call nr2003::core::read_background_player_records_0059cc60
 L0059c70e:
  add esp, 010h
 L0059c711:
  test eax, eax
 L0059c713:
  je L0059c7ae
 L0059c719:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da3898]
 L0059c71e:
  mov edx, dword ptr [nr2003::core::background_configuration_view_00da3894]
 L0059c724:
  test eax, eax
 L0059c726:
  mov eax, dword ptr [esp + 04h]
 L0059c72a:
  setne cl
 L0059c72d:
  push ecx
 L0059c72e:
  push edx
 L0059c72f:
  push eax
 L0059c730:
  call nr2003::core::read_background_opponent_names_0048d890
 L0059c735:
  add esp, 0ch
 L0059c738:
  test eax, eax
 L0059c73a:
  je L0059c7ae
 L0059c73c:
  mov ecx, dword ptr [esp + 04h]
 L0059c740:
  mov edx, dword ptr [esi + 080h]
 L0059c746:
  push ecx
 L0059c747:
  push offset nr2003::core::background_configuration_view_00da386c
 L0059c74c:
  push 09h
 L0059c74e:
  push edx
 L0059c74f:
  call nr2003::core::read_background_result_records_0059cd30
 L0059c754:
  add esp, 010h
 L0059c757:
  test eax, eax
 L0059c759:
  je L0059c7ae
 L0059c75b:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da9b34]
 L0059c760:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00da3898]
 L0059c766:
  or ah, 08h
 L0059c769:
  mov dword ptr [nr2003::core::background_configuration_view_00da9ae0], ecx
 L0059c76f:
  mov dword ptr [nr2003::core::background_configuration_view_00da9b34], eax
 L0059c774:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da3890]
 L0059c779:
  mov dword ptr [nr2003::core::background_configuration_view_00da9ad8], eax
 L0059c77e:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da3894]
 L0059c783:
  mov dword ptr [nr2003::core::background_configuration_view_00da9adc], eax
 L0059c788:
  mov edx, dword ptr [esi + 080h]
 L0059c78e:
  mov dword ptr [edx], eax
 L0059c790:
  mov eax, dword ptr [esp + 04h]
 L0059c794:
  push eax
 L0059c795:
  call nr2003::core::file_close_005cfd08
 L0059c79a:
  add esp, 04h
 L0059c79d:
  test eax, eax
 L0059c79f:
  je L0059c7ae
 L0059c7a1:
  mov ecx, dword ptr [esp + 0ch]
 L0059c7a5:
  pop esi
 L0059c7a6:
  mov dword ptr [ecx], 01h
 L0059c7ac:
  pop ecx
 L0059c7ad:
  ret
 L0059c7ae:
  mov edx, dword ptr [esp + 04h]
 L0059c7b2:
  push edx
 L0059c7b3:
  call nr2003::core::file_close_005cfd08
 L0059c7b8:
  add esp, 04h
 L0059c7bb:
  mov eax, dword ptr [esp + 0ch]
 L0059c7bf:
  pop esi
 L0059c7c0:
  mov dword ptr [eax], 00h
 L0059c7c6:
  pop ecx
 L0059c7c7:
  ret
 }
}
}

// Main 0059C990, 250 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl build_background_file_names_0059c990(char*,char*,std::int32_t,std::int32_t,const char*) {
 __asm {
 L0059c990:
  push ebx
 L0059c991:
  mov ebx, dword ptr [esp + 08h]
 L0059c995:
  push ebp
 L0059c996:
  mov ebp, dword ptr [esp + 010h]
 L0059c99a:
  push esi
 L0059c99b:
  push edi
 L0059c99c:
  mov byte ptr [ebx], 00h
 L0059c99f:
  _emit 0c6h
  _emit 045h
  _emit 000h
  _emit 000h
 L0059c9a3:
  call nr2003::core::player_profile_name_jump_00411960
 L0059c9a8:
  mov esi, eax
 L0059c9aa:
  test esi, esi
 L0059c9ac:
  je L0059c9ff
 L0059c9ae:
  mov edi, esi
 L0059c9b0:
  or ecx, -01h
 L0059c9b3:
  xor eax, eax
 L0059c9b5:
  repne scasb
 L0059c9b7:
  mov eax, dword ptr [esp + 01ch]
 L0059c9bb:
  not ecx
 L0059c9bd:
  add ecx, 07h
 L0059c9c0:
  dec eax
 L0059c9c1:
  cmp ecx, eax
 L0059c9c3:
  jge L0059c9ff
 L0059c9c5:
  mov eax, offset nr2003::core::background_configuration_view_0075138c
 L0059c9ca:
  mov edx, ebx
 L0059c9cc:
  sub edx, eax
 L0059c9ce:
  mov cl, byte ptr [eax]
 L0059c9d0:
  mov byte ptr [edx + eax], cl
 L0059c9d3:
  inc eax
 L0059c9d4:
  test cl, cl
 L0059c9d6:
  jne L0059c9ce
 L0059c9d8:
  mov edi, esi
 L0059c9da:
  or ecx, -01h
 L0059c9dd:
  xor eax, eax
 L0059c9df:
  repne scasb
 L0059c9e1:
  not ecx
 L0059c9e3:
  sub edi, ecx
 L0059c9e5:
  mov esi, edi
 L0059c9e7:
  mov edx, ecx
 L0059c9e9:
  mov edi, ebx
 L0059c9eb:
  or ecx, -01h
 L0059c9ee:
  repne scasb
 L0059c9f0:
  mov ecx, edx
 L0059c9f2:
  dec edi
 L0059c9f3:
  shr ecx, 02h
 L0059c9f6:
  rep movsd
 L0059c9f8:
  mov ecx, edx
 L0059c9fa:
  and ecx, 03h
 L0059c9fd:
  rep movsb
 L0059c9ff:
  mov esi, dword ptr [esp + 024h]
 L0059ca03:
  or ecx, -01h
 L0059ca06:
  mov edi, esi
 L0059ca08:
  xor eax, eax
 L0059ca0a:
  repne scasb
 L0059ca0c:
  mov eax, dword ptr [esp + 020h]
 L0059ca10:
  not ecx
 L0059ca12:
  add ecx, 04h
 L0059ca15:
  cmp ecx, eax
 L0059ca17:
  jge L0059ca85
 L0059ca19:
  mov edx, ebp
 L0059ca1b:
  mov eax, esi
 L0059ca1d:
  sub edx, esi
 L0059ca1f:
  mov cl, byte ptr [eax]
 L0059ca21:
  mov byte ptr [edx + eax], cl
 L0059ca24:
  inc eax
 L0059ca25:
  test cl, cl
 L0059ca27:
  jne L0059ca1f
 L0059ca29:
  mov edi, ebp
 L0059ca2b:
  or ecx, -01h
 L0059ca2e:
  xor eax, eax
 L0059ca30:
  push -01h
 L0059ca32:
  repne scasb
 L0059ca34:
  mov ax, word ptr [nr2003::core::background_configuration_view_00751396]
 L0059ca3a:
  mov word ptr [edi - 01h], ax
 L0059ca3e:
  call nr2003::core::series_category_name_0056c0f0
 L0059ca43:
  mov edi, eax
 L0059ca45:
  or ecx, -01h
 L0059ca48:
  xor eax, eax
 L0059ca4a:
  add esp, 04h
 L0059ca4d:
  repne scasb
 L0059ca4f:
  not ecx
 L0059ca51:
  sub edi, ecx
 L0059ca53:
  mov esi, edi
 L0059ca55:
  mov edx, ecx
 L0059ca57:
  mov edi, ebp
 L0059ca59:
  or ecx, -01h
 L0059ca5c:
  repne scasb
 L0059ca5e:
  mov ecx, edx
 L0059ca60:
  dec edi
 L0059ca61:
  shr ecx, 02h
 L0059ca64:
  rep movsd
 L0059ca66:
  mov ecx, edx
 L0059ca68:
  and ecx, 03h
 L0059ca6b:
  rep movsb
 L0059ca6d:
  mov edi, ebp
 L0059ca6f:
  or ecx, -01h
 L0059ca72:
  repne scasb
 L0059ca74:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00751398]
 L0059ca79:
  dec edi
 L0059ca7a:
  mov dword ptr [edi], eax
 L0059ca7c:
  mov cl, byte ptr [nr2003::core::background_configuration_view_0075139c]
 L0059ca82:
  mov byte ptr [edi + 04h], cl
 L0059ca85:
  pop edi
 L0059ca86:
  pop esi
 L0059ca87:
  pop ebp
 L0059ca88:
  pop ebx
 L0059ca89:
  ret
 }
}
}

// Main 0059CA90, 250 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl build_background_replay_names_0059ca90(char*,char*,std::int32_t,std::int32_t,const char*) {
 __asm {
 L0059ca90:
  push ebx
 L0059ca91:
  mov ebx, dword ptr [esp + 08h]
 L0059ca95:
  push ebp
 L0059ca96:
  mov ebp, dword ptr [esp + 010h]
 L0059ca9a:
  push esi
 L0059ca9b:
  push edi
 L0059ca9c:
  mov byte ptr [ebx], 00h
 L0059ca9f:
  _emit 0c6h
  _emit 045h
  _emit 000h
  _emit 000h
 L0059caa3:
  call nr2003::core::player_profile_name_jump_00411960
 L0059caa8:
  mov esi, eax
 L0059caaa:
  test esi, esi
 L0059caac:
  je L0059caff
 L0059caae:
  mov edi, esi
 L0059cab0:
  or ecx, -01h
 L0059cab3:
  xor eax, eax
 L0059cab5:
  repne scasb
 L0059cab7:
  mov eax, dword ptr [esp + 01ch]
 L0059cabb:
  not ecx
 L0059cabd:
  add ecx, 07h
 L0059cac0:
  dec eax
 L0059cac1:
  cmp ecx, eax
 L0059cac3:
  jge L0059caff
 L0059cac5:
  mov eax, offset nr2003::core::background_configuration_view_007513a0
 L0059caca:
  mov edx, ebx
 L0059cacc:
  sub edx, eax
 L0059cace:
  mov cl, byte ptr [eax]
 L0059cad0:
  mov byte ptr [edx + eax], cl
 L0059cad3:
  inc eax
 L0059cad4:
  test cl, cl
 L0059cad6:
  jne L0059cace
 L0059cad8:
  mov edi, esi
 L0059cada:
  or ecx, -01h
 L0059cadd:
  xor eax, eax
 L0059cadf:
  repne scasb
 L0059cae1:
  not ecx
 L0059cae3:
  sub edi, ecx
 L0059cae5:
  mov esi, edi
 L0059cae7:
  mov edx, ecx
 L0059cae9:
  mov edi, ebx
 L0059caeb:
  or ecx, -01h
 L0059caee:
  repne scasb
 L0059caf0:
  mov ecx, edx
 L0059caf2:
  dec edi
 L0059caf3:
  shr ecx, 02h
 L0059caf6:
  rep movsd
 L0059caf8:
  mov ecx, edx
 L0059cafa:
  and ecx, 03h
 L0059cafd:
  rep movsb
 L0059caff:
  mov esi, dword ptr [esp + 024h]
 L0059cb03:
  or ecx, -01h
 L0059cb06:
  mov edi, esi
 L0059cb08:
  xor eax, eax
 L0059cb0a:
  repne scasb
 L0059cb0c:
  mov eax, dword ptr [esp + 020h]
 L0059cb10:
  not ecx
 L0059cb12:
  add ecx, 04h
 L0059cb15:
  cmp ecx, eax
 L0059cb17:
  jge L0059cb85
 L0059cb19:
  mov edx, ebp
 L0059cb1b:
  mov eax, esi
 L0059cb1d:
  sub edx, esi
 L0059cb1f:
  mov cl, byte ptr [eax]
 L0059cb21:
  mov byte ptr [edx + eax], cl
 L0059cb24:
  inc eax
 L0059cb25:
  test cl, cl
 L0059cb27:
  jne L0059cb1f
 L0059cb29:
  mov edi, ebp
 L0059cb2b:
  or ecx, -01h
 L0059cb2e:
  xor eax, eax
 L0059cb30:
  push -01h
 L0059cb32:
  repne scasb
 L0059cb34:
  mov ax, word ptr [nr2003::core::background_configuration_view_007513aa]
 L0059cb3a:
  mov word ptr [edi - 01h], ax
 L0059cb3e:
  call nr2003::core::series_category_name_0056c0f0
 L0059cb43:
  mov edi, eax
 L0059cb45:
  or ecx, -01h
 L0059cb48:
  xor eax, eax
 L0059cb4a:
  add esp, 04h
 L0059cb4d:
  repne scasb
 L0059cb4f:
  not ecx
 L0059cb51:
  sub edi, ecx
 L0059cb53:
  mov esi, edi
 L0059cb55:
  mov edx, ecx
 L0059cb57:
  mov edi, ebp
 L0059cb59:
  or ecx, -01h
 L0059cb5c:
  repne scasb
 L0059cb5e:
  mov ecx, edx
 L0059cb60:
  dec edi
 L0059cb61:
  shr ecx, 02h
 L0059cb64:
  rep movsd
 L0059cb66:
  mov ecx, edx
 L0059cb68:
  and ecx, 03h
 L0059cb6b:
  rep movsb
 L0059cb6d:
  mov edi, ebp
 L0059cb6f:
  or ecx, -01h
 L0059cb72:
  repne scasb
 L0059cb74:
  mov eax, dword ptr [nr2003::core::background_configuration_view_007513ac]
 L0059cb79:
  dec edi
 L0059cb7a:
  mov dword ptr [edi], eax
 L0059cb7c:
  mov cl, byte ptr [nr2003::core::background_configuration_view_007513b0]
 L0059cb82:
  mov byte ptr [edi + 04h], cl
 L0059cb85:
  pop edi
 L0059cb86:
  pop esi
 L0059cb87:
  pop ebp
 L0059cb88:
  pop ebx
 L0059cb89:
  ret
 }
}
}

// Main 0059CBC0, 34 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_background_header_0059cbc0(void*,void*) {
 __asm {
 L0059cbc0:
  mov eax, dword ptr [esp + 08h]
 L0059cbc4:
  mov ecx, dword ptr [esp + 04h]
 L0059cbc8:
  push eax
 L0059cbc9:
  push 030h
 L0059cbcb:
  push 00h
 L0059cbcd:
  push 05356474dh
 L0059cbd2:
  push ecx
 L0059cbd3:
  call nr::physics::rts_piff_read_chunk_1000d580
 L0059cbd8:
  add esp, 014h
 L0059cbdb:
  neg eax
 L0059cbdd:
  sbb eax, eax
 L0059cbdf:
  neg eax
 L0059cbe1:
  ret
 }
}
}

// Main 0059CC60, 117 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_background_player_records_0059cc60(void*,std::int32_t,void*,void*) {
 __asm {
 L0059cc60:
  push ebx
 L0059cc61:
  mov ebx, dword ptr [esp + 010h]
 L0059cc65:
  push ebp
 L0059cc66:
  push esi
 L0059cc67:
  mov eax, dword ptr [ebx + 028h]
 L0059cc6a:
  xor esi, esi
 L0059cc6c:
  test eax, eax
 L0059cc6e:
  push edi
 L0059cc6f:
  jle L0059cc9d
 L0059cc71:
  mov edi, dword ptr [esp + 014h]
 L0059cc75:
  mov ebp, dword ptr [esp + 018h]
 L0059cc79:
  cmp esi, ebp
 L0059cc7b:
  jge L0059cc9d
 L0059cc7d:
  mov eax, dword ptr [esp + 020h]
 L0059cc81:
  push eax
 L0059cc82:
  push edi
 L0059cc83:
  call nr2003::core::read_player_result_record_00595190
 L0059cc88:
  add esp, 08h
 L0059cc8b:
  test eax, eax
 L0059cc8d:
  je L0059ccc4
 L0059cc8f:
  mov eax, dword ptr [ebx + 028h]
 L0059cc92:
  inc esi
 L0059cc93:
  add edi, 0208h
 L0059cc99:
  cmp esi, eax
 L0059cc9b:
  jl L0059cc79
 L0059cc9d:
  mov eax, dword ptr [ebx + 02ch]
 L0059cca0:
  test eax, eax
 L0059cca2:
  je L0059cccb
 L0059cca4:
  mov ecx, dword ptr [esp + 020h]
 L0059cca8:
  mov eax, dword ptr [esp + 014h]
 L0059ccac:
  mov edx, esi
 L0059ccae:
  push ecx
 L0059ccaf:
  shl edx, 06h
 L0059ccb2:
  add edx, esi
 L0059ccb4:
  lea ecx, [eax + 8*edx]
 L0059ccb7:
  push ecx
 L0059ccb8:
  call nr2003::core::read_player_result_record_00595190
 L0059ccbd:
  add esp, 08h
 L0059ccc0:
  test eax, eax
 L0059ccc2:
  jne L0059cccb
 L0059ccc4:
  pop edi
 L0059ccc5:
  pop esi
 L0059ccc6:
  pop ebp
 L0059ccc7:
  xor eax, eax
 L0059ccc9:
  pop ebx
 L0059ccca:
  ret
 L0059cccb:
  pop edi
 L0059cccc:
  pop esi
 L0059cccd:
  pop ebp
 L0059ccce:
  mov eax, 01h
 L0059ccd3:
  pop ebx
 L0059ccd4:
  ret
 }
}
}

// Main 0059CD30, 77 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_background_result_records_0059cd30(void*,std::int32_t,void*,void*) {
 __asm {
 L0059cd30:
  push ebx
 L0059cd31:
  mov ebx, dword ptr [esp + 010h]
 L0059cd35:
  push ebp
 L0059cd36:
  push esi
 L0059cd37:
  mov eax, dword ptr [ebx + 028h]
 L0059cd3a:
  xor esi, esi
 L0059cd3c:
  test eax, eax
 L0059cd3e:
  push edi
 L0059cd3f:
  jle L0059cd6c
 L0059cd41:
  mov eax, dword ptr [esp + 014h]
 L0059cd45:
  mov ebp, dword ptr [esp + 020h]
 L0059cd49:
  lea edi, [eax + 04h]
 L0059cd4c:
  cmp esi, dword ptr [esp + 018h]
 L0059cd50:
  jge L0059cd6c
 L0059cd52:
  push ebp
 L0059cd53:
  mov ecx, edi
 L0059cd55:
  call nr2003::network::read_recorded_grid_00544670
 L0059cd5a:
  test eax, eax
 L0059cd5c:
  je L0059cd76
 L0059cd5e:
  mov eax, dword ptr [ebx + 028h]
 L0059cd61:
  inc esi
 L0059cd62:
  add edi, 01054h
 L0059cd68:
  cmp esi, eax
 L0059cd6a:
  jl L0059cd4c
 L0059cd6c:
  pop edi
 L0059cd6d:
  pop esi
 L0059cd6e:
  pop ebp
 L0059cd6f:
  mov eax, 01h
 L0059cd74:
  pop ebx
 L0059cd75:
  ret
 L0059cd76:
  pop edi
 L0059cd77:
  pop esi
 L0059cd78:
  pop ebp
 L0059cd79:
  xor eax, eax
 L0059cd7b:
  pop ebx
 L0059cd7c:
  ret
 }
}
}

// Main 0059CE80, 46 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl refresh_background_driver_records_0059ce80() {
 __asm {
 L0059ce80:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da9ae4]
 L0059ce85:
  push esi
 L0059ce86:
  xor esi, esi
 L0059ce88:
  push edi
 L0059ce89:
  test eax, eax
 L0059ce8b:
  mov edi, offset nr2003::core::background_configuration_view_00da9b95
 L0059ce90:
  jle L0059ceab
 L0059ce92:
  push edi
 L0059ce93:
  call nr2003::core::refresh_background_driver_00574020
 L0059ce98:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da9ae4]
 L0059ce9d:
  add esp, 04h
 L0059cea0:
  inc esi
 L0059cea1:
  add edi, 0afh
 L0059cea7:
  cmp esi, eax
 L0059cea9:
  jl L0059ce92
 L0059ceab:
  pop edi
 L0059ceac:
  pop esi
 L0059cead:
  ret
 }
}
}

// Main 0056E700, 126 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_weekend_configuration_0056e700(void*,void*) {
 __asm {
 L0056e700:
  sub esp, 08h
 L0056e703:
  lea eax, [esp + 04h]
 L0056e707:
  _emit 08dh
  _emit 04ch
  _emit 024h
  _emit 000h
 L0056e70b:
  lea edx, [esp + 010h]
 L0056e70f:
  push esi
 L0056e710:
  mov esi, dword ptr [esp + 014h]
 L0056e714:
  push esi
 L0056e715:
  push eax
 L0056e716:
  push ecx
 L0056e717:
  push edx
 L0056e718:
  call nr::physics::rts_piff_peek_1000d4c0
 L0056e71d:
  add esp, 010h
 L0056e720:
  cmp eax, 01h
 L0056e723:
  jne L0056e777
 L0056e725:
  cmp dword ptr [esp + 014h], 0574b4e46h
 L0056e72d:
  jne L0056e777
 L0056e72f:
  mov eax, dword ptr [esp + 04h]
 L0056e733:
  test eax, eax
 L0056e735:
  jne L0056e777
 L0056e737:
  cmp dword ptr [esp + 08h], 0adh
 L0056e73f:
  jne L0056e777
 L0056e741:
  mov eax, dword ptr [esp + 010h]
 L0056e745:
  push esi
 L0056e746:
  push 0adh
 L0056e74b:
  push 00h
 L0056e74d:
  push 0574b4e46h
 L0056e752:
  push eax
 L0056e753:
  mov byte ptr [eax + 0abh], 00h
 L0056e75a:
  mov byte ptr [eax + 0ach], 01h
 L0056e761:
  call nr::physics::rts_piff_read_chunk_1000d580
 L0056e766:
  add esp, 014h
 L0056e769:
  test eax, eax
 L0056e76b:
  je L0056e777
 L0056e76d:
  mov eax, 01h
 L0056e772:
  pop esi
 L0056e773:
  add esp, 08h
 L0056e776:
  ret
 L0056e777:
  xor eax, eax
 L0056e779:
  pop esi
 L0056e77a:
  add esp, 08h
 L0056e77d:
  ret
 }
}
}

// Main 00575050, 121 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_background_driver_list_00575050(std::uint32_t*,void*,std::uint32_t,void*) {
 __asm {
 L00575050:
  sub esp, 010h
 L00575053:
  mov eax, dword ptr [esp + 018h]
 L00575057:
  mov ecx, dword ptr [esp + 01ch]
 L0057505b:
  mov edx, dword ptr [esp + 020h]
 L0057505f:
  _emit 0c7h
  _emit 044h
  _emit 024h
  _emit 000h
  _emit 000h
  _emit 000h
  _emit 000h
  _emit 000h
 L00575067:
  mov dword ptr [esp + 04h], eax
 L0057506b:
  mov dword ptr [esp + 08h], ecx
 L0057506f:
  mov dword ptr [esp + 0ch], edx
 L00575073:
  call nr2003::core::in_background_005f8870
 L00575078:
  test al, al
 L0057507a:
  je L005750a5
 L0057507c:
  _emit 08dh
  _emit 044h
  _emit 024h
  _emit 000h
 L00575080:
  lea ecx, [esp + 018h]
 L00575084:
  push eax
 L00575085:
  push ecx
 L00575086:
  push offset nr2003::core::read_background_driver_action_005750d0
 L0057508b:
  call nr2003::core::request_foreground_action_005f79a0
 L00575090:
  mov edx, dword ptr [esp + 020h]
 L00575094:
  mov eax, dword ptr [esp + 0ch]
 L00575098:
  add esp, 0ch
 L0057509b:
  mov dword ptr [edx], eax
 L0057509d:
  mov eax, dword ptr [esp + 018h]
 L005750a1:
  add esp, 010h
 L005750a4:
  ret
 L005750a5:
  _emit 08dh
  _emit 04ch
  _emit 024h
  _emit 000h
 L005750a9:
  lea edx, [esp + 018h]
 L005750ad:
  push ecx
 L005750ae:
  push edx
 L005750af:
  call nr2003::core::read_background_driver_action_005750d0
 L005750b4:
  mov eax, dword ptr [esp + 01ch]
 L005750b8:
  mov ecx, dword ptr [esp + 08h]
 L005750bc:
  add esp, 08h
 L005750bf:
  mov dword ptr [eax], ecx
 L005750c1:
  mov eax, dword ptr [esp + 018h]
 L005750c5:
  add esp, 010h
 L005750c8:
  ret
 }
}
}

// Main 005750D0, 103 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl read_background_driver_action_005750d0(void*,void*) {
 __asm {
 L005750d0:
  sub esp, 08h
 L005750d3:
  _emit 08dh
  _emit 04ch
  _emit 024h
  _emit 000h
 L005750d7:
  lea edx, [esp + 04h]
 L005750db:
  push esi
 L005750dc:
  mov esi, dword ptr [esp + 014h]
 L005750e0:
  mov eax, dword ptr [esi + 0ch]
 L005750e3:
  push eax
 L005750e4:
  push ecx
 L005750e5:
  lea eax, [esp + 01ch]
 L005750e9:
  push edx
 L005750ea:
  push eax
 L005750eb:
  call nr::physics::rts_piff_peek_1000d4c0
 L005750f0:
  add esp, 010h
 L005750f3:
  test eax, eax
 L005750f5:
  je L00575128
 L005750f7:
  cmp dword ptr [esp + 014h], 044524c53h
 L005750ff:
  jne L00575128
 L00575101:
  mov ecx, dword ptr [esi + 0ch]
 L00575104:
  push ecx
 L00575105:
  push 01h
 L00575107:
  push offset nr2003::core::background_configuration_view_0074f620
 L0057510c:
  push esi
 L0057510d:
  call nr::physics::rts_piff_parse_1000d630
 L00575112:
  add esp, 010h
 L00575115:
  test eax, eax
 L00575117:
  je L00575128
 L00575119:
  mov edx, dword ptr [esp + 010h]
 L0057511d:
  pop esi
 L0057511e:
  mov dword ptr [edx], 01h
 L00575124:
  add esp, 08h
 L00575127:
  ret
 L00575128:
  mov eax, dword ptr [esp + 010h]
 L0057512c:
  pop esi
 L0057512d:
  mov dword ptr [eax], 00h
 L00575133:
  add esp, 08h
 L00575136:
  ret
 }
}
}

// Main 00575140, 200 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_background_driver_chunk_00575140(void*,std::uint32_t,std::uint32_t,std::int32_t,void*) {
 __asm {
 L00575140:
  sub esp, 0b0h
 L00575146:
  lea eax, [esp + 0c0h]
 L0057514d:
  lea ecx, [esp + 0bch]
 L00575154:
  lea edx, [esp + 0b8h]
 L0057515b:
  push esi
 L0057515c:
  mov esi, dword ptr [esp + 0c8h]
 L00575163:
  push esi
 L00575164:
  push eax
 L00575165:
  push ecx
 L00575166:
  push edx
 L00575167:
  call nr::physics::rts_piff_header_1000d530
 L0057516c:
  add esp, 010h
 L0057516f:
  test eax, eax
 L00575171:
  je L005751fe
 L00575177:
  cmp dword ptr [esp + 0bch], 044524e54h
 L00575182:
  jne L005751fe
 L00575184:
  cmp dword ptr [esp + 0c4h], 0afh
 L0057518f:
  jne L005751fe
 L00575191:
  lea eax, [esp + 04h]
 L00575195:
  push 0afh
 L0057519a:
  push eax
 L0057519b:
  push esi
 L0057519c:
  call nr2003::core::file_read_exact_005cfdb6
 L005751a1:
  add esp, 0ch
 L005751a4:
  test eax, eax
 L005751a6:
  je L005751fe
 L005751a8:
  mov eax, dword ptr [esp + 0ach]
 L005751af:
  test eax, eax
 L005751b1:
  jl L005751fe
 L005751b3:
  cmp eax, 030h
 L005751b6:
  jge L005751fe
 L005751b8:
  mov edx, dword ptr [esp + 0b8h]
 L005751bf:
  mov ecx, dword ptr [edx]
 L005751c1:
  mov eax, dword ptr [edx + 08h]
 L005751c4:
  cmp ecx, eax
 L005751c6:
  jge L005751fe
 L005751c8:
  lea eax, [8*ecx]
 L005751cf:
  push edi
 L005751d0:
  sub eax, ecx
 L005751d2:
  mov ecx, dword ptr [edx + 04h]
 L005751d5:
  lea esi, [esp + 08h]
 L005751d9:
  lea eax, [eax + 4*eax]
 L005751dc:
  lea edi, [eax + 4*eax]
 L005751df:
  add edi, ecx
 L005751e1:
  mov ecx, 02bh
 L005751e6:
  rep movsd
 L005751e8:
  movsw
 L005751ea:
  movsb
 L005751eb:
  mov eax, dword ptr [edx]
 L005751ed:
  pop edi
 L005751ee:
  inc eax
 L005751ef:
  pop esi
 L005751f0:
  mov dword ptr [edx], eax
 L005751f2:
  mov eax, 01h
 L005751f7:
  add esp, 0b0h
 L005751fd:
  ret
 L005751fe:
  xor eax, eax
 L00575200:
  pop esi
 L00575201:
  add esp, 0b0h
 L00575207:
  ret
 }
}
}

// Main 0048D890, 13 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_background_opponent_names_0048d890(void*,std::int32_t,std::uint32_t) {
 __asm {
 L0048d890:
  mov eax, dword ptr [esp + 0ch]
 L0048d894:
  mov dword ptr [esp + 0ch], eax
 L0048d898:
  jmp nr2003::core::read_opponent_names_0048d900
 }
}
}

// Main 0048D900, 91 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_opponent_names_0048d900(void*,std::int32_t,std::uint32_t) {
 __asm {
 L0048d900:
  push ebx
 L0048d901:
  mov ebx, dword ptr [esp + 0ch]
 L0048d905:
  push ebp
 L0048d906:
  mov ebp, dword ptr [esp + 0ch]
 L0048d90a:
  push esi
 L0048d90b:
  xor esi, esi
 L0048d90d:
  test ebx, ebx
 L0048d90f:
  push edi
 L0048d910:
  jle L0048d930
 L0048d912:
  mov edi, offset nr2003::core::background_configuration_view_008cacc0
 L0048d917:
  push ebp
 L0048d918:
  push edi
 L0048d919:
  call nr2003::core::read_player_result_record_00595190
 L0048d91e:
  add esp, 08h
 L0048d921:
  test eax, eax
 L0048d923:
  je L0048d94a
 L0048d925:
  inc esi
 L0048d926:
  add edi, 0209h
 L0048d92c:
  cmp esi, ebx
 L0048d92e:
  jl L0048d917
 L0048d930:
  mov al, byte ptr [esp + 01ch]
 L0048d934:
  test al, al
 L0048d936:
  je L0048d951
 L0048d938:
  push ebp
 L0048d939:
  push offset nr2003::core::background_configuration_view_008ca6b8
 L0048d93e:
  call nr2003::core::read_player_result_record_00595190
 L0048d943:
  add esp, 08h
 L0048d946:
  test eax, eax
 L0048d948:
  jne L0048d951
 L0048d94a:
  pop edi
 L0048d94b:
  pop esi
 L0048d94c:
  pop ebp
 L0048d94d:
  xor eax, eax
 L0048d94f:
  pop ebx
 L0048d950:
  ret
 L0048d951:
  pop edi
 L0048d952:
  pop esi
 L0048d953:
  pop ebp
 L0048d954:
  mov eax, 01h
 L0048d959:
  pop ebx
 L0048d95a:
  ret
 }
}
}

// Main 00574020, 692 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl refresh_background_driver_00574020(void*) {
 __asm {
 L00574020:
  push ecx
 L00574021:
  push ebx
 L00574022:
  mov ebx, dword ptr [esp + 0ch]
 L00574026:
  push ebp
 L00574027:
  push esi
 L00574028:
  mov esi, dword ptr [ebx + 0a8h]
 L0057402e:
  push edi
 L0057402f:
  call nr2003::core::game_background_phase_0055a5a0
 L00574034:
  mov dword ptr [esp + 018h], eax
 L00574038:
  call nr2003::core::game_background_request_0055a5c0
 L0057403d:
  mov dword ptr [esp + 010h], eax
 L00574041:
  mov eax, esi
 L00574043:
  shl eax, 04h
 L00574046:
  add eax, esi
 L00574048:
  lea eax, [eax + 2*eax]
 L0057404b:
  lea ebp, [esi + 2*eax]
 L0057404e:
  mov al, byte ptr [ebp + ebp + nr2003::network::client_view_reset_00c72730]
 L00574055:
  add ebp, ebp
 L00574057:
  test al, al
 L00574059:
  je L00574190
 L0057405f:
  mov ecx, dword ptr [ebp + nr2003::network::client_view_reset_00c72730+0abh]
 L00574065:
  mov eax, dword ptr [ebx + 0a4h]
 L0057406b:
  cmp ecx, eax
 L0057406d:
  jne L00574190
 L00574073:
  mov edx, dword ptr [ebp + nr2003::network::client_view_reset_00c72730+097h]
 L00574079:
  mov eax, dword ptr [ebx + 090h]
 L0057407f:
  cmp edx, eax
 L00574081:
  jne L005740a3
 L00574083:
  mov eax, dword ptr [ebp + nr2003::network::client_view_reset_00c72730+09bh]
 L00574089:
  mov ecx, dword ptr [ebx + 094h]
 L0057408f:
  cmp eax, ecx
 L00574091:
  jne L005740a3
 L00574093:
  mov ecx, dword ptr [ebp + nr2003::network::client_view_reset_00c72730+0a3h]
 L00574099:
  mov eax, dword ptr [ebx + 09ch]
 L0057409f:
  cmp ecx, eax
 L005740a1:
  je L005740c9
 L005740a3:
  mov eax, dword ptr [ebx + 094h]
 L005740a9:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+02h], 01h
 L005740b0:
  test eax, eax
 L005740b2:
  setne dl
 L005740b5:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+03h], dl
 L005740bb:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+04h], 00h
 L005740c2:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+05h], 00h
 L005740c9:
  lea edi, [ebp + nr2003::network::client_view_reset_00c72730+07h]
 L005740cf:
  mov ecx, 02bh
 L005740d4:
  mov esi, ebx
 L005740d6:
  rep movsd
 L005740d8:
  movsw
 L005740da:
  movsb
 L005740db:
  mov eax, dword ptr [ebx + 0a8h]
 L005740e1:
  push eax
 L005740e2:
  call nr2003::core::server_model_interface_00562f70
 L005740e7:
  mov edi, dword ptr [esp + 01ch]
 L005740eb:
  mov cl, byte ptr [ebx + 0ach]
 L005740f1:
  add esp, 04h
 L005740f4:
  cmp edi, 01h
 L005740f7:
  mov byte ptr [eax + 059bh], cl
 L005740fd:
  jle L005742b9
 L00574103:
  mov esi, dword ptr [ebx + 0a8h]
 L00574109:
  call nr2003::core::selected_server_model_0055ab00
 L0057410e:
  cmp esi, eax
 L00574110:
  jne L00574127
 L00574112:
  cmp edi, 04h
 L00574115:
  je L0057411c
 L00574117:
  cmp edi, 05h
 L0057411a:
  jne L00574127
 L0057411c:
  cmp dword ptr [esp + 010h], 03h
 L00574121:
  je L005742b9
 L00574127:
  push esi
 L00574128:
  call nr2003::core::server_model_interface_00562f70
 L0057412d:
  mov edx, dword ptr [eax]
 L0057412f:
  add esp, 04h
 L00574132:
  mov ecx, eax
 L00574134:
  call dword ptr [edx]
 L00574136:
  mov eax, dword ptr [ebx + 0a8h]
 L0057413c:
  push eax
 L0057413d:
  call nr2003::network::recorded_model_at_005aa360
 L00574142:
  mov edx, dword ptr [eax]
 L00574144:
  add esp, 04h
 L00574147:
  mov ecx, eax
 L00574149:
  call dword ptr [edx]
 L0057414b:
  mov eax, dword ptr [nr2003::core::game_background_context_00c08194]
 L00574150:
  push eax
 L00574151:
  call nr2003::network::context_mode_005c2d20
 L00574156:
  add esp, 04h
 L00574159:
  cmp eax, 01h
 L0057415c:
  je L005742b9
 L00574162:
  mov ecx, dword ptr [ebx + 0a8h]
 L00574168:
  push ecx
 L00574169:
  call nr2003::core::server_model_interface_00562f70
 L0057416e:
  mov ebx, dword ptr [ebx + 0a8h]
 L00574174:
  mov ecx, ebx
 L00574176:
  shl ecx, 04h
 L00574179:
  add ecx, ebx
 L0057417b:
  lea edx, [ecx + 2*ecx]
 L0057417e:
  shl edx, 02h
 L00574181:
  sub edx, ebx
 L00574183:
  lea ecx, [4*edx + nr2003::core::background_configuration_view_00c08874]
 L0057418a:
  push ecx
 L0057418b:
  jmp L005742aa
 L00574190:
  lea edi, [ebp + nr2003::network::client_view_reset_00c72730+07h]
 L00574196:
  mov ecx, 02bh
 L0057419b:
  mov esi, ebx
 L0057419d:
  rep movsd
 L0057419f:
  movsw
 L005741a1:
  movsb
 L005741a2:
  mov edx, dword ptr [ebx + 0a8h]
 L005741a8:
  push edx
 L005741a9:
  call nr2003::core::server_model_interface_00562f70
 L005741ae:
  mov esi, dword ptr [esp + 01ch]
 L005741b2:
  mov cl, byte ptr [ebx + 0ach]
 L005741b8:
  add esp, 04h
 L005741bb:
  cmp esi, 01h
 L005741be:
  mov byte ptr [eax + 059bh], cl
 L005741c4:
  jle L005741d5
 L005741c6:
  mov edx, dword ptr [ebx + 0a8h]
 L005741cc:
  push edx
 L005741cd:
  call nr2003::network::reset_client_model_005631c0
 L005741d2:
  add esp, 04h
 L005741d5:
  mov eax, dword ptr [ebx + 0a8h]
 L005741db:
  push eax
 L005741dc:
  call nr2003::network::reset_recorded_model_005aa3c0
 L005741e1:
  mov ecx, dword ptr [ebx + 094h]
 L005741e7:
  add esp, 04h
 L005741ea:
  test ecx, ecx
 L005741ec:
  setne cl
 L005741ef:
  cmp esi, 01h
 L005741f2:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+03h], cl
 L005741f8:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+02h], 01h
 L005741ff:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+04h], 00h
 L00574206:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+05h], 00h
 L0057420d:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730], 01h
 L00574214:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+01h], 01h
 L0057421b:
  jle L00574232
 L0057421d:
  mov edx, dword ptr [ebx + 0a8h]
 L00574223:
  push edx
 L00574224:
  call nr2003::core::server_model_interface_00562f70
 L00574229:
  mov edx, dword ptr [eax]
 L0057422b:
  add esp, 04h
 L0057422e:
  mov ecx, eax
 L00574230:
  call dword ptr [edx]
 L00574232:
  mov eax, dword ptr [ebx + 0a8h]
 L00574238:
  push eax
 L00574239:
  call nr2003::network::recorded_model_at_005aa360
 L0057423e:
  mov edx, dword ptr [eax]
 L00574240:
  add esp, 04h
 L00574243:
  mov ecx, eax
 L00574245:
  call dword ptr [edx]
 L00574247:
  mov eax, dword ptr [nr2003::core::game_background_context_00c08194]
 L0057424c:
  push eax
 L0057424d:
  call nr2003::network::valid_context_005c2cf0
 L00574252:
  add esp, 04h
 L00574255:
  test al, al
 L00574257:
  je L005742b9
 L00574259:
  mov ecx, dword ptr [nr2003::core::game_background_context_00c08194]
 L0057425f:
  push ecx
 L00574260:
  call nr2003::network::context_state_005c2d40
 L00574265:
  add esp, 04h
 L00574268:
  cmp eax, 02h
 L0057426b:
  jne L005742b9
 L0057426d:
  mov edx, dword ptr [nr2003::core::game_background_context_00c08194]
 L00574273:
  push edx
 L00574274:
  call nr2003::network::context_mode_005c2d20
 L00574279:
  add esp, 04h
 L0057427c:
  cmp eax, 01h
 L0057427f:
  je L005742b9
 L00574281:
  mov eax, dword ptr [ebx + 0a8h]
 L00574287:
  push eax
 L00574288:
  call nr2003::core::server_model_interface_00562f70
 L0057428d:
  mov ebx, dword ptr [ebx + 0a8h]
 L00574293:
  mov ecx, ebx
 L00574295:
  shl ecx, 04h
 L00574298:
  add ecx, ebx
 L0057429a:
  lea ecx, [ecx + 2*ecx]
 L0057429d:
  shl ecx, 02h
 L005742a0:
  sub ecx, ebx
 L005742a2:
  lea edx, [4*ecx + nr2003::core::background_configuration_view_00c08874]
 L005742a9:
  push edx
 L005742aa:
  add eax, 058eh
 L005742af:
  push eax
 L005742b0:
  push ebx
 L005742b1:
  call nr2003::core::copy_session_model_00433cb0
 L005742b6:
  add esp, 010h
 L005742b9:
  pop edi
 L005742ba:
  mov byte ptr [ebp + nr2003::network::client_view_reset_00c72730+06h], 00h
 L005742c1:
  pop esi
 L005742c2:
  pop ebp
 L005742c3:
  mov byte ptr [nr2003::network::client_view_first_flag_00c74dd0], 01h
 L005742ca:
  mov byte ptr [nr2003::network::client_view_second_flag_00c74e00], 01h
 L005742d1:
  pop ebx
 L005742d2:
  pop ecx
 L005742d3:
  ret
 }
}
}

// Main 00595190, 37 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) std::uint32_t __cdecl read_player_result_record_00595190(void*,void*) {
 __asm {
 L00595190:
  mov eax, dword ptr [esp + 08h]
 L00595194:
  mov ecx, dword ptr [esp + 04h]
 L00595198:
  push eax
 L00595199:
  push 0208h
 L0059519e:
  push 00h
 L005951a0:
  push 052455320h
 L005951a5:
  push ecx
 L005951a6:
  call nr::physics::rts_piff_read_chunk_1000d580
 L005951ab:
  add esp, 014h
 L005951ae:
  neg eax
 L005951b0:
  sbb eax, eax
 L005951b2:
  neg eax
 L005951b4:
  ret
 }
}
}

#pragma runtime_checks("", restore)
