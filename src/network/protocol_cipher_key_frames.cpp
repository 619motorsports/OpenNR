#include "network/protocol_cipher_key.h"
#include "core/native_protocol_key_string.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
using namespace nr2003::network;
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 0069EE00, 763 bytes; retain public homes and native continuation roots.
__declspec(naked) std::uint32_t __fastcall lower_protocol_0069ee00(void*,void*,std::uint32_t,std::uint32_t) {
 __asm {
 L0069ee00:
  sub esp, 020h
 L0069ee03:
  push ebp
 L0069ee04:
  mov ebp, ecx
 L0069ee06:
  xor eax, eax
 L0069ee08:
  mov dword ptr [esp + 014h], ebp
 L0069ee0c:
  lea ecx, [ebp + 0400h]
 L0069ee12:
  lea edx, [ebp + 0800h]
 L0069ee18:
  mov dword ptr [esp + 018h], ecx
 L0069ee1c:
  lea ecx, [ebp + 0c00h]
 L0069ee22:
  mov dword ptr [esp + 020h], ecx
 L0069ee26:
  mov ecx, dword ptr [esp + 02ch]
 L0069ee2a:
  cmp ecx, 05h
 L0069ee2d:
  mov dword ptr [esp + 0ch], eax
 L0069ee31:
  mov dword ptr [esp + 010h], eax
 L0069ee35:
  mov dword ptr [esp + 01ch], edx
 L0069ee39:
  jl L0069f0eb
 L0069ee3f:
  cmp ecx, 038h
 L0069ee42:
  jg L0069f0eb
 L0069ee48:
  push ebx
 L0069ee49:
  push esi
 L0069ee4a:
  lea ebx, [ebp + 01000h]
 L0069ee50:
  push edi
 L0069ee51:
  mov ecx, 012h
 L0069ee56:
  mov esi, offset protocol_key_seed_006fd050
 L0069ee5b:
  mov edi, ebx
 L0069ee5d:
  mov edx, offset protocol_key_seed_006fd098
 L0069ee62:
  rep movsd
 L0069ee64:
  mov edi, dword ptr [esp + 4*eax + 020h]
 L0069ee68:
  mov esi, edx
 L0069ee6a:
  add edx, 0400h
 L0069ee70:
  inc eax
 L0069ee71:
  mov ecx, 0100h
 L0069ee76:
  cmp eax, 04h
 L0069ee79:
  rep movsd
 L0069ee7b:
  jl L0069ee64
 L0069ee7d:
  xor eax, eax
 L0069ee7f:
  xor ecx, ecx
 L0069ee81:
  mov dword ptr [esp + 010h], ebx
 L0069ee85:
  mov dword ptr [esp + 014h], 012h
 L0069ee8d:
  mov esi, 04h
 L0069ee92:
  cdq
 L0069ee93:
  idiv dword ptr [esp + 038h]
 L0069ee97:
  mov edi, dword ptr [esp + 034h]
 L0069ee9b:
  shl ecx, 08h
 L0069ee9e:
  mov eax, edx
 L0069eea0:
  xor edx, edx
 L0069eea2:
  mov dl, byte ptr [eax + edi]
 L0069eea5:
  or ecx, edx
 L0069eea7:
  inc eax
 L0069eea8:
  dec esi
 L0069eea9:
  jne L0069ee92
 L0069eeab:
  mov edx, dword ptr [esp + 010h]
 L0069eeaf:
  mov edi, dword ptr [edx]
 L0069eeb1:
  add edx, 04h
 L0069eeb4:
  xor edi, ecx
 L0069eeb6:
  mov dword ptr [esp + 010h], edx
 L0069eeba:
  mov dword ptr [edx - 04h], edi
 L0069eebd:
  mov edx, dword ptr [esp + 014h]
 L0069eec1:
  dec edx
 L0069eec2:
  mov dword ptr [esp + 014h], edx
 L0069eec6:
  jne L0069ee8d
 L0069eec8:
  push 00h
 L0069eeca:
  push ebx
 L0069eecb:
  lea eax, [esp + 020h]
 L0069eecf:
  push 00h
 L0069eed1:
  push eax
 L0069eed2:
  mov ecx, ebp
 L0069eed4:
  call encrypt_protocol_key_block_0069f100
 L0069eed9:
  xor eax, eax
 L0069eedb:
  lea esi, [eax + 02h]
 L0069eede:
  mov ecx, ebp
 L0069eee0:
  push esi
 L0069eee1:
  push ebx
 L0069eee2:
  push eax
 L0069eee3:
  push ebx
 L0069eee4:
  call encrypt_protocol_key_block_0069f100
 L0069eee9:
  mov eax, esi
 L0069eeeb:
  cmp eax, 010h
 L0069eeee:
  jl L0069eedb
 L0069eef0:
  mov ecx, dword ptr [ebx]
 L0069eef2:
  mov edx, dword ptr [ebp + 01004h]
 L0069eef8:
  mov eax, dword ptr [ebp + 01008h]
 L0069eefe:
  mov dword ptr [ebp + 01068h], ecx
 L0069ef04:
  mov ecx, dword ptr [ebp + 0100ch]
 L0069ef0a:
  mov dword ptr [ebp + 0106ch], edx
 L0069ef10:
  mov edx, dword ptr [ebp + 01010h]
 L0069ef16:
  mov dword ptr [ebp + 01070h], eax
 L0069ef1c:
  mov eax, dword ptr [ebp + 01014h]
 L0069ef22:
  mov dword ptr [ebp + 01074h], ecx
 L0069ef28:
  mov ecx, dword ptr [ebp + 01018h]
 L0069ef2e:
  mov dword ptr [ebp + 01078h], edx
 L0069ef34:
  mov edx, dword ptr [ebp + 0101ch]
 L0069ef3a:
  mov dword ptr [ebp + 0107ch], eax
 L0069ef40:
  mov eax, dword ptr [ebp + 01020h]
 L0069ef46:
  mov dword ptr [ebp + 01080h], ecx
 L0069ef4c:
  mov ecx, dword ptr [ebp + 01024h]
 L0069ef52:
  mov dword ptr [ebp + 01084h], edx
 L0069ef58:
  mov edx, dword ptr [ebp + 01028h]
 L0069ef5e:
  mov dword ptr [ebp + 01088h], eax
 L0069ef64:
  mov eax, dword ptr [ebp + 0102ch]
 L0069ef6a:
  mov dword ptr [ebp + 0108ch], ecx
 L0069ef70:
  mov ecx, dword ptr [ebp + 01030h]
 L0069ef76:
  mov dword ptr [ebp + 01090h], edx
 L0069ef7c:
  mov edx, dword ptr [ebp + 01034h]
 L0069ef82:
  mov dword ptr [ebp + 01094h], eax
 L0069ef88:
  mov eax, dword ptr [ebp + 01038h]
 L0069ef8e:
  mov dword ptr [ebp + 01098h], ecx
 L0069ef94:
  mov ecx, dword ptr [ebp + 0103ch]
 L0069ef9a:
  push 00h
 L0069ef9c:
  mov dword ptr [ebp + 0109ch], edx
 L0069efa2:
  mov edx, dword ptr [ebp + 01040h]
 L0069efa8:
  mov dword ptr [ebp + 010a0h], eax
 L0069efae:
  mov eax, dword ptr [ebp + 01044h]
 L0069efb4:
  push ebp
 L0069efb5:
  mov dword ptr [ebp + 010a4h], ecx
 L0069efbb:
  push 010h
 L0069efbd:
  push ebx
 L0069efbe:
  mov ecx, ebp
 L0069efc0:
  mov dword ptr [ebp + 010a8h], edx
 L0069efc6:
  mov dword ptr [ebp + 010ach], eax
 L0069efcc:
  call encrypt_protocol_key_block_0069f100
 L0069efd1:
  xor ebx, ebx
 L0069efd3:
  mov edi, dword ptr [esp + 4*ebx + 020h]
 L0069efd7:
  xor eax, eax
 L0069efd9:
  lea esi, [eax + 02h]
 L0069efdc:
  mov ecx, ebp
 L0069efde:
  push esi
 L0069efdf:
  push edi
 L0069efe0:
  push eax
 L0069efe1:
  push edi
 L0069efe2:
  call encrypt_protocol_key_block_0069f100
 L0069efe7:
  mov eax, esi
 L0069efe9:
  cmp eax, 0feh
 L0069efee:
  jl L0069efd9
 L0069eff0:
  cmp ebx, 03h
 L0069eff3:
  jge L0069f009
 L0069eff5:
  mov ecx, dword ptr [esp + 4*ebx + 024h]
 L0069eff9:
  push 00h
 L0069effb:
  push ecx
 L0069effc:
  push 0feh
 L0069f001:
  push edi
 L0069f002:
  mov ecx, ebp
 L0069f004:
  call encrypt_protocol_key_block_0069f100
 L0069f009:
  inc ebx
 L0069f00a:
  cmp ebx, 04h
 L0069f00d:
  jl L0069efd3
 L0069f00f:
  mov edi, dword ptr [esp + 038h]
 L0069f013:
  mov byte ptr [ebp + 010b0h], 01h
 L0069f01a:
  cmp edi, -03h
 L0069f01d:
  lea esi, [ebp + 01058h]
 L0069f023:
  jbe L0069f02a
 L0069f025:
  call throw_native_string_length_006d9d10
 L0069f02a:
  mov eax, dword ptr [esi + 04h]
 L0069f02d:
  xor ebx, ebx
 L0069f02f:
  cmp eax, ebx
 L0069f031:
  mov dword ptr [esi + 08h], ebx
 L0069f034:
  je L0069f05b
 L0069f036:
  mov cl, byte ptr [eax - 01h]
 L0069f039:
  test cl, cl
 L0069f03b:
  je L0069f05b
 L0069f03d:
  cmp edi, ebx
 L0069f03f:
  jne L0069f0b7
 L0069f041:
  dec cl
 L0069f043:
  pop edi
 L0069f044:
  mov byte ptr [eax - 01h], cl
 L0069f047:
  mov dword ptr [esi + 04h], ebx
 L0069f04a:
  mov dword ptr [esi + 08h], ebx
 L0069f04d:
  mov dword ptr [esi + 0ch], ebx
 L0069f050:
  pop esi
 L0069f051:
  pop ebx
 L0069f052:
  mov al, 01h
 L0069f054:
  pop ebp
 L0069f055:
  add esp, 020h
 L0069f058:
  ret 08h
 L0069f05b:
  cmp edi, ebx
 L0069f05d:
  jne L0069f0a2
 L0069f05f:
  cmp eax, ebx
 L0069f061:
  je L0069f08d
 L0069f063:
  mov cl, byte ptr [eax - 01h]
 L0069f066:
  dec eax
 L0069f067:
  test cl, cl
 L0069f069:
  je L0069f084
 L0069f06b:
  dec cl
 L0069f06d:
  pop edi
 L0069f06e:
  mov byte ptr [eax], cl
 L0069f070:
  mov dword ptr [esi + 04h], ebx
 L0069f073:
  mov dword ptr [esi + 08h], ebx
 L0069f076:
  mov dword ptr [esi + 0ch], ebx
 L0069f079:
  pop esi
 L0069f07a:
  pop ebx
 L0069f07b:
  mov al, 01h
 L0069f07d:
  pop ebp
 L0069f07e:
  add esp, 020h
 L0069f081:
  ret 08h
 L0069f084:
  push eax
 L0069f085:
  call delete_no_track_object_00401cf0
 L0069f08a:
  add esp, 04h
 L0069f08d:
  mov dword ptr [esi + 04h], ebx
 L0069f090:
  mov dword ptr [esi + 08h], ebx
 L0069f093:
  mov dword ptr [esi + 0ch], ebx
 L0069f096:
  pop edi
 L0069f097:
  pop esi
 L0069f098:
  pop ebx
 L0069f099:
  mov al, 01h
 L0069f09b:
  pop ebp
 L0069f09c:
  add esp, 020h
 L0069f09f:
  ret 08h
 L0069f0a2:
  mov eax, dword ptr [esi + 0ch]
 L0069f0a5:
  cmp eax, 01fh
 L0069f0a8:
  ja L0069f0ae
 L0069f0aa:
  cmp eax, edi
 L0069f0ac:
  jae L0069f0bf
 L0069f0ae:
  push 01h
 L0069f0b0:
  mov ecx, esi
 L0069f0b2:
  call reset_protocol_key_string_0062e5b0
 L0069f0b7:
  mov ecx, esi
 L0069f0b9:
  push edi
 L0069f0ba:
  call grow_protocol_key_string_00631160
 L0069f0bf:
  mov ecx, dword ptr [esp + 034h]
 L0069f0c3:
  mov eax, dword ptr [esi + 04h]
 L0069f0c6:
  cmp edi, ebx
 L0069f0c8:
  jbe L0069f0d5
 L0069f0ca:
  mov ebp, edi
 L0069f0cc:
  mov dl, byte ptr [ecx]
 L0069f0ce:
  mov byte ptr [eax], dl
 L0069f0d0:
  inc eax
 L0069f0d1:
  inc ecx
 L0069f0d2:
  dec ebp
 L0069f0d3:
  jne L0069f0cc
 L0069f0d5:
  mov eax, dword ptr [esi + 04h]
 L0069f0d8:
  mov dword ptr [esi + 08h], edi
 L0069f0db:
  mov byte ptr [edi + eax], 00h
 L0069f0df:
  pop edi
 L0069f0e0:
  pop esi
 L0069f0e1:
  pop ebx
 L0069f0e2:
  mov al, 01h
 L0069f0e4:
  pop ebp
 L0069f0e5:
  add esp, 020h
 L0069f0e8:
  ret 08h
 L0069f0eb:
  mov byte ptr [ebp + 010b0h], 00h
 L0069f0f2:
  xor al, al
 L0069f0f4:
  pop ebp
 L0069f0f5:
  add esp, 020h
 L0069f0f8:
  ret 08h
 }
}
// Main 0069F100, 223 bytes; retain public homes and native continuation roots.
__declspec(naked) std::uint32_t __fastcall encrypt_protocol_key_block_0069f100(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) {
 __asm {
 L0069f100:
  mov edx, dword ptr [esp + 04h]
 L0069f104:
  push ebx
 L0069f105:
  mov ebx, dword ptr [ecx + 01000h]
 L0069f10b:
  push ebp
 L0069f10c:
  push esi
 L0069f10d:
  push edi
 L0069f10e:
  mov edi, dword ptr [esp + 018h]
 L0069f112:
  lea esi, [ecx + 01000h]
 L0069f118:
  mov eax, dword ptr [edx + 4*edi]
 L0069f11b:
  mov edx, dword ptr [edx + 4*edi + 04h]
 L0069f11f:
  xor eax, ebx
 L0069f121:
  mov dword ptr [esp + 014h], edx
 L0069f125:
  mov dword ptr [esp + 018h], eax
 L0069f129:
  xor edi, edi
 L0069f12b:
  xor ebx, ebx
 L0069f12d:
  xor edx, edx
 L0069f12f:
  mov bl, byte ptr [esp + 01bh]
 L0069f133:
  mov dl, byte ptr [esp + 01ah]
 L0069f137:
  add esi, 04h
 L0069f13a:
  inc edi
 L0069f13b:
  mov ebp, dword ptr [ecx + 4*ebx]
 L0069f13e:
  mov edx, dword ptr [ecx + 4*edx + 0400h]
 L0069f145:
  xor ebx, ebx
 L0069f147:
  add edx, ebp
 L0069f149:
  mov bl, ah
 L0069f14b:
  add esi, 04h
 L0069f14e:
  mov ebp, dword ptr [ecx + 4*ebx + 0800h]
 L0069f155:
  mov ebx, eax
 L0069f157:
  and ebx, 0ffh
 L0069f15d:
  xor edx, ebp
 L0069f15f:
  mov ebp, dword ptr [ecx + 4*ebx + 0c00h]
 L0069f166:
  mov ebx, dword ptr [esi - 04h]
 L0069f169:
  add edx, ebp
 L0069f16b:
  mov ebp, dword ptr [esp + 014h]
 L0069f16f:
  xor edx, ebp
 L0069f171:
  xor edx, ebx
 L0069f173:
  xor ebx, ebx
 L0069f175:
  mov dword ptr [esp + 014h], edx
 L0069f179:
  xor edx, edx
 L0069f17b:
  mov dl, byte ptr [esp + 016h]
 L0069f17f:
  mov bl, byte ptr [esp + 017h]
 L0069f183:
  inc edi
 L0069f184:
  mov ebp, dword ptr [ecx + 4*edx + 0400h]
 L0069f18b:
  mov edx, dword ptr [ecx + 4*ebx]
 L0069f18e:
  add ebp, edx
 L0069f190:
  mov edx, dword ptr [esp + 014h]
 L0069f194:
  xor ebx, ebx
 L0069f196:
  mov bl, dh
 L0069f198:
  xor ebp, dword ptr [ecx + 4*ebx + 0800h]
 L0069f19f:
  mov ebx, edx
 L0069f1a1:
  and ebx, 0ffh
 L0069f1a7:
  add ebp, dword ptr [ecx + 4*ebx + 0c00h]
 L0069f1ae:
  xor ebp, eax
 L0069f1b0:
  mov eax, dword ptr [esi]
 L0069f1b2:
  xor eax, ebp
 L0069f1b4:
  cmp edi, 010h
 L0069f1b7:
  mov dword ptr [esp + 018h], eax
 L0069f1bb:
  jl L0069f12b
 L0069f1c1:
  mov esi, dword ptr [ecx + 01044h]
 L0069f1c7:
  mov ecx, dword ptr [esp + 01ch]
 L0069f1cb:
  xor esi, edx
 L0069f1cd:
  mov edx, dword ptr [esp + 020h]
 L0069f1d1:
  pop edi
 L0069f1d2:
  mov dword ptr [ecx + 4*edx], esi
 L0069f1d5:
  pop esi
 L0069f1d6:
  pop ebp
 L0069f1d7:
  mov dword ptr [ecx + 4*edx + 04h], eax
 L0069f1db:
  pop ebx
 L0069f1dc:
  ret 010h
 }
}
}
#pragma runtime_checks("", restore)
