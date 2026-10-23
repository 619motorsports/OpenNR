#include "track_model_state_morph.h"
#include "rts_persistent_fields.h"
#include "rts_memory_allocate_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;

// The public context word doubles as the allocation output.
static U __cdecl copy_lod_array(void* source, void* target, volatile U* incoming, U raw) {
    const auto status = raw & 0xffu;
    if (!status) return raw;
    raw = word(source, 0x90);
    if (!raw) return status;
    const auto bytes = word(source, 0x10) << 3u;
    auto* packet = incoming - 6; // Original copy entry ESP minus twenty.
    packet[1] = bytes;
    packet[0] = address(const_cast<U*>(incoming + 1));
    const auto allocated = rts_memory_allocate_from_home(packet);
    const auto output = incoming[1];
    raw = allocated ? output : 0;
    word(target, 0x90) = raw;
    if (!raw) return 0;
    auto count = (word(source, 0x10) << 3u) >> 2u;
    auto from = word(source, 0x90);
    auto to = raw;
    while (count--) {
        word(pointer(to)) = word(pointer(from));
        from += 4;
        to += 4;
    }
    return (raw & 0xffffff00u) | status;
}

__declspec(naked) U __fastcall copy_state_morph_005dd5c0(void*, void*, void*, void*) {
    __asm {
        mov eax, [esp+8]
        push ebx
        push esi
        push edi
        mov edi, [esp+10h]
        push eax
        push edi
        mov esi, ecx
        call copy_model_morph_vertices_005dbb10
        // Native allocator P=S-20; its lowest dispatcher word is S-64.
        lea ecx, [esp+10h]
        sub esp, 34h
        push eax
        push ecx
        push edi
        push esi
        call copy_lod_array
        add esp, 44h
        pop edi
        pop esi
        pop ebx
        ret 8
    }
}

__declspec(naked) void* __cdecl create_state_morph_005d83c0() {
    __asm {
        push ecx
        lea eax, [esp]
        push 94h
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz failed
        mov ecx, [esp]
        test ecx, ecx
        jz failed
        call construct_state_morph_005dd570
        test eax, eax
        jz finished
        inc dword ptr [eax+4]
    finished:
        pop ecx
        ret
    failed:
        xor eax, eax
        pop ecx
        ret
    }
}

void* __fastcall construct_state_morph_005dd570(void* object) {
    auto* original = object;
    construct_model_morph_vertices_005db120(original);
    word(original, 0x90) = 0;
    word(original) = address(state_morph_table_006f87d4);
    return original;
}

// Free and base disposal keep their original incoming homes.
__declspec(naked) void __fastcall dispose_state_morph_005dd590(void*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, [esi+90h]
        mov dword ptr [esi], offset state_morph_table_006f87d4
        test eax, eax
        jz clear
        push eax
        call _memFree
        add esp, 4
    clear:
        mov dword ptr [esi+90h], 0
        mov ecx, esi
        pop esi
        jmp dispose_model_morph_vertices_005db1b0
    }
}

const char* __fastcall state_morph_class_005e4150(void*) {
    return state_morph_class_name_00755084;
}

__declspec(naked) void* __fastcall delete_state_morph_005e4160(void*, void*, U) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_state_morph_005dd590
        test byte ptr [esp+8], 1
        jz finished
        test esi, esi
        jz finished
        push esi
        call _memFree
        add esp, 4
    finished:
        mov eax, esi
        pop esi
        ret 4
    }
}

// Context callbacks and copy retain the native packets and their lifetimes.
__declspec(naked) void* __fastcall clone_state_morph_005dd640(void*, void*, void*) {
    __asm {
        push ebx
        push esi
        mov esi, [esp+0ch]
        mov ebx, ecx
        push ebx
        mov ecx, esi
        mov eax, [esi]
        call dword ptr [eax+0ch]
        test eax, eax
        jnz found
        push edi
        call create_state_morph_005d83c0
        mov edi, eax
        test edi, edi
        jz complete
        push esi
        push edi
        mov ecx, ebx
        call copy_state_morph_005dd5c0
        test al, al
        push edi
        jnz publish
        call PersistentObject::release
        add esp, 4
        xor edi, edi
        jmp complete
    publish:
        mov edx, [esi]
        push ebx
        mov ecx, esi
        call dword ptr [edx+8]
    complete:
        mov eax, edi
        pop edi
    found:
        pop esi
        pop ebx
        ret 4
    }
}

// Archive calls publish the original argument word and nested provider homes.
__declspec(naked) U __fastcall archive_state_morph_005e21e0(void*, void*, Archive*) {
    __asm {
        push esi
        push edi
        mov edi, [esp+0ch]
        mov esi, ecx
        push edi
        call archive_model_morph_vertices_005e1730
        cmp eax, 1
        je version
        pop edi
        xor eax, eax
        pop esi
        ret 4
    version:
        lea eax, [esp+0ch]
        push 4
        push eax
        mov ecx, edi
        mov dword ptr [esp+14h], 1
        call Archive::transferBytes
        test eax, eax
        jnz check_version
        pop edi
        pop esi
        ret 4
    check_version:
        mov eax, [edi+5]
        test eax, eax
        jnz transfer
        cmp dword ptr [esp+0ch], 1
        je transfer
        pop edi
        xor eax, eax
        pop esi
        ret 4
    transfer:
        mov ecx, [esi+10h]
        add esi, 90h
        shl ecx, 3
        push ecx
        push esi
        mov ecx, edi
        call Archive::transferPointer
        neg eax
        sbb eax, eax
        pop edi
        neg eax
        pop esi
        ret 4
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
