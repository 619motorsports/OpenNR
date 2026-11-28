#include "track_model_spanning.h"
#include "rts_persistent_fields.h"
#include "core/crt_diagnostic_output.h"
#include "network/session_result_archive.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using U = std::uint32_t;
// The allocator publishes the factory output word.
__declspec(naked) void* __cdecl create_spanning_005d8440() {
    __asm {
        push ecx
        lea eax, [esp]
        push 9ch
        push eax
        call _memAlloc
        add esp, 8h
        test eax, eax
        je branch_5d846d
        mov ecx, dword ptr [esp]
        test ecx, ecx
        je branch_5d846d
        call construct_spanning_005dd690
        test eax, eax
        je branch_5d846b
        inc dword ptr [eax + 4h]
    branch_5d846b:
        pop ecx
        ret
    branch_5d846d:
        xor eax, eax
        pop ecx
        ret
    }
}

// Keep six pending allocator homes, the reused context output, and the visitor.
__declspec(naked) void* __fastcall build_spanning_005ddaa0(void*, void*, void*) {
    __asm {
        sub esp, 0ch
        push ebx
        push esi
        mov ebx, ecx
        call create_spanning_005d8440
        mov esi, eax
        test esi, esi
        je branch_5ddbc3
        push ebp
        mov ebp, dword ptr [esp + 1ch]
        push edi
        mov ecx, ebp
        mov eax, dword ptr [ebp]
        call dword ptr [eax + 8h]
        mov dword ptr [esi + 70h], eax
        mov ecx, dword ptr [ebx + 74h]
        mov dword ptr [esi + 74h], ecx
        mov eax, dword ptr [ebx + 78h]
        test eax, eax
        je branch_5ddb24
        mov eax, dword ptr [ebx + 74h]
        lea edx, [esp + 20h]
        shl eax, 2h
        push eax
        push edx
        call _memAlloc
        mov edx, dword ptr [esp + 28h]
        add esp, 8h
        neg eax
        sbb eax, eax
        and eax, edx
        test eax, eax
        mov dword ptr [esi + 78h], eax
        je branch_5ddb24
        mov eax, dword ptr [ebx + 74h]
        xor edi, edi
        test eax, eax
        jbe branch_5ddb24
    branch_5ddb02:
        mov eax, dword ptr [ebx + 78h]
        mov ecx, dword ptr [eax + 4*edi]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 18h]
        mov ecx, dword ptr [esi + 78h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 78h]
        cmp dword ptr [edx + 4*edi], 0h
        je branch_5ddb24
        mov eax, dword ptr [ebx + 74h]
        inc edi
        cmp edi, eax
        jb branch_5ddb02
    branch_5ddb24:
        mov eax, dword ptr [ebx + 74h]
        xor edi, edi
        test eax, eax
        jbe branch_5ddba4
    branch_5ddb2d:
        mov eax, dword ptr [esi + 70h]
        push eax
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 80h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 84h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 88h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 90h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 94h]
        mov dword ptr [ecx + 4*edi], eax
        mov edx, dword ptr [esi + 70h]
        push edx
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, dword ptr [esi + 98h]
        add esp, 18h
        mov dword ptr [ecx + 4*edi], eax
        mov eax, dword ptr [ebx + 74h]
        inc edi
        cmp edi, eax
        jb branch_5ddb2d
    branch_5ddba4:
        mov edx, dword ptr [ebp]
        lea eax, [esp + 10h]
        push eax
        mov ecx, ebp
        mov dword ptr [esp + 18h], esi
        mov dword ptr [esp + 1ch], ebx
        mov dword ptr [esp + 14h], offset spanning_visitor_table_006f8820
        call dword ptr [edx + 0ch]
        pop edi
        pop ebp
    branch_5ddbc3:
        mov eax, esi
        pop esi
        pop ebx
        add esp, 0ch
        ret 4h
    }
}

// Both diagnostic packets remain pending; each native count occupies one word.
__declspec(naked) void __fastcall describe_spanning_005de0e0(void*, void*, void*) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0ch]
        mov esi, ecx
        push esi
        push edi
        lea ecx, [esp + 14h]
        call nr2003::menus::begin_renderer_description_005d8b90
        mov eax, dword ptr [esi + 70h]
        add edi, 4h
        push eax
        push edi
        push offset spanning_vertex_format_00754b08
        call nr2003::menus::renderer_diagnostic_006c75a5
        mov ecx, dword ptr [esi + 74h]
        push ecx
        push edi
        push offset spanning_frame_format_00754b20
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 18h
        lea ecx, [esp + 0ch]
        call nr2003::menus::end_renderer_description_005d8be0
        pop edi
        pop esi
        ret 4h
    }
}

// Main 005DE130..005DE16F, 64 bytes. Reload the unsigned child count after each unsuccessful query.
__declspec(noinline) void* __fastcall query_spanning_005de130(void* object, void*, void*) {
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    const U self = reinterpret_cast<U>(object);
    using Query = void* (__thiscall*)(void*, void*);
    const U context_table = *reinterpret_cast<const volatile U*>(context);
    const U query = *reinterpret_cast<const volatile U*>(context_table + 8u);
    auto* result = reinterpret_cast<Query>(query)(reinterpret_cast<void*>(context), object);
    if (result) return result;
    U count = *reinterpret_cast<const volatile U*>(self + 0x74u);
    U index = 0;
    if (count != 0) {
        do {
            const U children = *reinterpret_cast<const volatile U*>(self + 0x78u);
            const U child = *reinterpret_cast<const volatile U*>(children + index * 4u);
            if (child) {
                const U table = *reinterpret_cast<const volatile U*>(child);
                const U query_child = *reinterpret_cast<const volatile U*>(table + 0x10u);
                result = reinterpret_cast<Query>(query_child)(reinterpret_cast<void*>(child), reinterpret_cast<void*>(context));
                if (result) return result;
            }
            count = *reinterpret_cast<const volatile U*>(self + 0x74u);
            ++index;
        } while (index < count);
    }
    return result;
}

// Main 005DE170..005DE1BF, 80 bytes. Reload the publication table after factory and copy callbacks.
__declspec(noinline) void* __fastcall clone_spanning_005de170(void* object, void*, void*) {
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    const U lookup_table = *reinterpret_cast<const volatile U*>(context);
    const U lookup = *reinterpret_cast<const volatile U*>(lookup_table + 0x0Cu);
    using Lookup = void* (__thiscall*)(void*, void*);
    if (auto* existing = reinterpret_cast<Lookup>(lookup)(reinterpret_cast<void*>(context), object))
        return existing;
    auto* clone = create_spanning_005d8440();
    if (!clone) return nullptr;
    const U copied = copy_spanning_005ddbe0(object, nullptr, clone, reinterpret_cast<void*>(context));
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
