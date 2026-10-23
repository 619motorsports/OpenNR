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
// Main 0064DEF0, 144 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall construct_protocol_result_0064def0(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t) {
 __asm {
 L0064def0:
  push -01h
 L0064def2:
  push offset protocol_stream_handler_006deb68
 L0064def7:
  mov eax, dword ptr fs:[00h]
 L0064defd:
  push eax
 L0064defe:
  mov dword ptr fs:[00h], esp
 L0064df05:
  push ecx
 L0064df06:
  push ebp
 L0064df07:
  mov ebp, ecx
 L0064df09:
  push esi
 L0064df0a:
  mov dword ptr [esp + 08h], ebp
 L0064df0e:
  mov dword ptr [ebp + 04h], 00h
 L0064df15:
  mov al, byte ptr [esp + 024h]
 L0064df19:
  mov dword ptr [esp + 014h], 00h
 L0064df21:
  test al, al
 L0064df23:
  mov dword ptr [ebp], offset protocol_stream_view_006fcb58
 L0064df2a:
  je L0064df3c
 L0064df2c:
  mov eax, dword ptr [esp + 01ch]
 L0064df30:
  mov ecx, dword ptr [esp + 020h]
 L0064df34:
  mov dword ptr [ebp + 08h], eax
 L0064df37:
  mov dword ptr [ebp + 0ch], ecx
 L0064df3a:
  jmp L0064df6b
 L0064df3c:
  mov esi, dword ptr [esp + 020h]
 L0064df40:
  push esi
 L0064df41:
  call allocate_no_track_object_00401d10
 L0064df46:
  add esp, 04h
 L0064df49:
  mov dword ptr [ebp + 08h], eax
 L0064df4c:
  test esi, esi
 L0064df4e:
  mov dword ptr [ebp + 0ch], esi
 L0064df51:
  jbe L0064df6b
 L0064df53:
  mov ecx, esi
 L0064df55:
  mov esi, dword ptr [esp + 01ch]
 L0064df59:
  mov edx, ecx
 L0064df5b:
  push edi
 L0064df5c:
  mov edi, eax
 L0064df5e:
  shr ecx, 02h
 L0064df61:
  rep movsd
 L0064df63:
  mov ecx, edx
 L0064df65:
  and ecx, 03h
 L0064df68:
  rep movsb
 L0064df6a:
  pop edi
 L0064df6b:
  mov ecx, dword ptr [esp + 0ch]
 L0064df6f:
  mov eax, ebp
 L0064df71:
  pop esi
 L0064df72:
  pop ebp
 L0064df73:
  mov dword ptr fs:[00h], ecx
 L0064df7a:
  add esp, 010h
 L0064df7d:
  ret 0ch
 }
}
// Main 0064DF80, 29 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall destroy_protocol_result_0064df80(void*,void*) {
 __asm {
 L0064df80:
  push esi
 L0064df81:
  mov esi, ecx
 L0064df83:
  mov eax, dword ptr [esi + 08h]
 L0064df86:
  mov dword ptr [esi], offset protocol_stream_view_006fcb58
 L0064df8c:
  push eax
 L0064df8d:
  call delete_no_track_object_00401cf0
 L0064df92:
  add esp, 04h
 L0064df95:
  mov dword ptr [esi], offset protocol_stream_view_006fc674
 L0064df9b:
  pop esi
 L0064df9c:
  ret
 }
}
// Main 0064DFA0, 46 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall construct_owned_protocol_result_0064dfa0(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t) {
 __asm {
 L0064dfa0:
  mov eax, dword ptr [esp + 0ch]
 L0064dfa4:
  push esi
 L0064dfa5:
  push edi
 L0064dfa6:
  mov edi, dword ptr [esp + 0ch]
 L0064dfaa:
  mov esi, ecx
 L0064dfac:
  mov ecx, dword ptr [esp + 010h]
 L0064dfb0:
  push 01h
 L0064dfb2:
  push eax
 L0064dfb3:
  lea edx, [edi + ecx]
 L0064dfb6:
  mov ecx, esi
 L0064dfb8:
  push edx
 L0064dfb9:
  call construct_protocol_result_0064def0
 L0064dfbe:
  mov dword ptr [esi + 010h], edi
 L0064dfc1:
  mov dword ptr [esi], offset protocol_stream_view_006fcb60
 L0064dfc7:
  mov eax, esi
 L0064dfc9:
  pop edi
 L0064dfca:
  pop esi
 L0064dfcb:
  ret 0ch
 }
}
// Main 0064DFF0, 36 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall destroy_owned_protocol_result_0064dff0(void*,void*) {
 __asm {
 L0064dff0:
  push esi
 L0064dff1:
  mov esi, ecx
 L0064dff3:
  mov eax, dword ptr [esi + 010h]
 L0064dff6:
  mov dword ptr [esi], offset protocol_stream_view_006fcb60
 L0064dffc:
  push eax
 L0064dffd:
  call delete_no_track_object_00401cf0
 L0064e002:
  add esp, 04h
 L0064e005:
  mov dword ptr [esi + 08h], 00h
 L0064e00c:
  mov ecx, esi
 L0064e00e:
  pop esi
 L0064e00f:
  jmp destroy_protocol_result_0064df80
 }
}
// Main 0064DFD0, 30 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall delete_owned_protocol_result_0064dfd0(void*,void*,std::uint32_t) {
 __asm {
 L0064dfd0:
  push esi
 L0064dfd1:
  mov esi, ecx
 L0064dfd3:
  call destroy_owned_protocol_result_0064dff0
 L0064dfd8:
  test byte ptr [esp + 08h], 01h
 L0064dfdd:
  je L0064dfe8
 L0064dfdf:
  push esi
 L0064dfe0:
  call delete_no_track_object_00401cf0
 L0064dfe5:
  add esp, 04h
 L0064dfe8:
  mov eax, esi
 L0064dfea:
  pop esi
 L0064dfeb:
  ret 04h
 }
}
// Main 0064DE40, 30 bytes; keep published argument and allocation homes.
__declspec(naked) std::uint32_t __fastcall delete_protocol_result_0064de40(void*,void*,std::uint32_t) {
 __asm {
 L0064de40:
  push esi
 L0064de41:
  mov esi, ecx
 L0064de43:
  call destroy_protocol_result_0064df80
 L0064de48:
  test byte ptr [esp + 08h], 01h
 L0064de4d:
  je L0064de58
 L0064de4f:
  push esi
 L0064de50:
  call delete_no_track_object_00401cf0
 L0064de55:
  add esp, 04h
 L0064de58:
  mov eax, esi
 L0064de5a:
  pop esi
 L0064de5b:
  ret 04h
 }
}
}
#pragma runtime_checks("", restore)
