#include "track_model_spanning.h"
#include "track_model_morph_vertices.h"
#include "track_model_morph_copy_internal.h"
#include "rts_memory_allocate_internal.h"
#include "rts_persistent_fields.h"
#include "track_model_transform.h"
#include "track_model_grouping_node.h"
#include "graphics/renderer_clone_methods.h"
#include <intrin.h>

// === src/physics/track_model_spanning_copy.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;
static U low(U raw, U byte) { return (raw & 0xffffff00u) | (byte & 0xffu); }
static bool positive(U value) { return static_cast<std::int32_t>(value) > 0; }

// Main 005DDBE0.
U __fastcall copy_spanning_005ddbe0(void* original, void*, void* target, void* context) {
    auto raw = static_cast<U>(nr2003::menus::copy_renderer_object_data_005d8cf0(original, nullptr, target, context));
    auto succeeded = static_cast<std::uint8_t>(raw);
    if (!succeeded) return raw;
    word(target, 0x70) = word(original, 0x70);
    word(target, 0x74) = word(original, 0x74);
    if (word(original, 0x78) != 0) {
        void* alloc = nullptr;
        const U array = static_cast<int>(::_memAlloc(&alloc, word(original, 0x74) << 2u)) != 0 ? address(alloc) : 0u;
        word(target, 0x78) = array;
        if (!array) {
            succeeded = 0;
        } else {
            for (U i = 0; i < word(original, 0x74); ++i) {
                auto* child = pointer(word(pointer(word(original, 0x78)), i * 4u));
                using Clone = void* (__thiscall*)(void*, void*);
                auto* cloned = reinterpret_cast<Clone>(word(pointer(word(child)), 0x14))(child, context);
                word(pointer(word(target, 0x78)), i * 4u) = address(cloned);
                if (word(pointer(word(target, 0x78)), i * 4u) == 0) {
                    succeeded = 0;
                    break;
                }
            }
        }
        raw = low(raw, succeeded);
    }
    for (U offset = 0x7c; offset != 0x9c; offset += 4) {
        const auto column = word(original, offset);
        if (column && static_cast<std::uint8_t>(raw)) {
            raw = copy_morph_rows_005e48e0(
                reinterpret_cast<void**>(add(target, offset)),
                pointer(column),
                word(original, 0x74),
                word(original, 0x70));
        }
    }
    return raw;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_transform.cpp ===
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
__declspec(noinline) std::uint32_t __fastcall copy_model_transform_005d96a0(void* object, void*, void* destination, void* context) {
    auto* source = object;
    auto raw = static_cast<std::uint32_t>(copy_grouping_node_data_005d8dd0(source, nullptr, destination, context));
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
            raw = address(method<Clone>(child, 0x14)(child, context));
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
    // Main 005D9730. Pass double payloads as raw x86 argument words (angles: [5C,60], [54,58], [64,68]).
    auto* indent = add(context, 4);
    nr2003::menus::renderer_diagnostic_006c75a5(
        transform_position_format_00754980, indent,
        word(original, 0x3c), word(original, 0x40),
        word(original, 0x44), word(original, 0x48),
        word(original, 0x4c), word(original, 0x50));
    nr2003::menus::renderer_diagnostic_006c75a5(
        transform_angles_format_00754998, indent,
        word(original, 0x5c), word(original, 0x60),
        word(original, 0x54), word(original, 0x58),
        word(original, 0x64), word(original, 0x68));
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)
