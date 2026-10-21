#include "track_model_lod.h"
#include "track_model_group.h"
#include "track_model_grouping_node.h"
#include "rts_persistent_fields.h"
#include "graphics/renderer_clone_methods.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
namespace {
template<class T> T method(void* object, std::uint32_t slot) {
    return reinterpret_cast<T>(word(pointer(word(object)), slot));
}
}
void* __cdecl create_model_lod_005d7ea0() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x61)) == 0 || allocation == nullptr) return nullptr;
    auto* object = construct_model_lod_005d8fd0(allocation);
    if (object != nullptr) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_lod_005d8fd0(void* object) {
    auto* original = object;
    construct_grouping_node_005d8da0(original);
    word(original) = address(lod_descriptor_table_006f8654);
    for (std::uint32_t offset = 0x3c; offset != 0x60; offset += 4) word(original, offset) = 0;
    *static_cast<volatile std::uint8_t*>(add(original, 0x60)) = 0;
    return original;
}
std::uint32_t __fastcall allocate_model_lod_samples_005d9010(void*, void*, std::uint32_t volatile count) {
    const auto status = ::_memAlloc(reinterpret_cast<void**>(const_cast<std::uint32_t*>(&count)), count * 8u);
    return static_cast<int>(status) != 0 ? count : 0u;
}
void __fastcall dispose_model_lod_005d9040(void* object) {
    auto* original = object;
    const auto samples = word(original, 0x40);
    word(original) = address(lod_descriptor_table_006f8654);
    if (samples != 0) ::_memFree(pointer(samples));
    const auto initial_children = word(original, 0x44);
    word(original, 0x40) = 0;
    if (initial_children != 0) {
        auto count = word(original, 0x3c);
        std::uint32_t index = 0;
        if (static_cast<std::int32_t>(count) > 0) {
            do {
                auto* child = reinterpret_cast<PersistentObject*>(word(pointer(word(original, 0x44)), index * 4u));
                PersistentObject::release(child);
                count = word(original, 0x3c);
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
        }
    }
    const auto children = word(original, 0x44);
    if (children != 0) ::_memFree(pointer(children));
    word(original, 0x44) = 0;
    word(original, 0x3c) = 0;
    dispose_grouping_node_005d8dc0(original);
}
std::uint8_t __fastcall copy_model_lod_005d90b0(void* object, void*, void*, void*) {
    auto* source = object;
    volatile std::uint32_t* incoming;
    __asm { lea eax, [ebp+8]
        mov incoming, eax }
    auto* destination = pointer(incoming[0]);
    const volatile std::uint8_t copied = static_cast<std::uint8_t>(copy_grouping_node_data_005d8dd0(source, nullptr, destination, pointer(incoming[1])));
    if (!copied) return copied;
    word(destination, 0x3c) = word(source, 0x3c);
    for (std::uint32_t offset = 0x48; offset != 0x60; offset += 4) word(destination, offset) = word(source, offset);
    *static_cast<volatile std::uint8_t*>(add(destination, 0x60)) = *static_cast<volatile std::uint8_t*>(add(source, 0x60));
    word(destination, 0x40) = allocate_model_lod_samples_005d9010(source, nullptr, word(source, 0x3c));
    const auto children = allocate_model_child_array_005d8d50(word(source, 0x3c));
    const auto samples = word(destination, 0x40);
    word(destination, 0x44) = children;
    if (samples == 0 || children == 0) return 0;
    auto count = word(source, 0x3c);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            auto* source_samples = pointer(word(source, 0x40));
            auto* destination_samples = pointer(word(destination, 0x40));
            // Two forward DWORD transfers retain overlap behavior and all double payload bits.
            word(destination_samples, index * 8u) = word(source_samples, index * 8u);
            word(destination_samples, index * 8u + 4u) = word(source_samples, index * 8u + 4u);
            auto* child = pointer(word(pointer(word(source, 0x44)), index * 4u));
            auto* context = pointer(incoming[1]);
            using Clone = void* (__thiscall*)(void*, void*);
            auto* clone = method<Clone>(child, 0x14)(child, context);
            word(pointer(word(destination, 0x44)), index * 4u) = address(clone);
            if (word(pointer(word(destination, 0x44)), index * 4u) == 0) return 0;
            count = word(source, 0x3c);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return copied;
}
void __fastcall describe_model_lod_005d9190(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    std::uint32_t scope;
    nr2003::menus::begin_renderer_description_005d8b90(&scope, nullptr, context, original);
    // Native variadic packets contain raw double words, without an x87 conversion.
    __asm {
        mov esi, original
        mov ebx, context
        mov ecx, [esi+5Ch]
        mov edx, [esi+58h]
        push ecx
        mov ecx, [esi+54h]
        push edx
        mov edx, [esi+50h]
        push ecx
        mov ecx, [esi+4Ch]
        push edx
        mov edx, [esi+48h]
        lea eax, [ebx+4]
        push ecx
        push edx
        push eax
        push offset lod_position_format_00754958
        call nr2003::menus::renderer_diagnostic_006c75a5
        add esp, 20h
    }
    auto count = word(original, 0x3c);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            __asm {
                mov esi, original
                mov edi, index
                mov ebx, context
                mov eax, [esi+40h]
                mov ecx, [eax+edi*8+4]
                push ecx
                mov edx, [eax+edi*8]
                lea eax, [ebx+4]
                push edx
                push eax
                push offset lod_distance_format_00754970
                call nr2003::menus::renderer_diagnostic_006c75a5
                add esp, 10h
            }
            auto* child = pointer(word(pointer(word(original, 0x44)), index * 4u));
            using Describe = void (__thiscall*)(void*, void*);
            method<Describe>(child, 0x0c)(child, context);
            count = word(original, 0x3c);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    nr2003::menus::end_renderer_description_005d8be0(&scope);
}
std::uint32_t __fastcall query_model_lod_005d9220(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Query = std::uint32_t (__thiscall*)(void*, void*);
    auto result = method<Query>(context, 8)(context, original);
    if (result != 0) return result;
    auto count = word(original, 0x3c);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            auto* child = pointer(word(pointer(word(original, 0x44)), index * 4u));
            result = method<Query>(child, 0x10)(child, context);
            if (result != 0) return result;
            count = word(original, 0x3c);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return result;
}
void* __fastcall clone_model_lod_005d9260(void* object, void*, void* visitor) {
    auto* source = object;
    auto* context = visitor;
    using Find = void* (__thiscall*)(void*, void*);
    auto* found = method<Find>(context, 0x0c)(context, source);
    if (found != nullptr) return found;
    auto* clone = create_model_lod_005d7ea0();
    if (clone == nullptr) return nullptr;
    if (copy_model_lod_005d90b0(source, nullptr, clone, context) == 0) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    __asm {
        push clone
        mov esi, context
        mov edx, [esi]
        push source
        mov ecx, esi
        call dword ptr [edx+8]
    }
    return clone;
}
const char* __fastcall model_lod_class_005e3bf0(void*) {
    return lod_descriptor_name_00754f00;
}
void* __fastcall delete_model_lod_005e3c00(void* object, void*, std::uint32_t volatile flags) {
    auto* original = object;
    dispose_model_lod_005d9040(original);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&flags) & 1u) != 0 && original != nullptr) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
