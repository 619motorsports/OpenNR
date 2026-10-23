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
namespace nr2003::core {
// Main 006C8345, 17 bytes; retain published native homes.
__declspec(naked) void __fastcall construct_native_exception_006c8345(void*, void*) {
    __asm {
    loc_006c8345:
        mov eax, ecx
    loc_006c8347:
        and dword ptr [eax + 04h], 00h
    loc_006c834b:
        and dword ptr [eax + 08h], 00h
    loc_006c834f:
        mov dword ptr [eax], offset protocol_native_view_006ffaf8
    loc_006c8355:
        ret
    }
}
// Main 006C8372, 61 bytes; retain published native homes.
__declspec(naked) void* __fastcall copy_native_exception_message_006c8372(void*, void*, const char**) {
    __asm {
    loc_006c8372:
        push esi
    loc_006c8373:
        push edi
    loc_006c8374:
        mov edi, dword ptr [esp + 0ch]
    loc_006c8378:
        mov esi, ecx
    loc_006c837a:
        mov dword ptr [esi], offset protocol_native_view_006ffaf8
    loc_006c8380:
        push dword ptr [edi]
    loc_006c8382:
        call crt_strlen_006cbb00
    loc_006c8387:
        inc eax
    loc_006c8388:
        push eax
    loc_006c8389:
        call allocate_no_track_object_00401d10
    loc_006c838e:
        pop ecx
    loc_006c838f:
        mov dword ptr [esi + 04h], eax
    loc_006c8392:
        test eax, eax
    loc_006c8394:
        pop ecx
    loc_006c8395:
        je loc_006c83a1
    loc_006c8397:
        push dword ptr [edi]
    loc_006c8399:
        push eax
    loc_006c839a:
        call crt_strcpy_006d3a20
    loc_006c839f:
        pop ecx
    loc_006c83a0:
        pop ecx
    loc_006c83a1:
        mov dword ptr [esi + 08h], 01h
    loc_006c83a8:
        mov eax, esi
    loc_006c83aa:
        pop edi
    loc_006c83ab:
        pop esi
    loc_006c83ac:
        ret 04h
    }
}
// Main 006C843B, 58 bytes; retain published native homes.
__declspec(naked) void __stdcall raise_native_cpp_exception_006c843b(void*, const void*) {
    __asm {
    loc_006c843b:
        push ebp
    loc_006c843c:
        mov ebp, esp
    loc_006c843e:
        sub esp, 020h
    loc_006c8441:
        mov eax, dword ptr [ebp + 08h]
    loc_006c8444:
        push esi
    loc_006c8445:
        push edi
    loc_006c8446:
        push 08h
    loc_006c8448:
        pop ecx
    loc_006c8449:
        mov esi, offset protocol_native_view_006ffb18
    loc_006c844e:
        lea edi, [ebp - 020h]
    loc_006c8451:
        rep movsd
    loc_006c8453:
        mov dword ptr [ebp - 08h], eax
    loc_006c8456:
        mov eax, dword ptr [ebp + 0ch]
    loc_006c8459:
        mov dword ptr [ebp - 04h], eax
    loc_006c845c:
        lea eax, [ebp - 0ch]
    loc_006c845f:
        push eax
    loc_006c8460:
        push dword ptr [ebp - 010h]
    loc_006c8463:
        push dword ptr [ebp - 01ch]
    loc_006c8466:
        push dword ptr [ebp - 020h]
    loc_006c8469:
        call dword ptr [RaiseException]
    loc_006c846f:
        pop edi
    loc_006c8470:
        pop esi
    loc_006c8471:
        leave
    loc_006c8472:
        ret 08h
    }
}
// Main 006D9D10, 89 bytes; retain published native homes.
__declspec(naked) void __cdecl throw_native_string_length_006d9d10() {
    __asm {
    loc_006d9d10:
        mov eax, offset protocol_native_handler_006e8174
    loc_006d9d15:
        call native_cpp_exception_prolog_006dad1c
    loc_006d9d1a:
        sub esp, 030h
    loc_006d9d1d:
        mov al, byte ptr [ebp - 0dh]
    loc_006d9d20:
        push esi
    loc_006d9d21:
        push 00h
    loc_006d9d23:
        lea ecx, [ebp - 020h]
    loc_006d9d26:
        mov byte ptr [ebp - 020h], al
    loc_006d9d29:
        call reset_native_string_0062e250
    loc_006d9d2e:
        mov esi, offset protocol_native_view_00700b08
    loc_006d9d33:
        push esi
    loc_006d9d34:
        call crt_strlen_006cbb00
    loc_006d9d39:
        pop ecx
    loc_006d9d3a:
        push eax
    loc_006d9d3b:
        push esi
    loc_006d9d3c:
        lea ecx, [ebp - 020h]
    loc_006d9d3f:
        call assign_native_text_00630d80
    loc_006d9d44:
        and dword ptr [ebp - 04h], 00h
    loc_006d9d48:
        lea eax, [ebp - 020h]
    loc_006d9d4b:
        push eax
    loc_006d9d4c:
        lea ecx, [ebp - 03ch]
    loc_006d9d4f:
        call construct_native_string_exception_006d9d6a
    loc_006d9d54:
        lea eax, [ebp - 03ch]
    loc_006d9d57:
        push offset protocol_native_view_00712c60
    loc_006d9d5c:
        push eax
    loc_006d9d5d:
        mov dword ptr [ebp - 03ch], offset protocol_native_view_00700afc
    loc_006d9d64:
        call raise_native_cpp_exception_006c843b
    }
}
// Main 006D9F3C, 89 bytes; retain published native homes.
__declspec(naked) void __cdecl throw_native_string_position_006d9f3c() {
    __asm {
    loc_006d9f3c:
        mov eax, offset protocol_native_handler_006e81d8
    loc_006d9f41:
        call native_cpp_exception_prolog_006dad1c
    loc_006d9f46:
        sub esp, 030h
    loc_006d9f49:
        mov al, byte ptr [ebp - 0dh]
    loc_006d9f4c:
        push esi
    loc_006d9f4d:
        push 00h
    loc_006d9f4f:
        lea ecx, [ebp - 020h]
    loc_006d9f52:
        mov byte ptr [ebp - 020h], al
    loc_006d9f55:
        call reset_native_string_0062e250
    loc_006d9f5a:
        mov esi, offset protocol_native_view_00700b3c
    loc_006d9f5f:
        push esi
    loc_006d9f60:
        call crt_strlen_006cbb00
    loc_006d9f65:
        pop ecx
    loc_006d9f66:
        push eax
    loc_006d9f67:
        push esi
    loc_006d9f68:
        lea ecx, [ebp - 020h]
    loc_006d9f6b:
        call assign_native_text_00630d80
    loc_006d9f70:
        and dword ptr [ebp - 04h], 00h
    loc_006d9f74:
        lea eax, [ebp - 020h]
    loc_006d9f77:
        push eax
    loc_006d9f78:
        lea ecx, [ebp - 03ch]
    loc_006d9f7b:
        call construct_native_string_exception_006d9d6a
    loc_006d9f80:
        lea eax, [ebp - 03ch]
    loc_006d9f83:
        push offset protocol_native_view_00712d88
    loc_006d9f88:
        push eax
    loc_006d9f89:
        mov dword ptr [ebp - 03ch], offset protocol_native_view_00700b30
    loc_006d9f90:
        call raise_native_cpp_exception_006c843b
    }
}
// Main 006D9D6A, 100 bytes; retain published native homes.
__declspec(naked) void* __fastcall construct_native_string_exception_006d9d6a(void*, void*, const void*) {
    __asm {
    loc_006d9d6a:
        mov eax, offset protocol_native_handler_006e8188
    loc_006d9d6f:
        call native_cpp_exception_prolog_006dad1c
    loc_006d9d74:
        push ecx
    loc_006d9d75:
        push ecx
    loc_006d9d76:
        push ebx
    loc_006d9d77:
        push esi
    loc_006d9d78:
        lea eax, [ebp - 010h]
    loc_006d9d7b:
        push edi
    loc_006d9d7c:
        mov esi, ecx
    loc_006d9d7e:
        push eax
    loc_006d9d7f:
        mov dword ptr [ebp - 014h], esi
    loc_006d9d82:
        mov dword ptr [ebp - 010h], offset layout_default_selection_008ce020
    loc_006d9d89:
        call copy_native_exception_message_006c8372
    loc_006d9d8e:
        mov ebx, dword ptr [ebp + 08h]
    loc_006d9d91:
        and dword ptr [ebp - 04h], 00h
    loc_006d9d95:
        lea edi, [esi + 0ch]
    loc_006d9d98:
        push 00h
    loc_006d9d9a:
        mov al, byte ptr [ebx]
    loc_006d9d9c:
        mov ecx, edi
    loc_006d9d9e:
        mov byte ptr [edi], al
    loc_006d9da0:
        call reset_native_string_0062e250
    loc_006d9da5:
        push dword ptr [protocol_native_view_00700b28]
    loc_006d9dab:
        mov ecx, edi
    loc_006d9dad:
        push 00h
    loc_006d9daf:
        push ebx
    loc_006d9db0:
        call assign_native_substring_0062e040
    loc_006d9db5:
        mov ecx, dword ptr [ebp - 0ch]
    loc_006d9db8:
        mov dword ptr [esi], offset protocol_native_view_00700b1c
    loc_006d9dbe:
        mov eax, esi
    loc_006d9dc0:
        pop edi
    loc_006d9dc1:
        pop esi
    loc_006d9dc2:
        pop ebx
    loc_006d9dc3:
        mov dword ptr fs:[00h], ecx
    loc_006d9dca:
        leave
    loc_006d9dcb:
        ret 04h
    }
}
// Main 006DAD1C, 31 bytes; retain published native homes.
__declspec(naked) void __cdecl native_cpp_exception_prolog_006dad1c() {
    __asm {
    loc_006dad1c:
        push -01h
    loc_006dad1e:
        push eax
    loc_006dad1f:
        mov eax, dword ptr fs:[00h]
    loc_006dad25:
        push eax
    loc_006dad26:
        mov eax, dword ptr [esp + 0ch]
    loc_006dad2a:
        mov dword ptr fs:[00h], esp
    loc_006dad31:
        mov dword ptr [esp + 0ch], ebp
    loc_006dad35:
        lea ebp, [esp + 0ch]
    loc_006dad39:
        push eax
    loc_006dad3a:
        ret
    }
}
}
#pragma runtime_checks("", restore)
