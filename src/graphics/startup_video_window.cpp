#include "startup_video.h"

namespace nr2003::graphics {

// NR2003.exe 4E8270..4E83AC; native paths remain unrun.
__declspec(naked) LRESULT __stdcall startup_video_window_proc_004e8270(HWND, UINT, WPARAM, LPARAM) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0ch]
        push edi
        mov edi, dword ptr [esp + 018h]
        cmp esi, 047h
        ja loc_4e835f
        je loc_4e833f
        lea eax, [esi - 07h]
        cmp eax, 03fh
        ja loc_4e838d
        xor ecx, ecx
        mov cl, byte ptr [eax + startup_video_message_map_004e83c8]
        jmp dword ptr [4*ecx + startup_video_message_targets_004e83b0]
        mov edx, dword ptr [startup_video_movie_00986ce8]
        push 01h
        push edx
        call dword ptr [BinkPause]
        jmp loc_4e838d
        mov eax, dword ptr [startup_video_movie_00986ce8]
        push 00h
        push eax
        call dword ptr [BinkPause]
        jmp loc_4e838d
        mov ecx, dword ptr [esp + 0ch]
        push ecx
        call paint_startup_video_004e8410
        mov eax, dword ptr [startup_video_buffer_00986cec]
        add esp, 04h
        test eax, eax
        je loc_4e82ec
        push 01h
        push 00h
        push eax
        call dword ptr [BinkBufferBlit]
    loc_4e82ec:
        pop edi
        xor eax, eax
        pop esi
        ret 010h
        pop edi
        mov eax, 01h
        pop esi
        ret 010h
        test byte ptr [edi + 018h], 02h
        jne loc_4e838d
        mov eax, dword ptr [startup_video_buffer_00986cec]
        test eax, eax
        je loc_4e838d
        mov edx, dword ptr [edi + 08h]
        mov ecx, dword ptr [edi + 0ch]
        mov dword ptr [esp + 010h], edx
        mov dword ptr [esp + 018h], ecx
        lea edx, [esp + 018h]
        lea ecx, [esp + 010h]
        push edx
        push ecx
        push eax
        call dword ptr [BinkBufferCheckWinPos]
        mov edx, dword ptr [esp + 010h]
        mov eax, dword ptr [esp + 018h]
        mov dword ptr [edi + 08h], edx
        mov dword ptr [edi + 0ch], eax
        jmp loc_4e838d
    loc_4e833f:
        mov eax, dword ptr [startup_video_buffer_00986cec]
        test eax, eax
        je loc_4e838d
        mov ecx, dword ptr [startup_video_y_00986ce0]
        mov edx, dword ptr [startup_video_x_00986cdc]
        push ecx
        push edx
        push eax
        call dword ptr [BinkBufferSetOffset]
        jmp loc_4e838d
    loc_4e835f:
        cmp esi, 0204h
        ja loc_4e837b
        je loc_4e8383
        cmp esi, 0102h
        je loc_4e8383
        cmp esi, 0201h
        je loc_4e8383
        jmp loc_4e838d
    loc_4e837b:
        cmp esi, 0207h
        jne loc_4e838d
    loc_4e8383:
        mov dword ptr [startup_video_stop_00986cf4], 01h
    loc_4e838d:
        mov eax, dword ptr [esp + 014h]
        mov ecx, dword ptr [startup_window_00986ce4]
        mov edx, dword ptr [startup_video_previous_proc_00986cf0]
        push edi
        push eax
        push esi
        push ecx
        push edx
        call dword ptr [CallWindowProcA]
        pop edi
        pop esi
        ret 010h
    }
}


// NR2003.exe 4E8410..4E844B; native paths remain unrun.
__declspec(naked) void __cdecl paint_startup_video_004e8410(HWND) {
    __asm {
        sub esp, 040h
        // Original LEA retains the explicit zero displacement.
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        push esi
        mov esi, dword ptr [esp + 048h]
        push eax
        push esi
        call dword ptr [BeginPaint]
        push 042h
        push 01000h
        push 01000h
        push 00h
        push 00h
        push eax
        call dword ptr [PatBlt]
        lea ecx, [esp + 04h]
        push ecx
        push esi
        call dword ptr [EndPaint]
        pop esi
        add esp, 040h
        ret
    }
}

}
