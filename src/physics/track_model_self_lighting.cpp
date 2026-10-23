#include "track_model_self_lighting.h"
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
void* __cdecl create_model_self_lighting_005d80d0() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x8b)) == 0 || !allocation) return nullptr;
    auto* object = construct_model_self_lighting_005d9d20(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_self_lighting_005d9d20(void* object) {
    auto* original = object;
    construct_grouping_node_005d8da0(original);
    for (std::uint32_t offset = 0x3c; offset != 0x3f; ++offset)
        *static_cast<volatile std::uint8_t*>(add(original, offset)) = 0;
    for (std::uint32_t offset = 0x3f; offset != 0x8f; offset += 8) word(original, offset) = 0;
    for (std::uint32_t offset = 0x43; offset != 0x8b; offset += 8) word(original, offset) = 0x3ff00000;
    word(original) = address(self_lighting_descriptor_table_006f86d4);
    return original;
}
void __fastcall dispose_model_self_lighting_005d9d90(void* object) {
    auto* original = object;
    const auto child = word(original, 0x87);
    word(original) = address(self_lighting_descriptor_table_006f86d4);
    PersistentObject::release(static_cast<PersistentObject*>(pointer(child)));
    word(original, 0x87) = 0;
    dispose_grouping_node_005d8dc0(original);
}
__declspec(noinline) std::uint32_t __fastcall copy_model_self_lighting_005d9dc0(void* object, void*, void*, void*) {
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
        for (std::uint32_t offset = 0x3c; offset != 0x3f; ++offset)
            *static_cast<volatile std::uint8_t*>(add(destination, offset)) = *static_cast<volatile std::uint8_t*>(add(source, offset));
        for (std::uint32_t offset = 0x3f; offset != 0x87; offset += 4) {
            const auto value = word(source, offset);
            word(destination, offset) = value;
            if (offset == 0x83) raw = value;
        }
        auto* child = pointer(word(source, 0x87));
        if (child) {
            using Clone = void* (__thiscall*)(void*, void*);
            raw = address(method<Clone>(child, 0x14)(child, pointer(incoming[1])));
            word(destination, 0x87) = raw;
            if (!raw) return 0;
        }
    }
    return (raw & 0xffffff00u) | copied;
}
void __fastcall describe_model_self_lighting_005d9e90(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    std::uint32_t scope;
    nr2003::menus::begin_renderer_description_005d8b90(&scope, nullptr, context, original);
    // Each native variadic packet is released before the next fresh flag read.
    __asm {
        mov esi, original
        mov ebx, context
        mov al, [esi+3ch]
        test al, al
        mov eax, offset self_lighting_diffuse_true_00754a00
        jnz diffuse_ready
        mov eax, offset self_lighting_diffuse_false_00754a08
    diffuse_ready:
        mov ecx, [esi+53h]
        mov edx, [esi+4fh]
        push ecx
        mov ecx, [esi+4bh]
        push edx
        mov edx, [esi+47h]
        push ecx
        mov ecx, [esi+43h]
        push edx
        mov edx, [esi+3fh]
        push ecx
        push edx
        push eax
        lea edi, [ebx+4]
        push edi
        push offset self_lighting_diffuse_format_00754a10
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 24h
    }
    __asm {
        mov esi, original
        mov ebx, context
        mov al, [esi+3dh]
        test al, al
        mov eax, offset self_lighting_specular_true_00754a40
        jnz specular_ready
        mov eax, offset self_lighting_specular_false_00754a48
    specular_ready:
        mov ecx, [esi+6bh]
        mov edx, [esi+67h]
        push ecx
        mov ecx, [esi+63h]
        push edx
        mov edx, [esi+5fh]
        push ecx
        mov ecx, [esi+5bh]
        push edx
        mov edx, [esi+57h]
        push ecx
        push edx
        push eax
        lea edi, [ebx+4]
        push edi
        push offset self_lighting_specular_format_00754a50
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 24h
    }
    __asm {
        mov esi, original
        mov ebx, context
        mov al, [esi+3eh]
        test al, al
        mov eax, offset self_lighting_ambient_true_00754a80
        jnz ambient_ready
        mov eax, offset self_lighting_ambient_false_00754a88
    ambient_ready:
        mov ecx, [esi+83h]
        mov edx, [esi+7fh]
        push ecx
        mov ecx, [esi+7bh]
        push edx
        mov edx, [esi+77h]
        push ecx
        mov ecx, [esi+73h]
        push edx
        mov edx, [esi+6fh]
        push ecx
        push edx
        push eax
        lea edi, [ebx+4]
        push edi
        push offset self_lighting_ambient_format_00754a90
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 24h
    }
    auto* child = pointer(word(original, 0x87));
    if (child) {
        using Describe = void(__thiscall*)(void*, void*);
        method<Describe>(child, 0xc)(child, context);
    }
    nr2003::menus::end_renderer_description_005d8be0(&scope);
}
std::uint32_t __fastcall query_model_self_lighting_005d9f80(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Query = std::uint32_t(__thiscall*)(void*, void*);
    auto result = method<Query>(context, 8)(context, original);
    if (!result) {
        auto* child = pointer(word(original, 0x87));
        if (child) result = method<Query>(child, 0x10)(child, context);
    }
    return result;
}
void* __fastcall clone_model_self_lighting_005d9fb0(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Lookup = void*(__thiscall*)(void*, void*);
    if (auto* existing = method<Lookup>(context, 0xc)(context, original)) return existing;
    auto* clone = create_model_self_lighting_005d80d0();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_self_lighting_005d9dc0(original, nullptr, clone, context))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Register = void(__thiscall*)(void*, void*, void*);
    method<Register>(context, 8)(context, original, clone);
    return clone;
}
const char* __fastcall model_self_lighting_class_005e3d30(void*) { return self_lighting_descriptor_class_00754f70; }
__declspec(noinline) void* __fastcall delete_model_self_lighting_005e3d40(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_self_lighting_005d9d90(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
