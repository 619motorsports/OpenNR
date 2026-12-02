#include "track_model_region_morph_internal.h"
#include "network/session_result_archive.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
static void* __cdecl build_region_records(void* source, void* target, void* builder) {
    word(target, 0x94) = 0;
    const auto count = word(source, 0x94);
    if (!positive(count)) return target;
    void* alloc = nullptr;
    const auto allocation = static_cast<int>(::_memAlloc(&alloc, count * 52u + 4u)) != 0 ? address(alloc) : 0u;
    U records = 0;
    if (allocation) {
        word(pointer(allocation)) = count;
        records = allocation + 4u;
        if (static_cast<std::int32_t>(count - 1u) >= 0) {
            auto remaining = count;
            auto cursor = records;
            do {
                for (U offset = 0; offset != 52; offset += 4) word(pointer(cursor), offset) = 0;
                cursor += 52;
            } while (--remaining);
        }
    }
    word(target, 0x98) = records;
    if (!records || !positive(word(source, 0x94))) return target;
    U index = 0, offset = 0;
    alignas(8) U scratch[0x50]{};
    do {
        volatile U pair[2] = { word(source, 0x98) + offset, address(builder) };
        auto* output = pointer(word(target, 0x98) + offset);
        const auto status = remap_record_body(output, pair, &scratch[0x10]);
        if (status != 1) {
            return nullptr;
        }
        const auto next_count = word(target, 0x94) + 1u;
        offset += 52;
        ++index;
        word(target, 0x94) = next_count;
    } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0x94)));
    return target;
}

// Main 005DCA20.
void* __fastcall build_region_morph_005dca20(void* object, void*, void* builder) {
    auto* target = create_region_morph_005d8240();
    if (!target) return nullptr;
    using GetCount = U(__thiscall*)(void*);
    word(target, 0x70) = reinterpret_cast<GetCount>(word(pointer(word(builder)), 8))(builder);
    word(target, 0x74) = address(nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x70)));
    word(target, 0x78) = address(nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x70)));
    word(target, 0x7c) = address(nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x70)));
    word(target, 0x84) = address(nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x70)));
    word(target, 0x88) = address(nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x70)));
    word(target, 0x8c) = address(nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x70)));
    struct Visitor {
        void* const* table;
        void* target;
        void* source;
    } visitor{ region_morph_visitor_table_006f87ac, target, object };
    using Visit = void(__thiscall*)(void*, void*);
    reinterpret_cast<Visit>(word(pointer(word(builder)), 0x0c))(builder, &visitor);
    if (!build_region_records(object, target, builder)) {
        PersistentObject::release(static_cast<PersistentObject*>(target));
        return nullptr;
    }
    return target;
}

// Main 005DD080..005DD09A, 27 bytes. Both description calls receive the original context argument home.
__declspec(noinline) void __fastcall describe_region_morph_005dd080(void* object, void*, void*) {
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    nr2003::menus::begin_renderer_description_005d8b90(
        const_cast<U*>(home), nullptr, reinterpret_cast<void*>(context), object);
    nr2003::menus::end_renderer_description_005d8be0(const_cast<U*>(home));
}

// Main 005DD400..005DD44F, 80 bytes. Reload the publication table after factory and copy callbacks.
__declspec(noinline) void* __fastcall clone_region_morph_005dd400(void* object, void*, void*) {
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U context = home[0];
    const U lookup_table = *reinterpret_cast<const volatile U*>(context);
    const U lookup = *reinterpret_cast<const volatile U*>(lookup_table + 0x0Cu);
    using Lookup = void* (__thiscall*)(void*, void*);
    if (auto* existing = reinterpret_cast<Lookup>(lookup)(reinterpret_cast<void*>(context), object))
        return existing;
    auto* clone = create_region_morph_005d8240();
    if (!clone) return nullptr;
    const U copied = copy_region_morph_005dd0a0(object, nullptr, clone, reinterpret_cast<void*>(context));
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
