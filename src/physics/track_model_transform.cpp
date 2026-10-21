#include "track_model_transform.h"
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
void* __cdecl create_model_transform_005d7ff0() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x70)) == 0 || !allocation) return nullptr;
    auto* object = construct_model_transform_005d95c0(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_transform_005d95c0(void* object) {
    auto* original = object;
    construct_grouping_node_005d8da0(original);
    word(original) = address(transform_descriptor_table_006f8684);
    for (std::uint32_t offset = 0x3c; offset != 0x70; offset += 4) word(original, offset) = 0;
    return original;
}
void __fastcall dispose_model_transform_005d9600(void* object) {
    auto* original = object;
    const auto child = word(original, 0x6c);
    word(original) = address(transform_descriptor_table_006f8684);
    PersistentObject::release(static_cast<PersistentObject*>(pointer(child)));
    word(original, 0x6c) = 0;
    dispose_grouping_node_005d8dc0(original);
}
void* __fastcall share_model_transform_005d9630(void* object) {
    auto* source = object;
    auto* destination = create_model_transform_005d7ff0();
    for (std::uint32_t offset = 0x3c; offset != 0x70; offset += 4)
        word(destination, offset) = word(source, offset);
    auto* child = pointer(word(source, 0x6c));
    if (child) word(child, 4) = word(child, 4) + 1u;
    return destination;
}
__declspec(noinline) std::uint32_t __fastcall copy_model_transform_005d96a0(void* object, void*, void*, void*) {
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
void __fastcall describe_model_transform_005d9730(void* object, void*, void* visitor) {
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
        push offset transform_position_format_00754980
        call nr2003::menus::renderer_diagnostic_006c75a5
        mov eax, [esi+68h]
        mov ecx, [esi+64h]
        mov edx, [esi+58h]
        push eax
        mov eax, [esi+54h]
        push ecx
        mov ecx, [esi+60h]
        push edx
        mov edx, [esi+5Ch]
        push eax
        push ecx
        push edx
        push edi
        push offset transform_angles_format_00754998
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
std::uint32_t __fastcall query_model_transform_005d97c0(void* object, void*, void* visitor) {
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
void* __fastcall clone_model_transform_005d97f0(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Lookup = void*(__thiscall*)(void*, void*);
    if (auto* existing = method<Lookup>(context, 0xc)(context, original)) return existing;
    auto* clone = create_model_transform_005d7ff0();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_transform_005d96a0(original, nullptr, clone, context))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Register = void(__thiscall*)(void*, void*, void*);
    method<Register>(context, 8)(context, original, clone);
    return clone;
}
const char* __fastcall model_transform_class_005e3c70(void*) { return transform_descriptor_class_00754f2c; }
__declspec(noinline) void* __fastcall delete_model_transform_005e3c80(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_transform_005d9600(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
