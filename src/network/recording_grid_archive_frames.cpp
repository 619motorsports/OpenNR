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

// Main 00544670, 89 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) std::uint32_t __fastcall read_recorded_grid_00544670(void*,void*,void*) {
 __asm {
 L00544670:
  sub esp, 0ch
 L00544673:
  push esi
 L00544674:
  mov esi, ecx
 L00544676:
  call nr2003::core::in_background_005f8870
 L0054467b:
  test al, al
 L0054467d:
  je L005446ad
 L0054467f:
  mov eax, dword ptr [esp + 014h]
 L00544683:
  lea ecx, [esp + 08h]
 L00544687:
  lea edx, [esp + 04h]
 L0054468b:
  push ecx
 L0054468c:
  push edx
 L0054468d:
  push offset nr2003::network::read_recorded_grid_action_005446d0
 L00544692:
  mov dword ptr [esp + 018h], esi
 L00544696:
  mov dword ptr [esp + 014h], eax
 L0054469a:
  call nr2003::core::request_foreground_action_005f79a0
 L0054469f:
  mov eax, dword ptr [esp + 010h]
 L005446a3:
  add esp, 0ch
 L005446a6:
  pop esi
 L005446a7:
  add esp, 0ch
 L005446aa:
  ret 04h
 L005446ad:
  lea eax, [esp + 014h]
 L005446b1:
  lea ecx, [esp + 04h]
 L005446b5:
  push eax
 L005446b6:
  push ecx
 L005446b7:
  mov ecx, esi
 L005446b9:
  call nr2003::network::read_recorded_grid_body_005445e0
 L005446be:
  mov eax, dword ptr [esp + 04h]
 L005446c2:
  pop esi
 L005446c3:
  add esp, 0ch
 L005446c6:
  ret 04h
 }
}
}

// Main 005446D0, 21 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void __cdecl read_recorded_grid_action_005446d0(void*,void*) {
 __asm {
 L005446d0:
  mov eax, dword ptr [esp + 08h]
 L005446d4:
  mov edx, dword ptr [esp + 04h]
 L005446d8:
  mov ecx, dword ptr [eax]
 L005446da:
  push ecx
 L005446db:
  mov ecx, dword ptr [eax + 04h]
 L005446de:
  push edx
 L005446df:
  call nr2003::network::read_recorded_grid_body_005445e0
 L005446e4:
  ret
 }
}
}

// Main 005445E0, 129 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) void __fastcall read_recorded_grid_body_005445e0(void*,void*,void*,void*) {
 __asm {
 L005445e0:
  sub esp, 0ch
 L005445e3:
  push esi
 L005445e4:
  push edi
 L005445e5:
  mov esi, ecx
 L005445e7:
  call nr2003::network::RecordedGridView::reset_00544240
 L005445ec:
  mov edi, dword ptr [esp + 01ch]
 L005445f0:
  lea ecx, [esp + 0ch]
 L005445f4:
  lea edx, [esp + 010h]
 L005445f8:
  mov eax, dword ptr [edi]
 L005445fa:
  push eax
 L005445fb:
  push ecx
 L005445fc:
  lea eax, [esp + 010h]
 L00544600:
  push edx
 L00544601:
  push eax
 L00544602:
  call nr::physics::rts_piff_peek_1000d4c0
 L00544607:
  add esp, 010h
 L0054460a:
  test eax, eax
 L0054460c:
  je L0054464f
 L0054460e:
  cmp dword ptr [esp + 08h], 04c505442h
 L00544616:
  jne L0054464f
 L00544618:
  mov ecx, esi
 L0054461a:
  call nr2003::network::RecordedGridView::clear_00543410
 L0054461f:
  mov ecx, dword ptr [edi]
 L00544621:
  push ecx
 L00544622:
  push 01h
 L00544624:
  push offset nr2003::core::background_configuration_view_0074c85c
 L00544629:
  push esi
 L0054462a:
  call nr::physics::rts_piff_parse_1000d630
 L0054462f:
  add esp, 010h
 L00544632:
  test eax, eax
 L00544634:
  je L0054464f
 L00544636:
  mov ecx, esi
 L00544638:
  call nr2003::network::RecordedGridView::recompute_005442c0
 L0054463d:
  mov edx, dword ptr [esp + 018h]
 L00544641:
  pop edi
 L00544642:
  pop esi
 L00544643:
  mov dword ptr [edx], 01h
 L00544649:
  add esp, 0ch
 L0054464c:
  ret 08h
 L0054464f:
  mov eax, dword ptr [esp + 018h]
 L00544653:
  pop edi
 L00544654:
  pop esi
 L00544655:
  mov dword ptr [eax], 00h
 L0054465b:
  add esp, 0ch
 L0054465e:
  ret 08h
 }
}
}

// Main 00544790, 30 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) std::uint32_t __cdecl read_recorded_grid_chunk_00544790(void*,std::uint32_t,std::uint32_t,std::int32_t,void*) {
 __asm {
 L00544790:
  mov eax, dword ptr [esp + 014h]
 L00544794:
  mov ecx, dword ptr [esp + 010h]
 L00544798:
  mov edx, dword ptr [esp + 0ch]
 L0054479c:
  push eax
 L0054479d:
  mov eax, dword ptr [esp + 0ch]
 L005447a1:
  push ecx
 L005447a2:
  mov ecx, dword ptr [esp + 0ch]
 L005447a6:
  push edx
 L005447a7:
  push eax
 L005447a8:
  call nr2003::network::read_recorded_grid_chunk_body_005446f0
 L005447ad:
  ret
 }
}
}

// Main 005446F0, 158 bytes; retain native public and callback homes.
namespace nr2003::network {
__declspec(naked) std::uint32_t __fastcall read_recorded_grid_chunk_body_005446f0(void*,void*,std::uint32_t,std::uint32_t,std::int32_t,void*) {
 __asm {
 L005446f0:
  push ebx
 L005446f1:
  mov ebx, dword ptr [esp + 014h]
 L005446f5:
  push esi
 L005446f6:
  push edi
 L005446f7:
  mov esi, ecx
 L005446f9:
  lea eax, [esp + 018h]
 L005446fd:
  push ebx
 L005446fe:
  lea ecx, [esp + 018h]
 L00544702:
  mov edi, dword ptr [esi + 04h]
 L00544705:
  push eax
 L00544706:
  lea edx, [esp + 018h]
 L0054470a:
  push ecx
 L0054470b:
  push edx
 L0054470c:
  shl edi, 02h
 L0054470f:
  call nr::physics::rts_piff_header_1000d530
 L00544714:
  add esp, 010h
 L00544717:
  test eax, eax
 L00544719:
  je L00544786
 L0054471b:
  lea eax, [esp + 01ch]
 L0054471f:
  push eax
 L00544720:
  push ebx
 L00544721:
  call nr::physics::rts_file_read_int32_10006780
 L00544726:
  add esp, 08h
 L00544729:
  test eax, eax
 L0054472b:
  je L00544786
 L0054472d:
  mov eax, dword ptr [esp + 018h]
 L00544731:
  mov ecx, dword ptr [esp + 01ch]
 L00544735:
  mov edx, dword ptr [esi]
 L00544737:
  sub eax, 04h
 L0054473a:
  cmp ecx, edx
 L0054473c:
  mov dword ptr [esp + 018h], eax
 L00544740:
  jge L00544786
 L00544742:
  cmp eax, edi
 L00544744:
  jl L00544748
 L00544746:
  mov eax, edi
 L00544748:
  mov edx, dword ptr [esi + 04h]
 L0054474b:
  push eax
 L0054474c:
  imul edx, ecx
 L0054474f:
  mov eax, dword ptr [esi + 0ch]
 L00544752:
  lea ecx, [eax + 4*edx]
 L00544755:
  push ecx
 L00544756:
  push ebx
 L00544757:
  call nr2003::core::file_read_exact_005cfdb6
 L0054475c:
  add esp, 0ch
 L0054475f:
  test eax, eax
 L00544761:
  je L00544786
 L00544763:
  mov eax, dword ptr [esp + 018h]
 L00544767:
  cmp eax, edi
 L00544769:
  jle L0054477b
 L0054476b:
  sub eax, edi
 L0054476d:
  push eax
 L0054476e:
  push ebx
 L0054476f:
  call nr::physics::rts_file_seek_current_10006800
 L00544774:
  add esp, 08h
 L00544777:
  test eax, eax
 L00544779:
  je L00544786
 L0054477b:
  pop edi
 L0054477c:
  pop esi
 L0054477d:
  mov eax, 01h
 L00544782:
  pop ebx
 L00544783:
  ret 010h
 L00544786:
  pop edi
 L00544787:
  pop esi
 L00544788:
  xor eax, eax
 L0054478a:
  pop ebx
 L0054478b:
  ret 010h
 }
}
}

#pragma runtime_checks("", restore)
