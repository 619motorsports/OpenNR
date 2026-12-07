#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "renderer_triangles.h"
#include <intrin.h>

// === src/graphics/renderer_triangles_lifetime.cpp ===
namespace nr2003::menus {

// NR2003.exe 0x005de290. See docs/graphics.md.
void* __fastcall initialize_triangle_strip_005de290(void* object) {
    initialize_renderer_node_base_005de1c0(object);
    auto* const node = static_cast<volatile RendererCloneNode*>(object);
    node->base.table = triangle_strip_table_006f8840;
    node->count = 0;
    node->coordinates = nullptr;
    return object;
}

// NR2003.exe 0x005de2b0. See docs/graphics.md.
void __fastcall dispose_triangle_strip_005de2b0(void* object) {
    auto* const node = static_cast<volatile RendererCloneNode*>(object);
    auto* const coordinates = node->coordinates;
    node->base.table = triangle_strip_table_006f8840;
    if (coordinates != nullptr) _memFree(coordinates);
    node->coordinates = nullptr;
    node->count = 0;
    dispose_renderer_node_base_005de210(object);
}

// NR2003.exe 0x005de460. See docs/graphics.md.
void* __fastcall initialize_triangle_fan_005de460(void* object) {
    initialize_renderer_node_base_005de1c0(object);
    auto* const node = static_cast<volatile RendererCloneNode*>(object);
    node->base.table = triangle_fan_table_006f885c;
    node->count = 0;
    node->coordinates = nullptr;
    return object;
}

// NR2003.exe 0x005de480. See docs/graphics.md.
void __fastcall dispose_triangle_fan_005de480(void* object) {
    auto* const node = static_cast<volatile RendererCloneNode*>(object);
    auto* const coordinates = node->coordinates;
    node->base.table = triangle_fan_table_006f885c;
    if (coordinates != nullptr) _memFree(coordinates);
    node->coordinates = nullptr;
    node->count = 0;
    dispose_renderer_node_base_005de210(object);
}

// NR2003.exe 0x005e4230. See docs/graphics.md.
void* __fastcall destroy_triangle_strip_005e4230(void* object, void*, std::uint32_t flags) {
    dispose_triangle_strip_005de2b0(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1u) != 0 && object != nullptr) _memFree(object);
    return object;
}

// NR2003.exe 0x005e4270. See docs/graphics.md.
void* __fastcall destroy_triangle_fan_005e4270(void* object, void*, std::uint32_t flags) {
    dispose_triangle_fan_005de480(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1u) != 0 && object != nullptr) _memFree(object);
    return object;
}

// NR2003.exe 0x005d84c0. See docs/graphics.md.
void* __cdecl create_triangle_strip_005d84c0() {
    void* allocation = nullptr;
    if (_memAlloc(&allocation, 0x18) == 0 || allocation == nullptr) return nullptr;
    auto* const object = initialize_triangle_strip_005de290(allocation);
    if (object != nullptr) {
        auto* const header = static_cast<volatile RendererCloneHeader*>(object);
        header->references = header->references + 1u;
    }
    return object;
}

// NR2003.exe 0x005d8530. See docs/graphics.md.
void* __cdecl create_triangle_fan_005d8530() {
    void* allocation = nullptr;
    if (_memAlloc(&allocation, 0x18) == 0 || allocation == nullptr) return nullptr;
    auto* const object = initialize_triangle_fan_005de460(allocation);
    if (object != nullptr) {
        auto* const header = static_cast<volatile RendererCloneHeader*>(object);
        header->references = header->references + 1u;
    }
    return object;
}

}

// === src/graphics/renderer_triangles_access.cpp ===
namespace nr2003::menus {

static const char triangle_strip_name_text_007550e0[] = "TriStripDescriptor";
static const char triangle_fan_name_text_007550f4[] = "TriFanDescriptor";

// NR2003.exe 0x005e4220. See docs/graphics.md.
const char* __fastcall triangle_strip_name_005e4220(void*) {
    return triangle_strip_name_text_007550e0;
}

// NR2003.exe 0x005e4260. See docs/graphics.md.
const char* __fastcall triangle_fan_name_005e4260(void*) {
    return triangle_fan_name_text_007550f4;
}

// NR2003.exe 0x005de2e0. See docs/graphics.md.
void __fastcall visit_triangle_strip_005de2e0(void* object, void*, void* visitor) {
    using VisitTriangleFn = void (__fastcall*)(void*, void*, const std::uint32_t*);
    auto* const node = static_cast<const RendererCloneNode*>(object);
    std::int32_t remaining = static_cast<std::int32_t>(node->count) - 2;
    if (remaining <= 0) return;

    const auto* cursor = static_cast<const std::uint32_t*>(node->coordinates);
    std::uint32_t second = 1;
    std::uint32_t third = 2;
    do {
        second = ((second - 1u) ^ 1u) + 1u;
        third = ((third - 1u) ^ 1u) + 1u;
        const std::uint32_t v0 = cursor[0];
        const std::uint32_t v2 = cursor[third];
        if (v0 != v2) {
            const std::uint32_t v1 = cursor[second];
            if (v0 != v1 && v1 != v2) {
                std::uint32_t triangle[3] = {v0, cursor[second], cursor[third]};
                const auto vtable = *static_cast<void* const* const*>(visitor);
                const auto emit = reinterpret_cast<VisitTriangleFn>(vtable[0]);
                emit(visitor, nullptr, triangle);
            }
        }
        ++cursor;
    } while (--remaining != 0);
}

// NR2003.exe 0x005de4b0. See docs/graphics.md.
void __fastcall visit_triangle_fan_005de4b0(void* object, void*, void* visitor) {
    using VisitTriangleFn = void (__fastcall*)(void*, void*, const std::uint32_t*);
    auto* const node = static_cast<const RendererCloneNode*>(object);
    std::int32_t remaining = static_cast<std::int32_t>(node->count) - 2;
    if (remaining <= 0) return;

    const auto* cursor = static_cast<const std::uint32_t*>(node->coordinates) + 2;
    do {
        const auto* const indices = static_cast<const std::uint32_t*>(node->coordinates);
        std::uint32_t triangle[3] = {indices[0], cursor[-1], cursor[0]};
        const auto vtable = *static_cast<void* const* const*>(visitor);
        const auto emit = reinterpret_cast<VisitTriangleFn>(vtable[0]);
        emit(visitor, nullptr, triangle);
        ++cursor;
    } while (--remaining != 0);
}

}

// === src/graphics/renderer_triangles_archive.cpp ===
namespace nr2003::menus {

namespace {
std::uint32_t archive_triangle_common(void* object, Archive* archive) {
    if (archive_renderer_node_base_005e25f0(object, nullptr, archive) != 1u) return 0;
    std::int32_t version = 1;
    if (!archive->transferBytes(&version, 4)) return 0;
    const auto mode = *reinterpret_cast<const std::uint32_t*>(
        reinterpret_cast<const std::uint8_t*>(archive) + 5);
    if (mode == 0 && version != 1) return 0;

    auto* const node = static_cast<RendererCloneNode*>(object);
    if (!archive->transferBytes(&node->count, 4)) return 0;
    if (static_cast<std::int32_t>(node->count) > 0x4098) return 0;
    return archive->transferPointer(reinterpret_cast<void**>(&node->coordinates), node->count * 4u) != 0 ? 1u : 0u;
}
}

// NR2003.exe 0x005e2660. See docs/graphics.md.
std::uint32_t __fastcall archive_triangle_strip_005e2660(void* object, void*, Archive* archive) {
    return archive_triangle_common(object, archive);
}

// NR2003.exe 0x005e2700. See docs/graphics.md.
std::uint32_t __fastcall archive_triangle_fan_005e2700(void* object, void*, Archive* archive) {
    return archive_triangle_common(object, archive);
}

}

// === src/graphics/renderer_triangles_mesh.cpp ===
namespace nr2003::menus {

alignas(4) char triangle_strip_count_text_00754b38[24] = "%snum_vertices = %d\n";
alignas(4) char triangle_fan_count_text_00754b50[24] = "%snum_vertices = %d\n";

// Main 005DE360..005DE3C2, 99 bytes. Reload coordinates after allocation and copy forward DWORDs.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_triangle_strip_data_005de360(
    void* object, void* inherited_edx, void* volatile destination_home, void* volatile context_home) {
    auto* const graph = context_home;
    auto* const destination = destination_home;
    auto* const input = static_cast<volatile RendererCloneNode*>(object);
    auto* const output = static_cast<volatile RendererCloneNode*>(destination);
    const auto copied = copy_renderer_node_links_005de240(object, inherited_edx, destination, graph);
    if (!copied) return false;
    output->count = input->count;
    if (input->coordinates != nullptr) {
        auto* const allocated = static_cast<std::uint32_t*>(allocate_renderer_coordinates_005de1e0(input->count));
        output->coordinates = allocated;
        if (allocated == nullptr) return false;
        auto remaining = (input->count * 4u) / 4u;
        auto* from = static_cast<const volatile std::uint32_t*>(input->coordinates);
        auto* to = static_cast<volatile std::uint32_t*>(allocated);
        while (remaining-- != 0) *to++ = *from++;
    }
    return copied;
}
#pragma optimize("", on)

// Main 005DE500..005DE562, 99 bytes. Reload coordinates after allocation and copy forward DWORDs.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_triangle_fan_data_005de500(
    void* object, void* inherited_edx, void* volatile destination_home, void* volatile context_home) {
    auto* const graph = context_home;
    auto* const destination = destination_home;
    auto* const input = static_cast<volatile RendererCloneNode*>(object);
    auto* const output = static_cast<volatile RendererCloneNode*>(destination);
    const auto copied = copy_renderer_node_links_005de240(object, inherited_edx, destination, graph);
    if (!copied) return false;
    output->count = input->count;
    if (input->coordinates != nullptr) {
        auto* const allocated = static_cast<std::uint32_t*>(allocate_renderer_coordinates_005de1e0(input->count));
        output->coordinates = allocated;
        if (allocated == nullptr) return false;
        auto remaining = (input->count * 4u) / 4u;
        auto* from = static_cast<const volatile std::uint32_t*>(input->coordinates);
        auto* to = static_cast<volatile std::uint32_t*>(allocated);
        while (remaining-- != 0) *to++ = *from++;
    }
    return copied;
}
#pragma optimize("", on)

// Main 005DE3D0..005DE405. Keep the original context home live through begin and end.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall describe_triangle_strip_005de3d0(void* object, void* inherited_edx, void*) {
    using Word = std::uint32_t;
    const Word address = nr::platform::ptr_to_u32(object);
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    begin_renderer_description_005d8b90(const_cast<Word*>(home), inherited_edx, reinterpret_cast<void*>(context), object);
    const Word count = *reinterpret_cast<const volatile Word*>(address + 0x10u);
    renderer_diagnostic_006c75a5(triangle_strip_count_text_00754b38, reinterpret_cast<const char*>(context + 4u), count);
    end_renderer_description_005d8be0(const_cast<Word*>(home));
}
#pragma runtime_checks("", restore)

// Main 005DE570..005DE5A5. Read the count after begin and retain the captured diagnostic context.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall describe_triangle_fan_005de570(void* object, void* inherited_edx, void*) {
    using Word = std::uint32_t;
    const Word address = nr::platform::ptr_to_u32(object);
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = *home;
    begin_renderer_description_005d8b90(const_cast<Word*>(home), inherited_edx, reinterpret_cast<void*>(context), object);
    const Word count = *reinterpret_cast<const volatile Word*>(address + 0x10u);
    renderer_diagnostic_006c75a5(triangle_fan_count_text_00754b50, reinterpret_cast<const char*>(context + 4u), count);
    end_renderer_description_005d8be0(const_cast<Word*>(home));
}
#pragma runtime_checks("", restore)

// NR2003.exe 0x005de410. See docs/graphics.md.
void* __fastcall copy_triangle_strip_graph_005de410(void* object, void* inherited_edx, void* graph) {
    using LookupFn = void* (__fastcall*)(void*, void*, void*);
    using InsertFn = void (__fastcall*)(void*, void*, void*, void*);

    const auto lookup_table = *static_cast<void* const* const*>(graph);
    const auto lookup = reinterpret_cast<LookupFn>(lookup_table[3]);
    if (auto* const existing = lookup(graph, inherited_edx, object)) return existing;

    auto* const copy = create_triangle_strip_005d84c0();
    if (copy == nullptr) return nullptr;

    if (!copy_triangle_strip_data_005de360(object, nullptr, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }

    const auto insert_table = *static_cast<void* const* const*>(graph);
    const auto insert = reinterpret_cast<InsertFn>(insert_table[2]);
    insert(graph, const_cast<void*>(static_cast<const void*>(insert_table)), object, copy);
    return copy;
}

// NR2003.exe 0x005de5b0. See docs/graphics.md.
void* __fastcall copy_triangle_fan_graph_005de5b0(void* object, void* inherited_edx, void* graph) {
    using LookupFn = void* (__fastcall*)(void*, void*, void*);
    using InsertFn = void (__fastcall*)(void*, void*, void*, void*);

    const auto lookup_table = *static_cast<void* const* const*>(graph);
    const auto lookup = reinterpret_cast<LookupFn>(lookup_table[3]);
    if (auto* const existing = lookup(graph, inherited_edx, object)) return existing;

    auto* const copy = create_triangle_fan_005d8530();
    if (copy == nullptr) return nullptr;

    if (!copy_triangle_fan_data_005de500(object, nullptr, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }

    const auto insert_table = *static_cast<void* const* const*>(graph);
    const auto insert = reinterpret_cast<InsertFn>(insert_table[2]);
    insert(graph, const_cast<void*>(static_cast<const void*>(insert_table)), object, copy);
    return copy;
}

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/graphics/renderer_triangles_tables.cpp ===
namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* triangle_strip_table_006f8840[7] = {
    reinterpret_cast<void*>(archive_triangle_strip_005e2660),
    reinterpret_cast<void*>(triangle_strip_name_005e4220),
    reinterpret_cast<void*>(destroy_triangle_strip_005e4230),
    reinterpret_cast<void*>(describe_triangle_strip_005de3d0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_triangle_strip_graph_005de410),
    reinterpret_cast<void*>(visit_triangle_strip_005de2e0)
};
void* triangle_fan_table_006f885c[7] = {
    reinterpret_cast<void*>(archive_triangle_fan_005e2700),
    reinterpret_cast<void*>(triangle_fan_name_005e4260),
    reinterpret_cast<void*>(destroy_triangle_fan_005e4270),
    reinterpret_cast<void*>(describe_triangle_fan_005de570),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_triangle_fan_graph_005de5b0),
    reinterpret_cast<void*>(visit_triangle_fan_005de4b0)
};

NR_ASSERT_LAYOUT_32((sizeof(triangle_strip_table_006f8840) == 28), "");
NR_ASSERT_LAYOUT_32((sizeof(triangle_fan_table_006f885c) == 28), "");

}
