#include "startup_window.h"
#include "main_image.h"

#include <Windows.h>

namespace nr2003::core {

using namespace nr2003::graphics;
using nr2003::menus::MainImage;
using nr2003::menus::image_table_006f380c;

// NR2003.exe 004E8450..004E8D44; native window, image, and text paths remain unrun.
__declspec(naked) void __cdecl begin_window_004e8450(const char*, const char*, const char*,
    const char*, std::uint8_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        sub esp, 0138h
        push esi
        push edi
        xor edi, edi
        mov esi, OFFSET startup_dib_table_006f3810
        push edi
        mov dword ptr [esp + 068h], edi
        mov dword ptr [esp + 06ch], edi
        mov dword ptr [esp + 070h], edi
        mov dword ptr [esp + 074h], edi
        mov dword ptr [esp + 078h], edi
        mov dword ptr [esp + 07ch], edi
        mov dword ptr [esp + 080h], edi
        mov dword ptr [esp + 084h], edi
        mov dword ptr [esp + 088h], edi
        mov dword ptr [esp + 08ch], edi
        mov dword ptr [esp + 064h], esi
        call dword ptr [ShowCursor]
        call dword ptr [GetActiveWindow]
        cmp eax, edi
        mov dword ptr [startup_window_00986ce4], eax
        jne loc_4e84de
        call startup_handle_005cfe9a
        cmp eax, edi
        je loc_4e84bf
        mov eax, dword ptr [eax]
        mov dword ptr [startup_window_00986ce4], eax
        jmp loc_4e84c4
    loc_4e84bf:
        mov eax, dword ptr [startup_window_00986ce4]
    loc_4e84c4:
        cmp eax, edi
        jne loc_4e84de
        lea ecx, [esp + 060h]
        mov dword ptr [esp + 060h], esi
        call clear_startup_dib_005d7950
        pop edi
        pop esi
        add esp, 0138h
        ret
    loc_4e84de:
        mov ecx, dword ptr [esp + 014ch]
        push ebx
        push ebp
        push ecx
        push eax
        call dword ptr [SetWindowTextA]
        mov al, byte ptr [esp + 015ch]
        mov ebp, dword ptr [esp + 0168h]
        test al, al
        mov dword ptr [esp + 018h], edi
        mov dword ptr [esp + 01ch], edi
        je loc_4e85fe
        mov edx, dword ptr [startup_window_00986ce4]
        push edx
        call dword ptr [GetDC]
        mov esi, eax
        push 0ch
        push esi
        call dword ptr [GetDeviceCaps]
        mov ebx, eax
        mov eax, dword ptr [startup_window_00986ce4]
        push esi
        push eax
        call dword ptr [ReleaseDC]
        cmp ebx, 010h
        jae loc_4e8595
        mov ecx, 025h
        xor eax, eax
        lea edi, [esp + 0b4h]
        push 04h
        rep stosd
        lea ecx, [esp + 0b8h]
        mov word ptr [esp + 0dch], 094h
        push ecx
        mov dword ptr [esp + 0124h], ebx
        mov dword ptr [esp + 0128h], 0280h
        mov dword ptr [esp + 012ch], 01e0h
        mov dword ptr [esp + 0e4h], 01c0000h
        call dword ptr [ChangeDisplaySettingsA]
        test eax, eax
        je loc_4e86c7
        xor edi, edi
    loc_4e8595:
        mov edx, dword ptr [startup_window_00986ce4]
        push edx
        call dword ptr [GetParent]
        cmp eax, edi
        jne loc_4e85ac
        call dword ptr [GetDesktopWindow]
    loc_4e85ac:
        lea ecx, [esp + 028h]
        push ecx
        push eax
        call dword ptr [GetWindowRect]
        mov ecx, dword ptr [esp + 028h]
        mov edx, dword ptr [esp + 030h]
        mov esi, dword ptr [esp + 034h]
        mov edi, dword ptr [esp + 02ch]
        lea eax, [ecx + edx]
        push 00h
        sar eax, 1
        sub eax, 0140h
        push esi
        mov dword ptr [esp + 020h], eax
        lea eax, [esi + edi]
        push edx
        mov edx, dword ptr [startup_window_00986ce4]
        sar eax, 1
        push edi
        push ecx
        sub eax, 0f0h
        push -01h
        push edx
        mov dword ptr [esp + 038h], eax
        call dword ptr [SetWindowPos]
        jmp loc_4e86c7
    loc_4e85fe:
        mov esi, dword ptr [esp + 016ch]
        lea eax, [ebp - 0280h]
        sar eax, 1
        mov dword ptr [esp + 018h], eax
        lea eax, [esi - 01e0h]
        sar eax, 1
        mov dword ptr [esp + 01ch], eax
        mov eax, dword ptr [startup_window_00986ce4]
        push -010h
        push eax
        call dword ptr [GetWindowLongA]
        mov ecx, dword ptr [startup_window_00986ce4]
        or eax, 0ca0000h
        push eax
        push -010h
        push ecx
        call dword ptr [SetWindowLongA]
        mov edx, dword ptr [startup_window_00986ce4]
        push edi
        push edx
        call dword ptr [GetSystemMenu]
        push edi
        push 0f060h
        push eax
        call dword ptr [DeleteMenu]
        mov edi, dword ptr [esp + 0160h]
        mov eax, dword ptr [startup_window_00986ce4]
        mov ebx, dword ptr [SetWindowPos]
        push 020h
        push esi
        mov esi, dword ptr [esp + 016ch]
        push ebp
        push esi
        push edi
        push -02h
        push eax
        call ebx
        mov edx, dword ptr [startup_window_00986ce4]
        lea ecx, [esp + 028h]
        push ecx
        push edx
        call dword ptr [GetClientRect]
        mov eax, dword ptr [esp + 016ch]
        mov edx, dword ptr [esp + 034h]
        push 00h
        lea ecx, [eax + eax]
        mov eax, dword ptr [esp + 030h]
        sub ecx, edx
        lea edx, [ebp + ebp]
        add ecx, eax
        mov eax, dword ptr [esp + 02ch]
        push ecx
        mov ecx, dword ptr [esp + 038h]
        sub edx, ecx
        add edx, eax
        mov eax, dword ptr [startup_window_00986ce4]
        push edx
        push esi
        push edi
        push -02h
        push eax
        call ebx
    loc_4e86c7:
        mov ecx, dword ptr [startup_window_00986ce4]
        mov esi, dword ptr [ShowWindow]
        push 01h
        push ecx
        call esi
        mov edx, dword ptr [startup_window_00986ce4]
        push edx
        call dword ptr [UpdateWindow]
        mov eax, dword ptr [startup_window_00986ce4]
        push 01h
        push eax
        call esi
        mov ecx, dword ptr [startup_window_00986ce4]
        push ecx
        call dword ptr [SetForegroundWindow]
        mov edx, dword ptr [startup_window_00986ce4]
        push edx
        call dword ptr [SetFocus]
        mov eax, dword ptr [startup_window_00986ce4]
        push eax
        call dword ptr [SetActiveWindow]
        mov esi, dword ptr [PeekMessageA]
        push 01h
        push 00h
        push 00h
        lea ecx, [esp + 0a4h]
        push 00h
        push ecx
        call esi
        test eax, eax
        je loc_4e8781
        mov edi, dword ptr [TranslateMessage]
        mov ebx, dword ptr [DispatchMessageA]
    loc_4e873d:
        cmp dword ptr [esp + 09ch], 012h
        je loc_4e8773
        lea edx, [esp + 098h]
        push edx
        call edi
        lea eax, [esp + 098h]
        push eax
        call ebx
        push 01h
        push 00h
        push 00h
        lea ecx, [esp + 0a4h]
        push 00h
        push ecx
        call esi
        test eax, eax
        jne loc_4e873d
        jmp loc_4e8781
    loc_4e8773:
        mov edx, dword ptr [esp + 0a0h]
        push edx
        call dword ptr [PostQuitMessage]
    loc_4e8781:
        cmp ebp, 0280h
        jl loc_4e87b0
        cmp dword ptr [esp + 016ch], 01e0h
        jl loc_4e87b0
        mov eax, dword ptr [esp + 01ch]
        mov ecx, dword ptr [esp + 018h]
        mov edx, dword ptr [esp + 0158h]
        push eax
        push ecx
        push edx
        call startup_intro_004e7e90
        add esp, 0ch
    loc_4e87b0:
        mov eax, dword ptr [startup_window_00986ce4]
        push 018h
        push 01e0h
        push 0280h
        push eax
        lea ecx, [esp + 078h]
        call create_startup_dib_005d77e0
        test eax, eax
        je loc_4e8b60
        call startup_home_005cfd1a
        push eax
        call startup_chdir_005cfd14
        add esp, 04h
        test eax, eax
        je loc_4e8b60
        lea ecx, [esp + 05ch]
        push 018h
        push ecx
        call startup_allocate_005cfce4
        add esp, 08h
        test eax, eax
        je loc_4e8b60
        mov esi, dword ptr [esp + 05ch]
        mov ebx, esi
        test esi, esi
        mov dword ptr [esp + 024h], ebx
        je loc_4e8b60
        add esi, 04h
        lea edx, [esp + 020h]
        xor ebp, ebp
        push OFFSET startup_copyright_00748414
        push edx
        mov dword ptr [esp + 05ch], esi
        mov dword ptr [esi], 01h
        mov dword ptr [ebx + 08h], ebp
        mov dword ptr [ebx + 0ch], ebp
        mov dword ptr [ebx + 010h], ebp
        mov dword ptr [ebx + 014h], ebp
        mov dword ptr [ebx], OFFSET image_table_006f380c
        call startup_open_005cfd0e
        add esp, 08h
        cmp eax, 01h
        jne loc_4e8b4d
        mov eax, dword ptr [esp + 020h]
        push eax
        call startup_file_name_005cfea0
        mov ecx, dword ptr [esp + 024h]
        add esp, 04h
        push ecx
        push eax
        mov ecx, ebx
        call MainImage::decode_stp_005d7b40
        cmp eax, 01h
        jne loc_4e8b40
        mov edi, dword ptr [esp + 078h]
        cmp edi, ebp
        mov dword ptr [esp + 038h], edi
        je loc_4e8b40
        mov ecx, dword ptr [esp + 074h]
        mov esi, dword ptr [ebx + 0ch]
        mov edx, ecx
        xor eax, eax
        shr ecx, 02h
        rep stosd
        mov ecx, edx
        and ecx, 03h
        rep stosb
        mov eax, dword ptr [esp + 090h]
        mov dword ptr [esp + 04ch], eax
        mov eax, dword ptr [esi + 08h]
        test eax, eax
        jle loc_4e8b1d
    loc_4e88ae:
        cmp ebp, dword ptr [esp + 088h]
        jge loc_4e8b1d
        mov eax, dword ptr [esi + 04h]
        mov ebx, dword ptr [esp + 038h]
        xor edi, edi
        mov dword ptr [esp + 050h], ebx
        cmp eax, edi
        jle loc_4e8aff
        mov dword ptr [esp + 048h], edi
    loc_4e88d4:
        cmp edi, dword ptr [esp + 084h]
        jge loc_4e8aff
        mov eax, dword ptr [esi]
        add eax, -03h
        cmp eax, 08h
        ja loc_4e8abb
        jmp dword ptr [4*eax + startup_format_table_004e8d48]
        mov eax, dword ptr [esi + 0ch]
        mov edx, dword ptr [esi + 010h]
        imul eax, ebp
        mov ecx, dword ptr [esp + 048h]
        add eax, edx
        add eax, ecx
        mov cl, byte ptr [eax]
        mov dl, byte ptr [eax + 01h]
        inc eax
        mov al, byte ptr [eax + 01h]
        mov byte ptr [esp + 011h], dl
        mov byte ptr [esp + 010h], al
        mov byte ptr [esp + 012h], cl
        mov byte ptr [esp + 013h], -01h
        jmp loc_4e8acf
        mov ecx, dword ptr [esi + 0ch]
        imul ecx, ebp
        lea eax, [ecx + 4*edi]
        mov ecx, dword ptr [esi + 010h]
        add eax, ecx
        mov cl, byte ptr [eax]
        mov dl, byte ptr [eax + 01h]
        inc eax
        mov byte ptr [esp + 017h], dl
        inc eax
        mov dl, byte ptr [eax]
        mov al, byte ptr [eax + 01h]
        mov byte ptr [esp + 010h], cl
        mov cl, byte ptr [esp + 017h]
        mov byte ptr [esp + 011h], cl
        mov byte ptr [esp + 012h], dl
        mov byte ptr [esp + 013h], al
        jmp loc_4e8acf
        mov edx, dword ptr [esi + 0ch]
        mov eax, dword ptr [esi + 010h]
        imul edx, ebp
        add edx, eax
        mov al, byte ptr [edx + edi]
        mov byte ptr [esp + 013h], -01h
        mov byte ptr [esp + 010h], al
        mov byte ptr [esp + 011h], al
        mov byte ptr [esp + 012h], al
        jmp loc_4e8acf
        mov eax, dword ptr [esi + 0ch]
        mov ecx, dword ptr [esi + 010h]
        imul eax, ebp
        add eax, ecx
        xor ecx, ecx
        mov cl, byte ptr [eax + edi]
        push ecx
        push 0ffh
        push 0ffh
        push 0ffh
        jmp loc_4e8ac6
        mov edx, dword ptr [esi + 0ch]
        mov ecx, dword ptr [esi + 010h]
        imul edx, ebp
        push 0ffh
        lea eax, [edx + 2*edi]
        xor edx, edx
        mov ax, word ptr [eax + ecx]
        mov ecx, eax
        mov dl, ah
        shl al, 03h
        mov byte ptr [esp + 05ch], al
        and dl, -08h
        mov eax, dword ptr [esp + 05ch]
        mov byte ptr [esp + 068h], dl
        shr ecx, 03h
        and cl, -04h
        and eax, 0ffh
        mov edx, dword ptr [esp + 068h]
        mov byte ptr [esp + 064h], cl
        mov ecx, dword ptr [esp + 064h]
        mov ebx, eax
        shr ebx, 05h
        and ecx, 0ffh
        or ebx, eax
        mov eax, ecx
        and edx, 0ffh
        shr eax, 06h
        or eax, ecx
        mov ecx, edx
        shr ecx, 05h
        push ebx
        or ecx, edx
        push eax
        push ecx
        lea ecx, [esp + 020h]
        call construct_startup_color_00465b80
        mov ebx, dword ptr [esp + 050h]
        jmp loc_4e8acf
        mov edx, dword ptr [esi + 0ch]
        mov ecx, dword ptr [esi + 010h]
        imul edx, ebp
        lea eax, [edx + 2*edi]
        mov ax, word ptr [eax + ecx]
        mov edx, eax
        mov ecx, eax
        shr edx, 07h
        and dl, -08h
        mov byte ptr [esp + 044h], dl
        mov dl, al
        mov ebx, dword ptr [esp + 044h]
        and eax, 08000h
        shr ecx, 02h
        shl dl, 03h
        and cl, -08h
        mov byte ptr [esp + 094h], dl
        mov byte ptr [esp + 03ch], cl
        mov ecx, dword ptr [esp + 094h]
        mov edx, dword ptr [esp + 03ch]
        and ecx, 0ffh
        and edx, 0ffh
        and ebx, 0ffh
        neg eax
        sbb eax, eax
        and eax, 0ffh
        push eax
        mov eax, ecx
        shr eax, 05h
        or eax, ecx
        mov ecx, edx
        shr ecx, 05h
        or ecx, edx
        mov edx, ebx
        shr edx, 05h
        push eax
        or edx, ebx
        push ecx
        push edx
        lea ecx, [esp + 020h]
        call construct_startup_color_00465b80
        mov ebx, dword ptr [esp + 050h]
        jmp loc_4e8acf
        push ebp
        lea eax, [esp + 014h]
        push edi
        push eax
        mov ecx, esi
        call read_startup_argb4444_004e8d70
        jmp loc_4e8acf
    loc_4e8abb:
        push 0ffh
        push 00h
        push 00h
        push 00h
    loc_4e8ac6:
        lea ecx, [esp + 020h]
        call construct_startup_color_00465b80
    loc_4e8acf:
        mov cl, byte ptr [esp + 010h]
        mov dl, byte ptr [esp + 011h]
        mov al, byte ptr [esp + 012h]
        mov byte ptr [ebx], cl
        inc ebx
        mov ecx, dword ptr [esp + 048h]
        add ecx, 03h
        mov byte ptr [ebx], dl
        inc ebx
        mov dword ptr [esp + 048h], ecx
        mov byte ptr [ebx], al
        mov eax, dword ptr [esi + 04h]
        inc ebx
        inc edi
        cmp edi, eax
        mov dword ptr [esp + 050h], ebx
        jl loc_4e88d4
    loc_4e8aff:
        mov ecx, dword ptr [esp + 04ch]
        mov edx, dword ptr [esp + 038h]
        mov eax, dword ptr [esi + 08h]
        mov ebx, dword ptr [esp + 024h]
        add edx, ecx
        inc ebp
        cmp ebp, eax
        mov dword ptr [esp + 038h], edx
        jl loc_4e88ae
    loc_4e8b1d:
        mov edx, dword ptr [esp + 01ch]
        mov eax, dword ptr [esp + 018h]
        push 01e0h
        push 0280h
        push edx
        push eax
        lea ecx, [esp + 078h]
        call present_startup_dib_005d7750
        mov esi, dword ptr [esp + 054h]
        xor ebp, ebp
    loc_4e8b40:
        mov ecx, dword ptr [esp + 020h]
        push ecx
        call startup_close_005cfd08
        add esp, 04h
    loc_4e8b4d:
        mov ecx, dword ptr [esi]
        dec ecx
        mov eax, ecx
        mov dword ptr [esi], ecx
        cmp eax, ebp
        jg loc_4e8b60
        mov edx, dword ptr [ebx]
        push 01h
        mov ecx, ebx
        call dword ptr [edx]
    loc_4e8b60:
        push 00h
        push 020h
        push 00h
        push 00h
        push 00h
        push 00h
        push 00h
        push 00h
        push 00h
        push 02bch
        push 00h
        push 00h
        push 00h
        push 010h
        call dword ptr [CreateFontA]
        mov edi, eax
        mov eax, dword ptr [startup_window_00986ce4]
        push eax
        mov dword ptr [esp + 028h], edi
        call dword ptr [GetDC]
        mov esi, eax
        test esi, esi
        je loc_4e8d29
        test edi, edi
        je loc_4e8bb3
        push edi
        push esi
        call dword ptr [SelectObject]
        mov dword ptr [esp + 020h], eax
        jmp loc_4e8bbb
    loc_4e8bb3:
        mov dword ptr [esp + 020h], 00h
    loc_4e8bbb:
        push 0ffh
        push esi
        call dword ptr [SetTextColor]
        push 00h
        push esi
        mov dword ptr [esp + 04ch], eax
        call dword ptr [SetBkColor]
        push 02h
        push esi
        mov dword ptr [esp + 054h], eax
        call dword ptr [SetBkMode]
        mov ebp, dword ptr [esp + 014ch]
        mov ebx, dword ptr [GetTextExtentPoint32A]
        test ebp, ebp
        mov dword ptr [esp + 054h], eax
        je loc_4e8c5e
        lea ecx, [esp + 03ch]
        mov edi, ebp
        push ecx
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        push ebp
        push esi
        call ebx
        mov edx, dword ptr [esp + 01ch]
        mov edi, dword ptr [esp + 040h]
        mov ecx, dword ptr [esp + 018h]
        push 05h
        lea eax, [edx + 01e0h]
        mov edx, dword ptr [esp + 040h]
        mov dword ptr [esp + 038h], eax
        sub eax, edi
        add ecx, 0ah
        sub eax, 02h
        mov dword ptr [esp + 030h], eax
        mov dword ptr [esp + 02ch], ecx
        lea eax, [edx + ecx + 04h]
        lea ecx, [esp + 02ch]
        mov dword ptr [esp + 034h], eax
        push ecx
        mov edi, ebp
        or ecx, -01h
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        push ecx
        push ebp
        push esi
        call dword ptr [DrawTextA]
        mov edi, dword ptr [esp + 024h]
    loc_4e8c5e:
        push 0ffffffh
        push esi
        call dword ptr [SetTextColor]
        mov ebp, dword ptr [esp + 0150h]
        test ebp, ebp
        je loc_4e8ce0
        mov edi, ebp
        or ecx, -01h
        xor eax, eax
        lea edx, [esp + 03ch]
        repne scasb
        not ecx
        dec ecx
        push edx
        push ecx
        push ebp
        push esi
        call ebx
        mov eax, dword ptr [esp + 01ch]
        mov ecx, dword ptr [esp + 018h]
        mov edx, dword ptr [esp + 040h]
        mov edi, dword ptr [esp + 03ch]
        add eax, 01e0h
        add ecx, 0276h
        mov dword ptr [esp + 034h], eax
        mov dword ptr [esp + 030h], ecx
        sub eax, edx
        sub ecx, edi
        sub eax, 02h
        sub ecx, 04h
        mov dword ptr [esp + 02ch], eax
        mov dword ptr [esp + 028h], ecx
        mov edi, ebp
        or ecx, -01h
        xor eax, eax
        lea edx, [esp + 028h]
        repne scasb
        not ecx
        push 05h
        dec ecx
        push edx
        push ecx
        push ebp
        push esi
        call dword ptr [DrawTextA]
        mov edi, dword ptr [esp + 024h]
    loc_4e8ce0:
        mov eax, dword ptr [esp + 054h]
        push eax
        push esi
        call dword ptr [SetBkMode]
        mov ecx, dword ptr [esp + 04ch]
        push ecx
        push esi
        call dword ptr [SetBkColor]
        mov edx, dword ptr [esp + 044h]
        push edx
        push esi
        call dword ptr [SetTextColor]
        test edi, edi
        je loc_4e8d1b
        mov eax, dword ptr [esp + 020h]
        push eax
        push esi
        call dword ptr [SelectObject]
        push edi
        call dword ptr [DeleteObject]
    loc_4e8d1b:
        mov ecx, dword ptr [startup_window_00986ce4]
        push esi
        push ecx
        call dword ptr [ReleaseDC]
    loc_4e8d29:
        lea ecx, [esp + 068h]
        mov dword ptr [esp + 068h], OFFSET startup_dib_table_006f3810
        call clear_startup_dib_005d7950
        pop ebp
        pop ebx
        pop edi
        pop esi
        add esp, 0138h
        ret
    }
}

}
