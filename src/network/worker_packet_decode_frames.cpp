#include "worker_packet_protocol.h"
#include "worker_packet_protocol_dependencies.h"
#include "protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "core/crt_heap_startup.h"
#include <windows.h>
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 0066C940, 391 bytes; retain native public and exception frames.
__declspec(naked) std::uint32_t __fastcall decode_worker_packet_0066c940(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
    loc_0066c940:
        push ebp
    loc_0066c941:
        mov ebp, esp
    loc_0066c943:
        push -01h
    loc_0066c945:
        push offset worker_protocol_handler_006e1420
    loc_0066c94a:
        mov eax, dword ptr fs:[00h]
    loc_0066c950:
        push eax
    loc_0066c951:
        mov dword ptr fs:[00h], esp
    loc_0066c958:
        sub esp, 018h
    loc_0066c95b:
        push ebx
    loc_0066c95c:
        mov ebx, dword ptr [ebp + 010h]
    loc_0066c95f:
        push esi
    loc_0066c960:
        push edi
    loc_0066c961:
        mov esi, dword ptr [ebx]
    loc_0066c963:
        mov edi, ecx
    loc_0066c965:
        test esi, esi
    loc_0066c967:
        mov dword ptr [ebp - 010h], esp
    loc_0066c96a:
        mov dword ptr [ebp - 014h], edi
    loc_0066c96d:
        je loc_0066c98f
    loc_0066c96f:
        lea eax, [esi + 04h]
    loc_0066c972:
        push eax
    loc_0066c973:
        call dword ptr [InterlockedDecrement]
    loc_0066c979:
        test eax, eax
    loc_0066c97b:
        jg loc_0066c989
    loc_0066c97d:
        test esi, esi
    loc_0066c97f:
        je loc_0066c989
    loc_0066c981:
        mov edx, dword ptr [esi]
    loc_0066c983:
        push 01h
    loc_0066c985:
        mov ecx, esi
    loc_0066c987:
        call dword ptr [edx]
    loc_0066c989:
        mov dword ptr [ebx], 00h
    loc_0066c98f:
        mov eax, dword ptr [edi + 02180h]
    loc_0066c995:
        test eax, eax
    loc_0066c997:
        jne loc_0066c9b1
    loc_0066c999:
        mov eax, 0186c7h
    loc_0066c99e:
        mov ecx, dword ptr [ebp - 0ch]
    loc_0066c9a1:
        mov dword ptr fs:[00h], ecx
    loc_0066c9a8:
        pop edi
    loc_0066c9a9:
        pop esi
    loc_0066c9aa:
        pop ebx
    loc_0066c9ab:
        mov esp, ebp
    loc_0066c9ad:
        pop ebp
    loc_0066c9ae:
        ret 0ch
    loc_0066c9b1:
        mov eax, dword ptr [ebp + 0ch]
    loc_0066c9b4:
        mov ecx, dword ptr [ebp + 08h]
    loc_0066c9b7:
        push eax
    loc_0066c9b8:
        push ecx
    loc_0066c9b9:
        lea ecx, [ebp - 024h]
    loc_0066c9bc:
        mov dword ptr [ebp - 04h], 00h
    loc_0066c9c3:
        call construct_protocol_reader_006514b0
    loc_0066c9c8:
        lea ecx, [ebp - 024h]
    loc_0066c9cb:
        call read_protocol_dword_00651650
    loc_0066c9d0:
        lea ecx, [ebp - 024h]
    loc_0066c9d3:
        mov esi, eax
    loc_0066c9d5:
        call read_protocol_dword_00651650
    loc_0066c9da:
        cmp esi, 0cbh
    loc_0066c9e0:
        je loc_0066c9fa
    loc_0066c9e2:
        mov eax, 0186c8h
    loc_0066c9e7:
        mov ecx, dword ptr [ebp - 0ch]
    loc_0066c9ea:
        mov dword ptr fs:[00h], ecx
    loc_0066c9f1:
        pop edi
    loc_0066c9f2:
        pop esi
    loc_0066c9f3:
        pop ebx
    loc_0066c9f4:
        mov esp, ebp
    loc_0066c9f6:
        pop ebp
    loc_0066c9f7:
        ret 0ch
    loc_0066c9fa:
        cmp eax, 032h
    loc_0066c9fd:
        jne loc_0066ca3a
    loc_0066c9ff:
        cmp dword ptr [edi + 02180h], 01h
    loc_0066ca06:
        je loc_0066ca20
    loc_0066ca08:
        mov eax, 0186c9h
    loc_0066ca0d:
        mov ecx, dword ptr [ebp - 0ch]
    loc_0066ca10:
        mov dword ptr fs:[00h], ecx
    loc_0066ca17:
        pop edi
    loc_0066ca18:
        pop esi
    loc_0066ca19:
        pop ebx
    loc_0066ca1a:
        mov esp, ebp
    loc_0066ca1c:
        pop ebp
    loc_0066ca1d:
        ret 0ch
    loc_0066ca20:
        lea edx, [ebp - 024h]
    loc_0066ca23:
        push ebx
    loc_0066ca24:
        push edx
    loc_0066ca25:
        mov ecx, edi
    loc_0066ca27:
        call accept_worker_greeting_0066c210
    loc_0066ca2c:
        mov esi, eax
    loc_0066ca2e:
        mov dword ptr [edi + 02180h], 02h
    loc_0066ca38:
        jmp loc_0066ca9e
    loc_0066ca3a:
        cmp eax, 034h
    loc_0066ca3d:
        jne loc_0066ca70
    loc_0066ca3f:
        cmp dword ptr [edi + 02180h], 02h
    loc_0066ca46:
        je loc_0066ca60
    loc_0066ca48:
        mov eax, 0186cah
    loc_0066ca4d:
        mov ecx, dword ptr [ebp - 0ch]
    loc_0066ca50:
        mov dword ptr fs:[00h], ecx
    loc_0066ca57:
        pop edi
    loc_0066ca58:
        pop esi
    loc_0066ca59:
        pop ebx
    loc_0066ca5a:
        mov esp, ebp
    loc_0066ca5c:
        pop ebp
    loc_0066ca5d:
        ret 0ch
    loc_0066ca60:
        lea eax, [ebp - 024h]
    loc_0066ca63:
        push ebx
    loc_0066ca64:
        push eax
    loc_0066ca65:
        mov ecx, edi
    loc_0066ca67:
        call accept_worker_payload_0066c7b0
    loc_0066ca6c:
        mov esi, eax
    loc_0066ca6e:
        jmp loc_0066ca9e
    loc_0066ca70:
        mov eax, 0186cbh
    loc_0066ca75:
        mov ecx, dword ptr [ebp - 0ch]
    loc_0066ca78:
        mov dword ptr fs:[00h], ecx
    loc_0066ca7f:
        pop edi
    loc_0066ca80:
        pop esi
    loc_0066ca81:
        pop ebx
    loc_0066ca82:
        mov esp, ebp
    loc_0066ca84:
        pop ebp
    loc_0066ca85:
        ret 0ch
    loc_0066ca88:
        mov dword ptr [ebp + 0ch], 0186cch
    loc_0066ca8f:
        mov eax, offset loc_0066ca95
    loc_0066ca94:
        ret
    loc_0066ca95:
        mov edi, dword ptr [ebp - 014h]
    loc_0066ca98:
        mov ebx, dword ptr [ebp + 010h]
    loc_0066ca9b:
        mov esi, dword ptr [ebp + 0ch]
    loc_0066ca9e:
        test esi, esi
    loc_0066caa0:
        mov dword ptr [ebp - 04h], 0ffffffffh
    loc_0066caa7:
        je loc_0066cab2
    loc_0066caa9:
        push ebx
    loc_0066caaa:
        push esi
    loc_0066caab:
        mov ecx, edi
    loc_0066caad:
        call finish_worker_protocol_reply_0066c490
    loc_0066cab2:
        mov ecx, dword ptr [ebp - 0ch]
    loc_0066cab5:
        mov eax, esi
    loc_0066cab7:
        pop edi
    loc_0066cab8:
        pop esi
    loc_0066cab9:
        mov dword ptr fs:[00h], ecx
    loc_0066cac0:
        pop ebx
    loc_0066cac1:
        mov esp, ebp
    loc_0066cac3:
        pop ebp
    loc_0066cac4:
        ret 0ch
    }
}
}
#pragma runtime_checks("", restore)
