#include "rts_piff_read_chunk.h"
#include "rts_startup_providers.h"
#pragma runtime_checks("", off)
namespace nr::physics {
// rts.dll 1000D580, 166 bytes. Keep pending size and original public outputs.
__declspec(naked) std::uint32_t __cdecl rts_piff_read_chunk_1000d580(void*,std::uint32_t,std::uint32_t,std::int32_t,void*) {
 __asm {
 L1000d580:
  sub esp, 08h
 L1000d583:
  lea eax, [esp + 01ch]
 L1000d587:
  _emit 08dh
  _emit 04ch
  _emit 024h
  _emit 000h
 L1000d58b:
  lea edx, [esp + 04h]
 L1000d58f:
  push esi
 L1000d590:
  mov esi, dword ptr [esp + 020h]
 L1000d594:
  push esi
 L1000d595:
  push eax
 L1000d596:
  push ecx
 L1000d597:
  push edx
 L1000d598:
  call rts_piff_peek_1000d4c0
 L1000d59d:
  add esp, 010h
 L1000d5a0:
  cmp eax, 01h
 L1000d5a3:
  jne L1000d61f
 L1000d5a5:
  mov eax, dword ptr [esp + 08h]
 L1000d5a9:
  mov ecx, dword ptr [esp + 014h]
 L1000d5ad:
  cmp eax, ecx
 L1000d5af:
  jne L1000d61f
 L1000d5b1:
  mov ecx, dword ptr [esp + 04h]
 L1000d5b5:
  mov eax, dword ptr [esp + 018h]
 L1000d5b9:
  cmp ecx, eax
 L1000d5bb:
  jne L1000d61f
 L1000d5bd:
  mov edx, dword ptr [esp + 020h]
 L1000d5c1:
  mov eax, dword ptr [esp + 01ch]
 L1000d5c5:
  cmp edx, eax
 L1000d5c7:
  jne L1000d61f
 L1000d5c9:
  lea eax, [esp + 020h]
 L1000d5cd:
  push esi
 L1000d5ce:
  lea ecx, [esp + 08h]
 L1000d5d2:
  push eax
 L1000d5d3:
  lea edx, [esp + 010h]
 L1000d5d7:
  push ecx
 L1000d5d8:
  push edx
 L1000d5d9:
  call rts_piff_header_1000d530
 L1000d5de:
  mov eax, dword ptr [esp + 030h]
 L1000d5e2:
  mov ecx, dword ptr [esp + 020h]
 L1000d5e6:
  push eax
 L1000d5e7:
  push ecx
 L1000d5e8:
  push esi
 L1000d5e9:
  call rts_profile_read_file_10006680
 L1000d5ee:
  add esp, 01ch
 L1000d5f1:
  cmp eax, 01h
 L1000d5f4:
  jne L1000d61f
 L1000d5f6:
  mov eax, dword ptr [esp + 020h]
 L1000d5fa:
  and eax, 03h
 L1000d5fd:
  je L1000d615
 L1000d5ff:
  mov edx, 04h
 L1000d604:
  sub edx, eax
 L1000d606:
  push edx
 L1000d607:
  push esi
 L1000d608:
  call rts_file_seek_current_10006800
 L1000d60d:
  add esp, 08h
 L1000d610:
  cmp eax, 01h
 L1000d613:
  jne L1000d61f
 L1000d615:
  mov eax, 01h
 L1000d61a:
  pop esi
 L1000d61b:
  add esp, 08h
 L1000d61e:
  ret
 L1000d61f:
  xor eax, eax
 L1000d621:
  pop esi
 L1000d622:
  add esp, 08h
 L1000d625:
  ret
 }
}
}
#pragma runtime_checks("", restore)
