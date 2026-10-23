#include "track_model_region_morph_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
static void* __cdecl build_region_records(void* source, void* target, void* frame) {
    word(target, 0x94) = 0;
    const auto count = word(source, 0x94);
    if (!positive(count)) return target;
    const auto allocation = allocate_at(words(add(frame, 0x10)), count * 52u + 4u, add(frame, -8));
    U records = 0;
    if (allocation) {
        word(pointer(allocation)) = count;
        records = allocation + 4u;
        if (static_cast<std::int32_t>(count - 1u) >= 0) {
            auto remaining = count;
            auto cursor = records;
            do {
                for (U offset = 0; offset != 52; offset += 4) word(pointer(cursor), offset) = 0;
                cursor += 52;
            } while (--remaining);
        }
    }
    word(target, 0x98) = records;
    if (!records || !positive(word(source, 0x94))) return target;
    U index = 0, offset = 0;
    do {
        const auto input = word(source, 0x98) + offset;
        const auto context = word(frame, 0x24);
        word(frame, -4) = context;
        word(frame, -8) = input;
        auto* output = pointer(word(target, 0x98) + offset);
        const auto aligned = (address(frame) - 16u) & ~7u;
        word(frame, -16) = address(source);
        const auto status = remap_record_body(output, words(add(frame, -8)), pointer(aligned - 0xa0u));
        const auto restored_source = word(frame, -16);
        if (status != 1) {
            return nullptr;
        }
        source = pointer(restored_source);
        const auto next_count = word(target, 0x94) + 1u;
        offset += 52;
        ++index;
        word(target, 0x94) = next_count;
    } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0x94)));
    return target;
}

// Factory, six pending allocator homes, and visitor retain their native frame.
__declspec(naked) void* __fastcall build_region_morph_005dca20(void*, void*, void*) {
    __asm {
        sub esp, 10h
        push ebx
        push ebp
        push esi
        push edi
        mov ebp, ecx
        call create_region_morph_005d8240
        mov esi, eax
        test esi, esi
        jz finished
        mov ebx, [esp+24h]
        mov ecx, ebx
        mov eax, [ebx]
        call dword ptr [eax+8]
        push eax
        mov [esi+70h], eax
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+70h]
        mov [esi+74h], eax
        push ecx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov edx, [esi+70h]
        mov [esi+78h], eax
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov [esi+7ch], eax
        mov eax, [esi+70h]
        push eax
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+70h]
        mov [esi+84h], eax
        push ecx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov edx, [esi+70h]
        mov [esi+88h], eax
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        add esp, 18h
        lea ecx, [esp+14h]
        mov [esi+8ch], eax
        mov eax, [ebx]
        push ecx
        mov ecx, ebx
        mov [esp+1ch], esi
        mov [esp+20h], ebp
        mov dword ptr [esp+18h], offset region_morph_visitor_table_006f87ac
        call dword ptr [eax+0ch]
        mov edi, esp
        // Lowest nested dispatcher packet is align(B-16,8)-220.
        lea eax, [esp-10h]
        and eax, -8
        sub eax, 0dch
        mov esp, eax
        push edi
        push esi
        push ebp
        call build_region_records
        mov esp, edi
        test eax, eax
        jnz finished
        push esi
        call PersistentObject::release
        add esp, 4
        xor esi, esi
    finished:
        mov eax, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 10h
        ret 4
    }
}

// The description scope overwrites the original context argument word.
__declspec(naked) void __fastcall describe_region_morph_005dd080(void*, void*, void*) {
    __asm {
        mov eax, [esp+4]
        push ecx
        push eax
        lea ecx, [esp+0ch]
        call nr2003::menus::begin_renderer_description_005d8b90
        lea ecx, [esp+4]
        call nr2003::menus::end_renderer_description_005d8be0
        ret 4
    }
}

// Keep factory/copy public homes in the same frame as the context callbacks.
__declspec(naked) void* __fastcall clone_region_morph_005dd400(void*, void*, void*) {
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
        call create_region_morph_005d8240
        mov edi, eax
        test edi, edi
        jz complete
        push esi
        push edi
        mov ecx, ebx
        call copy_region_morph_005dd0a0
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
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
