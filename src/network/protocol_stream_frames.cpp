#include "protocol_stream.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include <windows.h>
#undef InterlockedIncrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 00658BD0, 34 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall reset_protocol_stream_00658bd0(void*,void*) {
 __asm {
 L00658bd0:
  push esi
 L00658bd1:
  mov esi, ecx
 L00658bd3:
  mov eax, dword ptr [esi + 014h]
 L00658bd6:
  push eax
 L00658bd7:
  call delete_no_track_object_00401cf0
 L00658bdc:
  add esp, 04h
 L00658bdf:
  xor eax, eax
 L00658be1:
  mov dword ptr [esi + 014h], eax
 L00658be4:
  mov dword ptr [esi + 010h], eax
 L00658be7:
  mov dword ptr [esi + 0ch], eax
 L00658bea:
  mov dword ptr [esi + 08h], eax
 L00658bed:
  mov byte ptr [esi + 018h], al
 L00658bf0:
  pop esi
 L00658bf1:
  ret
 }
}
// Main 00658C00, 13 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall detach_protocol_stream_00658c00(void*,void*) {
 __asm {
 L00658c00:
  xor eax, eax
 L00658c02:
  mov dword ptr [ecx + 014h], eax
 L00658c05:
  mov dword ptr [ecx + 010h], eax
 L00658c08:
  jmp reset_protocol_stream_00658bd0
 }
}
// Main 00658C10, 44 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall lower_protocol_00658c10(void*,void*,std::uint32_t,std::uint32_t) {
 __asm {
 L00658c10:
  push esi
 L00658c11:
  mov esi, ecx
 L00658c13:
  mov cl, byte ptr [esp + 0ch]
 L00658c17:
  xor eax, eax
 L00658c19:
  mov dword ptr [esi + 014h], eax
 L00658c1c:
  mov dword ptr [esi + 010h], eax
 L00658c1f:
  mov al, byte ptr [esp + 08h]
 L00658c23:
  mov byte ptr [esi + 05h], cl
 L00658c26:
  mov ecx, esi
 L00658c28:
  mov dword ptr [esi], offset protocol_stream_view_006fcbd8
 L00658c2e:
  mov byte ptr [esi + 04h], al
 L00658c31:
  call reset_protocol_stream_00658bd0
 L00658c36:
  mov eax, esi
 L00658c38:
  pop esi
 L00658c39:
  ret 08h
 }
}
// Main 00658C60, 17 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall lower_protocol_00658c60(void*,void*) {
 __asm {
 L00658c60:
  mov eax, dword ptr [ecx + 014h]
 L00658c63:
  mov dword ptr [ecx], offset protocol_stream_view_006fcbd8
 L00658c69:
  push eax
 L00658c6a:
  call delete_no_track_object_00401cf0
 L00658c6f:
  pop ecx
 L00658c70:
  ret
 }
}
// Main 00658CA0, 48 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall ensure_protocol_stream_00658ca0(void*,void*,std::uint32_t) {
 __asm {
 L00658ca0:
  mov edx, dword ptr [ecx + 0ch]
 L00658ca3:
  mov eax, dword ptr [esp + 04h]
 L00658ca7:
  add edx, eax
 L00658ca9:
  mov eax, dword ptr [ecx + 08h]
 L00658cac:
  cmp edx, eax
 L00658cae:
  jbe L00658ccd
 L00658cb0:
  cmp eax, 020h
 L00658cb3:
  jge L00658cba
 L00658cb5:
  mov eax, 020h
 L00658cba:
  cmp eax, edx
 L00658cbc:
  jge L00658cc4
 L00658cbe:
  add eax, eax
 L00658cc0:
  cmp eax, edx
 L00658cc2:
  jl L00658cbe
 L00658cc4:
  mov dword ptr [esp + 04h], eax
 L00658cc8:
  jmp grow_protocol_stream_00658d10
 L00658ccd:
  ret 04h
 }
}
// Main 00658D10, 91 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall grow_protocol_stream_00658d10(void*,void*,std::uint32_t) {
 __asm {
 L00658d10:
  push ecx
 L00658d11:
  mov eax, dword ptr [esp + 08h]
 L00658d15:
  push ebx
 L00658d16:
  mov ebx, ecx
 L00658d18:
  cmp dword ptr [ebx + 08h], eax
 L00658d1b:
  jae L00658d66
 L00658d1d:
  push ebp
 L00658d1e:
  push esi
 L00658d1f:
  add eax, 06h
 L00658d22:
  push edi
 L00658d23:
  push eax
 L00658d24:
  call allocate_no_track_object_00401d10
 L00658d29:
  mov ecx, dword ptr [ebx + 0ch]
 L00658d2c:
  mov esi, dword ptr [ebx + 010h]
 L00658d2f:
  mov ebp, eax
 L00658d31:
  mov eax, ecx
 L00658d33:
  shr ecx, 02h
 L00658d36:
  lea edi, [ebp + 06h]
 L00658d39:
  mov dword ptr [esp + 014h], edi
 L00658d3d:
  rep movsd
 L00658d3f:
  mov ecx, eax
 L00658d41:
  and ecx, 03h
 L00658d44:
  rep movsb
 L00658d46:
  mov ecx, dword ptr [ebx + 014h]
 L00658d49:
  push ecx
 L00658d4a:
  call delete_no_track_object_00401cf0
 L00658d4f:
  mov edx, dword ptr [esp + 018h]
 L00658d53:
  mov eax, dword ptr [esp + 020h]
 L00658d57:
  add esp, 08h
 L00658d5a:
  mov dword ptr [ebx + 014h], ebp
 L00658d5d:
  mov dword ptr [ebx + 010h], edx
 L00658d60:
  mov dword ptr [ebx + 08h], eax
 L00658d63:
  pop edi
 L00658d64:
  pop esi
 L00658d65:
  pop ebp
 L00658d66:
  pop ebx
 L00658d67:
  pop ecx
 L00658d68:
  ret 04h
 }
}
// Main 00658DB0, 59 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall lower_protocol_00658db0(void*,void*,std::uint32_t,std::uint32_t) {
 __asm {
 L00658db0:
  push ebx
 L00658db1:
  push ebp
 L00658db2:
  mov ebp, dword ptr [esp + 010h]
 L00658db6:
  push esi
 L00658db7:
  push edi
 L00658db8:
  push ebp
 L00658db9:
  mov ebx, ecx
 L00658dbb:
  call ensure_protocol_stream_00658ca0
 L00658dc0:
  mov edi, dword ptr [ebx + 010h]
 L00658dc3:
  mov eax, dword ptr [ebx + 0ch]
 L00658dc6:
  mov esi, dword ptr [esp + 014h]
 L00658dca:
  mov ecx, ebp
 L00658dcc:
  add edi, eax
 L00658dce:
  mov eax, ecx
 L00658dd0:
  shr ecx, 02h
 L00658dd3:
  rep movsd
 L00658dd5:
  mov ecx, eax
 L00658dd7:
  and ecx, 03h
 L00658dda:
  rep movsb
 L00658ddc:
  mov eax, dword ptr [ebx + 0ch]
 L00658ddf:
  pop edi
 L00658de0:
  add eax, ebp
 L00658de2:
  pop esi
 L00658de3:
  mov dword ptr [ebx + 0ch], eax
 L00658de6:
  pop ebp
 L00658de7:
  pop ebx
 L00658de8:
  ret 08h
 }
}
// Main 00658E40, 15 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall write_protocol_stream_byte_00658e40(void*,void*,std::uint32_t) {
 __asm {
 L00658e40:
  lea eax, [esp + 04h]
 L00658e44:
  push 01h
 L00658e46:
  push eax
 L00658e47:
  call lower_protocol_00658db0
 L00658e4c:
  ret 04h
 }
}
// Main 00658E70, 15 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall lower_protocol_00658e70(void*,void*,std::uint32_t) {
 __asm {
 L00658e70:
  lea eax, [esp + 04h]
 L00658e74:
  push 02h
 L00658e76:
  push eax
 L00658e77:
  call lower_protocol_00658db0
 L00658e7c:
  ret 04h
 }
}
// Main 00658E80, 15 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall lower_protocol_00658e80(void*,void*,std::uint32_t) {
 __asm {
 L00658e80:
  lea eax, [esp + 04h]
 L00658e84:
  push 04h
 L00658e86:
  push eax
 L00658e87:
  call lower_protocol_00658db0
 L00658e8c:
  ret 04h
 }
}
// Main 00658EA0, 59 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall write_protocol_stream_length_00658ea0(void*,void*,std::uint32_t,std::uint32_t) {
 __asm {
 L00658ea0:
  mov eax, dword ptr [esp + 08h]
 L00658ea4:
  and eax, 0ffh
 L00658ea9:
  dec eax
 L00658eaa:
  je L00658ece
 L00658eac:
  dec eax
 L00658ead:
  je L00658ec1
 L00658eaf:
  sub eax, 02h
 L00658eb2:
  jne L00658ed8
 L00658eb4:
  mov eax, dword ptr [esp + 04h]
 L00658eb8:
  push eax
 L00658eb9:
  call lower_protocol_00658e80
 L00658ebe:
  ret 08h
 L00658ec1:
  mov edx, dword ptr [esp + 04h]
 L00658ec5:
  push edx
 L00658ec6:
  call lower_protocol_00658e70
 L00658ecb:
  ret 08h
 L00658ece:
  mov eax, dword ptr [esp + 04h]
 L00658ed2:
  push eax
 L00658ed3:
  call write_protocol_stream_byte_00658e40
 L00658ed8:
  ret 08h
 }
}
// Main 00658EE0, 53 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall lower_protocol_00658ee0(void*,void*,std::uint32_t,std::uint32_t) {
 __asm {
 L00658ee0:
  mov eax, dword ptr [esp + 08h]
 L00658ee4:
  push esi
 L00658ee5:
  mov esi, dword ptr [esp + 08h]
 L00658ee9:
  push edi
 L00658eea:
  mov edi, ecx
 L00658eec:
  push eax
 L00658eed:
  mov ecx, dword ptr [esi + 08h]
 L00658ef0:
  push ecx
 L00658ef1:
  mov ecx, edi
 L00658ef3:
  call write_protocol_stream_length_00658ea0
 L00658ef8:
  mov eax, dword ptr [esi + 08h]
 L00658efb:
  mov esi, dword ptr [esi + 04h]
 L00658efe:
  test esi, esi
 L00658f00:
  jne L00658f07
 L00658f02:
  mov esi, offset protocol_native_view_006fc5f8
 L00658f07:
  push eax
 L00658f08:
  push esi
 L00658f09:
  mov ecx, edi
 L00658f0b:
  call lower_protocol_00658db0
 L00658f10:
  pop edi
 L00658f11:
  pop esi
 L00658f12:
  ret 08h
 }
}
// Main 00659070, 303 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall lower_protocol_00659070(void*,void*,std::uint32_t,std::uint32_t) {
 __asm {
 L00659070:
  push -01h
 L00659072:
  push offset protocol_stream_handler_006df326
 L00659077:
  mov eax, dword ptr fs:[00h]
 L0065907d:
  push eax
 L0065907e:
  mov dword ptr fs:[00h], esp
 L00659085:
  push ecx
 L00659086:
  mov eax, dword ptr [ecx + 0ch]
 L00659089:
  xor edx, edx
 L0065908b:
  mov dl, byte ptr [ecx + 04h]
 L0065908e:
  push esi
 L0065908f:
  mov esi, dword ptr [ecx + 010h]
 L00659092:
  push edi
 L00659093:
  dec edx
 L00659094:
  mov dword ptr [esp + 08h], 00h
 L0065909c:
  mov edi, eax
 L0065909e:
  je L006590f2
 L006590a0:
  dec edx
 L006590a1:
  je L006590bc
 L006590a3:
  sub edx, 02h
 L006590a6:
  jne L006590fe
 L006590a8:
  mov dl, byte ptr [ecx + 05h]
 L006590ab:
  test dl, dl
 L006590ad:
  je L006590b2
 L006590af:
  add eax, 04h
 L006590b2:
  add esi, -04h
 L006590b5:
  add edi, 04h
 L006590b8:
  mov dword ptr [esi], eax
 L006590ba:
  jmp L006590fe
 L006590bc:
  cmp eax, 0ffffh
 L006590c1:
  jae L006590d8
 L006590c3:
  mov dl, byte ptr [ecx + 05h]
 L006590c6:
  test dl, dl
 L006590c8:
  je L006590cd
 L006590ca:
  add eax, 02h
 L006590cd:
  add esi, -02h
 L006590d0:
  add edi, 02h
 L006590d3:
  mov word ptr [esi], ax
 L006590d6:
  jmp L006590fe
 L006590d8:
  add esi, -06h
 L006590db:
  add edi, 06h
 L006590de:
  mov word ptr [esi], 0ffffh
 L006590e3:
  mov dl, byte ptr [ecx + 05h]
 L006590e6:
  test dl, dl
 L006590e8:
  je L006590ed
 L006590ea:
  add eax, 04h
 L006590ed:
  mov dword ptr [esi + 02h], eax
 L006590f0:
  jmp L006590fe
 L006590f2:
  mov dl, byte ptr [ecx + 05h]
 L006590f5:
  test dl, dl
 L006590f7:
  je L006590fa
 L006590f9:
  inc eax
 L006590fa:
  dec esi
 L006590fb:
  inc edi
 L006590fc:
  mov byte ptr [esi], al
 L006590fe:
  mov al, byte ptr [esp + 020h]
 L00659102:
  test al, al
 L00659104:
  je L0065914d
 L00659106:
  push ebp
 L00659107:
  mov ebp, dword ptr [ecx + 014h]
 L0065910a:
  call detach_protocol_stream_00658c00
 L0065910f:
  push 014h
 L00659111:
  call allocate_no_track_object_00401d10
 L00659116:
  add esp, 04h
 L00659119:
  mov dword ptr [esp + 024h], eax
 L0065911d:
  test eax, eax
 L0065911f:
  mov dword ptr [esp + 018h], 00h
 L00659127:
  je L00659148
 L00659129:
  sub esi, ebp
 L0065912b:
  push edi
 L0065912c:
  push esi
 L0065912d:
  push ebp
 L0065912e:
  mov ecx, eax
 L00659130:
  call construct_owned_protocol_result_0064dfa0
 L00659135:
  mov esi, eax
 L00659137:
  test esi, esi
 L00659139:
  je L00659148
 L0065913b:
  lea eax, [esi + 04h]
 L0065913e:
  push eax
 L0065913f:
  call dword ptr [InterlockedIncrement]
 L00659145:
  pop ebp
 L00659146:
  jmp L00659186
 L00659148:
  xor esi, esi
 L0065914a:
  pop ebp
 L0065914b:
  jmp L00659186
 L0065914d:
  push 010h
 L0065914f:
  call allocate_no_track_object_00401d10
 L00659154:
  add esp, 04h
 L00659157:
  mov dword ptr [esp + 020h], eax
 L0065915b:
  test eax, eax
 L0065915d:
  mov dword ptr [esp + 014h], 01h
 L00659165:
  je L00659184
 L00659167:
  push 00h
 L00659169:
  push edi
 L0065916a:
  push esi
 L0065916b:
  mov ecx, eax
 L0065916d:
  call construct_protocol_result_0064def0
 L00659172:
  mov esi, eax
 L00659174:
  test esi, esi
 L00659176:
  je L00659184
 L00659178:
  lea ecx, [esi + 04h]
 L0065917b:
  push ecx
 L0065917c:
  call dword ptr [InterlockedIncrement]
 L00659182:
  jmp L00659186
 L00659184:
  xor esi, esi
 L00659186:
  mov eax, dword ptr [esp + 01ch]
 L0065918a:
  mov ecx, dword ptr [esp + 0ch]
 L0065918e:
  pop edi
 L0065918f:
  mov dword ptr [eax], esi
 L00659191:
  pop esi
 L00659192:
  mov dword ptr fs:[00h], ecx
 L00659199:
  add esp, 010h
 L0065919c:
  ret 08h
 }
}
// Main 00658C40, 30 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall delete_protocol_stream_00658c40(void*,void*,std::uint32_t) {
 __asm {
 L00658c40:
  push esi
 L00658c41:
  mov esi, ecx
 L00658c43:
  call lower_protocol_00658c60
 L00658c48:
  test byte ptr [esp + 08h], 01h
 L00658c4d:
  je L00658c58
 L00658c4f:
  push esi
 L00658c50:
  call delete_no_track_object_00401cf0
 L00658c55:
  add esp, 04h
 L00658c58:
  mov eax, esi
 L00658c5a:
  pop esi
 L00658c5b:
  ret 04h
 }
}
}
#pragma runtime_checks("", restore)
