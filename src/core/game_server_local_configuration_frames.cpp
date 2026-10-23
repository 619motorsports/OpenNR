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

// Main 0059CDD0, 111 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl publish_local_background_header_0059cdd0(void**,std::uint32_t*) {
 __asm {
 L0059cdd0:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00da9adc]
 L0059cdd6:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da9ad8]
 L0059cddb:
  mov dword ptr [nr2003::core::background_configuration_view_00da3854], ecx
 L0059cde1:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00da9ae4]
 L0059cde7:
  mov edx, dword ptr [nr2003::core::background_configuration_view_00da9ae0]
 L0059cded:
  mov dword ptr [nr2003::core::background_configuration_view_00da3850], eax
 L0059cdf2:
  lea eax, [8*ecx]
 L0059cdf9:
  mov dword ptr [nr2003::core::background_configuration_view_00da385c], ecx
 L0059cdff:
  sub eax, ecx
 L0059ce01:
  mov ecx, dword ptr [esp + 04h]
 L0059ce05:
  mov dword ptr [nr2003::core::background_configuration_view_00da3858], edx
 L0059ce0b:
  mov edx, dword ptr [esp + 08h]
 L0059ce0f:
  lea eax, [eax + 4*eax]
 L0059ce12:
  mov dword ptr [nr2003::core::background_configuration_view_00da3860], offset nr2003::core::background_configuration_view_00da9ae8
 L0059ce1c:
  mov dword ptr [nr2003::core::background_configuration_view_00da3864], offset nr2003::core::background_configuration_view_00da9b95
 L0059ce26:
  lea eax, [eax + 4*eax + nr2003::core::background_configuration_view_00da9b95]
 L0059ce2d:
  mov dword ptr [nr2003::core::background_configuration_view_00da3868], eax
 L0059ce32:
  mov dword ptr [ecx], offset nr2003::core::background_configuration_view_00da3850
 L0059ce38:
  mov dword ptr [edx], 01ch
 L0059ce3e:
  ret
 }
}
}

// Main 0059CE40, 57 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl publish_remote_background_payload_0059ce40(void**,std::uint32_t*) {
 __asm {
 L0059ce40:
  mov eax, dword ptr [esp + 04h]
 L0059ce44:
  mov dword ptr [eax], offset nr2003::core::background_configuration_view_00da9ad8
 L0059ce4a:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00da9adc]
 L0059ce4f:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00da9ae4]
 L0059ce55:
  mov edx, eax
 L0059ce57:
  shl edx, 06h
 L0059ce5a:
  add edx, eax
 L0059ce5c:
  lea eax, [8*ecx]
 L0059ce63:
  sub eax, ecx
 L0059ce65:
  lea eax, [eax + 4*eax]
 L0059ce68:
  lea eax, [eax + 4*eax]
 L0059ce6b:
  lea ecx, [eax + 8*edx + 0bdh]
 L0059ce72:
  mov edx, dword ptr [esp + 08h]
 L0059ce76:
  mov dword ptr [edx], ecx
 L0059ce78:
  ret
 }
}
}

// Main 004FA350, 86 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl receive_server_status_004fa350(std::uint8_t*,void*) {
 __asm {
 L004fa350:
  call nr2003::core::game_server_phase_00544e60
 L004fa355:
  cmp eax, 01h
 L004fa358:
  jne L004fa3a5
 L004fa35a:
  mov eax, dword ptr [esp + 04h]
 L004fa35e:
  push eax
 L004fa35f:
  call nr2003::network::context_index_005c2e10
 L004fa364:
  mov ecx, eax
 L004fa366:
  add esp, 04h
 L004fa369:
  shl ecx, 06h
 L004fa36c:
  sub ecx, eax
 L004fa36e:
  shl ecx, 02h
 L004fa371:
  sub ecx, eax
 L004fa373:
  mov edx, dword ptr [4*ecx + nr2003::core::game_server_records_00be11a7]
 L004fa37a:
  test byte ptr [edx + 01234h], 01h
 L004fa381:
  je L004fa3a5
 L004fa383:
  mov ecx, dword ptr [esp + 08h]
 L004fa387:
  lea eax, [esp + 04h]
 L004fa38b:
  push eax
 L004fa38c:
  mov dword ptr [esp + 08h], 01h
 L004fa394:
  mov edx, dword ptr [ecx + 010h]
 L004fa397:
  push edx
 L004fa398:
  call nr2003::core::apply_server_configuration_004f9780
 L004fa39d:
  add esp, 08h
 L004fa3a0:
  jmp nr2003::core::apply_received_server_configuration_004f9990
 L004fa3a5:
  ret
 }
}
}

// Main 004F9990, 31 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl apply_received_server_configuration_004f9990() {
 __asm {
 L004f9990:
  call nr2003::core::clear_server_model_preparation_004facb0
 L004f9995:
  push 02h
 L004f9997:
  call nr2003::core::set_game_server_phase_00544e70
 L004f999c:
  add esp, 04h
 L004f999f:
  mov ecx, offset nr2003::core::server_session_engine_00e0ba38
 L004f99a4:
  push offset nr2003::core::game_server_session_00bebd38
 L004f99a9:
  call nr2003::core::ServerSessionConfiguration::apply_005a3c00
 L004f99ae:
  ret
 }
}
}

// Main 004FACB0, 13 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void __cdecl clear_server_model_preparation_004facb0() {
 __asm {
 L004facb0:
  xor eax, eax
 L004facb2:
  mov dword ptr [nr2003::core::server_model_prepare_cursor_00b6e948], eax
 L004facb7:
  mov dword ptr [nr2003::core::server_model_prepare_delay_00b6e94c], eax
 L004facbc:
  ret
 }
}
}

// Main 00538B40, 6 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void* __cdecl background_model_interface_00538b40() {
 __asm {
 L00538b40:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00be0e48]
 L00538b45:
  ret
 }
}
}

// Main 00538B60, 6 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void* __cdecl background_auxiliary_interface_00538b60() {
 __asm {
 L00538b60:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00be0e60]
 L00538b65:
  ret
 }
}
}

// Main 00538B70, 14 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void* __cdecl background_named_interface_00538b70(std::uint32_t) {
 __asm {
 L00538b70:
  mov eax, dword ptr [esp + 04h]
 L00538b74:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00be0e50]
 L00538b7a:
  mov eax, dword ptr [ecx + 4*eax]
 L00538b7d:
  ret
 }
}
}

// Main 00538B80, 14 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void* __cdecl background_player_interface_00538b80(std::uint32_t) {
 __asm {
 L00538b80:
  mov eax, dword ptr [esp + 04h]
 L00538b84:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00be0e54]
 L00538b8a:
  mov eax, dword ptr [ecx + 4*eax]
 L00538b8d:
  ret
 }
}
}

// Main 00538B90, 14 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) void* __cdecl background_record_interface_00538b90(std::uint32_t) {
 __asm {
 L00538b90:
  mov eax, dword ptr [esp + 04h]
 L00538b94:
  mov ecx, dword ptr [nr2003::core::background_configuration_view_00be0e5c]
 L00538b9a:
  mov eax, dword ptr [ecx + 4*eax]
 L00538b9d:
  ret
 }
}
}

#pragma runtime_checks("", restore)
