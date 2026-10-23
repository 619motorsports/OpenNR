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

// Main 00411960, 5 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) char* __cdecl player_profile_name_jump_00411960() {
 __asm {
 L00411960:
  jmp nr2003::core::player_profile_name_00445ed0
 }
}
}

// Main 00445ED0, 14 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) char* __cdecl player_profile_name_00445ed0() {
 __asm {
 L00445ed0:
  push offset nr2003::core::player_first_name_00897f3c
 L00445ed5:
  call nr2003::core::query_player_profile_name_00445e50
 L00445eda:
  add esp, 04h
 L00445edd:
  ret
 }
}
}

// Main 00445E50, 52 bytes; retain native public and callback homes.
namespace nr2003::core {
__declspec(naked) char* __cdecl query_player_profile_name_00445e50(void*) {
 __asm {
 L00445e50:
  mov eax, dword ptr [esp + 04h]
 L00445e54:
  test eax, eax
 L00445e56:
  jne L00445e5e
 L00445e58:
  mov byte ptr [nr2003::core::background_configuration_view_00897f70], al
 L00445e5d:
  ret
 L00445e5e:
  lea ecx, [eax + 010h]
 L00445e61:
  push ecx
 L00445e62:
  push eax
 L00445e63:
  push 0405h
 L00445e68:
  push offset nr2003::core::background_configuration_view_00897f70
 L00445e6d:
  call nr2003::core::format_player_directory_00445a80
 L00445e72:
  mov al, byte ptr [nr2003::core::background_configuration_view_00897f70]
 L00445e77:
  add esp, 010h
 L00445e7a:
  neg al
 L00445e7c:
  sbb eax, eax
 L00445e7e:
  and eax, offset nr2003::core::background_configuration_view_00897f70
 L00445e83:
  ret
 }
}
}

#pragma runtime_checks("", restore)
