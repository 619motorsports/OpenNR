#include "worker_channel_status.h"
#include "worker_backend_frames.h"
#include "worker_packet_protocol.h"
#include "worker_reference_lifetime.h"
#include "core/game_server_view_queries.h"
#include "core/game_server.h"
#include <windows.h>
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
using namespace nr2003::core;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 006234D0, 27 bytes; preserve published frames and native partial results.
__declspec(naked) std::uint32_t __cdecl worker_channels_enabled_006234d0() {
 __asm {
 loc_006234d0:
  call game_server_view_active_0061f420
 loc_006234d5:
  test al, al
 loc_006234d7:
  je loc_006234e8
 loc_006234d9:
  call worker_channel_remaining_006234f0
 loc_006234de:
  test eax, eax
 loc_006234e0:
  jle loc_006234e8
 loc_006234e2:
  mov eax, 01h
 loc_006234e7:
  ret
 loc_006234e8:
  xor eax, eax
 loc_006234ea:
  ret
 }
}
// Main 006234F0, 257 bytes; preserve published frames and native partial results.
__declspec(naked) std::uint32_t __cdecl worker_channel_remaining_006234f0() {
 __asm {
 loc_006234f0:
  push -01h
 loc_006234f2:
  push offset worker_exception_handler_006dba6e
 loc_006234f7:
  mov eax, dword ptr fs:[00h]
 loc_006234fd:
  push eax
 loc_006234fe:
  mov dword ptr fs:[00h], esp
 loc_00623505:
  sub esp, 08h
 loc_00623508:
  push ebp
 loc_00623509:
  push esi
 loc_0062350a:
  xor esi, esi
 loc_0062350c:
  push edi
 loc_0062350d:
  mov dword ptr [esp + 0ch], esi
 loc_00623511:
  mov ecx, dword ptr [worker_record_view_00f95228]
 loc_00623517:
  mov ebp, dword ptr [InterlockedDecrement]
 loc_0062351d:
  test ecx, ecx
 loc_0062351f:
  mov dword ptr [esp + 01ch], esi
 loc_00623523:
  je loc_006235bf
 loc_00623529:
  lea eax, [esp + 010h]
 loc_0062352d:
  push eax
 loc_0062352e:
  call acquire_worker_channel_00664af0
 loc_00623533:
  mov edi, dword ptr [eax]
 loc_00623535:
  test edi, edi
 loc_00623537:
  je loc_00623549
 loc_00623539:
  lea ecx, [edi + 04h]
 loc_0062353c:
  push ecx
 loc_0062353d:
  call dword ptr [InterlockedIncrement]
 loc_00623543:
  mov esi, edi
 loc_00623545:
  mov dword ptr [esp + 0ch], esi
 loc_00623549:
  mov eax, dword ptr [esp + 010h]
 loc_0062354d:
  push ebx
 loc_0062354e:
  test esi, esi
 loc_00623550:
  setne bl
 loc_00623553:
  test eax, eax
 loc_00623555:
  mov byte ptr [esp + 020h], 00h
 loc_0062355a:
  je loc_00623574
 loc_0062355c:
  mov edi, eax
 loc_0062355e:
  add eax, 04h
 loc_00623561:
  push eax
 loc_00623562:
  call ebp
 loc_00623564:
  test eax, eax
 loc_00623566:
  jg loc_00623574
 loc_00623568:
  test edi, edi
 loc_0062356a:
  je loc_00623574
 loc_0062356c:
  mov edx, dword ptr [edi]
 loc_0062356e:
  push 01h
 loc_00623570:
  mov ecx, edi
 loc_00623572:
  call dword ptr [edx]
 loc_00623574:
  test bl, bl
 loc_00623576:
  pop ebx
 loc_00623577:
  je loc_006235bf
 loc_00623579:
  mov ecx, esi
 loc_0062357b:
  call worker_channel_ready_00665820
 loc_00623580:
  test al, al
 loc_00623582:
  je loc_006235bf
 loc_00623584:
  mov ecx, esi
 loc_00623586:
  call worker_channel_time_left_00665880
 loc_0062358b:
  test esi, esi
 loc_0062358d:
  mov edi, eax
 loc_0062358f:
  mov dword ptr [esp + 01ch], 0ffffffffh
 loc_00623597:
  je loc_006235ab
 loc_00623599:
  lea eax, [esi + 04h]
 loc_0062359c:
  push eax
 loc_0062359d:
  call ebp
 loc_0062359f:
  test eax, eax
 loc_006235a1:
  jg loc_006235ab
 loc_006235a3:
  mov edx, dword ptr [esi]
 loc_006235a5:
  push 01h
 loc_006235a7:
  mov ecx, esi
 loc_006235a9:
  call dword ptr [edx]
 loc_006235ab:
  mov eax, edi
 loc_006235ad:
  pop edi
 loc_006235ae:
  pop esi
 loc_006235af:
  pop ebp
 loc_006235b0:
  mov ecx, dword ptr [esp + 08h]
 loc_006235b4:
  mov dword ptr fs:[00h], ecx
 loc_006235bb:
  add esp, 014h
 loc_006235be:
  ret
 loc_006235bf:
  test esi, esi
 loc_006235c1:
  mov dword ptr [esp + 01ch], 0ffffffffh
 loc_006235c9:
  je loc_006235dd
 loc_006235cb:
  lea eax, [esi + 04h]
 loc_006235ce:
  push eax
 loc_006235cf:
  call ebp
 loc_006235d1:
  test eax, eax
 loc_006235d3:
  jg loc_006235dd
 loc_006235d5:
  mov edx, dword ptr [esi]
 loc_006235d7:
  push 01h
 loc_006235d9:
  mov ecx, esi
 loc_006235db:
  call dword ptr [edx]
 loc_006235dd:
  mov ecx, dword ptr [esp + 014h]
 loc_006235e1:
  pop edi
 loc_006235e2:
  pop esi
 loc_006235e3:
  xor eax, eax
 loc_006235e5:
  pop ebp
 loc_006235e6:
  mov dword ptr fs:[00h], ecx
 loc_006235ed:
  add esp, 014h
 loc_006235f0:
  ret
 }
}
// Main 00665820, 41 bytes; preserve published frames and native partial results.
__declspec(naked) std::uint32_t __fastcall worker_channel_ready_00665820(void*,void*) {
 __asm {
 loc_00665820:
  mov eax, dword ptr [ecx + 010h]
 loc_00665823:
  mov dl, byte ptr [eax + 018h]
 loc_00665826:
  test dl, dl
 loc_00665828:
  je loc_00665846
 loc_0066582a:
  mov edx, dword ptr [ecx + 08h]
 loc_0066582d:
  mov al, byte ptr [edx + 018h]
 loc_00665830:
  test al, al
 loc_00665832:
  je loc_00665846
 loc_00665834:
  add ecx, 018h
 loc_00665837:
  call worker_channel_ready_byte_006a0690
 loc_0066583c:
  test al, al
 loc_0066583e:
  je loc_00665846
 loc_00665840:
  mov eax, 01h
 loc_00665845:
  ret
 loc_00665846:
  xor eax, eax
 loc_00665848:
  ret
 }
}
// Main 00665880, 50 bytes; preserve published frames and native partial results.
__declspec(naked) std::uint32_t __fastcall worker_channel_time_left_00665880(void*,void*) {
 __asm {
 loc_00665880:
  push edi
 loc_00665881:
  push 00h
 loc_00665883:
  mov edi, ecx
 loc_00665885:
  call worker_channel_expired_relative_006657e0
 loc_0066588a:
  test al, al
 loc_0066588c:
  je loc_00665892
 loc_0066588e:
  xor eax, eax
 loc_00665890:
  pop edi
 loc_00665891:
  ret
 loc_00665892:
  mov eax, dword ptr [edi + 08h]
 loc_00665895:
  push esi
 loc_00665896:
  push 00h
 loc_00665898:
  mov esi, dword ptr [eax + 014h]
 loc_0066589b:
  call worker_clock_006c5825
 loc_006658a0:
  mov edx, dword ptr [edi + 01c0h]
 loc_006658a6:
  add esp, 04h
 loc_006658a9:
  sub esi, edx
 loc_006658ab:
  sub esi, eax
 loc_006658ad:
  mov eax, esi
 loc_006658af:
  pop esi
 loc_006658b0:
  pop edi
 loc_006658b1:
  ret
 }
}
// Main 006657E0, 26 bytes; preserve published frames and native partial results.
__declspec(naked) std::uint32_t __fastcall worker_channel_expired_relative_006657e0(void*,void*,std::uint32_t) {
 __asm {
 loc_006657e0:
  mov edx, dword ptr [esp + 04h]
 loc_006657e4:
  mov eax, ecx
 loc_006657e6:
  mov ecx, dword ptr [eax + 08h]
 loc_006657e9:
  mov eax, dword ptr [eax + 01c0h]
 loc_006657ef:
  add eax, edx
 loc_006657f1:
  mov dword ptr [esp + 04h], eax
 loc_006657f5:
  jmp lower_protocol_0065f430
 }
}
// Main 006A0690, 7 bytes; preserve published frames and native partial results.
__declspec(naked) std::uint8_t __fastcall worker_channel_ready_byte_006a0690(void*,void*) {
 __asm {
 loc_006a0690:
  mov al, byte ptr [ecx + 01a0h]
 loc_006a0696:
  ret
 }
}
// Main 0065F430, 48 bytes; preserve published frames and native partial results.
__declspec(naked) std::uint32_t __fastcall lower_protocol_0065f430(void*,void*,std::uint32_t) {
 __asm {
 loc_0065f430:
  push esi
 loc_0065f431:
  mov esi, ecx
 loc_0065f433:
  mov al, byte ptr [esi + 018h]
 loc_0065f436:
  test al, al
 loc_0065f438:
  jne loc_0065f440
 loc_0065f43a:
  mov al, 01h
 loc_0065f43c:
  pop esi
 loc_0065f43d:
  ret 04h
 loc_0065f440:
  push 00h
 loc_0065f442:
  call worker_clock_006c5825
 loc_0065f447:
  mov ecx, dword ptr [esp + 0ch]
 loc_0065f44b:
  mov edx, dword ptr [esi + 014h]
 loc_0065f44e:
  add eax, ecx
 loc_0065f450:
  add esp, 04h
 loc_0065f453:
  xor ecx, ecx
 loc_0065f455:
  cmp edx, eax
 loc_0065f457:
  setle cl
 loc_0065f45a:
  mov al, cl
 loc_0065f45c:
  pop esi
 loc_0065f45d:
  ret 04h
 }
}
}
#pragma runtime_checks("", restore)
