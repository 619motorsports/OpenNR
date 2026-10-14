#include "startup_video.h"

namespace nr2003::core {

using namespace nr2003::graphics;

// NR2003.exe 4E7E90..4E8116; native paths remain unrun.
__declspec(naked) void __cdecl startup_intro_004e7e90(const char*, std::int32_t, std::int32_t) {
    __asm {
        sub esp, 0120h
        push ebx
        mov ebx, dword ptr [esp + 0128h]
        test ebx, ebx
        je loc_4e810f
        call dword ptr [GetActiveWindow]
        test eax, eax
        mov dword ptr [startup_window_00986ce4], eax
        jne loc_4e7ed4
        call startup_handle_005cfe9a
        test eax, eax
        je loc_4e7ec7
        mov eax, dword ptr [eax]
        mov dword ptr [startup_window_00986ce4], eax
        jmp loc_4e7ecc
    loc_4e7ec7:
        mov eax, dword ptr [startup_window_00986ce4]
    loc_4e7ecc:
        test eax, eax
        je loc_4e810f
    loc_4e7ed4:
        push eax
        call dword ptr [SetForegroundWindow]
        mov eax, dword ptr [startup_window_00986ce4]
        push OFFSET startup_video_window_proc_004e8270
        push -04h
        push eax
        call dword ptr [SetWindowLongA]
        mov ecx, dword ptr [esp + 012ch]
        mov edx, dword ptr [esp + 0130h]
        mov dword ptr [startup_video_previous_proc_00986cf0], eax
        mov eax, dword ptr [BinkOpenDirectSound]
        push 00h
        push eax
        mov dword ptr [startup_video_x_00986cdc], ecx
        mov dword ptr [startup_video_y_00986ce0], edx
        call dword ptr [BinkSetSoundSystem]
        call startup_home_005cfd1a
        lea edx, [esp + 020h]
    loc_4e7f24:
        mov cl, byte ptr [eax]
        inc eax
        mov byte ptr [edx], cl
        inc edx
        test cl, cl
        jne loc_4e7f24
        push ebp
        push esi
        push edi
        lea edi, [esp + 02ch]
        or ecx, -01h
        xor eax, eax
        repne scasb
        mov cx, word ptr [startup_video_home_separator_00748410]
        lea edx, [esp + 02ch]
        mov word ptr [edi - 01h], cx
        mov edi, ebx
        or ecx, -01h
        push eax
        repne scasb
        not ecx
        sub edi, ecx
        mov esi, edi
        mov ebp, ecx
        mov edi, edx
        or ecx, -01h
        repne scasb
        mov ecx, ebp
        dec edi
        shr ecx, 02h
        rep movsd
        mov ecx, ebp
        mov ebp, dword ptr [BinkOpen]
        and ecx, 03h
        lea eax, [esp + 030h]
        rep movsb
        push eax
        call ebp
        test eax, eax
        mov dword ptr [startup_video_movie_00986ce8], eax
        jne loc_4e7ffe
        call startup_cd_present_005cfe94
        test al, al
        je loc_4e7ff1
        call startup_cd_home_005cfe8e
        lea edx, [esp + 02ch]
    loc_4e7f99:
        mov cl, byte ptr [eax]
        inc eax
        mov byte ptr [edx], cl
        inc edx
        test cl, cl
        jne loc_4e7f99
        lea edi, [esp + 02ch]
        or ecx, -01h
        xor eax, eax
        lea edx, [esp + 02ch]
        repne scasb
        mov cx, word ptr [startup_video_cd_separator_00748412]
        push eax
        mov word ptr [edi - 01h], cx
        mov edi, ebx
        or ecx, -01h
        repne scasb
        not ecx
        sub edi, ecx
        mov esi, edi
        mov ebx, ecx
        mov edi, edx
        or ecx, -01h
        repne scasb
        mov ecx, ebx
        dec edi
        shr ecx, 02h
        rep movsd
        mov ecx, ebx
        lea eax, [esp + 030h]
        and ecx, 03h
        push eax
        rep movsb
        call ebp
        mov dword ptr [startup_video_movie_00986ce8], eax
        jmp loc_4e7ff6
    loc_4e7ff1:
        mov eax, dword ptr [startup_video_movie_00986ce8]
    loc_4e7ff6:
        test eax, eax
        je loc_4e80f6
    loc_4e7ffe:
        mov ecx, dword ptr [eax + 04h]
        mov edx, dword ptr [eax]
        mov eax, dword ptr [startup_window_00986ce4]
        push 00h
        push ecx
        push edx
        push eax
        call dword ptr [BinkBufferOpen]
        test eax, eax
        mov dword ptr [startup_video_buffer_00986cec], eax
        je loc_4e80ea
        mov ecx, dword ptr [startup_video_y_00986ce0]
        mov edx, dword ptr [startup_video_x_00986cdc]
        push ecx
        push edx
        push eax
        call dword ptr [BinkBufferSetOffset]
        mov esi, dword ptr [PeekMessageA]
        mov edi, dword ptr [TranslateMessage]
        mov ebp, dword ptr [DispatchMessageA]
    loc_4e8047:
        push 01h
        push 00h
        push 00h
        lea eax, [esp + 01ch]
        push 00h
        push eax
        call esi
        test eax, eax
        je loc_4e80a8
        cmp dword ptr [esp + 014h], 012h
        je loc_4e8078
        lea ecx, [esp + 010h]
        push ecx
        call edi
        lea edx, [esp + 010h]
        push edx
        call ebp
        mov eax, dword ptr [startup_video_stop_00986cf4]
        test eax, eax
        je loc_4e8047
    loc_4e8078:
        mov eax, dword ptr [startup_video_movie_00986ce8]
        xor esi, esi
        cmp eax, esi
        je loc_4e8090
        push eax
        call dword ptr [BinkClose]
        mov dword ptr [startup_video_movie_00986ce8], esi
    loc_4e8090:
        mov eax, dword ptr [startup_video_buffer_00986cec]
        cmp eax, esi
        je loc_4e80f6
        push eax
        call dword ptr [BinkBufferClose]
        mov dword ptr [startup_video_buffer_00986cec], esi
        jmp loc_4e80f6
    loc_4e80a8:
        mov eax, dword ptr [startup_video_movie_00986ce8]
        push eax
        call dword ptr [BinkWait]
        test eax, eax
        jne loc_4e80d8
        mov ecx, dword ptr [startup_video_buffer_00986cec]
        mov edx, dword ptr [startup_video_movie_00986ce8]
        push ecx
        push edx
        call draw_startup_video_frame_004e8120
        add esp, 08h
        test al, al
        jne loc_4e8047
        jmp loc_4e8078
    loc_4e80d8:
        push 01f4h
        call pace_startup_video_004e8190
        add esp, 04h
        jmp loc_4e8047
    loc_4e80ea:
        mov eax, dword ptr [startup_video_movie_00986ce8]
        push eax
        call dword ptr [BinkClose]
    loc_4e80f6:
        mov ecx, dword ptr [startup_video_previous_proc_00986cf0]
        mov edx, dword ptr [startup_window_00986ce4]
        push ecx
        push -04h
        push edx
        call dword ptr [SetWindowLongA]
        pop edi
        pop esi
        pop ebp
    loc_4e810f:
        pop ebx
        add esp, 0120h
        ret
    }
}

}
