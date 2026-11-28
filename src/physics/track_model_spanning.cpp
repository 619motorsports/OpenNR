#include "track_model_spanning.h"
#include "rts_persistent_fields.h"
#include "rts_memory_free_internal.h"
#include "core/background_state_release.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;

void* __fastcall construct_spanning_005dd690(void* object) {
    auto* original = object;
    nr2003::menus::initialize_vertex_list_005da000(original);
    nr2003::menus::initialize_vertex_channels_005da080(add(original, 0xc));
    word(original) = address(spanning_table_006f87fc);
    for (U offset = 0x70; offset != 0x9c; offset += 4) word(original, offset) = 0;
    word(original, 0xc) = address(spanning_embedded_table_006f87f8);
    return original;
}

static void free_column_rows(void* object, U offset, volatile U* home, raw_memory_detail::State* state) {
    if (!word(object, offset)) return;
    state->eax = word(object, 0x74);
    U row = 0;
    if (!state->eax) return;
    do {
        const auto column = word(object, offset);
        if (offset == 0x7c || offset == 0x88 || offset == 0x94) state->edx = column;
        else if (offset == 0x84 || offset == 0x90) state->ecx = column;
        state->eax = word(pointer(column), row * 4u);
        if (state->eax) {
            home[0] = state->eax;
            rts_memory_free_from_home(state, home);
        }
        state->eax = word(object, 0x74);
        ++row;
    } while (row < state->eax);
}

static void free_column(void* object, U offset, volatile U* home, raw_memory_detail::State* state) {
    state->eax = word(object, offset);
    if (state->eax) {
        home[0] = state->eax;
        rts_memory_free_from_home(state, home);
    }
}

// Each free exposes B-4, with the native operation at B-36.
static void __cdecl dispose_spanning_columns(void* object, volatile U* home, U eax, U ecx, U edx) {
    raw_memory_detail::State state{eax, ecx, edx};
    free_column_rows(object, 0x7c, home, &state);
    free_column(object, 0x7c, home, &state);
    for (U offset = 0x80; offset != 0x90; offset += 4) free_column_rows(object, offset, home, &state);
    for (U offset = 0x80; offset != 0x90; offset += 4) free_column(object, offset, home, &state);
    for (U offset = 0x90; offset != 0x9c; offset += 4) free_column_rows(object, offset, home, &state);
    for (U offset = 0x90; offset != 0x9c; offset += 4) free_column(object, offset, home, &state);
    for (U offset = 0x70; offset != 0x9c; offset += 4) word(object, offset) = 0;
}

// Child release and base disposal retain their original native call frames.
__declspec(naked) void __fastcall dispose_spanning_005dd6f0(void*) {
    __asm {
        push ebx
        push ebp
        push esi
        mov esi, ecx
        xor ebx, ebx
        push edi
        mov eax, [esi+78h]
        lea ebp, [esi+0ch]
        cmp eax, ebx
        mov dword ptr [esi], offset spanning_table_006f87fc
        mov dword ptr [ebp], offset spanning_embedded_table_006f87f8
        jz child_array
        mov eax, [esi+74h]
        xor edi, edi
        cmp eax, ebx
        jbe child_array
    child:
        mov eax, [esi+78h]
        mov ecx, [eax+edi*4]
        push ecx
        call PersistentObject::release
        mov eax, [esi+74h]
        add esp, 4
        inc edi
        cmp edi, eax
        jb child
    child_array:
        mov eax, [esi+78h]
        cmp eax, ebx
        jz columns
        push eax
        call _memFree
        add esp, 4
    columns:
        // Protect P-32 where P=B-4 before any private helper arguments.
        sub esp, 24h
        push edx
        push ecx
        push eax
        lea eax, [esp+2ch]
        push eax
        push esi
        call dispose_spanning_columns
        add esp, 38h
        mov ecx, ebp
        call nr2003::menus::dispose_vertex_channels_005da0e0
        mov ecx, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        jmp nr2003::menus::dispose_vertex_list_005da070
    }
}

static void __cdecl visit_spanning_body(void* visitor, volatile U* home, volatile U* scratch) {
    auto* target = pointer(word(visitor, 4));
    U row = 0;
    if (!word(target, 0x74)) return;
    U from = home[1];
    const auto to = home[0];
    do {
        auto* source = pointer(word(visitor, 8));
        auto* target_row = pointer(word(pointer(word(target, 0x80)), row * 4u));
        auto* source_row = pointer(word(pointer(word(source, 0x80)), row * 4u));
        ++row;
        word(target_row, to * 8u) = word(source_row, from * 8u);
        scratch[0] = address(target_row);
        from = home[1];
        const auto first_upper = word(source_row, from * 8u + 4u);
        target_row = pointer(scratch[0]);
        word(target_row, to * 8u + 4u) = first_upper;

        source = pointer(word(visitor, 8));
        target = pointer(word(visitor, 4));
        source_row = pointer(word(pointer(word(source, 0x84)), (row - 1u) * 4u));
        target_row = pointer(word(pointer(word(target, 0x84)), (row - 1u) * 4u));
        word(target_row, to * 8u) = word(source_row, from * 8u);
        from = home[1];
        word(target_row, to * 8u + 4u) = word(source_row, from * 8u + 4u);

        source = pointer(word(visitor, 8));
        source_row = pointer(word(pointer(word(source, 0x88)), (row - 1u) * 4u));
        target = pointer(word(visitor, 4));
        const auto third_lower = word(source_row, from * 8u);
        target_row = pointer(word(pointer(word(target, 0x88)), (row - 1u) * 4u));
        word(target_row, to * 8u) = third_lower;
        scratch[0] = address(target_row);
        from = home[1];
        const auto third_upper = word(source_row, from * 8u + 4u);
        target_row = pointer(scratch[0]);
        word(target_row, to * 8u + 4u) = third_upper;
        target = pointer(word(visitor, 4));
    } while (row < word(target, 0x74));
}

// Preserve the aligned scratch and the repeatedly read source-index public word.
__declspec(naked) void __fastcall visit_spanning_005dd990(void*, void*, U, U, U, U) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        push ecx
        push ebx
        push esi
        push edi
        lea eax, [esp+0ch]
        push eax
        lea eax, [ebp+8]
        push eax
        push ecx
        call visit_spanning_body
        add esp, 0ch
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 10h
    }
}

U __fastcall spanning_count_005ddbd0(void* object) { return word(object, 0x70); }
const char* __fastcall spanning_class_005e4190(void*) { return spanning_class_name_007550a4; }

// Keep the native x87 conversions and fresh column reads between stores.
__declspec(naked) void __fastcall spanning_coordinates_005dda60(void*, void*, U, float*) {
    __asm {
        mov edx, [ecx+80h]
        mov eax, [esp+4]
        push esi
        mov edx, [edx]
        fld qword ptr [edx+eax*8]
        mov edx, [esp+0ch]
        fstp dword ptr [edx]
        mov esi, [ecx+84h]
        mov esi, [esi]
        fld qword ptr [esi+eax*8]
        fstp dword ptr [edx+4]
        mov ecx, [ecx+88h]
        pop esi
        mov ecx, [ecx]
        fld qword ptr [ecx+eax*8]
        fstp dword ptr [edx+8]
        ret 8
    }
}

// Main 005E41A0..005E41C1, 34 bytes. Read the original flag byte after disposal.
__declspec(noinline) void* __fastcall delete_spanning_005e41a0(void* object, void*, U) {
    auto* original = object;
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    dispose_spanning_005dd6f0(original);
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(home);
    if ((flags & 1u) != 0 && original)
        nr2003::core::memory_free_005cfccc(original);
    return original;
}
__declspec(naked) void* __fastcall delete_spanning_embedded_005e4a30(void*, void*, U) {
    __asm {
        sub ecx, 0ch
        jmp delete_spanning_005e41a0
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
