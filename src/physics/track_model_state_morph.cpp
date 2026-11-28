#include "track_model_state_morph.h"
#include "rts_persistent_fields.h"
#include "rts_memory_allocate_internal.h"
#include "core/background_state_release.h"
#include "network/session_result_archive.h"
#include <intrin.h>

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

// Main 005DD590..005DD5BD, 46 bytes. Capture the allocation before publishing the descriptor table.
__declspec(noinline) void __fastcall dispose_state_morph_005dd590(void* object) {
    const U self = reinterpret_cast<U>(object);
    const U allocation = *reinterpret_cast<const volatile U*>(self + 0x90u);
    *reinterpret_cast<volatile U*>(self) = reinterpret_cast<U>(state_morph_table_006f87d4);
    if (allocation != 0)
        nr2003::core::memory_free_005cfccc(reinterpret_cast<void*>(allocation));
    *reinterpret_cast<volatile U*>(self + 0x90u) = 0;
    dispose_model_morph_vertices_005db1b0(object);
}

const char* __fastcall state_morph_class_005e4150(void*) {
    return state_morph_class_name_00755084;
}

// Main 005E4160..005E4181, 34 bytes. Read the original flag byte after disposal.
__declspec(noinline) void* __fastcall delete_state_morph_005e4160(void* object, void*, U) {
    auto* original = object;
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    dispose_state_morph_005dd590(original);
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(home);
    if ((flags & 1u) != 0 && original)
        nr2003::core::memory_free_005cfccc(original);
    return original;
}

// Main 005DD640..005DD68F, 80 bytes. Reload the publication table after factory and copy callbacks.
__declspec(noinline) void* __fastcall clone_state_morph_005dd640(void* object, void*, void*) {
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    const U lookup_table = *reinterpret_cast<const volatile U*>(context);
    const U lookup = *reinterpret_cast<const volatile U*>(lookup_table + 0x0Cu);
    using Lookup = void* (__thiscall*)(void*, void*);
    if (auto* existing = reinterpret_cast<Lookup>(lookup)(reinterpret_cast<void*>(context), object))
        return existing;
    auto* clone = create_state_morph_005d83c0();
    if (!clone) return nullptr;
    const U copied = copy_state_morph_005dd5c0(object, nullptr, clone, reinterpret_cast<void*>(context));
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

// Main 005E21E0..005E224D, 110 bytes. The original archive home becomes the transferred version word.
__declspec(noinline) U __fastcall archive_state_morph_005e21e0(void* object, void*, Archive*) {
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U archive = home[0];
    const U self = reinterpret_cast<U>(object);
    if (archive_model_morph_vertices_005e1730(object, nullptr, reinterpret_cast<Archive*>(archive)) != 1)
        return 0;
    home[0] = 1;
    const U transferred = reinterpret_cast<nr2003::network::SnapshotArchiveView*>(archive)->transfer_bytes_005cff5a(
        const_cast<U*>(home), 4);
    if (transferred == 0) return 0;
    const U mode = *reinterpret_cast<const volatile U*>(archive + 5u);
    if (mode == 0 && home[0] != 1) return 0;
    const U count = *reinterpret_cast<const volatile U*>(self + 0x10u);
    const U result = static_cast<U>(reinterpret_cast<Archive*>(archive)->transferPointer(
        reinterpret_cast<void**>(self + 0x90u), count << 3u));
    return result != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
