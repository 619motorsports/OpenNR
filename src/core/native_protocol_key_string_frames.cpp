#include "network/protocol_cipher_key.h"
#include "core/native_protocol_key_string.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
using namespace nr2003::network;
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::core {
// Main 0062E5B0, 66 bytes; retain public homes and native continuation roots.
__declspec(naked) std::uint32_t __fastcall reset_protocol_key_string_0062e5b0(void*,void*,std::uint32_t) {
 __asm {
 L0062e5b0:
  mov al, byte ptr [esp + 04h]
 L0062e5b4:
  push esi
 L0062e5b5:
  test al, al
 L0062e5b7:
  mov esi, ecx
 L0062e5b9:
  je L0062e5d9
 L0062e5bb:
  mov eax, dword ptr [esi + 04h]
 L0062e5be:
  test eax, eax
 L0062e5c0:
  je L0062e5d9
 L0062e5c2:
  mov cl, byte ptr [eax - 01h]
 L0062e5c5:
  dec eax
 L0062e5c6:
  test cl, cl
 L0062e5c8:
  je L0062e5d0
 L0062e5ca:
  dec cl
 L0062e5cc:
  mov byte ptr [eax], cl
 L0062e5ce:
  jmp L0062e5d9
 L0062e5d0:
  push eax
 L0062e5d1:
  call delete_no_track_object_00401cf0
 L0062e5d6:
  add esp, 04h
 L0062e5d9:
  mov dword ptr [esi + 04h], 00h
 L0062e5e0:
  mov dword ptr [esi + 08h], 00h
 L0062e5e7:
  mov dword ptr [esi + 0ch], 00h
 L0062e5ee:
  pop esi
 L0062e5ef:
  ret 04h
 }
}
// Main 00631160, 231 bytes; retain public homes and native continuation roots.
__declspec(naked) std::uint32_t __fastcall grow_protocol_key_string_00631160(void*,void*,std::uint32_t) {
 __asm {
 L00631160:
  push ebp
 L00631161:
  mov ebp, esp
 L00631163:
  push -01h
 L00631165:
  push offset protocol_key_handler_006dc3b0
 L0063116a:
  mov eax, dword ptr fs:[00h]
 L00631170:
  push eax
 L00631171:
  mov dword ptr fs:[00h], esp
 L00631178:
  sub esp, 0ch
 L0063117b:
  mov eax, dword ptr [ebp + 08h]
 L0063117e:
  push ebx
 L0063117f:
  mov ebx, eax
 L00631181:
  push esi
 L00631182:
  push edi
 L00631183:
  or ebx, 01fh
 L00631186:
  mov edi, ecx
 L00631188:
  cmp ebx, -03h
 L0063118b:
  mov dword ptr [ebp - 010h], esp
 L0063118e:
  mov dword ptr [ebp - 018h], edi
 L00631191:
  mov dword ptr [ebp - 014h], ebx
 L00631194:
  jbe L0063119b
 L00631196:
  mov ebx, eax
 L00631198:
  mov dword ptr [ebp - 014h], ebx
 L0063119b:
  lea eax, [ebx + 02h]
 L0063119e:
  mov dword ptr [ebp - 04h], 00h
 L006311a5:
  test eax, eax
 L006311a7:
  jge L006311ab
 L006311a9:
  xor eax, eax
 L006311ab:
  push eax
 L006311ac:
  call allocate_no_track_object_00401d10
 L006311b1:
  add esp, 04h
 L006311b4:
  mov dword ptr [ebp + 08h], eax
 L006311b7:
  jmp L006311e0
 L006311b9:
  mov eax, dword ptr [ebp + 08h]
 L006311bc:
  mov dword ptr [ebp - 014h], eax
 L006311bf:
  add eax, 02h
 L006311c2:
  test eax, eax
 L006311c4:
  jge L006311c8
 L006311c6:
  xor eax, eax
 L006311c8:
  push eax
 L006311c9:
  call allocate_no_track_object_00401d10
 L006311ce:
  mov dword ptr [ebp + 08h], eax
 L006311d1:
  add esp, 04h
 L006311d4:
  mov eax, offset L006311da
 L006311d9:
  ret
 L006311da:
  mov edi, dword ptr [ebp - 018h]
 L006311dd:
  mov ebx, dword ptr [ebp - 014h]
 L006311e0:
  mov esi, dword ptr [edi + 08h]
 L006311e3:
  test esi, esi
 L006311e5:
  jbe L00631202
 L006311e7:
  mov ecx, dword ptr [ebp + 08h]
 L006311ea:
  mov eax, dword ptr [edi + 04h]
 L006311ed:
  inc ecx
 L006311ee:
  test esi, esi
 L006311f0:
  jbe L00631202
 L006311f2:
  sub ecx, eax
 L006311f4:
  mov edx, esi
 L006311f6:
  mov bl, byte ptr [eax]
 L006311f8:
  mov byte ptr [ecx + eax], bl
 L006311fb:
  inc eax
 L006311fc:
  dec edx
 L006311fd:
  jne L006311f6
 L006311ff:
  mov ebx, dword ptr [ebp - 014h]
 L00631202:
  mov eax, dword ptr [edi + 04h]
 L00631205:
  test eax, eax
 L00631207:
  je L00631220
 L00631209:
  mov cl, byte ptr [eax - 01h]
 L0063120c:
  dec eax
 L0063120d:
  test cl, cl
 L0063120f:
  je L00631217
 L00631211:
  dec cl
 L00631213:
  mov byte ptr [eax], cl
 L00631215:
  jmp L00631220
 L00631217:
  push eax
 L00631218:
  call delete_no_track_object_00401cf0
 L0063121d:
  add esp, 04h
 L00631220:
  mov edx, dword ptr [ebp + 08h]
 L00631223:
  mov ecx, dword ptr [ebp - 0ch]
 L00631226:
  mov dword ptr [edi + 0ch], ebx
 L00631229:
  mov dword ptr fs:[00h], ecx
 L00631230:
  lea eax, [edx + 01h]
 L00631233:
  mov dword ptr [edi + 04h], eax
 L00631236:
  pop edi
 L00631237:
  mov byte ptr [eax - 01h], 00h
 L0063123b:
  mov byte ptr [eax + esi], 00h
 L0063123f:
  pop esi
 L00631240:
  pop ebx
 L00631241:
  mov esp, ebp
 L00631243:
  pop ebp
 L00631244:
  ret 04h
 }
}
}
#pragma runtime_checks("", restore)
