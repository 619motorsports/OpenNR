#include "track_model_morph_vertices.h"
#include "rts_persistent_fields.h"
#include <intrin.h>
#include <initializer_list>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;
namespace {
template<class T> T method(void* object, U offset) {
    return reinterpret_cast<T>(word(pointer(word(object)), offset));
}
}
void* __fastcall clone_model_morph_vertices_005dc7e0(void* object, void*, void* context) {
    auto* original = object;
    auto* captured = context;
    using Lookup = void*(__thiscall*)(void*, void*);
    if (auto* found = method<Lookup>(captured, 0xc)(captured, original)) return found;
    auto* clone = create_model_morph_vertices_005d82c0();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_morph_vertices_005dbb10(original, nullptr, clone, captured))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Publish = void(__thiscall*)(void*, void*, void*);
    method<Publish>(captured, 8)(captured, original, clone);
    return clone;
}

// The six allocator homes and three-word visitor share the original entry frame.
__declspec(naked) void* __fastcall build_model_morph_vertices_005dba00(void*, void*, void*) {
    __asm {
        sub esp, 0ch
        push ebx
        push esi
        mov ebx, ecx
        call create_model_morph_vertices_005d82c0
        mov esi, eax
        test esi, esi
        jz finished
        push ebp
        mov ebp, [esp+1ch]
        push edi
        mov ecx, ebp
        mov eax, [ebp]
        call dword ptr [eax+8]
        mov [esi+0ch], eax
        mov ecx, [ebx+10h]
        mov [esi+10h], ecx
        mov eax, [ebx+10h]
        xor edi, edi
        test eax, eax
        jle visit
    next_row:
        push dword ptr [esi+0ch]
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+14h]
        mov [ecx+edi*4], eax
        push dword ptr [esi+0ch]
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+18h]
        mov [ecx+edi*4], eax
        push dword ptr [esi+0ch]
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+1ch]
        mov [ecx+edi*4], eax
        push dword ptr [esi+0ch]
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+24h]
        mov [ecx+edi*4], eax
        push dword ptr [esi+0ch]
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+28h]
        mov [ecx+edi*4], eax
        push dword ptr [esi+0ch]
        call nr2003::menus::allocate_vertex_channel_005da010
        mov ecx, [esi+2ch]
        add esp, 18h
        mov [ecx+edi*4], eax
        mov eax, [ebx+10h]
        inc edi
        cmp edi, eax
        jl next_row
    visit:
        mov edx, [ebp]
        lea eax, [esp+10h]
        push eax
        mov ecx, ebp
        mov [esp+18h], esi
        mov [esp+1ch], ebx
        mov dword ptr [esp+14h], offset morph_vertex_visitor_table_006f8780
        call dword ptr [edx+0ch]
        pop edi
        pop ebp
    finished:
        mov eax, esi
        pop esi
        pop ebx
        add esp, 0ch
        ret 4
    }
}

__declspec(noinline) void __fastcall visit_morph_vertices_005db950(void* object, void*, U, U, U, U) {
    auto* original = object;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* target = pointer(word(original, 4));
    if (static_cast<std::int32_t>(word(target, 0x10)) <= 0) return;
    U source_index = home[1];
    const U destination_index = home[0];
    U row = 0;
    do {
        auto* source = pointer(word(original, 8));
        auto* to = pointer(word(pointer(word(target, 0x14)), row * 4u));
        auto* from = pointer(word(pointer(word(source, 0x14)), row * 4u));
        word(to, destination_index * 8u) = word(from, source_index * 8u);
        source_index = home[1];
        word(to, destination_index * 8u + 4u) = word(from, source_index * 8u + 4u);

        source = pointer(word(original, 8));
        target = pointer(word(original, 4));
        from = pointer(word(pointer(word(source, 0x18)), row * 4u));
        to = pointer(word(pointer(word(target, 0x18)), row * 4u));
        word(to, destination_index * 8u) = word(from, source_index * 8u);
        source_index = home[1];
        word(to, destination_index * 8u + 4u) = word(from, source_index * 8u + 4u);

        source = pointer(word(original, 8));
        from = pointer(word(pointer(word(source, 0x1c)), row * 4u));
        target = pointer(word(original, 4));
        auto* column = pointer(word(target, 0x1c));
        const auto lower = word(from, source_index * 8u);
        to = pointer(word(column, row * 4u));
        word(to, destination_index * 8u) = lower;
        source_index = home[1];
        word(to, destination_index * 8u + 4u) = word(from, source_index * 8u + 4u);
        target = pointer(word(original, 4));
        ++row;
    } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(word(target, 0x10)));
}
U __fastcall morph_vertices_count_005dbad0(void* object) { return word(object, 0xc); }

// Retain the native x87 conversion and its interleaved field reads and stores.
__declspec(naked) void __fastcall morph_vertices_coordinates_005dbae0(void*, void*, U, float*) {
    __asm {
        mov edx, [ecx+14h]
        mov eax, [esp+4]
        push esi
        mov edx, [edx]
        fld qword ptr [edx+eax*8]
        mov edx, [esp+0ch]
        fstp dword ptr [edx]
        mov esi, [ecx+18h]
        mov esi, [esi]
        fld qword ptr [esi+eax*8]
        fstp dword ptr [edx+4]
        mov ecx, [ecx+1ch]
        pop esi
        mov ecx, [ecx]
        fld qword ptr [ecx+eax*8]
        fstp dword ptr [edx+8]
        ret 8
    }
}

__declspec(noinline) void __fastcall describe_model_morph_vertices_005dc790(void* object, void*, void*) {
    auto* original = object;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* context = pointer(home[0]);
    nr2003::menus::begin_renderer_description_005d8b90(const_cast<U*>(home), nullptr, context, original);
    // Both original variadic packets remain pending until the second call returns.
    __asm {
        mov esi, original
        mov edi, context
        mov eax, [esi+0ch]
        add edi, 4
        push eax
        push edi
        push offset morph_vertices_count_format_00754ad8
        call nr2003::menus::renderer_diagnostic_006c75a5
        mov ecx, [esi+10h]
        push ecx
        push edi
        push offset morph_keyframes_count_format_00754af0
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 18h
    }
    nr2003::menus::end_renderer_description_005d8be0(const_cast<U*>(home));
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
