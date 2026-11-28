#include "track_model_group.h"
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
std::uint32_t __cdecl allocate_model_child_array_005d8d50(std::uint32_t volatile count) {
    const auto size = count * 4u;
    const auto status = ::_memAlloc(reinterpret_cast<void**>(const_cast<std::uint32_t*>(&count)), size);
    return static_cast<int>(status) != 0 ? count : 0u;
}
void* __cdecl create_model_group_005d7e30() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x44)) == 0 || allocation == nullptr) return nullptr;
    auto* object = construct_model_group_005d8e00(allocation);
    if (object != nullptr) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_group_005d8e00(void* object) {
    auto* original = object;
    construct_grouping_node_005d8da0(original);
    word(original) = address(group_descriptor_table_006f863c);
    word(original, 0x3c) = 0;
    word(original, 0x40) = 0;
    return original;
}
std::uint8_t __fastcall copy_model_group_005d8e20(void* object, void*, void*, void*) {
    auto* source = object;
    volatile std::uint32_t* incoming;
    __asm { lea eax, [ebp + 8]
        mov incoming, eax }
    auto* destination = pointer(incoming[0]);
    auto* context = pointer(incoming[1]);
    const auto copied = copy_grouping_node_data_005d8dd0(source, nullptr, destination, context);
    *reinterpret_cast<volatile std::uint8_t*>(incoming + 1) = static_cast<std::uint8_t>(copied);
    if (!copied) return 0;
    word(destination, 0x3c) = word(source, 0x3c);
    const auto children = allocate_model_child_array_005d8d50(word(source, 0x3c));
    word(destination, 0x40) = children;
    if (children == 0) return 0;
    auto count = word(source, 0x3c);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            auto* child = pointer(word(pointer(word(source, 0x40)), index * 4u));
            using Clone = void* (__thiscall*)(void*, void*);
            auto* clone = method<Clone>(child, 0x14)(child, context);
            word(pointer(word(destination, 0x40)), index * 4u) = address(clone);
            if (word(pointer(word(destination, 0x40)), index * 4u) == 0) return 0;
            count = word(source, 0x3c);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return *reinterpret_cast<volatile std::uint8_t*>(incoming + 1);
}
void __fastcall dispose_model_group_005d8ea0(void* object) {
    auto* original = object;
    const auto initial_children = word(original, 0x40);
    word(original) = address(group_descriptor_table_006f863c);
    if (initial_children != 0) {
        auto count = word(original, 0x3c);
        std::uint32_t index = 0;
        if (static_cast<std::int32_t>(count) > 0) {
            do {
                auto* child = reinterpret_cast<PersistentObject*>(word(pointer(word(original, 0x40)), index * 4u));
                PersistentObject::release(child);
                count = word(original, 0x3c);
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
        }
    }
    const auto children = word(original, 0x40);
    if (children != 0) ::_memFree(pointer(children));
    word(original, 0x40) = 0;
    word(original, 0x3c) = 0;
    dispose_grouping_node_005d8dc0(original);
}
// Main 005D8F00..005D8F3F, 64 bytes. Keep the original scope home and reload the signed child count.
__declspec(noinline) void __fastcall describe_model_group_005d8f00(void* object, void*, void*) {
    using U = std::uint32_t;
    const U self = reinterpret_cast<U>(object);
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    nr2003::menus::begin_renderer_description_005d8b90(
        const_cast<U*>(home), nullptr, reinterpret_cast<void*>(context), object);
    U count = *reinterpret_cast<const volatile U*>(self + 0x3Cu);
    U index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            const U children = *reinterpret_cast<const volatile U*>(self + 0x40u);
            const U child = *reinterpret_cast<const volatile U*>(children + index * 4u);
            const U table = *reinterpret_cast<const volatile U*>(child);
            const U describe = *reinterpret_cast<const volatile U*>(table + 0x0Cu);
            using Describe = void (__thiscall*)(void*, void*);
            reinterpret_cast<Describe>(describe)(reinterpret_cast<void*>(child), reinterpret_cast<void*>(context));
            count = *reinterpret_cast<const volatile U*>(self + 0x3Cu);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    nr2003::menus::end_renderer_description_005d8be0(const_cast<U*>(home));
}
std::uint32_t __fastcall query_model_group_005d8f40(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Query = std::uint32_t (__thiscall*)(void*, void*);
    auto result = method<Query>(context, 8)(context, original);
    if (result != 0) return result;
    auto count = word(original, 0x3c);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            auto* child = pointer(word(pointer(word(original, 0x40)), index * 4u));
            result = method<Query>(child, 0x10)(child, context);
            if (result != 0) return result;
            count = word(original, 0x3c);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return result;
}
void* __fastcall clone_model_group_005d8f80(void* object, void*, void* visitor) {
    auto* source = object;
    auto* context = visitor;
    using Find = void* (__thiscall*)(void*, void*);
    auto* found = method<Find>(context, 0x0c)(context, source);
    if (found != nullptr) return found;
    auto* clone = create_model_group_005d7e30();
    if (clone == nullptr) return nullptr;
    if (copy_model_group_005d8e20(source, nullptr, clone, context) == 0) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Publish = void (__thiscall*)(void*, void*, void*);
    method<Publish>(context, 8)(context, source, clone);
    return clone;
}
const char* __fastcall model_group_class_005e3bb0(void*) {
    return group_descriptor_name_00754ef0;
}
void* __fastcall delete_model_group_005e3bc0(void* object, void*, std::uint32_t volatile flags) {
    auto* original = object;
    dispose_model_group_005d8ea0(original);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&flags) & 1u) != 0 && original != nullptr) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
