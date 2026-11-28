#include "track_model_region_morph_internal.h"
#include "network/session_result_archive.h"
#include <intrin.h>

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

// Main 005DD080..005DD09A, 27 bytes. Both description calls receive the original context argument home.
__declspec(noinline) void __fastcall describe_region_morph_005dd080(void* object, void*, void*) {
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    nr2003::menus::begin_renderer_description_005d8b90(
        const_cast<U*>(home), nullptr, reinterpret_cast<void*>(context), object);
    nr2003::menus::end_renderer_description_005d8be0(const_cast<U*>(home));
}

// Main 005DD400..005DD44F, 80 bytes. Reload the publication table after factory and copy callbacks.
__declspec(noinline) void* __fastcall clone_region_morph_005dd400(void* object, void*, void*) {
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    const U lookup_table = *reinterpret_cast<const volatile U*>(context);
    const U lookup = *reinterpret_cast<const volatile U*>(lookup_table + 0x0Cu);
    using Lookup = void* (__thiscall*)(void*, void*);
    if (auto* existing = reinterpret_cast<Lookup>(lookup)(reinterpret_cast<void*>(context), object))
        return existing;
    auto* clone = create_region_morph_005d8240();
    if (!clone) return nullptr;
    const U copied = copy_region_morph_005dd0a0(object, nullptr, clone, reinterpret_cast<void*>(context));
    if (static_cast<std::uint8_t>(copied) == 0) {
        nr2003::network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    const U publish_table = *reinterpret_cast<const volatile U*>(context);
    const U publish = *reinterpret_cast<const volatile U*>(publish_table + 8u);
    using Publish = void (__thiscall*)(void*, void*, void*);
    reinterpret_cast<Publish>(publish)(reinterpret_cast<void*>(context), object, clone);
    return clone;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
