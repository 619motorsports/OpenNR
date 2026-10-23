#include "rts_archive_manager.h"

namespace nr::physics {
using namespace archive_detail;

// rts.dll 10009D80, 58 bytes. Search all twenty active records by their actual file word.
void* RtsArchiveManagerOpaque::find_file_10009d80(void* file) {
    auto* requested = *reinterpret_cast<void* volatile*>(&file);
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        if (field<std::uint8_t>(slot, 64) != 0 && field<void*>(slot, 16) == requested) return add(slot, 4);
    }
    return nullptr;
}

// rts.dll 10009DC0, 548 bytes. Keep the two key pairs and nested allocation packets in the original frame.
__declspec(naked) void* RtsArchiveManagerOpaque::find_name_10009dc0(std::uint32_t, const char*, const char*) {
    __asm {
        sub esp, 024h
        push ebx
        push ebp
        xor ebp, ebp
        lea ebx, [ecx + 020h]
        push esi
        push edi
        mov dword ptr [esp + 020h], ecx
        mov dword ptr [esp + 018h], ebp
        mov dword ptr [esp + 010h], ebx
    L10009dd8:
        mov al, byte ptr [ebx + 020h]
        test al, al
        je L10009fa1
        mov eax, dword ptr [esp + 038h]
        mov ecx, dword ptr [ebx - 01ch]
        cmp ecx, eax
        jne L10009fa1
        mov eax, dword ptr [esp + 03ch]
        xor esi, esi
        xor edi, edi
        cmp eax, ebp
        mov dword ptr [esp + 024h], esi
        mov dword ptr [esp + 028h], edi
        je L10009e58
        cmp byte ptr [eax], 00h
        je L10009e14
    L10009e0b:
        mov cl, byte ptr [esi + eax + 01h]
        inc esi
        test cl, cl
        jne L10009e0b
    L10009e14:
        lea ecx, [esi + 010h]
        lea edx, [esp + 014h]
        and ecx, -010h
        push ecx
        push esi
        push eax
        push edx
        call rts_archive_allocate_text_1000ad30
        add esp, 010h
        lea ecx, [esp + 028h]
        push eax
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
        mov eax, dword ptr [esp + 014h]
        lea ecx, [esp + 014h]
        push eax
        call rts_archive_release_buffer_1000acb0
        mov edi, dword ptr [esp + 028h]
        mov dword ptr [esp + 014h], ebp
        cmp edi, ebp
        je L10009e54
        mov dword ptr [esp + 024h], esi
        jmp L10009e58
    L10009e54:
        mov esi, dword ptr [esp + 024h]
    L10009e58:
        add edi, 08h
        cmp esi, ebp
        jle L10009e88
    L10009e5f:
        movsx ebp, byte ptr [edi]
        push ebp
        call rts_archive_is_upper_1001699a
        add esp, 04h
        test eax, eax
        je L10009e7a
        push ebp
        call rts_tolower_10017968
        add esp, 04h
        mov byte ptr [edi], al
    L10009e7a:
        inc edi
        dec esi
        jne L10009e5f
        mov esi, dword ptr [esp + 024h]
        mov ebx, dword ptr [esp + 010h]
        xor ebp, ebp
    L10009e88:
        mov edi, dword ptr [ebx - 04h]
        cmp edi, esi
        jne L10009ec8
        mov eax, dword ptr [ebx]
        cmp eax, ebp
        je L10009e9f
        mov byte ptr [edi + eax + 08h], 00h
        lea esi, [eax + 08h]
        jmp L10009ea1
    L10009e9f:
        xor esi, esi
    L10009ea1:
        lea ecx, [esp + 024h]
        call RtsArchiveKeyOpaque::text_1000ab60
        mov ecx, edi
        cmp ecx, ebp
        je L10009ebd
    L10009eb0:
        mov dl, byte ptr [esi]
        mov bl, byte ptr [eax]
        cmp dl, bl
        jne L10009ebd
        inc esi
        inc eax
        dec ecx
        jne L10009eb0
    L10009ebd:
        mov cl, byte ptr [esi]
        mov dl, byte ptr [eax]
        cmp cl, dl
        sete bl
        jmp L10009eca
    L10009ec8:
        xor bl, bl
    L10009eca:
        mov edx, dword ptr [esp + 028h]
        lea ecx, [esp + 028h]
        push edx
        mov dword ptr [esp + 028h], ebp
        call rts_archive_release_buffer_1000acb0
        test bl, bl
        mov dword ptr [esp + 028h], ebp
        je L10009f9d
        mov ecx, dword ptr [esp + 040h]
        xor esi, esi
        xor eax, eax
        cmp ecx, ebp
        mov dword ptr [esp + 02ch], esi
        mov dword ptr [esp + 030h], eax
        je L10009f44
        cmp byte ptr [ecx], 00h
        je L10009f0a
    L10009f01:
        mov al, byte ptr [esi + ecx + 01h]
        inc esi
        test al, al
        jne L10009f01
    L10009f0a:
        lea eax, [esi + 010h]
        and al, -010h
        push eax
        push esi
        push ecx
        lea ecx, [esp + 028h]
        push ecx
        call rts_archive_allocate_text_1000ad30
        add esp, 010h
        lea ecx, [esp + 030h]
        push eax
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
        lea ecx, [esp + 01ch]
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        mov eax, dword ptr [esp + 030h]
        cmp eax, ebp
        je L10009f40
        mov dword ptr [esp + 02ch], esi
        jmp L10009f44
    L10009f40:
        mov esi, dword ptr [esp + 02ch]
    L10009f44:
        cmp esi, ebp
        lea edi, [eax + 08h]
        jle L10009f6c
        mov ebx, esi
    L10009f4d:
        movsx esi, byte ptr [edi]
        push esi
        call rts_archive_is_upper_1001699a
        add esp, 04h
        test eax, eax
        je L10009f68
        push esi
        call rts_tolower_10017968
        add esp, 04h
        mov byte ptr [edi], al
    L10009f68:
        inc edi
        dec ebx
        jne L10009f4d
    L10009f6c:
        mov eax, dword ptr [esp + 010h]
        lea edx, [esp + 02ch]
        add eax, 04h
        push edx
        push eax
        call rts_archive_key_equal_1000ab80
        mov ecx, dword ptr [esp + 038h]
        add esp, 08h
        mov bl, al
        mov dword ptr [esp + 02ch], ebp
        push ecx
        lea ecx, [esp + 034h]
        call rts_archive_release_buffer_1000acb0
        test bl, bl
        mov dword ptr [esp + 030h], ebp
        jne L10009fc6
    L10009f9d:
        mov ebx, dword ptr [esp + 010h]
    L10009fa1:
        mov eax, dword ptr [esp + 018h]
        add ebx, 03dh
        inc eax
        mov dword ptr [esp + 010h], ebx
        cmp eax, 014h
        mov dword ptr [esp + 018h], eax
        jb L10009dd8
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 024h
        ret 0ch
    L10009fc6:
        mov ecx, dword ptr [esp + 018h]
        pop edi
        pop esi
        pop ebp
        lea eax, [ecx + 2*ecx]
        pop ebx
        lea edx, [eax + 4*eax]
        mov eax, dword ptr [esp + 010h]
        add eax, ecx
        lea eax, [eax + 4*edx + 04h]
        add esp, 024h
        ret 0ch
    }
}

// RTS 10009C60, 281 bytes. Retain close, temporary reference, and free packets.
__declspec(naked) void RtsArchiveManagerOpaque::release_file_10009c60(void*) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        sub esp, 08h
        push ebx
        push edi
        push eax
        call RtsArchiveManagerOpaque::find_file_10009d80
        mov edi, eax
        xor ebx, ebx
        cmp edi, ebx
        je L10009d71
        mov eax, dword ptr [edi + 04h]
        dec eax
        mov dword ptr [edi + 04h], eax
        jne L10009d71
        mov ecx, dword ptr [edi + 0ch]
        mov byte ptr [edi + 03ch], bl
        push ecx
        call rts_profile_close_file_10005bf0
        add esp, 04h
        test eax, eax
        je L10009c9e
        mov dword ptr [edi + 0ch], ebx
    L10009c9e:
        push esi
        call rts_archive_log_enabled_10007a50
        test al, al
        je L10009d0f
        mov eax, dword ptr [edi + 010h]
        cmp eax, ebx
        je L10009d0f
        push ebp
        push offset rts_archive_log_contents_1002b460
        push eax
        call rts_archive_log_text_10009270
        add esp, 08h
        lea edx, [esp + 01ch]
        lea ecx, [edi + 028h]
        push edx
        call RtsArchiveKeyOpaque::tree_begin_1000a580
        mov esi, dword ptr [eax]
        lea ebp, [edi + 02ch]
        cmp esi, ebp
        je L10009d02
    L10009cd4:
        mov eax, dword ptr [esi + 014h]
        cmp eax, ebx
        je L10009ce6
        mov ecx, dword ptr [esi + 010h]
        add eax, 08h
        mov byte ptr [eax + ecx], bl
        jmp L10009ce8
    L10009ce6:
        xor eax, eax
    L10009ce8:
        push eax
        mov eax, dword ptr [edi + 010h]
        push eax
        call rts_archive_log_name_100091f0
        add esp, 08h
        mov ecx, esi
        call rts_profile_next_node_100024c0
        mov esi, eax
        cmp esi, ebp
        jne L10009cd4
    L10009d02:
        mov edx, dword ptr [edi + 010h]
        push edx
        call rts_profile_close_file_10005bf0
        add esp, 04h
        pop ebp
    L10009d0f:
        lea esi, [edi + 01ch]
        mov dword ptr [edi + 018h], ebx
        mov ecx, esi
        mov dword ptr [esp + 0ch], ebx
        mov eax, dword ptr [esi]
        mov dword ptr [esp + 010h], ebx
        push eax
        call rts_archive_release_buffer_1000acb0
        mov eax, dword ptr [esp + 010h]
        lea ecx, [esp + 010h]
        push eax
        mov dword ptr [esi], eax
        mov dword ptr [esp + 010h], ebx
        call rts_archive_release_buffer_1000acb0
        mov dword ptr [edi + 020h], ebx
        mov esi, dword ptr [edi + 024h]
        cmp esi, ebx
        je L10009d5c
        mov eax, dword ptr [esi]
        dec eax
        mov dword ptr [esi], eax
        jne L10009d5c
        mov ecx, esi
        call rts_archive_buffer_hook_1000acd0
        push esi
        call rts_memory_free_1000c5b0
        add esp, 04h
    L10009d5c:
        lea esi, [edi + 028h]
        mov dword ptr [edi + 024h], ebx
        mov ecx, dword ptr [esi + 0ch]
        push ecx
        mov ecx, esi
        call RtsArchiveKeyOpaque::clear_subtree_1000a8f0
        mov dword ptr [esi + 0ch], ebx
        pop esi
    L10009d71:
        pop edi
        pop ebx
        add esp, 08h
        ret 04h
    }
}
}
