#include "track_model_region_morph_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
__declspec(naked) void* __cdecl create_region_morph_005d8240() {
    __asm {
        push ecx
        lea eax, [esp]
        push 9ch
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz failed
        mov ecx, [esp]
        test ecx, ecx
        jz failed
        call construct_region_morph_005dc830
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

void* __fastcall construct_region_morph_005dc830(void* object) {
    auto* original = object;
    nr2003::menus::initialize_vertex_list_005da000(original);
    nr2003::menus::initialize_vertex_channels_005da080(add(original, 0xc));
    word(original) = address(region_morph_table_006f8788);
    for (U offset = 0x70; offset != 0x9c; offset += 4) word(original, offset) = 0;
    word(original, 0xc) = address(region_morph_embedded_table_006f8784);
    return original;
}

void __fastcall dispose_region_morph_005dc890(void* object) {
    auto* original = object;
    auto* first = pointer(word(original, 0x74));
    word(original) = address(region_morph_table_006f8788);
    word(original, 0xc) = address(region_morph_embedded_table_006f8784);
    if (first) ::_memFree(first);
    for (U offset = 0x78; offset != 0x94; offset += 4) {
        auto* data = pointer(word(original, offset));
        if (data) ::_memFree(data);
    }
    const auto records = word(original, 0x98);
    if (records) {
        const auto count = word(pointer(records - 4u));
        const auto allocation = records - 4u;
        auto cursor = records + count * 52u;
        if (static_cast<std::int32_t>(count - 1u) >= 0) {
            auto remaining = count;
            do {
                cursor -= 52u;
                dispose_region_morph_record_005e3f10(pointer(cursor));
            } while (--remaining);
        }
        if (allocation) ::_memFree(pointer(allocation));
    }
    for (U offset = 0x74; offset != 0x94; offset += 4) word(original, offset) = 0;
    word(original, 0x98) = 0;
    word(original, 0x70) = 0;
    word(original, 0x94) = 0;
    nr2003::menus::dispose_vertex_channels_005da0e0(add(original, 0xc));
    nr2003::menus::dispose_vertex_list_005da070(original);
}

void __fastcall visit_region_morph_005dc9c0(void* visitor, void*, U target_index, U source_index, U, U) {
    const auto to = target_index * 8u;
    const auto from = source_index * 8u;
    for (U offset = 0x74; offset != 0x80; offset += 4) {
        const auto source = word(visitor, 8);
        const auto target = word(visitor, 4);
        auto* source_column = pointer(word(pointer(source), offset));
        auto* target_column = pointer(word(pointer(target), offset));
        const auto lower = word(source_column, from);
        word(target_column, to) = lower;
        const auto upper = word(source_column, from + 4u);
        word(target_column, to + 4u) = upper;
    }
}

U __fastcall region_morph_count_005dcbb0(void* object) { return word(object, 0x70); }

// Retain the native x87 conversions and fresh column reads between stores.
__declspec(naked) void __fastcall region_morph_coordinates_005dcbc0(void*, void*, U, float*) {
    __asm {
        mov eax, [esp+4]
        mov edx, [ecx+74h]
        push esi
        fld qword ptr [edx+eax*8]
        mov edx, [esp+0ch]
        fstp dword ptr [edx]
        mov esi, [ecx+78h]
        fld qword ptr [esi+eax*8]
        fstp dword ptr [edx+4]
        mov ecx, [ecx+7ch]
        pop esi
        fld qword ptr [ecx+eax*8]
        fstp dword ptr [edx+8]
        ret 8
    }
}

const char* __fastcall region_morph_class_005e3ed0(void*) { return region_morph_class_name_00755044; }
__declspec(noinline) void* __fastcall delete_region_morph_005e3ee0(void* object, void*, U) {
    auto* original = object;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    dispose_region_morph_005dc890(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(home) & 1u) && original) ::_memFree(original);
    return original;
}
__declspec(naked) void* __fastcall delete_region_morph_embedded_005e4a20(void*, void*, U) {
    __asm {
        sub ecx, 0ch
        jmp delete_region_morph_005e3ee0
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
