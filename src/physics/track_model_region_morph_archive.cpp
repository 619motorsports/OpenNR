#include "track_model_region_morph_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
static U __cdecl initialize_region_records(U allocation, U count) {
    word(pointer(allocation)) = count;
    const auto records = allocation + 4u;
    if (static_cast<std::int32_t>(count - 1u) >= 0) {
        auto cursor = records;
        auto remaining = count;
        do {
            for (U offset = 0; offset != 52; offset += 4) word(pointer(cursor), offset) = 0;
            cursor += 52;
        } while (--remaining);
    }
    return records;
}

// RTS publishes its actual argument homes. Keep every transfer on this frame.
__declspec(naked) U __fastcall archive_region_morph_005e1350(void*, void*, Archive*) {
    __asm {
        sub esp, 8
        push ebx
        push ebp
        push esi
        push edi
        mov edi, [esp+1ch]
        mov ebp, ecx
        push edi
        call nr2003::menus::archive_vertex_list_005e0be0
        cmp eax, 1
        jne failed
        lea eax, [esp+10h]
        push 4
        push eax
        mov ecx, edi
        mov dword ptr [esp+18h], 1
        call Archive::transferBytes
        test eax, eax
        jz failed
        cmp dword ptr [edi+5], 0
        jnz vertices
        cmp dword ptr [esp+10h], 1
        jne failed
    vertices:
        lea esi, [ebp+70h]
        push 4
        push esi
        mov ecx, edi
        call Archive::transferBytes
        test eax, eax
        jz failed
        cmp dword ptr [esi], 4098h
        jg failed
        mov eax, [esi]
        lea edx, [ebp+74h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea edx, [ebp+78h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea edx, [ebp+7ch]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea edx, [ebp+80h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea edx, [ebp+84h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea edx, [ebp+88h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea edx, [ebp+8ch]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea edx, [ebp+90h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esi]
        lea ecx, [ebp+0ch]
        push eax
        push edi
        call nr2003::menus::archive_vertex_channels_005e0c40
        cmp eax, 1
        jne failed
        lea esi, [ebp+94h]
        push 4
        push esi
        mov ecx, edi
        call Archive::transferBytes
        test eax, eax
        jz failed
        cmp dword ptr [edi+5], 0
        jne record_loop
        mov esi, [esi]
        test esi, esi
        jle no_records
        imul edx, esi, 34h
        add edx, 4
        lea eax, [esp+1ch]
        push edx
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz allocation_failed
        mov eax, [esp+1ch]
        test eax, eax
        jz allocation_failed
        // No callback runs while this pure initialization helper has a frame.
        sub esp, 34h
        push esi
        push eax
        call initialize_region_records
        add esp, 3ch
        mov [ebp+98h], eax
        test eax, eax
        jz failed
        jmp record_loop
    allocation_failed:
        mov dword ptr [ebp+98h], 0
        jmp failed
    no_records:
        mov dword ptr [ebp+98h], 0
    record_loop:
        mov dword ptr [esp+14h], 0
        cmp dword ptr [ebp+94h], 0
        jle succeeded
        mov dword ptr [esp+1ch], 0
    next_record:
        mov esi, [ebp+98h]
        add esi, [esp+1ch]
        mov ecx, edi
        push esi
        call Archive::transferString
        test eax, eax
        jz failed
        lea eax, [esi+4]
        push 4
        push eax
        mov ecx, edi
        call Archive::transferBytes
        test eax, eax
        jz failed
        lea eax, [esi+8]
        push 4
        push eax
        mov ecx, edi
        call Archive::transferBytes
        test eax, eax
        jz failed
        lea ebx, [esi+0ch]
        push 4
        push ebx
        mov ecx, edi
        call Archive::transferBytes
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+14h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+18h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+1ch]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+20h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+24h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+28h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+2ch]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        lea edx, [esi+30h]
        shl eax, 3
        push eax
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [ebx]
        add esi, 10h
        shl eax, 2
        push eax
        push esi
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz failed
        mov eax, [esp+14h]
        mov edx, [esp+1ch]
        mov ecx, [ebp+94h]
        inc eax
        add edx, 34h
        cmp eax, ecx
        mov [esp+14h], eax
        mov [esp+1ch], edx
        jl next_record
    succeeded:
        mov eax, 1
        jmp finished
    failed:
        xor eax, eax
    finished:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 8
        ret 4
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
