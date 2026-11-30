#include "server_renderer_vertex_lists_internal.h"

#include "renderer_clone_methods.h"
#include "runtime/rts.h"
#include "server_renderer_vertex_channels.h"

#pragma runtime_checks("", off)
namespace nr2003::server::vertex_lists_detail {

// The current ESP is B. The count push must stay inside this bridge: this is
// the incoming count word (allocator out home), not the context/status home.
// clang-format off
#define NR_COPY_LIST_COLUMN(FIELD, SKIP, FAILED, DONE) \
    __asm je SKIP \
    __asm test al, al \
    __asm je SKIP \
    __asm mov eax, [ebp+70h] \
    __asm push eax \
    __asm call allocate_vertex_channel_005d9b20 \
    __asm add esp, 4 \
    __asm mov [ebx+FIELD], eax \
    __asm test eax, eax \
    __asm je FAILED \
    __asm mov ecx, [ebp+70h] \
    __asm mov esi, [ebp+FIELD] \
    __asm shl ecx, 3 \
    __asm mov edx, ecx \
    __asm mov edi, eax \
    __asm shr ecx, 2 \
    __asm rep movsd \
    __asm jmp DONE

#define NR_COPY_LIST_INTERMEDIATE(FIELD, SKIP, FAILED) \
    __asm cmp dword ptr [ebp+FIELD], 0 \
    __asm mov al, byte ptr [esp+18h] \
    NR_COPY_LIST_COLUMN(FIELD, SKIP, FAILED, SKIP) \
    __asm FAILED: \
    __asm mov byte ptr [esp+18h], 0 \
    __asm SKIP:

__declspec(naked) bool __fastcall copy_plain_vertices_data_005da870(void*, void*, void*, void*) {
    __asm {
        push ebx
        mov ebx, [esp+8]
        push ebp
        push esi
        mov esi, [esp+14h]
        push edi
        push esi
        push ebx
        mov ebp, ecx
        call copy_renderer_object_data_005d8800
        test al, al
        jz finished
        mov eax, [ebp+70h]
        lea edx, [ebx+0ch]
        mov [ebx+70h], eax
        mov ecx, [ebp+70h]
        push ecx
        push esi
        push edx
        lea ecx, [ebp+0ch]
        call copy_vertex_channels_005d9dd0
        mov ecx, [ebp+74h]
        mov byte ptr [esp+18h], al
        test ecx, ecx
    }
    NR_COPY_LIST_COLUMN(74h, column_78, first_failed, column_78)
    __asm first_failed:
    __asm mov byte ptr [esp+18h], 0
    __asm column_78:
    NR_COPY_LIST_INTERMEDIATE(78h, column_7c, fail_78)
    NR_COPY_LIST_INTERMEDIATE(7ch, column_80, fail_7c)
    NR_COPY_LIST_INTERMEDIATE(80h, column_84, fail_80)
    NR_COPY_LIST_INTERMEDIATE(84h, column_88, fail_84)
    NR_COPY_LIST_INTERMEDIATE(88h, column_8c, fail_88)
    __asm mov eax, [ebp+8ch]
    __asm test eax, eax
    __asm mov al, byte ptr [esp+18h]
    NR_COPY_LIST_COLUMN(8ch, finished, failed, last_copied)
    __asm {
    last_copied:
        mov al, byte ptr [esp+18h]
        xor ecx, ecx
        jmp finished
    failed:
        xor al, al
    finished:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 8
    }
}

__declspec(naked) bool __fastcall copy_region_morph_data_005dcbb0(void*, void*, void*, void*) {
    __asm {
        push ebx
        mov ebx, [esp+8]
        push ebp
        push esi
        mov esi, [esp+14h]
        push edi
        push esi
        push ebx
        mov ebp, ecx
        call copy_renderer_object_data_005d8800
        test al, al
        jz finished
        mov eax, [ebp+70h]
        lea edx, [ebx+0ch]
        mov [ebx+70h], eax
        mov ecx, [ebp+70h]
        push ecx
        push esi
        push edx
        lea ecx, [ebp+0ch]
        call copy_vertex_channels_005d9dd0
        mov ecx, [ebp+74h]
        mov byte ptr [esp+18h], al
        test ecx, ecx
    }
    NR_COPY_LIST_COLUMN(74h, column_78, first_failed, column_78)
    __asm first_failed:
    __asm mov byte ptr [esp+18h], 0
    __asm column_78:
    NR_COPY_LIST_INTERMEDIATE(78h, column_7c, fail_78)
    NR_COPY_LIST_INTERMEDIATE(7ch, column_80, fail_7c)
    NR_COPY_LIST_INTERMEDIATE(80h, column_84, fail_80)
    NR_COPY_LIST_INTERMEDIATE(84h, column_88, fail_84)
    NR_COPY_LIST_INTERMEDIATE(88h, column_8c, fail_88)
    NR_COPY_LIST_INTERMEDIATE(8ch, column_90, fail_8c)
    NR_COPY_LIST_INTERMEDIATE(90h, records_begin, fail_90)
    __asm {
        mov al, byte ptr [esp+18h]
        mov dword ptr [ebx+94h], 0
        mov edi, [ebp+94h]
        test edi, edi
        jle finished
        test al, al
        jz finished
        // The named destination argument's original word is still B+14.
        imul edx, edi, 34h
        add edx, 4
        lea eax, [esp+14h]
        push edx
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz no_record_allocation
        mov eax, [esp+14h]
        test eax, eax
        jz no_record_allocation
        push edi
        push eax
        call initialize_records
        add esp, 8
        jmp publish_records
    no_record_allocation:
        xor eax, eax
    publish_records:
        mov edx, eax
        mov [ebx+98h], edx
        test edx, edx
        jz records_failed
        xor esi, esi
        xor edi, edi
        mov eax, [ebp+94h]
        test eax, eax
        jle records_copied
    record_next:
        mov ecx, [ebp+98h]
        add ecx, esi
        push ecx
        mov ecx, [ebx+98h]
        add ecx, esi
        call copy_region_record_005dc920
        cmp eax, 1
        jne records_failed
        mov eax, [ebx+94h]
        add esi, 34h
        inc eax
        inc edi
        mov [ebx+94h], eax
        mov eax, [ebp+94h]
        cmp edi, eax
        jl record_next
    records_copied:
        mov al, byte ptr [esp+18h]
        jmp finished
    records_failed:
        xor al, al
    finished:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 8
    }
}

#undef NR_COPY_LIST_INTERMEDIATE
#undef NR_COPY_LIST_COLUMN
// clang-format on
} // namespace nr2003::server::vertex_lists_detail
#pragma runtime_checks("", restore)
