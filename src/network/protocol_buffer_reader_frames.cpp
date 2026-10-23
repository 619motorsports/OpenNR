#include "network/protocol_buffer_reader.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include "menus/layout_button_shared.h"
#include "menus/view_object_initialize.h"
#include "core/crt_memory.h"
#include "core/crt_error_text.h"
#include <windows.h>

using namespace nr2003::core;
using namespace nr2003::network;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 006514B0, 26 bytes; retain published native homes.
__declspec(naked) void* __fastcall construct_protocol_reader_006514b0(void*, void*, const void*, std::uint32_t) {
    __asm {
    loc_006514b0:
        mov eax, dword ptr [esp + 08h]
    loc_006514b4:
        push esi
    loc_006514b5:
        mov esi, ecx
    loc_006514b7:
        mov ecx, dword ptr [esp + 08h]
    loc_006514bb:
        push eax
    loc_006514bc:
        push ecx
    loc_006514bd:
        mov ecx, esi
    loc_006514bf:
        call reset_protocol_reader_006514d0
    loc_006514c4:
        mov eax, esi
    loc_006514c6:
        pop esi
    loc_006514c7:
        ret 08h
    }
}
// Main 006514D0, 30 bytes; retain published native homes.
__declspec(naked) void __fastcall reset_protocol_reader_006514d0(void*, void*, const void*, std::uint32_t) {
    __asm {
    loc_006514d0:
        mov eax, dword ptr [esp + 04h]
    loc_006514d4:
        mov edx, dword ptr [esp + 08h]
    loc_006514d8:
        mov dword ptr [ecx + 04h], eax
    loc_006514db:
        xor al, al
    loc_006514dd:
        mov dword ptr [ecx + 08h], edx
    loc_006514e0:
        mov byte ptr [ecx + 0ch], al
    loc_006514e3:
        mov byte ptr [ecx + 0dh], al
    loc_006514e6:
        call rewind_protocol_reader_006519a0
    loc_006514eb:
        ret 08h
    }
}
// Main 006514F0, 252 bytes; retain published native homes.
__declspec(naked) void* __fastcall take_protocol_bytes_006514f0(void*, void*, std::uint32_t) {
    __asm {
    loc_006514f0:
        mov eax, dword ptr fs:[00h]
    loc_006514f6:
        push -01h
    loc_006514f8:
        push offset protocol_native_handler_006dee78
    loc_006514fd:
        push eax
    loc_006514fe:
        mov dword ptr fs:[00h], esp
    loc_00651505:
        mov eax, dword ptr [ecx + 08h]
    loc_00651508:
        mov edx, dword ptr [ecx]
    loc_0065150a:
        sub esp, 02ch
    loc_0065150d:
        sub eax, edx
    loc_0065150f:
        push esi
    loc_00651510:
        mov esi, dword ptr [esp + 040h]
    loc_00651514:
        cmp eax, esi
    loc_00651516:
        jae loc_006515d1
    loc_0065151c:
        mov al, byte ptr [esp + 040h]
    loc_00651520:
        push ebx
    loc_00651521:
        push ebp
    loc_00651522:
        push edi
    loc_00651523:
        mov byte ptr [esp + 010h], al
    loc_00651527:
        mov edi, offset protocol_native_view_00757aec
    loc_0065152c:
        or ecx, -01h
    loc_0065152f:
        xor eax, eax
    loc_00651531:
        xor ebx, ebx
    loc_00651533:
        push 01h
    loc_00651535:
        repne scasb
    loc_00651537:
        not ecx
    loc_00651539:
        dec ecx
    loc_0065153a:
        mov dword ptr [esp + 018h], ebx
    loc_0065153e:
        mov ebp, ecx
    loc_00651540:
        lea ecx, [esp + 014h]
    loc_00651544:
        push ebp
    loc_00651545:
        mov dword ptr [esp + 020h], ebx
    loc_00651549:
        mov dword ptr [esp + 024h], ebx
    loc_0065154d:
        call reserve_native_string_00630f30
    loc_00651552:
        test al, al
    loc_00651554:
        je loc_00651579
    loc_00651556:
        mov edi, dword ptr [esp + 014h]
    loc_0065155a:
        mov ecx, ebp
    loc_0065155c:
        mov edx, ecx
    loc_0065155e:
        mov esi, offset protocol_native_view_00757aec
    loc_00651563:
        shr ecx, 02h
    loc_00651566:
        rep movsd
    loc_00651568:
        mov ecx, edx
    loc_0065156a:
        push ebp
    loc_0065156b:
        and ecx, 03h
    loc_0065156e:
        rep movsb
    loc_00651570:
        lea ecx, [esp + 014h]
    loc_00651574:
        call terminate_native_string_00630f10
    loc_00651579:
        lea ecx, [esp + 020h]
    loc_0065157d:
        mov dword ptr [esp + 044h], ebx
    loc_00651581:
        call construct_native_exception_006c8345
    loc_00651586:
        mov al, byte ptr [esp + 04ch]
    loc_0065158a:
        push ebx
    loc_0065158b:
        lea ecx, [esp + 030h]
    loc_0065158f:
        mov byte ptr [esp + 048h], 01h
    loc_00651594:
        mov byte ptr [esp + 030h], al
    loc_00651598:
        call reset_native_string_0062e250
    loc_0065159d:
        push -01h
    loc_0065159f:
        lea ecx, [esp + 014h]
    loc_006515a3:
        push ebx
    loc_006515a4:
        push ecx
    loc_006515a5:
        lea ecx, [esp + 038h]
    loc_006515a9:
        mov byte ptr [esp + 050h], 02h
    loc_006515ae:
        mov dword ptr [esp + 02ch], offset protocol_native_view_006fcb80
    loc_006515b6:
        call assign_native_substring_0062e040
    loc_006515bb:
        lea edx, [esp + 020h]
    loc_006515bf:
        push offset protocol_native_view_00705d60
    loc_006515c4:
        push edx
    loc_006515c5:
        mov byte ptr [esp + 04ch], bl
    loc_006515c9:
        call raise_native_cpp_exception_006c843b
    loc_006515ce:
        pop edi
    loc_006515cf:
        pop ebp
    loc_006515d0:
        pop ebx
    loc_006515d1:
        mov eax, dword ptr [ecx + 04h]
    loc_006515d4:
        add eax, edx
    loc_006515d6:
        add edx, esi
    loc_006515d8:
        mov dword ptr [ecx], edx
    loc_006515da:
        mov ecx, dword ptr [esp + 030h]
    loc_006515de:
        pop esi
    loc_006515df:
        mov dword ptr fs:[00h], ecx
    loc_006515e6:
        add esp, 038h
    loc_006515e9:
        ret 04h
    }
}
// Main 00651630, 10 bytes; retain published native homes.
__declspec(naked) std::uint32_t __fastcall read_protocol_byte_00651630(void*, void*) {
    __asm {
    loc_00651630:
        push 01h
    loc_00651632:
        call take_protocol_bytes_006514f0
    loc_00651637:
        mov al, byte ptr [eax]
    loc_00651639:
        ret
    }
}
// Main 00651640, 11 bytes; retain published native homes.
__declspec(naked) std::uint32_t __fastcall read_protocol_word_00651640(void*, void*) {
    __asm {
    loc_00651640:
        push 02h
    loc_00651642:
        call take_protocol_bytes_006514f0
    loc_00651647:
        mov ax, word ptr [eax]
    loc_0065164a:
        ret
    }
}
// Main 00651650, 10 bytes; retain published native homes.
__declspec(naked) std::uint32_t __fastcall read_protocol_dword_00651650(void*, void*) {
    __asm {
    loc_00651650:
        push 04h
    loc_00651652:
        call take_protocol_bytes_006514f0
    loc_00651657:
        mov eax, dword ptr [eax]
    loc_00651659:
        ret
    }
}
// Main 006519A0, 7 bytes; retain published native homes.
__declspec(naked) void __fastcall rewind_protocol_reader_006519a0(void*, void*) {
    __asm {
    loc_006519a0:
        mov dword ptr [ecx], 00h
    loc_006519a6:
        ret
    }
}
}
#pragma runtime_checks("", restore)
