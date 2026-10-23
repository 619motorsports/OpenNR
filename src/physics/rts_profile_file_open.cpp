#include "rts_profile_file_open.h"

namespace nr::physics {

// RTS 100073E0, 321 bytes. Preserve the original public words and call packets.
__declspec(naked) std::uint32_t __cdecl rts_file_open_native_100073e0(void**, const char*) {
    __asm {
        sub esp, 040ch
        lea eax, [esp + 04h]
        push eax
        call rts_file_get_directory_10006140
        add esp, 04h
        cmp eax, 01h
        je L100073fd
        mov byte ptr [esp + 04h], 00h
    L100073fd:
        push ebx
        push ebp
        push esi
        push edi
        lea edi, [esp + 014h]
        or ecx, -01h
        xor eax, eax
        mov ebx, dword ptr [esp + 0424h]
        repne scasb
        mov cx, word ptr [rts_file_path_separator_1002b30c]
        lea edx, [esp + 014h]
        mov word ptr [edi - 01h], cx
        lea edi, [esp + 014h]
        or ecx, -01h
        push 0922h
        repne scasb
        not ecx
        dec ecx
        mov edi, ebx
        mov ebp, ecx
        or ecx, -01h
        repne scasb
        not ecx
        sub edi, ecx
        mov eax, ecx
        mov esi, edi
        mov edi, edx
        mov edx, eax
        or ecx, -01h
        xor eax, eax
        repne scasb
        mov ecx, edx
        dec edi
        shr ecx, 02h
        rep movsd
        mov ecx, edx
        lea eax, [esp + 014h]
        and ecx, 03h
        push eax
        rep movsb
        call rts_memory_allocate_1000c530
        add esp, 08h
        test eax, eax
        je L10007514
        mov ecx, dword ptr [esp + 010h]
        test ecx, ecx
        je L10007514
        lea edx, [esp + 014h]
        push ebp
        push edx
        call RtsRawFileOpaque::construct_10007350
        mov esi, eax
        test esi, esi
        je L10007514
        push 00h
        push 00h
        push ebx
        mov ecx, esi
        call RtsRawFileOpaque::open_10006e80
        mov edi, eax
        cmp edi, 01h
        jne L100074fb
        mov byte ptr [esi + 0110h], al
        lea eax, [esi + 011dh]
        mov dword ptr [esi + 0115h], eax
        mov dword ptr [esi + 0119h], eax
        mov eax, dword ptr [esp + 0420h]
        mov dword ptr [esi + 0111h], 00h
        mov byte ptr [esi + 0921h], 00h
        mov dword ptr [eax], esi
        call rts_file_log_enabled_10007a70
        test al, al
        je L100074f0
        push ebx
        push offset rts_file_open_log_1002b310
        call rts_file_log_10007a80
        add esp, 08h
    L100074f0:
        push 00h
        mov ecx, esi
        call RtsRawFileOpaque::prepare_100078a0
        mov edi, eax
    L100074fb:
        test edi, edi
        jne L10007507
        mov edx, dword ptr [esi]
        push 01h
        mov ecx, esi
        call dword ptr [edx]
    L10007507:
        mov eax, edi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 040ch
        ret
    L10007514:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 040ch
        ret
    }
}

// RTS 10009430, 700 bytes. Keep the public scratch and nested call words.
__declspec(naked) std::uint32_t __cdecl rts_profile_open_shared_10009430(void**, const char*) {
    __asm {
        sub esp, 0x424
        push ebx
        push ebp
        push esi
        lea eax, [esp + 0x10]
        push edi
        xor esi, esi
        push eax
        mov dword ptr [esp + 0x20], esi
        mov byte ptr [esp + 0x17], 0x1
        mov dword ptr [esp + 0x18], esi
        call rts_file_get_failed_callback_100063d0
        mov ebx, dword ptr [esp + 0x440]
        add esp, 0x4
        mov dword ptr [esp + 0x20], esi
    L10009461:
        lea ecx, [esp + 0x24]
        push ecx
        call rts_file_get_drive_100062c0
        add esp, 0x4
        cmp eax, 0x1
        jne L100095ea
        mov edx, dword ptr [rts_file_primary_drive_1003deec]
        push edx
        call rts_file_set_drive_10006980
        add esp, 0x4
        cmp eax, 0x1
        jne L100094a5
        mov eax, dword ptr [esp + 0x438]
        push ebx
        push eax
        call rts_file_open_raw_100064c0
        add esp, 0x8
        cmp eax, 0x1
        je L100096cf
    L100094a5:
        mov al, byte ptr [rts_file_alternate_enabled_1003def0]
        test al, al
        je L100094e5
        mov al, byte ptr [rts_file_alternate_active_1003def8]
        test al, al
        je L100094e5
        mov ecx, dword ptr [rts_file_alternate_drive_1003def4]
        push ecx
        call rts_file_set_drive_10006980
        add esp, 0x4
        cmp eax, 0x1
        jne L100094e5
        mov edx, dword ptr [esp + 0x438]
        push ebx
        push edx
        call rts_file_open_raw_100064c0
        add esp, 0x8
        cmp eax, 0x1
        je L100096cf
    L100094e5:
        lea eax, [esp + 0x2c]
        push eax
        call rts_file_get_directory_10006140
        add esp, 0x4
        cmp eax, 0x1
        je L100094fc
        mov byte ptr [esp + 0x2c], 0x0
    L100094fc:
        lea edi, [esp + 0x2c]
        or ecx, -0x1
        xor eax, eax
        lea edx, [esp + 0x2c]
        repne scasb
        mov cx, word ptr [rts_archive_path_separator_1002b42e]
        push 0x129
        mov word ptr [edi - 0x1], cx
        lea edi, [esp + 0x30]
        or ecx, -0x1
        repne scasb
        not ecx
        dec ecx
        mov edi, ebx
        mov ebp, ecx
        or ecx, -0x1
        repne scasb
        not ecx
        sub edi, ecx
        mov eax, ecx
        mov esi, edi
        mov edi, edx
        mov edx, eax
        or ecx, -0x1
        xor eax, eax
        repne scasb
        mov ecx, edx
        dec edi
        shr ecx, 0x2
        rep movsd
        mov ecx, edx
        lea eax, [esp + 0x1c]
        and ecx, 0x3
        push eax
        rep movsb
        call rts_memory_allocate_1000c530
        add esp, 0x8
        test eax, eax
        je L100095cc
        mov ecx, dword ptr [esp + 0x18]
        test ecx, ecx
        je L100095cc
        lea edx, [esp + 0x2c]
        push ebp
        push edx
        call RtsArchiveFileOpaque::construct_100085b0
        mov ebp, eax
        test ebp, ebp
        je L100095cc
        mov ecx, dword ptr [rts_file_primary_drive_1003deec]
        mov eax, dword ptr [esp + 0x438]
        push ebx
        push ecx
        mov ecx, ebp
        mov dword ptr [eax], ebp
        call RtsArchiveFileOpaque::open_100092a0
        cmp eax, 0x1
        je L100096be
        mov al, byte ptr [rts_file_alternate_enabled_1003def0]
        test al, al
        je L100095c3
        mov al, byte ptr [rts_file_alternate_active_1003def8]
        test al, al
        je L100095c3
        mov edx, dword ptr [rts_file_alternate_drive_1003def4]
        push ebx
        push edx
        mov ecx, ebp
        call RtsArchiveFileOpaque::open_100092a0
        cmp eax, 0x1
        je L10009640
    L100095c3:
        mov eax, dword ptr [ebp]
        push 0x1
        mov ecx, ebp
        call dword ptr [eax]
    L100095cc:
        mov ecx, dword ptr [esp + 0x438]
        mov edx, dword ptr [esp + 0x24]
        push edx
        mov dword ptr [ecx], 0x0
        call rts_file_set_drive_10006980
        mov esi, dword ptr [esp + 0x24]
        add esp, 0x4
    L100095ea:
        mov eax, dword ptr [esp + 0x14]
        test eax, eax
        je L1000961a
        mov al, byte ptr [esp + 0x13]
        test al, al
        je L10009604
        mov byte ptr [esp + 0x13], 0x0
        call rts_file_push_directory_10007f50
    L10009604:
        push esi
        call dword ptr [esp + 0x18]
        add esp, 0x4
        inc esi
        cmp eax, 0x1
        mov dword ptr [esp + 0x1c], eax
        je L10009604
        mov dword ptr [esp + 0x20], esi
    L1000961a:
        mov eax, dword ptr [esp + 0x1c]
        test eax, eax
        jne L10009461
        mov al, byte ptr [esp + 0x13]
        test al, al
        jne L10009633
        call rts_file_pop_directory_10007fc0
    L10009633:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 0x424
        ret
    L10009640:
        lea eax, [esp + 0x2c]
        push eax
        call rts_file_get_directory_10006140
        add esp, 0x4
        cmp eax, 0x1
        je L10009657
        mov byte ptr [esp + 0x2c], 0x0
    L10009657:
        lea edi, [esp + 0x2c]
        or ecx, -0x1
        xor eax, eax
        repne scasb
        mov cx, word ptr [rts_archive_alternate_separator_1002b430]
        mov word ptr [edi - 0x1], cx
        lea edi, [esp + 0x2c]
        or ecx, -0x1
        repne scasb
        not ecx
        dec ecx
        lea eax, [esp + 0x2c]
        mov edx, ecx
        mov dword ptr [esp + 0x18], eax
        mov edi, ebx
        or ecx, -0x1
        xor eax, eax
        push edx
        repne scasb
        mov eax, dword ptr [esp + 0x1c]
        not ecx
        sub edi, ecx
        mov esi, edi
        mov ebx, ecx
        mov edi, eax
        or ecx, -0x1
        xor eax, eax
        repne scasb
        mov ecx, ebx
        dec edi
        shr ecx, 0x2
        rep movsd
        mov ecx, ebx
        and ecx, 0x3
        rep movsb
        mov eax, dword ptr [ebp]
        lea ecx, [esp + 0x30]
        push ecx
        mov ecx, ebp
        call dword ptr [eax + 0x2c]
    L100096be:
        mov eax, dword ptr [ebp + 0x110]
        test eax, eax
        je L100096cf
        mov ecx, ebp
        call RtsArchiveFileOpaque::allocate_buffer_10008660
    L100096cf:
        mov al, byte ptr [esp + 0x13]
        test al, al
        jne L100096dc
        call rts_file_pop_directory_10007fc0
    L100096dc:
        pop edi
        pop esi
        pop ebp
        mov eax, 0x1
        pop ebx
        add esp, 0x424
        ret
    }
}

}
