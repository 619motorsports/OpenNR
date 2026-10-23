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
// Main 00626030, 591 bytes; preserve published frames and native partial results.
__declspec(naked) void __cdecl process_worker_channels_00626030() {
 __asm {
 loc_00626030:
  mov eax, dword ptr fs:[00h]
 loc_00626036:
  push -01h
 loc_00626038:
  push offset worker_exception_handler_006dbc7e
 loc_0062603d:
  push eax
 loc_0062603e:
  mov dword ptr fs:[00h], esp
 loc_00626045:
  sub esp, 0ch
 loc_00626048:
  push ebx
 loc_00626049:
  push ebp
 loc_0062604a:
  push esi
 loc_0062604b:
  push edi
 loc_0062604c:
  xor ebp, ebp
 loc_0062604e:
  xor edi, edi
 loc_00626050:
  cmp edi, 040h
 loc_00626053:
  mov dword ptr [esp + 014h], edi
 loc_00626057:
  jge loc_0062626c
 loc_0062605d:
  mov eax, edi
 loc_0062605f:
  shl eax, 05h
 loc_00626062:
  add eax, edi
 loc_00626064:
  lea eax, [eax + 2*eax]
 loc_00626067:
  lea ebx, [edi + 2*eax]
 loc_0062606a:
  shl ebx, 02h
 loc_0062606d:
  cmp dword ptr [ebx + worker_record_view_00f78b84], ebp
 loc_00626073:
  jne loc_006260a2
 loc_00626075:
  cmp dword ptr [ebx + worker_record_view_00f78b80], ebp
 loc_0062607b:
  je loc_0062617b
 loc_00626081:
  call game_server_view_ready_0061d950
 loc_00626086:
  test al, al
 loc_00626088:
  je loc_0062609c
 loc_0062608a:
  call game_server_view_active_0061f420
 loc_0062608f:
  test al, al
 loc_00626091:
  je loc_0062609c
 loc_00626093:
  call worker_channels_enabled_006234d0
 loc_00626098:
  test al, al
 loc_0062609a:
  jne loc_006260e4
 loc_0062609c:
  mov dword ptr [ebx + worker_record_view_00f78b80], ebp
 loc_006260a2:
  mov ecx, dword ptr [ebx + worker_record_view_00f78a78]
 loc_006260a8:
  mov edx, dword ptr [ebx + worker_record_view_00f78b80]
 loc_006260ae:
  mov eax, dword ptr [ebx + worker_record_view_00f78b84]
 loc_006260b4:
  mov dword ptr [ebx + worker_record_view_00f78c8c], ebp
 loc_006260ba:
  cmp edx, eax
 loc_006260bc:
  mov dword ptr [ecx + 02180h], ebp
 loc_006260c2:
  mov dword ptr [ebx + worker_record_view_00f78a7c], ebp
 loc_006260c8:
  mov dword ptr [ebx + worker_record_view_00f78c90], ebp
 loc_006260ce:
  mov dword ptr [ebx + worker_record_view_00f78b88], ebp
 loc_006260d4:
  jge loc_006260dc
 loc_006260d6:
  mov dword ptr [ebx + worker_record_view_00f78b80], ebp
 loc_006260dc:
  mov dword ptr [ebx + worker_record_view_00f78b84], ebp
 loc_006260e2:
  jmp loc_00626075
 loc_006260e4:
  mov ecx, dword ptr [worker_record_view_00f95228]
 loc_006260ea:
  lea eax, [esp + 018h]
 loc_006260ee:
  push eax
 loc_006260ef:
  mov dword ptr [ebx + worker_record_view_00f78c8c], ebp
 loc_006260f5:
  mov dword ptr [ebx + worker_record_view_00f78c90], ebp
 loc_006260fb:
  call acquire_worker_channel_00664af0
 loc_00626100:
  mov eax, dword ptr [eax]
 loc_00626102:
  mov ecx, dword ptr [ebx + worker_record_view_00f78a78]
 loc_00626108:
  push ebp
 loc_00626109:
  push eax
 loc_0062610a:
  mov dword ptr [esp + 02ch], ebp
 loc_0062610e:
  call replace_worker_connection_0066bed0
 loc_00626113:
  mov eax, dword ptr [esp + 018h]
 loc_00626117:
  mov dword ptr [esp + 024h], 0ffffffffh
 loc_0062611f:
  cmp eax, ebp
 loc_00626121:
  je loc_0062613f
 loc_00626123:
  mov esi, eax
 loc_00626125:
  add eax, 04h
 loc_00626128:
  push eax
 loc_00626129:
  call dword ptr [InterlockedDecrement]
 loc_0062612f:
  test eax, eax
 loc_00626131:
  jg loc_0062613f
 loc_00626133:
  cmp esi, ebp
 loc_00626135:
  je loc_0062613f
 loc_00626137:
  mov edx, dword ptr [esi]
 loc_00626139:
  push 01h
 loc_0062613b:
  mov ecx, esi
 loc_0062613d:
  call dword ptr [edx]
 loc_0062613f:
  mov ecx, dword ptr [ebx + worker_record_view_00f78a7c]
 loc_00626145:
  lea esi, [ebx + worker_record_view_00f78a80]
 loc_0062614b:
  mov eax, ecx
 loc_0062614d:
  lea edi, [ebx + worker_record_view_00f78b8c]
 loc_00626153:
  shr ecx, 02h
 loc_00626156:
  rep movsd
 loc_00626158:
  mov ecx, eax
 loc_0062615a:
  and ecx, 03h
 loc_0062615d:
  rep movsb
 loc_0062615f:
  mov ecx, dword ptr [ebx + worker_record_view_00f78a7c]
 loc_00626165:
  mov edi, dword ptr [esp + 014h]
 loc_00626169:
  mov dword ptr [ebx + worker_record_view_00f78b88], ecx
 loc_0062616f:
  mov dword ptr [ebx + worker_record_view_00f78a7c], ebp
 loc_00626175:
  mov dword ptr [ebx + worker_record_view_00f78b80], ebp
 loc_0062617b:
  mov eax, dword ptr [ebx + worker_record_view_00f78b88]
 loc_00626181:
  cmp eax, ebp
 loc_00626183:
  jle loc_00626228
 loc_00626189:
  mov dword ptr [esp + 010h], ebp
 loc_0062618d:
  mov ecx, dword ptr [ebx + worker_record_view_00f78a78]
 loc_00626193:
  lea edx, [esp + 010h]
 loc_00626197:
  push edx
 loc_00626198:
  push eax
 loc_00626199:
  lea eax, [ebx + worker_record_view_00f78b8c]
 loc_0062619f:
  mov dword ptr [esp + 02ch], 01h
 loc_006261a7:
  push eax
 loc_006261a8:
  call decode_worker_packet_0066c940
 loc_006261ad:
  cmp eax, ebp
 loc_006261af:
  mov eax, dword ptr [esp + 010h]
 loc_006261b3:
  jne loc_006261c4
 loc_006261b5:
  cmp eax, ebp
 loc_006261b7:
  je loc_0062622e
 loc_006261b9:
  mov ecx, dword ptr [eax + 0ch]
 loc_006261bc:
  cmp ecx, 0100h
 loc_006261c2:
  jbe loc_00626230
 loc_006261c4:
  mov dword ptr [ebx + worker_record_view_00f78c8c], 02h
 loc_006261ce:
  mov dword ptr [ebx + worker_record_view_00f78c90], ebp
 loc_006261d4:
  cmp eax, ebp
 loc_006261d6:
  mov dword ptr [ebx + worker_record_view_00f78b88], ebp
 loc_006261dc:
  je loc_00626200
 loc_006261de:
  mov esi, eax
 loc_006261e0:
  add eax, 04h
 loc_006261e3:
  push eax
 loc_006261e4:
  call dword ptr [InterlockedDecrement]
 loc_006261ea:
  test eax, eax
 loc_006261ec:
  jg loc_006261fa
 loc_006261ee:
  cmp esi, ebp
 loc_006261f0:
  je loc_006261fa
 loc_006261f2:
  mov eax, dword ptr [esi]
 loc_006261f4:
  push 01h
 loc_006261f6:
  mov ecx, esi
 loc_006261f8:
  call dword ptr [eax]
 loc_006261fa:
  xor eax, eax
 loc_006261fc:
  mov dword ptr [esp + 010h], eax
 loc_00626200:
  cmp eax, ebp
 loc_00626202:
  mov dword ptr [esp + 024h], 0ffffffffh
 loc_0062620a:
  je loc_00626228
 loc_0062620c:
  mov esi, eax
 loc_0062620e:
  add eax, 04h
 loc_00626211:
  push eax
 loc_00626212:
  call dword ptr [InterlockedDecrement]
 loc_00626218:
  test eax, eax
 loc_0062621a:
  jg loc_00626228
 loc_0062621c:
  cmp esi, ebp
 loc_0062621e:
  je loc_00626228
 loc_00626220:
  mov edx, dword ptr [esi]
 loc_00626222:
  push 01h
 loc_00626224:
  mov ecx, esi
 loc_00626226:
  call dword ptr [edx]
 loc_00626228:
  inc edi
 loc_00626229:
  jmp loc_00626050
 loc_0062622e:
  xor ecx, ecx
 loc_00626230:
  cmp ecx, ebp
 loc_00626232:
  mov dword ptr [ebx + worker_record_view_00f78c90], ecx
 loc_00626238:
  jle loc_0062625d
 loc_0062623a:
  cmp eax, ebp
 loc_0062623c:
  je loc_00626243
 loc_0062623e:
  mov esi, dword ptr [eax + 08h]
 loc_00626241:
  jmp loc_00626245
 loc_00626243:
  xor esi, esi
 loc_00626245:
  mov edx, ecx
 loc_00626247:
  lea edi, [ebx + worker_record_view_00f78c94]
 loc_0062624d:
  shr ecx, 02h
 loc_00626250:
  rep movsd
 loc_00626252:
  mov ecx, edx
 loc_00626254:
  and ecx, 03h
 loc_00626257:
  rep movsb
 loc_00626259:
  mov edi, dword ptr [esp + 014h]
 loc_0062625d:
  mov dword ptr [ebx + worker_record_view_00f78c8c], 01h
 loc_00626267:
  jmp loc_006261d4
 loc_0062626c:
  mov ecx, dword ptr [esp + 01ch]
 loc_00626270:
  pop edi
 loc_00626271:
  pop esi
 loc_00626272:
  pop ebp
 loc_00626273:
  pop ebx
 loc_00626274:
  mov dword ptr fs:[00h], ecx
 loc_0062627b:
  add esp, 018h
 loc_0062627e:
  ret
 }
}
}
#pragma runtime_checks("", restore)
