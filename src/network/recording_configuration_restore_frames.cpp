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

// Main 005631C0, 164 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void __cdecl reset_client_model_005631c0(std::uint32_t) {
 __asm {
 L005631c0:
  push ebx
 L005631c1:
  push esi
 L005631c2:
  push edi
 L005631c3:
  mov edi, dword ptr [esp + 010h]
 L005631c7:
  push edi
 L005631c8:
  call nr2003::core::server_model_interface_00562f70
 L005631cd:
  mov ecx, dword ptr [eax + 04h]
 L005631d0:
  add esp, 04h
 L005631d3:
  test ecx, ecx
 L005631d5:
  je L005631e0
 L005631d7:
  push eax
 L005631d8:
  call nr2003::network::unlink_client_model_00563730
 L005631dd:
  add esp, 04h
 L005631e0:
  lea eax, [edi + 2*edi]
 L005631e3:
  push 01h
 L005631e5:
  shl eax, 03h
 L005631e8:
  sub eax, edi
 L005631ea:
  lea eax, [eax + 2*eax]
 L005631ed:
  lea eax, [edi + 2*eax]
 L005631f0:
  lea esi, [eax + 4*eax]
 L005631f3:
  shl esi, 03h
 L005631f6:
  lea ebx, [esi + nr2003::core::server_model_interfaces_00c12030]
 L005631fc:
  mov byte ptr [esi + nr2003::network::client_model_view_00c125ca], 01h
 L00563203:
  push ebx
 L00563204:
  call nr2003::network::reset_model_packet_00563080
 L00563209:
  lea edx, [esi + nr2003::core::server_model_interfaces_00c12030+0120bh]
 L0056320f:
  xor ecx, ecx
 L00563211:
  add esp, 08h
 L00563214:
  xor eax, eax
 L00563216:
  mov dword ptr [edx], ecx
 L00563218:
  mov dword ptr [edx + 04h], ecx
 L0056321b:
  mov dword ptr [edx + 08h], ecx
 L0056321e:
  mov dword ptr [edx + 0ch], ecx
 L00563221:
  lea ecx, [esi + nr2003::core::server_model_interfaces_00c12030+011fbh]
 L00563227:
  mov edx, 03f800000h
 L0056322c:
  mov dword ptr [ecx], eax
 L0056322e:
  mov dword ptr [ecx + 04h], eax
 L00563231:
  mov dword ptr [ecx + 08h], eax
 L00563234:
  mov dword ptr [ecx + 0ch], eax
 L00563237:
  lea eax, [esi + nr2003::core::server_model_interfaces_00c12030+0122bh]
 L0056323d:
  mov ecx, 04h
 L00563242:
  mov dword ptr [eax - 010h], edx
 L00563245:
  mov dword ptr [eax], 00h
 L0056324b:
  add eax, 04h
 L0056324e:
  dec ecx
 L0056324f:
  jne L00563242
 L00563251:
  push edi
 L00563252:
  call nr2003::network::reset_background_model_interfaces_005392c0
 L00563257:
  push ebx
 L00563258:
  call nr2003::network::clear_recorded_references_005632f0
 L0056325d:
  add esp, 08h
 L00563260:
  pop edi
 L00563261:
  pop esi
 L00563262:
  pop ebx
 L00563263:
  ret
 }
}
}

// Main 005AA360, 29 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void* __cdecl recorded_model_at_005aa360(std::uint32_t) {
 __asm {
 L005aa360:
  mov ecx, dword ptr [esp + 04h]
 L005aa364:
  lea eax, [ecx + 2*ecx]
 L005aa367:
  shl eax, 03h
 L005aa36a:
  sub eax, ecx
 L005aa36c:
  lea eax, [eax + 2*eax]
 L005aa36f:
  lea eax, [ecx + 2*eax]
 L005aa372:
  lea ecx, [eax + 4*eax]
 L005aa375:
  lea eax, [8*ecx + nr2003::network::recording_models_00e0c238]
 L005aa37c:
  ret
 }
}
}

// Main 005AA3C0, 82 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void __cdecl reset_recorded_model_005aa3c0(std::uint32_t) {
 __asm {
 L005aa3c0:
  push esi
 L005aa3c1:
  mov esi, dword ptr [esp + 08h]
 L005aa3c5:
  push esi
 L005aa3c6:
  call nr2003::network::recorded_model_at_005aa360
 L005aa3cb:
  mov ecx, dword ptr [eax + 04h]
 L005aa3ce:
  add esp, 04h
 L005aa3d1:
  test ecx, ecx
 L005aa3d3:
  je L005aa3de
 L005aa3d5:
  push eax
 L005aa3d6:
  call nr2003::network::unlink_recorded_model_005aa570
 L005aa3db:
  add esp, 04h
 L005aa3de:
  lea eax, [esi + 2*esi]
 L005aa3e1:
  push 01h
 L005aa3e3:
  shl eax, 03h
 L005aa3e6:
  sub eax, esi
 L005aa3e8:
  lea eax, [eax + 2*eax]
 L005aa3eb:
  lea eax, [esi + 2*eax]
 L005aa3ee:
  lea eax, [eax + 4*eax]
 L005aa3f1:
  shl eax, 03h
 L005aa3f4:
  lea esi, [eax + nr2003::network::recording_models_00e0c238]
 L005aa3fa:
  mov byte ptr [eax + nr2003::network::client_remote_model_view_00e0c7d2], 01h
 L005aa401:
  push esi
 L005aa402:
  call nr2003::network::reset_model_packet_00563080
 L005aa407:
  push esi
 L005aa408:
  call nr2003::network::clear_recorded_references_005632f0
 L005aa40d:
  add esp, 0ch
 L005aa410:
  pop esi
 L005aa411:
  ret
 }
}
}

// Main 00563730, 169 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void __cdecl unlink_client_model_00563730(void*) {
 __asm {
 L00563730:
  mov ecx, dword ptr [esp + 04h]
 L00563734:
  mov eax, dword ptr [ecx + 04h]
 L00563737:
  test eax, eax
 L00563739:
  je L00563740
 L0056373b:
  lea edx, [eax - 04h]
 L0056373e:
  jmp L00563742
 L00563740:
  xor edx, edx
 L00563742:
  cmp edx, ecx
 L00563744:
  jne L00563752
 L00563746:
  mov dword ptr [nr2003::core::background_configuration_view_00c08768], 00h
 L00563750:
  jmp L005637be
 L00563752:
  cmp ecx, dword ptr [nr2003::core::background_configuration_view_00c08768]
 L00563758:
  jne L00563772
 L0056375a:
  test eax, eax
 L0056375c:
  je L00563768
 L0056375e:
  add eax, -04h
 L00563761:
  mov dword ptr [nr2003::core::background_configuration_view_00c08768], eax
 L00563766:
  jmp L00563772
 L00563768:
  mov dword ptr [nr2003::core::background_configuration_view_00c08768], 00h
 L00563772:
  mov eax, dword ptr [ecx + 08h]
 L00563775:
  test eax, eax
 L00563777:
  je L00563785
 L00563779:
  add eax, -04h
 L0056377c:
  test eax, eax
 L0056377e:
  je L00563785
 L00563780:
  lea edx, [eax + 04h]
 L00563783:
  jmp L00563787
 L00563785:
  xor edx, edx
 L00563787:
  mov eax, dword ptr [ecx + 04h]
 L0056378a:
  test eax, eax
 L0056378c:
  je L00563793
 L0056378e:
  add eax, -04h
 L00563791:
  jmp L00563795
 L00563793:
  xor eax, eax
 L00563795:
  mov dword ptr [eax + 08h], edx
 L00563798:
  mov eax, dword ptr [ecx + 04h]
 L0056379b:
  test eax, eax
 L0056379d:
  je L005637ab
 L0056379f:
  add eax, -04h
 L005637a2:
  test eax, eax
 L005637a4:
  je L005637ab
 L005637a6:
  lea edx, [eax + 04h]
 L005637a9:
  jmp L005637ad
 L005637ab:
  xor edx, edx
 L005637ad:
  mov eax, dword ptr [ecx + 08h]
 L005637b0:
  test eax, eax
 L005637b2:
  je L005637b9
 L005637b4:
  add eax, -04h
 L005637b7:
  jmp L005637bb
 L005637b9:
  xor eax, eax
 L005637bb:
  mov dword ptr [eax + 04h], edx
 L005637be:
  mov eax, dword ptr [nr2003::core::background_configuration_view_00c0876c]
 L005637c3:
  mov dword ptr [esp + 04h], ecx
 L005637c7:
  dec eax
 L005637c8:
  mov dword ptr [nr2003::core::background_configuration_view_00c0876c], eax
 L005637cd:
  mov dword ptr [ecx + 04h], 00h
 L005637d4:
  jmp nr2003::network::clear_recorded_references_005632f0
 }
}
}

// Main 00563080, 123 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void __cdecl reset_model_packet_00563080(void*,std::uint32_t) {
 __asm {
 L00563080:
  mov al, byte ptr [esp + 08h]
 L00563084:
  push esi
 L00563085:
  mov esi, dword ptr [esp + 08h]
 L00563089:
  test al, al
 L0056308b:
  je L005630ac
 L0056308d:
  push 01h
 L0056308f:
  push esi
 L00563090:
  call nr2003::network::set_model_reference_00563070
 L00563095:
  push esi
 L00563096:
  call nr2003::core::server_model_packet_00592db0
 L0056309b:
  mov ecx, dword ptr [esi + 05b2h]
 L005630a1:
  add esp, 0ch
 L005630a4:
  push ecx
 L005630a5:
  mov ecx, eax
 L005630a7:
  call nr2003::core::ServerSessionPacket::construct_0054b3c0
 L005630ac:
  push edi
 L005630ad:
  mov edi, dword ptr [esi + 05b2h]
 L005630b3:
  mov dword ptr [esi + 0148fh], 00h
 L005630bd:
  mov dword ptr [esi + 01487h], 00h
 L005630c7:
  mov dword ptr [esi + 0148bh], 00h
 L005630d1:
  call nr2003::core::selected_server_model_0055ab00
 L005630d6:
  cmp edi, eax
 L005630d8:
  pop edi
 L005630d9:
  jne L005630f9
 L005630db:
  mov eax, dword ptr [nr2003::network::model_render_packet_00c7e75c]
 L005630e0:
  test eax, eax
 L005630e2:
  je L005630f9
 L005630e4:
  push 01h
 L005630e6:
  push eax
 L005630e7:
  push esi
 L005630e8:
  call nr2003::core::server_model_packet_00592db0
 L005630ed:
  add esp, 04h
 L005630f0:
  push eax
 L005630f1:
  call nr2003::core::write_session_model_packet_0054b0d0
 L005630f6:
  add esp, 0ch
 L005630f9:
  pop esi
 L005630fa:
  ret
 }
}
}

// Main 005392C0, 189 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void __cdecl reset_background_model_interfaces_005392c0(std::uint32_t) {
 __asm {
 L005392c0:
  call nr2003::core::game_background_phase_0055a5a0
 L005392c5:
  cmp eax, 04h
 L005392c8:
  jne L0053937c
 L005392ce:
  push esi
 L005392cf:
  push edi
 L005392d0:
  call nr2003::core::background_first_object_00538b00
 L005392d5:
  mov esi, dword ptr [esp + 0ch]
 L005392d9:
  mov edx, dword ptr [eax]
 L005392db:
  push esi
 L005392dc:
  mov ecx, eax
 L005392de:
  call dword ptr [edx + 014h]
 L005392e1:
  call nr2003::core::background_second_object_00538b10
 L005392e6:
  mov edx, dword ptr [eax]
 L005392e8:
  push esi
 L005392e9:
  mov ecx, eax
 L005392eb:
  call dword ptr [edx + 014h]
 L005392ee:
  call nr2003::network::client_race_interface_00538b30
 L005392f3:
  mov edx, dword ptr [eax]
 L005392f5:
  push esi
 L005392f6:
  mov ecx, eax
 L005392f8:
  call dword ptr [edx + 014h]
 L005392fb:
  call nr2003::core::background_model_interface_00538b40
 L00539300:
  mov edx, dword ptr [eax]
 L00539302:
  push esi
 L00539303:
  mov ecx, eax
 L00539305:
  call dword ptr [edx + 014h]
 L00539308:
  call nr2003::core::server_background_interface_00538b20
 L0053930d:
  mov edx, dword ptr [eax]
 L0053930f:
  push esi
 L00539310:
  mov ecx, eax
 L00539312:
  call dword ptr [edx + 014h]
 L00539315:
  call nr2003::network::record_controller_receiver_00538b50
 L0053931a:
  mov edx, dword ptr [eax]
 L0053931c:
  push esi
 L0053931d:
  mov ecx, eax
 L0053931f:
  call dword ptr [edx + 014h]
 L00539322:
  call nr2003::core::background_auxiliary_interface_00538b60
 L00539327:
  mov edx, dword ptr [eax]
 L00539329:
  push esi
 L0053932a:
  mov ecx, eax
 L0053932c:
  call dword ptr [edx + 014h]
 L0053932f:
  xor edi, edi
 L00539331:
  push edi
 L00539332:
  call nr2003::core::background_player_interface_00538b80
 L00539337:
  mov edx, dword ptr [eax]
 L00539339:
  add esp, 04h
 L0053933c:
  mov ecx, eax
 L0053933e:
  push esi
 L0053933f:
  call dword ptr [edx + 014h]
 L00539342:
  inc edi
 L00539343:
  cmp edi, 02h
 L00539346:
  jl L00539331
 L00539348:
  xor edi, edi
 L0053934a:
  push edi
 L0053934b:
  call nr2003::core::background_named_interface_00538b70
 L00539350:
  mov edx, dword ptr [eax]
 L00539352:
  add esp, 04h
 L00539355:
  mov ecx, eax
 L00539357:
  push esi
 L00539358:
  call dword ptr [edx + 014h]
 L0053935b:
  inc edi
 L0053935c:
  cmp edi, 02h
 L0053935f:
  jl L0053934a
 L00539361:
  xor edi, edi
 L00539363:
  push edi
 L00539364:
  call nr2003::core::background_record_interface_00538b90
 L00539369:
  mov edx, dword ptr [eax]
 L0053936b:
  add esp, 04h
 L0053936e:
  mov ecx, eax
 L00539370:
  push esi
 L00539371:
  call dword ptr [edx + 014h]
 L00539374:
  inc edi
 L00539375:
  cmp edi, 01ah
 L00539378:
  jl L00539363
 L0053937a:
  pop edi
 L0053937b:
  pop esi
 L0053937c:
  ret
 }
}
}

// Main 00563070, 15 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void* __cdecl set_model_reference_00563070(void*) {
 __asm {
 L00563070:
  mov eax, dword ptr [esp + 04h]
 L00563074:
  mov dword ptr [eax + 015b4h], 00h
 L0056307e:
  ret
 }
}
}

#pragma runtime_checks("", restore)
