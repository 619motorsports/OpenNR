#include "rts_archive_manager.h"
#include "../menus/rts_streaming_source.h"

namespace nr::physics {

// rts.dll 1000A030, 1150 bytes. Retain the original count, packed records, and nested provider homes.
__declspec(naked) std::uint32_t RtsArchiveManagerOpaque::parse_1000a030(void*, std::uint32_t) {
    __asm {
        sub esp, 06ch
        mov eax, dword ptr [esp + 074h]
        push ebx
        push ebp
        push esi
        lea edx, [eax + 2*eax]
        add ecx, eax
        push edi
        mov edi, dword ptr [esp + 080h]
        lea edx, [edx + 4*edx]
        xor ebx, ebx
        push ebx
        push edi
        lea eax, [ecx + 4*edx + 04h]
        mov dword ptr [esp + 024h], ebx
        mov dword ptr [esp + 018h], eax
        call nr2003::menus::seek_stream_file_10006900
        lea ecx, [esp + 08ch]
        mov dword ptr [esp + 08ch], ebx
        push ecx
        push edi
        call rts_archive_read_int16_10006760
        add esp, 010h
        cmp eax, 01h
        jne L1000a4a0
        mov eax, dword ptr [esp + 084h]
        cmp ax, bx
        jle L1000a26e
        movsx eax, ax
        lea edx, [esp + 018h]
        lea eax, [eax + 2*eax]
        lea esi, [eax + 8*eax]
        push esi
        push edx
        call rts_memory_allocate_1000c530
        add esp, 08h
        test eax, eax
        je L1000a4a0
        mov eax, dword ptr [esp + 018h]
        mov ebp, eax
        cmp eax, ebx
        mov dword ptr [esp + 024h], ebp
        je L1000a4a0
        push esi
        push eax
        push edi
        call rts_profile_read_file_10006680
        add esp, 0ch
        cmp eax, 01h
        jne L1000a265
        cmp word ptr [esp + 084h], bx
        mov dword ptr [esp + 014h], ebx
        jle L1000a23f
        lea edi, [ebp + 02h]
    L1000a0ea:
        mov al, byte ptr [edi - 02h]
        mov cl, byte ptr [edi - 01h]
        mov edx, dword ptr [edi]
        mov byte ptr [esp + 03ch], al
        mov eax, dword ptr [edi + 04h]
        mov byte ptr [esp + 03dh], cl
        mov ecx, dword ptr [edi + 015h]
        mov dword ptr [esp + 042h], eax
        mov dword ptr [esp + 046h], ecx
        lea eax, [edi + 08h]
        xor esi, esi
        xor ecx, ecx
        cmp eax, ebx
        mov dword ptr [esp + 03eh], edx
        mov byte ptr [edi + 014h], 00h
        mov dword ptr [esp + 034h], esi
        mov dword ptr [esp + 038h], ecx
        je L1000a16c
        cmp byte ptr [eax], 00h
        je L1000a131
    L1000a128:
        mov cl, byte ptr [esi + eax + 01h]
        inc esi
        test cl, cl
        jne L1000a128
    L1000a131:
        lea edx, [esi + 010h]
        and edx, -010h
        push edx
        push esi
        push eax
        lea eax, [esp + 02ch]
        push eax
        call rts_archive_allocate_text_1000ad30
        add esp, 010h
        lea ecx, [esp + 038h]
        push eax
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
        lea ecx, [esp + 020h]
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        mov ecx, dword ptr [esp + 038h]
        cmp ecx, ebx
        je L1000a168
        mov dword ptr [esp + 034h], esi
        jmp L1000a16c
    L1000a168:
        mov esi, dword ptr [esp + 034h]
    L1000a16c:
        cmp esi, ebx
        lea ebp, [ecx + 08h]
        jle L1000a198
        mov ebx, esi
    L1000a175:
        movsx esi, byte ptr [ebp]
        push esi
        call rts_archive_is_upper_1001699a
        add esp, 04h
        test eax, eax
        je L1000a192
        push esi
        call rts_tolower_10017968
        add esp, 04h
        mov byte ptr [ebp], al
    L1000a192:
        inc ebp
        dec ebx
        jne L1000a175
        xor ebx, ebx
    L1000a198:
        lea ecx, [esp + 034h]
        push ecx
        lea ecx, [esp + 050h]
        call RtsArchiveKeyOpaque::copy_key_1000a9e0
        mov edx, dword ptr [esp + 03ch]
        mov eax, dword ptr [esp + 040h]
        mov ecx, dword ptr [esp + 044h]
        mov dword ptr [esp + 054h], edx
        mov dx, word ptr [esp + 048h]
        mov dword ptr [esp + 058h], eax
        mov word ptr [esp + 060h], dx
        mov edx, dword ptr [esp + 010h]
        mov dword ptr [esp + 05ch], ecx
        lea eax, [esp + 04ch]
        lea ecx, [esp + 030h]
        push eax
        lea ebp, [edx + 028h]
        push ecx
        mov ecx, ebp
        call RtsArchiveKeyOpaque::tree_insert_1000a6b0
        mov esi, dword ptr [eax]
        lea ecx, [esp + 04ch]
        call RtsArchiveKeyOpaque::clear_key_1000ab30
        mov eax, dword ptr [esp + 038h]
        lea ecx, [esp + 038h]
        push eax
        mov dword ptr [esp + 038h], ebx
        call rts_archive_release_buffer_1000acb0
        mov ecx, dword ptr [esp + 010h]
        mov dword ptr [esp + 038h], ebx
        lea eax, [ecx + 02ch]
        cmp esi, eax
        je L1000a22a
        mov eax, dword ptr [esp + 014h]
        add edi, 01bh
        movsx edx, word ptr [esp + 084h]
        inc eax
        cmp eax, edx
        mov dword ptr [esp + 014h], eax
        jl L1000a0ea
        jmp L1000a238
    L1000a22a:
        mov eax, dword ptr [ebp + 0ch]
        mov ecx, ebp
        push eax
        call RtsArchiveKeyOpaque::clear_subtree_1000a8f0
        mov dword ptr [ebp + 0ch], ebx
    L1000a238:
        mov edi, dword ptr [esp + 080h]
    L1000a23f:
        movsx ecx, word ptr [esp + 084h]
        cmp dword ptr [esp + 014h], ecx
        jl L1000a265
        push edi
        call rts_archive_file_position_100060d0
        mov edx, dword ptr [esp + 014h]
        add esp, 04h
        mov dword ptr [esp + 01ch], 01h
        mov dword ptr [edx + 014h], eax
    L1000a265:
        mov eax, dword ptr [esp + 024h]
        jmp L1000a497
    L1000a26e:
        lea ecx, [esp + 014h]
        mov dword ptr [esp + 014h], ebx
        neg eax
        push ecx
        push edi
        mov dword ptr [esp + 08ch], eax
        mov dword ptr [esp + 02ch], ebx
        call rts_archive_read_uint32_100067e0
        add esp, 08h
        test eax, eax
        je L1000a4a0
        lea edx, [esp + 024h]
        push edx
        push edi
        call rts_archive_read_uint32_100067e0
        add esp, 08h
        test eax, eax
        je L1000a4a0
        mov eax, dword ptr [esp + 014h]
        cmp eax, ebx
        jbe L1000a4a0
        push eax
        lea eax, [esp + 024h]
        push eax
        call rts_memory_allocate_1000c530
        add esp, 08h
        test eax, eax
        je L1000a4a0
        mov eax, dword ptr [esp + 020h]
        mov esi, eax
        cmp eax, ebx
        mov dword ptr [esp + 030h], esi
        je L1000a4a0
        mov ecx, dword ptr [esp + 014h]
        push ecx
        push eax
        push edi
        call rts_profile_read_file_10006680
        add esp, 0ch
        test eax, eax
        je L1000a493
        cmp word ptr [esp + 084h], bx
        mov dword ptr [esp + 018h], ebx
        jle L1000a46d
    L1000a308:
        mov cl, byte ptr [esi]
        xor eax, eax
        mov al, byte ptr [esi + 0eh]
        mov byte ptr [esp + 04ch], cl
        mov ecx, dword ptr [esi + 02h]
        xor edi, edi
        lea edx, [eax + 010h]
        mov dword ptr [esp + 04eh], ecx
        mov ecx, dword ptr [esi + 0ah]
        mov dword ptr [esp + 02ch], edx
        mov dl, byte ptr [esi + 01h]
        mov dword ptr [esp + 056h], ecx
        mov byte ptr [esp + 04dh], dl
        mov edx, dword ptr [esi + 06h]
        mov byte ptr [eax + esi + 0fh], 00h
        lea eax, [esi + 0fh]
        xor ecx, ecx
        cmp eax, ebx
        mov dword ptr [esp + 052h], edx
        mov dword ptr [esp + 03ch], edi
        mov dword ptr [esp + 040h], ecx
        je L1000a397
        cmp byte ptr [eax], 00h
        je L1000a35c
    L1000a353:
        mov cl, byte ptr [edi + eax + 01h]
        inc edi
        test cl, cl
        jne L1000a353
    L1000a35c:
        lea edx, [edi + 010h]
        and edx, -010h
        push edx
        push edi
        push eax
        lea eax, [esp + 034h]
        push eax
        call rts_archive_allocate_text_1000ad30
        add esp, 010h
        lea ecx, [esp + 040h]
        push eax
        call RtsArchiveKeyOpaque::assign_reference_1000ac50
        lea ecx, [esp + 028h]
        call RtsArchiveKeyOpaque::clear_reference_1000ac80
        mov ecx, dword ptr [esp + 040h]
        cmp ecx, ebx
        je L1000a393
        mov dword ptr [esp + 03ch], edi
        jmp L1000a397
    L1000a393:
        mov edi, dword ptr [esp + 03ch]
    L1000a397:
        cmp edi, ebx
        lea ebp, [ecx + 08h]
        jle L1000a3c3
        mov ebx, edi
    L1000a3a0:
        movsx edi, byte ptr [ebp]
        push edi
        call rts_archive_is_upper_1001699a
        add esp, 04h
        test eax, eax
        je L1000a3bd
        push edi
        call rts_tolower_10017968
        add esp, 04h
        mov byte ptr [ebp], al
    L1000a3bd:
        inc ebp
        dec ebx
        jne L1000a3a0
        xor ebx, ebx
    L1000a3c3:
        lea ecx, [esp + 03ch]
        push ecx
        lea ecx, [esp + 06ah]
        call RtsArchiveKeyOpaque::copy_key_1000a9e0
        mov edx, dword ptr [esp + 04ch]
        mov eax, dword ptr [esp + 050h]
        mov ecx, dword ptr [esp + 054h]
        mov dword ptr [esp + 06eh], edx
        mov dx, word ptr [esp + 058h]
        mov dword ptr [esp + 072h], eax
        mov word ptr [esp + 07ah], dx
        mov edx, dword ptr [esp + 010h]
        mov dword ptr [esp + 076h], ecx
        lea eax, [esp + 066h]
        lea ecx, [esp + 034h]
        push eax
        lea ebp, [edx + 028h]
        push ecx
        mov ecx, ebp
        call RtsArchiveKeyOpaque::tree_insert_1000a6b0
        mov edi, dword ptr [eax]
        lea ecx, [esp + 066h]
        call RtsArchiveKeyOpaque::clear_key_1000ab30
        mov eax, dword ptr [esp + 040h]
        lea ecx, [esp + 040h]
        push eax
        mov dword ptr [esp + 040h], ebx
        call rts_archive_release_buffer_1000acb0
        mov ecx, dword ptr [esp + 010h]
        mov dword ptr [esp + 040h], ebx
        lea eax, [ecx + 02ch]
        cmp edi, eax
        je L1000a458
        mov edi, dword ptr [esp + 02ch]
        mov eax, dword ptr [esp + 018h]
        movsx edx, word ptr [esp + 084h]
        add esi, edi
        inc eax
        cmp eax, edx
        mov dword ptr [esp + 018h], eax
        jl L1000a308
        jmp L1000a466
    L1000a458:
        mov eax, dword ptr [ebp + 0ch]
        mov ecx, ebp
        push eax
        call RtsArchiveKeyOpaque::clear_subtree_1000a8f0
        mov dword ptr [ebp + 0ch], ebx
    L1000a466:
        mov edi, dword ptr [esp + 080h]
    L1000a46d:
        movsx ecx, word ptr [esp + 084h]
        cmp dword ptr [esp + 018h], ecx
        jl L1000a493
        push edi
        call rts_archive_file_position_100060d0
        mov edx, dword ptr [esp + 014h]
        add esp, 04h
        mov dword ptr [esp + 01ch], 01h
        mov dword ptr [edx + 014h], eax
    L1000a493:
        mov eax, dword ptr [esp + 030h]
    L1000a497:
        push eax
        call rts_memory_free_1000c5b0
        add esp, 04h
    L1000a4a0:
        mov eax, dword ptr [esp + 01ch]
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 06ch
        ret 08h
    }
}
}
