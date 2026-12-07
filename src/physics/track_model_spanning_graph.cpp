#include "../platform/ptr32.h"
#include "track_model_spanning.h"
#include "rts_persistent_fields.h"
#include "core/crt_diagnostic_output.h"
#include "network/session_result_archive.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using U = std::uint32_t;
// Main 005D8440.
void* __cdecl create_spanning_005d8440() {
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, 0x9c)) == 0 || !allocation) return nullptr;
    auto* object = construct_spanning_005dd690(allocation);
    if (object) persistent_detail::word(object, 4) = persistent_detail::word(object, 4) + 1u;
    return object;
}

// Main 005DDAA0.
void* __fastcall build_spanning_005ddaa0(void* object, void*, void* builder) {
    using namespace persistent_detail;
    auto* target = create_spanning_005d8440();
    if (!target) return nullptr;
    using GetCount = U(__thiscall*)(void*);
    word(target, 0x70) = reinterpret_cast<GetCount>(word(pointer(word(builder)), 8))(builder);
    word(target, 0x74) = word(object, 0x74);
    if (word(object, 0x78) != 0) {
        void* alloc = nullptr;
        const U array = static_cast<int>(::_memAlloc(&alloc, word(object, 0x74) << 2u)) != 0 ? address(alloc) : 0u;
        word(target, 0x78) = array;
        if (array != 0) {
            for (U i = 0; i < word(object, 0x74); ++i) {
                auto* child = pointer(word(pointer(word(object, 0x78)), i * 4u));
                using CloneChild = void*(__thiscall*)(void*);
                auto* cloned = reinterpret_cast<CloneChild>(word(pointer(word(child)), 0x18))(child);
                word(pointer(word(target, 0x78)), i * 4u) = address(cloned);
                if (word(pointer(word(target, 0x78)), i * 4u) == 0) break;
            }
        }
    }
    constexpr U channel_offsets[] = {0x80u, 0x84u, 0x88u, 0x90u, 0x94u, 0x98u};
    for (U i = 0; i < word(object, 0x74); ++i) {
        for (const U channel_offset : channel_offsets) {
            auto* channel = nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x70));
            word(pointer(word(target, channel_offset)), i * 4u) = address(channel);
        }
    }
    struct Visitor {
        void* const* table;
        void* target;
        void* source;
    } visitor{ spanning_visitor_table_006f8820, target, object };
    using Visit = void(__thiscall*)(void*, void*);
    reinterpret_cast<Visit>(word(pointer(word(builder)), 0x0c))(builder, &visitor);
    return target;
}

// Main 005DE0E0.
__declspec(noinline) void __fastcall describe_spanning_005de0e0(void* object, void*, void*) {
    using namespace persistent_detail;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* context = pointer(home[0]);
    nr2003::menus::begin_renderer_description_005d8b90(const_cast<U*>(home), nullptr, context, object);
    auto* indent = add(context, 4);
    nr2003::menus::renderer_diagnostic_006c75a5(spanning_vertex_format_00754b08, indent, word(object, 0x70));
    nr2003::menus::renderer_diagnostic_006c75a5(spanning_frame_format_00754b20, indent, word(object, 0x74));
    nr2003::menus::end_renderer_description_005d8be0(const_cast<U*>(home));
}

// Main 005DE130..005DE16F, 64 bytes. Reload the unsigned child count after each unsuccessful query.
__declspec(noinline) void* __fastcall query_spanning_005de130(void* object, void*, void*) {
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    const U self = nr::platform::ptr_to_u32(object);
    using Query = void* (__thiscall*)(void*, void*);
    const U context_table = *reinterpret_cast<const volatile U*>(context);
    const U query = *reinterpret_cast<const volatile U*>(context_table + 8u);
    auto* result = reinterpret_cast<Query>(query)(reinterpret_cast<void*>(context), object);
    if (result) return result;
    U count = *reinterpret_cast<const volatile U*>(self + 0x74u);
    U index = 0;
    if (count != 0) {
        do {
            const U children = *reinterpret_cast<const volatile U*>(self + 0x78u);
            const U child = *reinterpret_cast<const volatile U*>(children + index * 4u);
            if (child) {
                const U table = *reinterpret_cast<const volatile U*>(child);
                const U query_child = *reinterpret_cast<const volatile U*>(table + 0x10u);
                result = reinterpret_cast<Query>(query_child)(reinterpret_cast<void*>(child), reinterpret_cast<void*>(context));
                if (result) return result;
            }
            count = *reinterpret_cast<const volatile U*>(self + 0x74u);
            ++index;
        } while (index < count);
    }
    return result;
}

// Main 005DE170..005DE1BF, 80 bytes. Reload the publication table after factory and copy callbacks.
__declspec(noinline) void* __fastcall clone_spanning_005de170(void* object, void*, void*) {
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    const U lookup_table = *reinterpret_cast<const volatile U*>(context);
    const U lookup = *reinterpret_cast<const volatile U*>(lookup_table + 0x0Cu);
    using Lookup = void* (__thiscall*)(void*, void*);
    if (auto* existing = reinterpret_cast<Lookup>(lookup)(reinterpret_cast<void*>(context), object))
        return existing;
    auto* clone = create_spanning_005d8440();
    if (!clone) return nullptr;
    const U copied = copy_spanning_005ddbe0(object, nullptr, clone, reinterpret_cast<void*>(context));
    if (static_cast<std::uint8_t>(copied) == 0) {
        nr2003::network::snapshot_release_jump_005cff12(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    const U publish_table = *reinterpret_cast<const volatile U*>(context);
    const U publish = *reinterpret_cast<const volatile U*>(publish_table + 8u);
    using Publish = void (__thiscall*)(void*, void*, void*);
    reinterpret_cast<Publish>(publish)(reinterpret_cast<void*>(context), object, clone);
    return clone;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
