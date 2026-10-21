#include "track_model_billboard.h"
#include "track_model_grouping_node.h"
#include "rts_persistent_fields.h"
#include "graphics/renderer_clone_methods.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
namespace {
template<class T> T method(void* object, std::uint32_t slot) {
    return reinterpret_cast<T>(word(pointer(word(object)), slot));
}
}
void* __cdecl create_model_billboard_005d8060() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x70)) == 0 || !allocation) return nullptr;
    auto* object = construct_model_billboard_005d9b10(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_billboard_005d9b10(void* object) {
    auto* original = object;
    construct_grouping_node_005d8da0(original);
    word(original) = address(billboard_descriptor_table_006f86bc);
    for (std::uint32_t offset = 0x3c; offset != 0x70; offset += 4) word(original, offset) = 0;
    return original;
}
void __fastcall dispose_model_billboard_005d9b50(void* object) {
    auto* original = object;
    const auto child = word(original, 0x6c);
    word(original) = address(billboard_descriptor_table_006f86bc);
    PersistentObject::release(static_cast<PersistentObject*>(pointer(child)));
    word(original, 0x6c) = 0;
    dispose_grouping_node_005d8dc0(original);
}
__declspec(noinline) std::uint32_t __fastcall copy_model_billboard_005d9b80(void* object, void*, void*, void*) {
    auto* source = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* destination = pointer(incoming[0]);
    std::uint32_t raw;
    __asm {
        mov eax, incoming
        push dword ptr [eax+4]
        push destination
        mov ecx, source
        call copy_grouping_node_data_005d8dd0
        mov raw, eax
    }
    const auto copied = static_cast<std::uint8_t>(raw);
    if (copied) {
        for (std::uint32_t offset = 0x3c; offset != 0x6c; offset += 4) {
            const auto value = word(source, offset);
            word(destination, offset) = value;
            if (offset == 0x68) raw = value;
        }
        auto* child = pointer(word(source, 0x6c));
        if (child) {
            using Clone = void* (__thiscall*)(void*, void*);
            raw = address(method<Clone>(child, 0x14)(child, pointer(incoming[1])));
            word(destination, 0x6c) = raw;
            if (!raw) return 0;
        }
    }
    return (raw & 0xffffff00u) | copied;
}
void __fastcall describe_model_billboard_005d9c10(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    std::uint32_t scope;
    nr2003::menus::begin_renderer_description_005d8b90(&scope, nullptr, context, original);
    // Both native diagnostic packets stay pending until the second call returns.
    __asm {
        mov esi, original
        mov ebx, context
        mov eax, [esi+50h]
        mov ecx, [esi+4Ch]
        mov edx, [esi+48h]
        push eax
        mov eax, [esi+44h]
        push ecx
        mov ecx, [esi+40h]
        push edx
        mov edx, [esi+3Ch]
        push eax
        lea edi, [ebx+4]
        push ecx
        push edx
        push edi
        push offset billboard_translation_format_007549bc
        call nr2003::menus::renderer_diagnostic_006c75a5
        mov eax, [esi+68h]
        mov ecx, [esi+64h]
        mov edx, [esi+60h]
        push eax
        mov eax, [esi+5Ch]
        push ecx
        mov ecx, [esi+58h]
        push edx
        mov edx, [esi+54h]
        push eax
        push ecx
        push edx
        push edi
        push offset billboard_axis_format_007549e0
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 40h
    }
    auto* child = pointer(word(original, 0x6c));
    if (child) {
        using Describe = void(__thiscall*)(void*, void*);
        method<Describe>(child, 0xc)(child, context);
    }
    nr2003::menus::end_renderer_description_005d8be0(&scope);
}
std::uint32_t __fastcall query_model_billboard_005d9ca0(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Query = std::uint32_t(__thiscall*)(void*, void*);
    auto result = method<Query>(context, 8)(context, original);
    if (!result) {
        auto* child = pointer(word(original, 0x6c));
        if (child) result = method<Query>(child, 0x10)(child, context);
    }
    return result;
}
void* __fastcall clone_model_billboard_005d9cd0(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Lookup = void*(__thiscall*)(void*, void*);
    if (auto* existing = method<Lookup>(context, 0xc)(context, original)) return existing;
    auto* clone = create_model_billboard_005d8060();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_billboard_005d9b80(original, nullptr, clone, context))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Register = void(__thiscall*)(void*, void*, void*);
    method<Register>(context, 8)(context, original, clone);
    return clone;
}
const char* __fastcall model_billboard_class_005e3cf0(void*) { return billboard_descriptor_class_00754f5c; }
__declspec(noinline) void* __fastcall delete_model_billboard_005e3d00(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_billboard_005d9b50(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
