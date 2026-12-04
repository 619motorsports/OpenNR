#include "track_model_spanning.h"
#include "rts_persistent_fields.h"
#include "core/crt_diagnostic_output.h"
#include "track_model_state_switch.h"
#include "track_model_group.h"
#include "track_model_grouping_node.h"
#include "graphics/renderer_clone_methods.h"
#include <intrin.h>

// === src/physics/track_model_spanning_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using U = std::uint32_t;
// Main 005E2250.
U __fastcall archive_spanning_005e2250(void* object, void*, Archive* archive) {
    using namespace persistent_detail;
    if (nr2003::menus::archive_vertex_list_005e0be0(object, nullptr, archive) != 1) return 0;
    U version = 1;
    if (!archive->transferBytes(&version, 4)) return 0;
    if (word(archive, 5) == 0 && version != 1) return 0;
    if (!archive->transferBytes(add(object, 0x70), 4)) return 0;
    if (!archive->transferBytes(add(object, 0x74), 4)) return 0;
    if (word(object, 0x70) > 0x4098u) return 0;
    if (!archive->transferPointerButNotData(reinterpret_cast<void**>(add(object, 0x78)), word(object, 0x74) << 2u)) return 0;
    if (word(object, 0x78) != 0) {
        for (U i = 0; i < word(object, 0x74); ++i) {
            if (!archive->transferPersistentObject(reinterpret_cast<PersistentObject**>(word(object, 0x78) + i * 4u))) return 0;
        }
    }
    if (!archive->transferPointerButNotData(reinterpret_cast<void**>(add(object, 0x7c)), word(object, 0x74) << 2u)) return 0;
    if (word(object, 0x7c) != 0) {
        for (U i = 0; i < word(object, 0x74); ++i) {
            if (!archive->transferPointer(reinterpret_cast<void**>(word(object, 0x7c) + i * 4u), word(object, 0x70) << 3u)) return 0;
        }
    }
    constexpr U first_group[] = {0x80u, 0x84u, 0x88u, 0x8cu};
    for (const U off : first_group) {
        if (!archive->transferPointerButNotData(reinterpret_cast<void**>(add(object, off)), word(object, 0x74) << 2u)) return 0;
    }
    for (U i = 0; i < word(object, 0x74); ++i) {
        for (const U off : first_group) {
            if (word(object, off) != 0) {
                if (!archive->transferPointer(reinterpret_cast<void**>(word(object, off) + i * 4u), word(object, 0x70) << 3u)) return 0;
            }
        }
    }
    constexpr U second_group[] = {0x90u, 0x94u, 0x98u};
    for (const U off : second_group) {
        if (!archive->transferPointerButNotData(reinterpret_cast<void**>(add(object, off)), word(object, 0x74) << 2u)) return 0;
    }
    for (U i = 0; i < word(object, 0x74); ++i) {
        for (const U off : second_group) {
            if (word(object, off) != 0) {
                if (!archive->transferPointer(reinterpret_cast<void**>(word(object, off) + i * 4u), word(object, 0x70) << 3u)) return 0;
            }
        }
    }
    return nr2003::menus::archive_vertex_channels_005e0c40(add(object, 0x0c), nullptr, archive, word(object, 0x70)) == 1 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_state_switch.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
namespace {
template<class T> T method(void* object, std::uint32_t slot) {
    return reinterpret_cast<T>(word(pointer(word(object)), slot));
}
std::uint32_t terminated_bytes(const char* text) {
    std::uint32_t remaining = UINT32_MAX;
    while (remaining) { --remaining; if (!*reinterpret_cast<const volatile std::uint8_t*>(text++)) break; }
    return ~remaining;
}
}
void* __cdecl create_model_state_switch_005d7f10() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x55)) == 0 || !allocation) return nullptr;
    auto* object = construct_model_state_switch_005d92b0(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_state_switch_005d92b0(void* object) {
    auto* original = object;
    construct_grouping_node_005d8da0(original);
    word(original) = address(state_switch_table_006f866c);
    *static_cast<volatile std::uint8_t*>(add(original, 0x3c)) = 0;
    for (std::uint32_t offset = 0x3d; offset != 0x55; offset += 4) word(original, offset) = 0;
    return original;
}
__declspec(noinline) std::uint32_t __fastcall allocate_state_switch_pairs_005d93e0(void*, void*, std::uint32_t count) {
    const auto bytes = count * 8u;
    void* allocation = reinterpret_cast<void*>(static_cast<std::uintptr_t>(count));
    const auto status = ::_memAlloc(&allocation, bytes);
    return static_cast<int>(status) != 0 ? static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(allocation)) : 0u;
}
__declspec(noinline) std::uint32_t __fastcall copy_model_state_switch_005d92e0(void* object, void*, void* destination, void* context) {
    auto* source = object;
    auto raw = static_cast<std::uint32_t>(copy_grouping_node_data_005d8dd0(source, nullptr, destination, context));
    const auto copied = static_cast<std::uint8_t>(raw);
    if (!copied) return raw;
    *static_cast<volatile std::uint8_t*>(add(destination, 0x3c)) = *static_cast<volatile std::uint8_t*>(add(source, 0x3c));
    for (std::uint32_t offset = 0x41; offset != 0x4d; offset += 4) word(destination, offset) = word(source, offset);
    void* allocation = source;
    const auto bytes = terminated_bytes(static_cast<char*>(pointer(word(source, 0x3d))));
    const auto status = ::_memAlloc(&allocation, bytes);
    word(destination, 0x3d) = static_cast<int>(status) != 0 ? address(allocation) : 0;
    word(destination, 0x4d) = allocate_state_switch_pairs_005d93e0(source, nullptr, word(source, 0x41));
    raw = allocate_model_child_array_005d8d50(word(source, 0x41));
    auto* text_output = static_cast<char*>(pointer(word(destination, 0x3d)));
    word(destination, 0x51) = raw;
    if (!text_output || !word(destination, 0x4d) || !raw) return raw & 0xffffff00u;
    auto* text_input = static_cast<char*>(pointer(word(source, 0x3d)));
    for (;;) {
        const auto byte = *reinterpret_cast<volatile std::uint8_t*>(text_input++);
        *reinterpret_cast<volatile std::uint8_t*>(text_output++) = byte;
        if (!byte) break;
    }
    raw = word(source, 0x41);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(raw) > 0) {
        do {
            auto* pairs = pointer(word(source, 0x4d));
            auto* output = pointer(word(destination, 0x4d));
            word(output, index * 8u) = word(pairs, index * 8u);
            word(output, index * 8u + 4u) = word(pairs, index * 8u + 4u);
            auto* child = pointer(word(pointer(word(source, 0x51)), index * 4u));
            using Clone = void* (__thiscall*)(void*, void*);
            raw = address(method<Clone>(child, 0x14)(child, context));
            word(pointer(word(destination, 0x51)), index * 4u) = raw;
            if (!word(pointer(word(destination, 0x51)), index * 4u)) return raw & 0xffffff00u;
            raw = word(source, 0x41);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(raw));
    }
    return (raw & 0xffffff00u) | copied;
}
void __fastcall dispose_model_state_switch_005d9470(void* object) {
    auto* original = object;
    const auto text = word(original, 0x3d);
    word(original) = address(state_switch_table_006f866c);
    if (text) ::_memFree(pointer(text));
    const auto pairs = word(original, 0x4d);
    word(original, 0x3d) = 0;
    if (pairs) ::_memFree(pointer(pairs));
    const auto initial_children = word(original, 0x51);
    word(original, 0x4d) = 0;
    if (initial_children) {
        auto count = word(original, 0x41);
        std::uint32_t index = 0;
        if (static_cast<std::int32_t>(count) > 0) {
            do {
                PersistentObject::release(reinterpret_cast<PersistentObject*>(word(pointer(word(original, 0x51)), index * 4u)));
                count = word(original, 0x41);
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
        }
    }
    const auto children = word(original, 0x51);
    if (children) ::_memFree(pointer(children));
    word(original, 0x51) = 0;
    word(original, 0x41) = 0;
    dispose_grouping_node_005d8dc0(original);
}
__declspec(noinline) void __fastcall describe_model_state_switch_005d94f0(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    auto* scope = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    nr2003::menus::begin_renderer_description_005d8b90(const_cast<std::uint32_t*>(scope), nullptr, context, original);
    std::uint32_t index = 0;
    auto count = word(original, 0x41);
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            auto* child = pointer(word(pointer(word(original, 0x51)), index * 4u));
            using Describe = void(__thiscall*)(void*, void*);
            method<Describe>(child, 0xc)(child, context);
            count = word(original, 0x41);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    nr2003::menus::end_renderer_description_005d8be0(const_cast<std::uint32_t*>(scope));
}
std::uint32_t __fastcall query_model_state_switch_005d9530(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Query = std::uint32_t(__thiscall*)(void*, void*);
    auto result = method<Query>(context, 8)(context, original);
    if (result) return result;
    std::uint32_t index = 0;
    auto count = word(original, 0x41);
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            auto* child = pointer(word(pointer(word(original, 0x51)), index * 4u));
            result = method<Query>(child, 0x10)(child, context);
            if (result) return result;
            count = word(original, 0x41);
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    return result;
}
void* __fastcall clone_model_state_switch_005d9570(void* object, void*, void* visitor) {
    auto* original = object;
    auto* context = visitor;
    using Lookup = void*(__thiscall*)(void*, void*);
    if (auto* existing = method<Lookup>(context, 0xc)(context, original)) return existing;
    auto* clone = create_model_state_switch_005d7f10();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_state_switch_005d92e0(original, nullptr, clone, context))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Register = void(__thiscall*)(void*, void*, void*);
    method<Register>(context, 8)(context, original, clone);
    return clone;
}
const char* __fastcall model_state_switch_class_005e3c30(void*) { return state_switch_class_name_00754f14; }
__declspec(noinline) void* __fastcall delete_model_state_switch_005e3c40(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* flags = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_state_switch_005d9470(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(flags) & 1u) && original) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)
