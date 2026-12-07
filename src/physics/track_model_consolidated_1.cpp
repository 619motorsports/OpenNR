#include "../platform/msvc_alias.h"
#include "track_model_spanning.h"
#include "rts_persistent_fields.h"
#include "rts_memory_free_internal.h"
#include "core/background_state_release.h"
#include <intrin.h>
#include "track_model_state_morph.h"
#include "track_model_pointer_archive.h"
#include "graphics/renderer_shape.h"
#include "track_model_grouping_node.h"
#include "graphics/renderer_clone_methods.h"
#include "track_model_group.h"
#include "track_model_lod.h"
#include "track_model_state_switch.h"
#include "core/series_selection.h"
#include "track_model_transform.h"
#include "track_model_animated_transform.h"
#include "track_model_billboard.h"
#include "track_model_self_lighting.h"
#include "track_model_texture_coordinates.h"
#include "track_model_morph_vertices.h"
#include "track_model_region_morph_internal.h"
#include "track_model_region_morph.h"
#include "track_model_lod_morph.h"
#include "track_model_descriptor_startup.h"
#include "track_model_resources.h"
#include "track_model_group_profile.h"
#include "core/series_profiles.h"
#include "core/crt_startup.h"
#include "track_model_name_profile.h"
#include "core/crt_strings.h"
#include "runtime/rts.h"
#include "track_model_binding.h"

// === src/physics/track_model_spanning.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;

void* __fastcall construct_spanning_005dd690(void* object) {
    auto* original = object;
    nr2003::menus::initialize_vertex_list_005da000(original);
    nr2003::menus::initialize_vertex_channels_005da080(add(original, 0xc));
    word(original) = address(spanning_table_006f87fc);
    for (U offset = 0x70; offset != 0x9c; offset += 4) word(original, offset) = 0;
    word(original, 0xc) = address(spanning_embedded_table_006f87f8);
    return original;
}

static void free_column_rows(void* object, U offset) {
    if (!word(object, offset)) return;
    for (U row = 0; row < word(object, 0x74); ++row) {
        const auto column = word(object, offset);
        if (const auto row_ptr = word(pointer(column), row * 4u))
            ::_memFree(pointer(row_ptr));
    }
}

static void free_column(void* object, U offset) {
    if (const auto column = word(object, offset))
        ::_memFree(pointer(column));
}

// Main 005DD6F0.
void __fastcall dispose_spanning_005dd6f0(void* object) {
    const auto initial_children = word(object, 0x78);
    word(object) = address(spanning_table_006f87fc);
    word(object, 0x0c) = address(spanning_embedded_table_006f87f8);
    if (initial_children) {
        for (U i = 0; i < word(object, 0x74); ++i) {
            auto* child = reinterpret_cast<PersistentObject*>(word(pointer(word(object, 0x78)), i * 4u));
            PersistentObject::release(child);
        }
    }
    if (const auto children = word(object, 0x78))
        ::_memFree(pointer(children));
    free_column_rows(object, 0x7c);
    free_column(object, 0x7c);
    for (U offset = 0x80; offset != 0x90; offset += 4) free_column_rows(object, offset);
    for (U offset = 0x80; offset != 0x90; offset += 4) free_column(object, offset);
    for (U offset = 0x90; offset != 0x9c; offset += 4) free_column_rows(object, offset);
    for (U offset = 0x90; offset != 0x9c; offset += 4) free_column(object, offset);
    for (U offset = 0x70; offset != 0x9c; offset += 4) word(object, offset) = 0;
    nr2003::menus::dispose_vertex_channels_005da0e0(add(object, 0x0c));
    nr2003::menus::dispose_vertex_list_005da070(object);
}

// Main 005DD990.
void __fastcall visit_spanning_005dd990(void* visitor, void*, U to, U from, U, U) {
    auto* target = pointer(word(visitor, 4));
    if (!word(target, 0x74)) return;
    U row = 0;
    constexpr U columns[] = {0x80u, 0x84u, 0x88u};
    do {
        for (const U col : columns) {
            auto* source = pointer(word(visitor, 8));
            target = pointer(word(visitor, 4));
            auto* source_row = pointer(word(pointer(word(source, col)), row * 4u));
            auto* target_row = pointer(word(pointer(word(target, col)), row * 4u));
            word(target_row, to * 8u) = word(source_row, from * 8u);
            word(target_row, to * 8u + 4u) = word(source_row, from * 8u + 4u);
        }
        target = pointer(word(visitor, 4));
        ++row;
    } while (row < word(target, 0x74));
}

U __fastcall spanning_count_005ddbd0(void* object) { return word(object, 0x70); }
const char* __fastcall spanning_class_005e4190(void*) { return spanning_class_name_007550a4; }

// Main 005DDA60.
void __fastcall spanning_coordinates_005dda60(void* object, void*, U index, float* out) {
    const auto* x_channel = reinterpret_cast<const double*>(word(pointer(word(object, 0x80))));
    out[0] = static_cast<float>(x_channel[index]);
    const auto* y_channel = reinterpret_cast<const double*>(word(pointer(word(object, 0x84))));
    out[1] = static_cast<float>(y_channel[index]);
    const auto* z_channel = reinterpret_cast<const double*>(word(pointer(word(object, 0x88))));
    out[2] = static_cast<float>(z_channel[index]);
}

// Main 005E41A0..005E41C1, 34 bytes. Read the original flag byte after disposal.
__declspec(noinline) void* __fastcall delete_spanning_005e41a0(void* object, void*, U) {
    auto* original = object;
    auto* home = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    dispose_spanning_005dd6f0(original);
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(home);
    if ((flags & 1u) != 0 && original)
        nr2003::core::memory_free_005cfccc(original);
    return original;
}
void* __fastcall delete_spanning_embedded_005e4a30(void* object, void* edx, U flags) {
    return delete_spanning_005e41a0(static_cast<std::uint8_t*>(object) - 0x0c, edx, flags);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_spanning_data.cpp ===
namespace nr::physics {
void* const spanning_embedded_table_006f87f8[1] = {
    reinterpret_cast<void*>(delete_spanning_embedded_005e4a30)
};
void* const spanning_table_006f87fc[9] = {
    reinterpret_cast<void*>(archive_spanning_005e2250),
    reinterpret_cast<void*>(spanning_class_005e4190),
    reinterpret_cast<void*>(delete_spanning_005e41a0),
    reinterpret_cast<void*>(describe_spanning_005de0e0),
    reinterpret_cast<void*>(query_spanning_005de130),
    reinterpret_cast<void*>(clone_spanning_005de170),
    reinterpret_cast<void*>(build_spanning_005ddaa0),
    reinterpret_cast<void*>(spanning_coordinates_005dda60),
    reinterpret_cast<void*>(spanning_count_005ddbd0)
};
void* const spanning_visitor_table_006f8820[1] = {
    reinterpret_cast<void*>(visit_spanning_005dd990)
};
char spanning_registration_name_007547d0[29] = "SpanningVertexListDescriptor";
char spanning_class_name_007550a4[29] = "SpanningVertexListDescriptor";
char spanning_vertex_format_00754b08[21] = "%snum_vertices = %f\n";
char spanning_frame_format_00754b20[23] = "%snum_ref_frames = %f\n";
}

// === src/physics/track_model_spanning_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_spanning_registration_005d8490() {
    spanning_registration_00f5e8f8.name = spanning_registration_name_007547d0;
    spanning_registration_00f5e8f8.factory = create_spanning_005d8440;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    spanning_registration_00f5e8f8.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&spanning_registration_00f5e8f8);
    return head;
}
// Main 005D8480, 5 bytes. Return the real registration result.
void** __cdecl start_spanning_registration_005d8480() {
    return initialize_spanning_registration_005d8490();
}
}

// === src/physics/track_model_state_morph_data.cpp ===
namespace nr::physics {
void* const state_morph_table_006f87d4[9] = {
    reinterpret_cast<void*>(archive_state_morph_005e21e0),
    reinterpret_cast<void*>(state_morph_class_005e4150),
    reinterpret_cast<void*>(delete_state_morph_005e4160),
    reinterpret_cast<void*>(describe_model_morph_vertices_005dc790),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_state_morph_005dd640),
    reinterpret_cast<void*>(build_model_morph_vertices_005dba00),
    reinterpret_cast<void*>(morph_vertices_coordinates_005dbae0),
    reinterpret_cast<void*>(morph_vertices_count_005dbad0)
};
char state_morph_registration_name_007547b0[31] = "StateMorphVertexListDescriptor";
char state_morph_class_name_00755084[31] = "StateMorphVertexListDescriptor";
}

// === src/physics/track_model_state_morph_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_state_morph_registration_005d8410() {
    state_morph_registration_00f6e398.name = state_morph_registration_name_007547b0;
    state_morph_registration_00f6e398.factory = create_state_morph_005d83c0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    state_morph_registration_00f6e398.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&state_morph_registration_00f6e398);
    return head;
}
// Main 005D8400, 5 bytes. Return the real registration result.
void** __cdecl start_state_morph_registration_005d8400() {
    return initialize_state_morph_registration_005d8410();
}
}

// === src/physics/track_model_pointer_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
std::uint32_t __fastcall archive_model_transform_005e03c0(void* object, void*, Archive* volatile packet) {
    auto* archive = packet;
    if (nr2003::menus::archive_child_node_005e0360(object, nullptr, archive) != 1) return 0;
    packet = reinterpret_cast<Archive*>(1);
    if (static_cast<int>(archive->transferBytes(const_cast<Archive**>(&packet), 4)) == 0) return 0;
    if (word(archive, 5) == 0 && address(packet) != 1) return 0;
    return static_cast<int>(archive->transferBytes(add(object, 12), 48)) != 0 ? 1u : 0u;
}
std::uint32_t __fastcall archive_model_children_005e0430(void* object, void*, Archive* volatile packet) {
    auto* archive = packet;
    if (archive_model_transform_005e03c0(object, nullptr, archive) != 1) return 0;
    packet = reinterpret_cast<Archive*>(1);
    if (static_cast<int>(archive->transferBytes(const_cast<Archive**>(&packet), 4)) == 0) return 0;
    if (word(archive, 5) == 0 && address(packet) != 1) return 0;
    auto* count = add(object, 0x3c);
    if (static_cast<int>(archive->transferBytes(count, 4)) == 0) return 0;
    auto* children = add(object, 0x40);
    if (static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(children), word(count) << 2u)) == 0) return 0;
    if (word(children) != 0 && static_cast<std::int32_t>(word(count)) > 0) {
        std::uint32_t index = 0;
        do {
            auto* output = reinterpret_cast<PersistentObject**>(pointer(word(children) + index * 4u));
            if (static_cast<int>(archive->transferPersistentObject(output)) == 0) return 0;
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(count)));
    }
    return 1;
}
std::uint32_t __fastcall archive_model_samples_005e04f0(void* object, void*, Archive* volatile packet) {
    auto* archive = packet;
    if (archive_model_transform_005e03c0(object, nullptr, archive) != 1) return 0;
    packet = reinterpret_cast<Archive*>(2);
    if (static_cast<int>(archive->transferBytes(const_cast<Archive**>(&packet), 4)) == 0) return 0;
    if (word(archive, 5) == 0 && static_cast<std::int32_t>(address(packet)) > 2) return 0;
    auto* count = add(object, 0x3c);
    if (static_cast<int>(archive->transferBytes(count, 4)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(object, 0x48), 8)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(object, 0x50), 8)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(object, 0x58), 8)) == 0) return 0;
    if (static_cast<std::int32_t>(address(packet)) > 1 &&
        static_cast<int>(archive->transferBytes(add(object, 0x60), 1)) == 0) return 0;
    if (static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(object, 0x40)), word(count) << 3u)) == 0) return 0;
    auto* children = add(object, 0x44);
    if (static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(children), word(count) << 2u)) == 0) return 0;
    if (word(children) != 0 && static_cast<std::int32_t>(word(count)) > 0) {
        std::uint32_t index = 0;
        do {
            auto* output = reinterpret_cast<PersistentObject**>(pointer(word(children) + index * 4u));
            if (static_cast<int>(archive->transferPersistentObject(output)) == 0) return 0;
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(count)));
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_grouping_node.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
void* __fastcall construct_grouping_node_005d8da0(void* object) {
    auto* original = object;
    nr2003::menus::initialize_child_node_005d8d80(original);
    word(original) = address(grouping_node_table_006f8624);
    for (std::uint32_t offset = 12; offset != 60; offset += 4) word(original, offset) = 0;
    return original;
}
void __fastcall dispose_grouping_node_005d8dc0(void* object) {
    word(object) = address(grouping_node_table_006f8624);
    nr2003::menus::dispose_child_node_005d8d90(object);
}
// Main 005D8DD0.
bool __fastcall copy_grouping_node_data_005d8dd0(void* source, void* edx, void* destination, void* context) {
    if (!nr2003::menus::copy_renderer_object_data_005d8cf0(source, edx, destination, context))
        return false;
    for (std::uint32_t offset = 0x0c; offset != 0x3c; offset += 4)
        word(destination, offset) = word(source, offset);
    return true;
}
const char* __fastcall grouping_node_class_005e3b70(void*) {
    return grouping_node_name_00754ed8;
}
void* __fastcall delete_grouping_node_005e3b80(void* object, void*, std::uint32_t volatile flags) {
    auto* original = object;
    dispose_grouping_node_005d8dc0(original);
    const auto low_flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags);
    if ((low_flags & 1u) != 0 && original != nullptr) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_grouping_node_data.cpp ===
namespace nr::physics {
char grouping_node_name_00754ed8[23] = "GroupingNodeDescriptor";
void* const grouping_node_table_006f8624[6] = {
    reinterpret_cast<void*>(archive_model_transform_005e03c0),
    reinterpret_cast<void*>(grouping_node_class_005e3b70),
    reinterpret_cast<void*>(delete_grouping_node_005e3b80),
    reinterpret_cast<void*>(nr2003::menus::describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(nr2003::menus::pure_call_006c4ac0)
};
NR_ASSERT_LAYOUT_32((sizeof(grouping_node_table_006f8624) == 24), "");
}

// === src/physics/track_model_group_data.cpp ===
namespace nr::physics {
char group_descriptor_name_00754ef0[16] = "GroupDescriptor";
void* const group_descriptor_table_006f863c[6] = {
    reinterpret_cast<void*>(archive_model_children_005e0430),
    reinterpret_cast<void*>(model_group_class_005e3bb0),
    reinterpret_cast<void*>(delete_model_group_005e3bc0),
    reinterpret_cast<void*>(describe_model_group_005d8f00),
    reinterpret_cast<void*>(query_model_group_005d8f40),
    reinterpret_cast<void*>(clone_model_group_005d8f80)
};
NR_ASSERT_LAYOUT_32((sizeof(group_descriptor_table_006f863c) == 24), "");
}

// === src/physics/track_model_lod.cpp ===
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
std::uint8_t __fastcall copy_model_lod_005d90b0(void* object, void*, void* destination, void* context) {
    auto* source = object;
    const volatile std::uint8_t copied = static_cast<std::uint8_t>(copy_grouping_node_data_005d8dd0(source, nullptr, destination, context));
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
    auto* indent = add(context, 4);
    nr2003::menus::renderer_diagnostic_006c75a5(
        lod_position_format_00754958, indent,
        word(original, 0x48), word(original, 0x4c),
        word(original, 0x50), word(original, 0x54),
        word(original, 0x58), word(original, 0x5c));
    auto count = word(original, 0x3c);
    std::uint32_t index = 0;
    if (static_cast<std::int32_t>(count) > 0) {
        do {
            auto* samples = pointer(word(original, 0x40));
            nr2003::menus::renderer_diagnostic_006c75a5(
                lod_distance_format_00754970, indent,
                word(samples, index * 8u), word(samples, index * 8u + 4u));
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
    using Publish = void (__thiscall*)(void*, void*, void*);
    method<Publish>(context, 8)(context, source, clone);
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_lod_data.cpp ===
namespace nr::physics {
char lod_descriptor_name_00754f00[20] = "LodSwitchDescriptor";
char lod_position_format_00754958[24] = "%sx, y, z = %f, %f, %f\n";
char lod_distance_format_00754970[13] = "%sdist = %f\n";
void* const lod_descriptor_table_006f8654[6] = {
    reinterpret_cast<void*>(archive_model_samples_005e04f0),
    reinterpret_cast<void*>(model_lod_class_005e3bf0),
    reinterpret_cast<void*>(delete_model_lod_005e3c00),
    reinterpret_cast<void*>(describe_model_lod_005d9190),
    reinterpret_cast<void*>(query_model_lod_005d9220),
    reinterpret_cast<void*>(clone_model_lod_005d9260)
};
NR_ASSERT_LAYOUT_32((sizeof(lod_descriptor_table_006f8654) == 24), "");
}

// === src/physics/track_model_state_switch_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_model_state_switch_005e0640(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_model_transform_005e03c0(original, nullptr, archive) != 1) return 0;
    std::uint32_t version = 2;
    if (static_cast<int>(archive->transferBytes(&version, 4)) == 0) return 0;
    if (!word(archive, 5) && static_cast<std::int32_t>(version) < 1) return 0;
    auto* name = reinterpret_cast<char**>(add(original, 0x3d));
    if (static_cast<int>(archive->transferString(name)) == 0) return 0;
    if (word(archive, 5) || static_cast<std::int32_t>(version) >= 2) {
        if (static_cast<int>(archive->transferBytes(add(original, 0x3c), 1)) == 0) return 0;
    }
    if (!word(archive, 5)) {
        if (!nr2003::core::compare_strings_006c6530(static_cast<const char*>(pointer(word(name))), state_switch_weather_00754e7c) ||
            !nr2003::core::compare_strings_006c6530(static_cast<const char*>(pointer(word(name))), state_switch_weekend_00754e84) ||
            !nr2003::core::compare_strings_006c6530(static_cast<const char*>(pointer(word(name))), state_switch_day_night_00754e8c))
            *static_cast<volatile std::uint8_t*>(add(original, 0x3c)) = 1;
    }
    auto* count = add(original, 0x41);
    if (static_cast<int>(archive->transferBytes(count, 4)) == 0) return 0;
    if (static_cast<int>(archive->transferBytes(add(original, 0x45), 8)) == 0) return 0;
    if (static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(original, 0x4d)), word(count) * 8u + 8u)) == 0) return 0;
    auto* children = add(original, 0x51);
    if (static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(children), word(count) * 4u)) == 0) return 0;
    if (word(children)) {
        const auto flag = *static_cast<volatile std::uint8_t*>(add(original, 0x3c));
        // The saved scope BYTE occupies the actual archive argument, not a private copy.
        *reinterpret_cast<volatile std::uint8_t*>(incoming) = *static_cast<volatile std::uint8_t*>(add(archive, 0xa));
        if (flag) *static_cast<volatile std::uint8_t*>(add(archive, 0xa)) = 0;
        std::uint32_t index = 0;
        auto current_count = word(count);
        if (static_cast<std::int32_t>(current_count) > 0) {
            do {
                auto* output = reinterpret_cast<PersistentObject**>(pointer(word(original, 0x51) + index * 4u));
                if (static_cast<int>(archive->transferPersistentObject(output)) == 0) return 0;
                current_count = word(count);
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(current_count));
        }
        if (*static_cast<volatile std::uint8_t*>(add(original, 0x3c)))
            *static_cast<volatile std::uint8_t*>(add(archive, 0xa)) = *reinterpret_cast<volatile std::uint8_t*>(incoming);
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_state_switch_data.cpp ===
namespace nr::physics {
void* const state_switch_table_006f866c[6] = {
    reinterpret_cast<void*>(archive_model_state_switch_005e0640),
    reinterpret_cast<void*>(model_state_switch_class_005e3c30),
    reinterpret_cast<void*>(delete_model_state_switch_005e3c40),
    reinterpret_cast<void*>(describe_model_state_switch_005d94f0),
    reinterpret_cast<void*>(query_model_state_switch_005d9530),
    reinterpret_cast<void*>(clone_model_state_switch_005d9570),
};
char state_switch_class_name_00754f14[22] = "StateSwitchDescriptor";
char state_switch_registry_name_007546ac[22] = "StateSwitchDescriptor";
char state_switch_weather_00754e7c[8] = "weather";
char state_switch_weekend_00754e84[8] = "weekend";
char state_switch_day_night_00754e8c[10] = "day_night";
}

// === src/physics/track_model_state_switch_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_state_switch_registration_005d7f50() {
    state_switch_registration_00f6e338.name = state_switch_registry_name_007546ac;
    state_switch_registration_00f6e338.factory = create_model_state_switch_005d7f10;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    state_switch_registration_00f6e338.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&state_switch_registration_00f6e338);
    return head;
}
// Main 005D7F40, 5 bytes. Return the real registration result.
void** __cdecl start_state_switch_registration_005d7f40() {
    return initialize_state_switch_registration_005d7f50();
}
}

// === src/physics/track_model_transform_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_transform_descriptor_005e07f0(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_model_transform_005e03c0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    for (std::uint32_t offset = 0x3c; offset != 0x6c; offset += 8) {
        raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, offset), 8));
        if (!raw) return raw;
    }
    return static_cast<int>(archive->transferPersistentObject(reinterpret_cast<PersistentObject**>(add(original, 0x6c)))) != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_transform_data.cpp ===
namespace nr::physics {
void* const transform_descriptor_table_006f8684[7] = {
    reinterpret_cast<void*>(archive_transform_descriptor_005e07f0),
    reinterpret_cast<void*>(model_transform_class_005e3c70),
    reinterpret_cast<void*>(delete_model_transform_005e3c80),
    reinterpret_cast<void*>(describe_model_transform_005d9730),
    reinterpret_cast<void*>(query_model_transform_005d97c0),
    reinterpret_cast<void*>(clone_model_transform_005d97f0),
    reinterpret_cast<void*>(share_model_transform_005d9630),
};
char transform_descriptor_class_00754f2c[20] = "TransformDescriptor";
char transform_registration_name_007546e0[20] = "TransformDescriptor";
char transform_position_format_00754980[24] = "%sx, y, z = %f, %f, %f\n";
char transform_angles_format_00754998[33] = "%spitch, yaw, roll = %f, %f, %f\n";
}

// === src/physics/track_model_transform_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_transform_registration_005d8030() {
    transform_registration_00f6e3c8.name = transform_registration_name_007546e0;
    transform_registration_00f6e3c8.factory = create_model_transform_005d7ff0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    transform_registration_00f6e3c8.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&transform_registration_00f6e3c8);
    return head;
}
// Main 005D8020, 5 bytes. Return the real registration result.
void** __cdecl start_transform_registration_005d8020() {
    return initialize_transform_registration_005d8030();
}
}

// === src/physics/track_model_animated_transform_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_animated_transform_005e08e0(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_transform_descriptor_005e07f0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    raw = static_cast<std::uint32_t>(archive->transferString(reinterpret_cast<char**>(add(original, 0x70))));
    if (!raw) return raw;
    auto* count = add(original, 0x74);
    raw = static_cast<std::uint32_t>(archive->transferBytes(count, 4));
    if (!raw) return raw;
    return static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(original, 0x78)), word(count) * 32u)) != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_animated_transform_data.cpp ===
namespace nr::physics {
void* const animated_transform_table_006f86a0[7] = {
    reinterpret_cast<void*>(archive_animated_transform_005e08e0),
    reinterpret_cast<void*>(animated_transform_class_005e3cb0),
    reinterpret_cast<void*>(delete_animated_transform_005e3cc0),
    reinterpret_cast<void*>(describe_animated_transform_005d9a60),
    reinterpret_cast<void*>(query_animated_transform_005d9a90),
    reinterpret_cast<void*>(clone_animated_transform_005d9ac0),
    reinterpret_cast<void*>(share_animated_transform_005d98b0),
};
char animated_transform_class_00754f40[28] = "AnimatedTransformDescriptor";
char animated_transform_registration_name_007546c4[28] = "AnimatedTransformDescriptor";
}

// === src/physics/track_model_animated_transform_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_animated_transform_registration_005d7fc0() {
    animated_transform_registration_00f5e88c.name = animated_transform_registration_name_007546c4;
    animated_transform_registration_00f5e88c.factory = create_animated_transform_005d7f80;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    animated_transform_registration_00f5e88c.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&animated_transform_registration_00f5e88c);
    return head;
}
// Main 005D7FB0, 5 bytes. Return the real registration result.
void** __cdecl start_animated_transform_registration_005d7fb0() {
    return initialize_animated_transform_registration_005d7fc0();
}
}

// === src/physics/track_model_billboard_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_model_billboard_005e0980(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_model_transform_005e03c0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    for (std::uint32_t offset = 0x3c; offset != 0x6c; offset += 8) {
        raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, offset), 8));
        if (!raw) return raw;
    }
    return static_cast<int>(archive->transferPersistentObject(reinterpret_cast<PersistentObject**>(add(original, 0x6c)))) != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_billboard_data.cpp ===
namespace nr::physics {
void* const billboard_descriptor_table_006f86bc[6] = {
    reinterpret_cast<void*>(archive_model_billboard_005e0980),
    reinterpret_cast<void*>(model_billboard_class_005e3cf0),
    reinterpret_cast<void*>(delete_model_billboard_005e3d00),
    reinterpret_cast<void*>(describe_model_billboard_005d9c10),
    reinterpret_cast<void*>(query_model_billboard_005d9ca0),
    reinterpret_cast<void*>(clone_model_billboard_005d9cd0),
};
char billboard_descriptor_class_00754f5c[20] = "BillboardDescriptor";
char billboard_registration_name_007546f4[20] = "BillboardDescriptor";
char billboard_translation_format_007549bc[34] = "%stranslate x, y, z = %f, %f, %f\n";
char billboard_axis_format_007549e0[29] = "%saxis x, y, z = %f, %f, %f\n";
}

// === src/physics/track_model_billboard_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_billboard_registration_005d80a0() {
    billboard_registration_00f5e880.name = billboard_registration_name_007546f4;
    billboard_registration_00f5e880.factory = create_model_billboard_005d8060;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    billboard_registration_00f5e880.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&billboard_registration_00f5e880);
    return head;
}
// Main 005D8090, 5 bytes. Return the real registration result.
void** __cdecl start_billboard_registration_005d8090() {
    return initialize_billboard_registration_005d80a0();
}
}

// === src/physics/track_model_self_lighting_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_model_self_lighting_005e0a70(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (archive_model_transform_005e03c0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    for (std::uint32_t offset = 0x3c; offset != 0x3f; ++offset) {
        raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, offset), 1));
        if (!raw) return raw;
    }
    for (std::uint32_t offset = 0x3f; offset != 0x87; offset += 8) {
        raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, offset), 8));
        if (!raw) return raw;
    }
    return static_cast<int>(archive->transferPersistentObject(reinterpret_cast<PersistentObject**>(add(original, 0x87)))) != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_self_lighting_data.cpp ===
namespace nr::physics {
void* const self_lighting_descriptor_table_006f86d4[6] = {
    reinterpret_cast<void*>(archive_model_self_lighting_005e0a70),
    reinterpret_cast<void*>(model_self_lighting_class_005e3d30),
    reinterpret_cast<void*>(delete_model_self_lighting_005e3d40),
    reinterpret_cast<void*>(describe_model_self_lighting_005d9e90),
    reinterpret_cast<void*>(query_model_self_lighting_005d9f80),
    reinterpret_cast<void*>(clone_model_self_lighting_005d9fb0),
};
char self_lighting_descriptor_class_00754f70[23] = "SelfLightingDescriptor";
char self_lighting_registration_name_00754708[23] = "SelfLightingDescriptor";
char self_lighting_diffuse_true_00754a00[5] = "true";
char self_lighting_diffuse_false_00754a08[6] = "false";
char self_lighting_diffuse_format_00754a10[47] = "%sdiffuse light set, r, g, b = %s, %f, %f, %f\n";
char self_lighting_specular_true_00754a40[5] = "true";
char self_lighting_specular_false_00754a48[6] = "false";
char self_lighting_specular_format_00754a50[48] = "%sspecular light set, r, g, b = %s, %f, %f, %f\n";
char self_lighting_ambient_true_00754a80[5] = "true";
char self_lighting_ambient_false_00754a88[6] = "false";
char self_lighting_ambient_format_00754a90[47] = "%sambient light set, r, g, b = %s, %f, %f, %f\n";
}

// === src/physics/track_model_self_lighting_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_self_lighting_registration_005d8120() {
    self_lighting_registration_00f6e35c.name = self_lighting_registration_name_00754708;
    self_lighting_registration_00f6e35c.factory = create_model_self_lighting_005d80d0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    self_lighting_registration_00f6e35c.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&self_lighting_registration_00f6e35c);
    return head;
}
// Main 005D8110, 5 bytes. Return the real registration result.
void** __cdecl start_self_lighting_registration_005d8110() {
    return initialize_self_lighting_registration_005d8120();
}
}

// === src/physics/track_model_texture_coordinates.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using namespace nr2003::menus;

// Native Main spans and ordered calls: docs/physics.md.
void* __cdecl create_model_texture_coordinates_005d8150() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x74)) == 0 || !allocation) return nullptr;
    auto* object = construct_model_texture_coordinates_005db030(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_texture_coordinates_005db030(void* object) {
    auto* original = object;
    initialize_renderer_object_005d8c00(original);
    initialize_vertex_channels_005da080(add(original, 0xc));
    word(original, 0xc) = address(texture_coordinate_channels_table_006f8758);
    word(original, 0x70) = 0;
    word(original) = address(texture_coordinates_table_006f8740);
    return original;
}
void __fastcall dispose_model_texture_coordinates_005db060(void* object) {
    auto* original = object;
    word(original) = address(texture_coordinates_table_006f8740);
    word(original, 0x70) = 0;
    word(original, 0xc) = address(texture_coordinate_channels_table_006f8758);
    dispose_vertex_channels_005da0e0(add(original, 0xc));
    dispose_renderer_object_005d8c20(original);
}
std::uint32_t __fastcall copy_model_texture_coordinates_005db090(void* object, void*, void* destination, void* context) {
    auto* original = object;
    auto* target = destination;
    auto raw = static_cast<std::uint32_t>(copy_renderer_object_data_005d8cf0(original, nullptr, target, context));
    if (static_cast<std::uint8_t>(raw)) {
        word(target, 0x70) = word(original, 0x70);
        const auto count = word(original, 0x70);
        raw = static_cast<std::uint32_t>(copy_vertex_channels_005da2c0(add(original, 0xc), nullptr, add(target, 0xc), context, count));
    }
    return raw;
}
void* __fastcall clone_model_texture_coordinates_005db0d0(void* object, void*, void* context) {
    auto* original = object;
    auto* captured_context = context;
    using Lookup = void*(__thiscall*)(void*, void*);
    auto lookup = reinterpret_cast<Lookup>(word(pointer(word(captured_context)), 0xc));
    if (auto* existing = lookup(captured_context, original)) return existing;
    auto* clone = create_model_texture_coordinates_005d8150();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_texture_coordinates_005db090(original, nullptr, clone, captured_context))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Publish = void(__thiscall*)(void*, void*, void*);
    auto publish = reinterpret_cast<Publish>(word(pointer(word(captured_context)), 8));
    publish(captured_context, original, clone);
    return clone;
}
const char* __fastcall model_texture_coordinates_class_005e3e50(void*) { return texture_coordinates_class_00754fbc; }
__declspec(noinline) void* __fastcall delete_model_texture_coordinates_005e3e60(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_texture_coordinates_005db060(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
void* __fastcall delete_texture_coordinate_channels_005e4a40(void* object, void* edx, std::uint32_t flags) {
    return delete_model_texture_coordinates_005e3e60(static_cast<std::uint8_t*>(object) - 0x0c, edx, flags);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_texture_coordinates_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
__declspec(noinline) std::uint32_t __fastcall archive_model_texture_coordinates_005e0ed0(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (nr2003::menus::archive_renderer_object_005e0300(original, nullptr, archive) != 1) return 0;
    incoming[0] = 1;
    auto raw = static_cast<std::uint32_t>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4));
    if (!raw) return raw;
    if (!word(archive, 5) && incoming[0] != 1) return 0;
    raw = static_cast<std::uint32_t>(archive->transferBytes(add(original, 0x70), 4));
    if (!raw) return raw;
    const auto count = word(original, 0x70);
    if (count > 0x4098u) return 0;
    return nr2003::menus::archive_vertex_channels_005e0c40(add(original, 0xc), nullptr, archive, count) == 1 ? 1u : 0u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_texture_coordinates_data.cpp ===
namespace nr::physics {
void* const texture_coordinates_table_006f8740[6] = {
    reinterpret_cast<void*>(archive_model_texture_coordinates_005e0ed0),
    reinterpret_cast<void*>(model_texture_coordinates_class_005e3e50),
    reinterpret_cast<void*>(delete_model_texture_coordinates_005e3e60),
    reinterpret_cast<void*>(nr2003::menus::describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_model_texture_coordinates_005db0d0)
};
void* const texture_coordinate_channels_table_006f8758[1] = {
    reinterpret_cast<void*>(delete_texture_coordinate_channels_005e4a40)
};
char texture_coordinates_class_00754fbc[24] = "TextureCoordsDescriptor";
char texture_coordinates_registration_name_00754720[24] = "TextureCoordsDescriptor";
}

// === src/physics/track_model_texture_coordinates_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_texture_coordinates_registration_005d8190() {
    texture_coordinates_registration_00f6e374.name = texture_coordinates_registration_name_00754720;
    texture_coordinates_registration_00f6e374.factory = create_model_texture_coordinates_005d8150;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    texture_coordinates_registration_00f6e374.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&texture_coordinates_registration_00f6e374);
    return head;
}
// Main 005D8180, 5 bytes. Return the real registration result.
void** __cdecl start_texture_coordinates_registration_005d8180() {
    return initialize_texture_coordinates_registration_005d8190();
}
}

// === src/physics/track_model_morph_vertices.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
// Main 005D82C0.
void* __cdecl create_model_morph_vertices_005d82c0() {
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, 0x90)) == 0 || !allocation) return nullptr;
    auto* object = construct_model_morph_vertices_005db120(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}
void* __fastcall construct_model_morph_vertices_005db120(void* object) {
    auto* original = object;
    nr2003::menus::initialize_vertex_list_005da000(original);
    word(original) = address(morph_vertices_table_006f875c);
    for (std::uint32_t offset = 0xc; offset != 0x90; offset += 4) word(original, offset) = 0;
    return original;
}
// Native frees every column's rows before freeing that group's column arrays.
void __fastcall dispose_model_morph_vertices_005db1b0(void* object) {
    auto* original = object;
    word(original) = address(morph_vertices_table_006f875c);
    for (std::uint32_t group = 0; group != 8; ++group) {
        const auto first = group == 0 ? 0x14u : group == 1 ? 0x24u : 0x30u + (group - 2u) * 0x10u;
        const auto end = first + (group == 1 ? 12u : 16u);
        for (auto offset = first; offset != end; offset += 4) {
            if (word(original, offset) && static_cast<std::int32_t>(word(original, 0x10)) > 0) {
                std::uint32_t index = 0;
                do {
                    auto* row = pointer(word(pointer(word(original, offset)), index * 4u));
                    if (row) ::_memFree(row);
                    ++index;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(original, 0x10)));
            }
        }
        for (auto offset = first; offset != end; offset += 4) {
            auto* column = pointer(word(original, offset));
            if (column) ::_memFree(column);
        }
    }
    for (std::uint32_t offset = 0xc; offset != 0x90; offset += 4) word(original, offset) = 0;
    nr2003::menus::dispose_vertex_list_005da070(original);
}
const char* __fastcall model_morph_vertices_class_005e3e90(void*) { return morph_vertices_class_00754fd4; }
__declspec(noinline) void* __fastcall delete_model_morph_vertices_005e3ea0(void* object, void*, std::uint32_t) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_model_morph_vertices_005db1b0(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) ::_memFree(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_morph_vertices_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
namespace {
bool transfer_columns(void* object, Archive* archive, std::uint32_t first, std::uint32_t end) {
    for (auto offset = first; offset != end; offset += 4) {
        if (!static_cast<int>(archive->transferPointerButNotData(reinterpret_cast<void**>(add(object, offset)), word(object, 0x10) << 2u))) return false;
    }
    if (static_cast<std::int32_t>(word(object, 0x10)) > 0) {
        std::uint32_t index = 0;
        do {
            for (auto offset = first; offset != end; offset += 4) {
                auto* column = pointer(word(object, offset));
                if (column && !static_cast<int>(archive->transferPointer(reinterpret_cast<void**>(add(column, index * 4u)), word(object, 0xc) << 3u))) return false;
            }
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(object, 0x10)));
    }
    return true;
}
}
__declspec(noinline) std::uint32_t __fastcall archive_model_morph_vertices_005e1730(void* object, void*, Archive*) {
    auto* original = object;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* archive = reinterpret_cast<Archive*>(incoming[0]);
    if (nr2003::menus::archive_vertex_list_005e0be0(original, nullptr, archive) != 1) return 0;
    incoming[0] = 2;
    if (!static_cast<int>(archive->transferBytes(const_cast<std::uint32_t*>(incoming), 4))) return 0;
    if (!word(archive, 5) && incoming[0] != 2) return 0;
    if (!static_cast<int>(archive->transferBytes(add(original, 0xc), 4))) return 0;
    if (!static_cast<int>(archive->transferBytes(add(original, 0x10), 4))) return 0;
    if (static_cast<std::int32_t>(word(original, 0xc)) > 0x4098) return 0;
    if (!transfer_columns(original, archive, 0x14, 0x24)) return 0;
    if (!transfer_columns(original, archive, 0x24, 0x30)) return 0;
    if (!transfer_columns(original, archive, 0x30, 0x40)) return 0;
    if (static_cast<std::int32_t>(incoming[0]) > 1 || word(archive, 5)) {
        if (!transfer_columns(original, archive, 0x40, 0x50)) return 0;
    }
    for (std::uint32_t first = 0x50; first != 0x90; first += 0x10) {
        if (!transfer_columns(original, archive, first, first + 0x10)) return 0;
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_morph_vertices_data.cpp ===
namespace nr::physics {
char morph_vertices_class_00754fd4[26] = "MorphVertexListDescriptor";
char morph_vertices_registration_name_00754774[26] = "MorphVertexListDescriptor";
}

// === src/physics/track_model_morph_vertices_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_morph_vertices_registration_005d8310() {
    morph_vertices_registration_00f5e8bc.name = morph_vertices_registration_name_00754774;
    morph_vertices_registration_00f5e8bc.factory = create_model_morph_vertices_005d82c0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    morph_vertices_registration_00f5e8bc.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&morph_vertices_registration_00f5e8bc);
    return head;
}
// Main 005D8300, 5 bytes. Return the real registration result.
void** __cdecl start_morph_vertices_registration_005d8300() {
    return initialize_morph_vertices_registration_005d8310();
}
}

// === src/physics/track_model_morph_vertices_virtual_data.cpp ===
namespace nr::physics {
void* const morph_vertices_table_006f875c[9] = {
    reinterpret_cast<void*>(archive_model_morph_vertices_005e1730),
    reinterpret_cast<void*>(model_morph_vertices_class_005e3e90),
    reinterpret_cast<void*>(delete_model_morph_vertices_005e3ea0),
    reinterpret_cast<void*>(describe_model_morph_vertices_005dc790),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_model_morph_vertices_005dc7e0),
    reinterpret_cast<void*>(build_model_morph_vertices_005dba00),
    reinterpret_cast<void*>(morph_vertices_coordinates_005dbae0),
    reinterpret_cast<void*>(morph_vertices_count_005dbad0)
};
void* const morph_vertex_visitor_table_006f8780[1] = {
    reinterpret_cast<void*>(visit_morph_vertices_005db950)
};
char morph_vertices_count_format_00754ad8[21] = "%snum_vertices = %f\n";
char morph_keyframes_count_format_00754af0[22] = "%snum_keyframes = %f\n";
char morph_array_dimension_00754ff0[12] = "array_dim_1";
char morph_row_dimension_00754ffc[12] = "array_dim_2";
char morph_array_file_00755008[60] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\src\\gfxnodes.cpp";
}

// === src/physics/track_model_region_morph.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
// Main 005D8240.
void* __cdecl create_region_morph_005d8240() {
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, 0x9c)) == 0 || !allocation) return nullptr;
    auto* object = construct_region_morph_005dc830(allocation);
    if (object) word(object, 4) = word(object, 4) + 1u;
    return object;
}

void* __fastcall construct_region_morph_005dc830(void* object) {
    auto* original = object;
    nr2003::menus::initialize_vertex_list_005da000(original);
    nr2003::menus::initialize_vertex_channels_005da080(add(original, 0xc));
    word(original) = address(region_morph_table_006f8788);
    for (U offset = 0x70; offset != 0x9c; offset += 4) word(original, offset) = 0;
    word(original, 0xc) = address(region_morph_embedded_table_006f8784);
    return original;
}

void __fastcall dispose_region_morph_005dc890(void* object) {
    auto* original = object;
    auto* first = pointer(word(original, 0x74));
    word(original) = address(region_morph_table_006f8788);
    word(original, 0xc) = address(region_morph_embedded_table_006f8784);
    if (first) ::_memFree(first);
    for (U offset = 0x78; offset != 0x94; offset += 4) {
        auto* data = pointer(word(original, offset));
        if (data) ::_memFree(data);
    }
    const auto records = word(original, 0x98);
    if (records) {
        const auto count = word(pointer(records - 4u));
        const auto allocation = records - 4u;
        auto cursor = records + count * 52u;
        if (static_cast<std::int32_t>(count - 1u) >= 0) {
            auto remaining = count;
            do {
                cursor -= 52u;
                dispose_region_morph_record_005e3f10(pointer(cursor));
            } while (--remaining);
        }
        if (allocation) ::_memFree(pointer(allocation));
    }
    for (U offset = 0x74; offset != 0x94; offset += 4) word(original, offset) = 0;
    word(original, 0x98) = 0;
    word(original, 0x70) = 0;
    word(original, 0x94) = 0;
    nr2003::menus::dispose_vertex_channels_005da0e0(add(original, 0xc));
    nr2003::menus::dispose_vertex_list_005da070(original);
}

void __fastcall visit_region_morph_005dc9c0(void* visitor, void*, U target_index, U source_index, U, U) {
    const auto to = target_index * 8u;
    const auto from = source_index * 8u;
    for (U offset = 0x74; offset != 0x80; offset += 4) {
        const auto source = word(visitor, 8);
        const auto target = word(visitor, 4);
        auto* source_column = pointer(word(pointer(source), offset));
        auto* target_column = pointer(word(pointer(target), offset));
        const auto lower = word(source_column, from);
        word(target_column, to) = lower;
        const auto upper = word(source_column, from + 4u);
        word(target_column, to + 4u) = upper;
    }
}

U __fastcall region_morph_count_005dcbb0(void* object) { return word(object, 0x70); }

// Main 005DCBC0.
void __fastcall region_morph_coordinates_005dcbc0(void* object, void*, U index, float* out) {
    const auto* x_channel = reinterpret_cast<const double*>(word(object, 0x74));
    out[0] = static_cast<float>(x_channel[index]);
    const auto* y_channel = reinterpret_cast<const double*>(word(object, 0x78));
    out[1] = static_cast<float>(y_channel[index]);
    const auto* z_channel = reinterpret_cast<const double*>(word(object, 0x7c));
    out[2] = static_cast<float>(z_channel[index]);
}

const char* __fastcall region_morph_class_005e3ed0(void*) { return region_morph_class_name_00755044; }
__declspec(noinline) void* __fastcall delete_region_morph_005e3ee0(void* object, void*, U) {
    auto* original = object;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    dispose_region_morph_005dc890(original);
    if ((*reinterpret_cast<volatile std::uint8_t*>(home) & 1u) && original) ::_memFree(original);
    return original;
}
void* __fastcall delete_region_morph_embedded_005e4a20(void* object, void* edx, U flags) {
    return delete_region_morph_005e3ee0(static_cast<std::uint8_t*>(object) - 0x0c, edx, flags);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_region_morph_archive.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
static U __cdecl initialize_region_records(U allocation, U count) {
    word(pointer(allocation)) = count;
    const auto records = allocation + 4u;
    if (static_cast<std::int32_t>(count - 1u) >= 0) {
        auto cursor = records;
        auto remaining = count;
        do {
            for (U offset = 0; offset != 52; offset += 4) word(pointer(cursor), offset) = 0;
            cursor += 52;
        } while (--remaining);
    }
    return records;
}

// Main 005E1350.
U __fastcall archive_region_morph_005e1350(void* object, void*, Archive* archive) {
    if (nr2003::menus::archive_vertex_list_005e0be0(object, nullptr, archive) != 1) return 0;
    U version = 1;
    if (!archive->transferBytes(&version, 4)) return 0;
    if (word(archive, 5) == 0 && version != 1) return 0;
    if (!archive->transferBytes(add(object, 0x70), 4)) return 0;
    if (static_cast<std::int32_t>(word(object, 0x70)) > 0x4098) return 0;
    for (U off = 0x74; off <= 0x90; off += 4) {
        if (!archive->transferPointer(reinterpret_cast<void**>(add(object, off)), word(object, 0x70) << 3u)) return 0;
    }
    if (nr2003::menus::archive_vertex_channels_005e0c40(add(object, 0x0c), nullptr, archive, word(object, 0x70)) != 1) return 0;
    if (!archive->transferBytes(add(object, 0x94), 4)) return 0;
    if (word(archive, 5) == 0) {
        const auto count = static_cast<std::int32_t>(word(object, 0x94));
        if (count <= 0) {
            word(object, 0x98) = 0;
        } else {
            void* alloc = nullptr;
            if (static_cast<int>(::_memAlloc(&alloc, static_cast<U>(count) * 0x34u + 4u)) == 0 || !alloc) {
                word(object, 0x98) = 0;
                return 0;
            }
            const auto records = initialize_region_records(address(alloc), static_cast<U>(count));
            word(object, 0x98) = records;
            if (!records) return 0;
        }
    }
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(word(object, 0x94)); ++i) {
        auto* record = pointer(word(object, 0x98) + static_cast<U>(i) * 0x34u);
        if (!archive->transferString(reinterpret_cast<char**>(record))) return 0;
        if (!archive->transferBytes(add(record, 4), 4)) return 0;
        if (!archive->transferBytes(add(record, 8), 4)) return 0;
        if (!archive->transferBytes(add(record, 0x0c), 4)) return 0;
        for (U off = 0x14; off <= 0x30; off += 4) {
            if (!archive->transferPointer(reinterpret_cast<void**>(add(record, off)), word(record, 0x0c) << 3u)) return 0;
        }
        if (!archive->transferPointer(reinterpret_cast<void**>(add(record, 0x10)), word(record, 0x0c) << 2u)) return 0;
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_region_morph_copy.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
// Main 005DD0A0.
std::uint8_t __fastcall copy_region_morph_005dd0a0(void* source, void*, void* target, void* context) {
    if (!nr2003::menus::copy_renderer_object_data_005d8cf0(source, nullptr, target, context))
        return 0;
    word(target, 0x70) = word(source, 0x70);
    auto status = static_cast<std::uint8_t>(
        nr2003::menus::copy_vertex_channels_005da2c0(add(source, 0x0c), nullptr, add(target, 0x0c), context, word(source, 0x70)));
    for (U offset = 0x74; offset != 0x94; offset += 4) {
        if (word(source, offset) && status) {
            void* alloc = nullptr;
            const U bytes = word(source, 0x70) * 8u;
            const U output = static_cast<int>(::_memAlloc(&alloc, bytes)) != 0 ? address(alloc) : 0u;
            word(target, offset) = output;
            if (!output) {
                status = 0;
            } else {
                copy_words(output, word(source, offset), bytes >> 2u);
            }
        }
    }
    word(target, 0x94) = 0;
    const auto count = word(source, 0x94);
    if (!positive(count) || !status) return status;
    void* alloc = nullptr;
    const U allocation = static_cast<int>(::_memAlloc(&alloc, count * 52u + 4u)) != 0 ? address(alloc) : 0u;
    U records = 0;
    if (allocation) {
        word(pointer(allocation)) = count;
        records = allocation + 4u;
        if (static_cast<std::int32_t>(count - 1u) >= 0) {
            auto cursor = records;
            auto remaining = count;
            do {
                for (U offset = 0; offset != 52; offset += 4) word(pointer(cursor), offset) = 0;
                cursor += 52;
            } while (--remaining);
        }
    }
    word(target, 0x98) = records;
    if (!records) return 0;
    alignas(8) U scratch[0x40]{};
    U index = 0, offset = 0;
    if (positive(word(source, 0x94))) {
        do {
            volatile U input_home[1] = { word(source, 0x98) + offset };
            auto* output = pointer(word(target, 0x98) + offset);
            if (copy_record_body(output, input_home, &scratch[0x10]) != 1) return 0;
            word(target, 0x94) = word(target, 0x94) + 1u;
            offset += 52;
            ++index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0x94)));
    }
    return status;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_region_morph_data.cpp ===
namespace nr::physics {
void* const region_morph_embedded_table_006f8784[1] = {
    reinterpret_cast<void*>(delete_region_morph_embedded_005e4a20)
};
void* const region_morph_table_006f8788[9] = {
    reinterpret_cast<void*>(archive_region_morph_005e1350),
    reinterpret_cast<void*>(region_morph_class_005e3ed0),
    reinterpret_cast<void*>(delete_region_morph_005e3ee0),
    reinterpret_cast<void*>(describe_region_morph_005dd080),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_region_morph_005dd400),
    reinterpret_cast<void*>(build_region_morph_005dca20),
    reinterpret_cast<void*>(region_morph_coordinates_005dcbc0),
    reinterpret_cast<void*>(region_morph_count_005dcbb0)
};
void* const region_morph_visitor_table_006f87ac[1] = {
    reinterpret_cast<void*>(visit_region_morph_005dc9c0)
};
char region_morph_registration_name_00754754[32] = "RegionMorphVertexListDescriptor";
char region_morph_class_name_00755044[32] = "RegionMorphVertexListDescriptor";
}

// === src/physics/track_model_region_morph_records.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace region_morph_detail;
namespace {
U string_bytes(U source) {
    U remaining = 0xffffffffu;
    while (remaining) {
        --remaining;
        if (!*reinterpret_cast<volatile std::uint8_t*>(source++)) break;
    }
    return ~remaining;
}
void copy_string(U target, U source) {
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<volatile std::uint8_t*>(source++);
        *reinterpret_cast<volatile std::uint8_t*>(target++) = byte;
    } while (byte);
}
}

// Native record: string, two tags, count, indices, and eight double arrays.
void __fastcall dispose_region_morph_record_005e3f10(void* record) {
    auto* original = record;
    auto* data = pointer(word(original));
    if (data) ::_memFree(data);
    for (U offset = 0x14; offset != 0x34; offset += 4) {
        data = pointer(word(original, offset));
        if (data) ::_memFree(data);
    }
    data = pointer(word(original, 0x10));
    if (data) ::_memFree(data);
    for (U offset = 0x10; offset != 0x34; offset += 4) word(original, offset) = 0;
    word(original, 0xc) = 0;
}

namespace region_morph_detail {
U __cdecl copy_record_body(void* target, volatile U* home, void* frame) {
    auto* source = pointer(home[0]);
    const auto name = word(source);
    if (name) {
        const auto output = allocate_at(home, string_bytes(name), add(frame, -8));
        word(target) = output;
        if (!output) return 0;
        copy_string(output, word(source));
    }
    word(target, 4) = word(source, 4);
    word(target, 8) = word(source, 8);
    const auto count = word(source, 0xc);
    if (positive(count)) {
        const auto output = allocate_count_at(add(frame, -4), count, 4);
        word(target, 0x10) = output;
        if (!output) return 0;
        const auto fresh_count = word(source, 0xc);
        word(target, 0xc) = fresh_count;
        copy_words(output, word(source, 0x10), fresh_count);
        for (U offset = 0x14; offset != 0x34; offset += 4) {
            if (word(source, offset)) {
                const auto channel = allocate_count_at(add(frame, -4), word(target, 0xc), 8);
                word(target, offset) = channel;
                if (!channel) return 0;
                const auto bytes = word(target, 0xc) * 8u;
                const auto input = word(source, offset);
                copy_words(channel, input, bytes >> 2u);
            }
        }
    }
    return 1;
}

U __cdecl remap_record_body(void* target, volatile U* home, void* frame) {
    auto* source = pointer(home[0]);
    const auto name = word(source);
    word(frame, 0x1c) = address(target);
    if (name) {
        const auto output = allocate_at(words(add(frame, 0x10)), string_bytes(name), add(frame, -8));
        word(target) = output;
        if (!output) return 0;
        copy_string(output, word(source));
    }
    word(target, 4) = word(source, 4);
    word(target, 8) = word(source, 8);
    if (!positive(word(source, 0xc))) return 1;
    word(target, 0xc) = 0;
    U index = 0;
    using Map = U(__thiscall*)(void*, U, void*, U);
    if (positive(word(source, 0xc))) {
        do {
            auto* context = pointer(home[1]);
            word(frame, -4) = 0x20;
            word(frame, -8) = address(add(frame, 0x20));
            const auto inputs = word(source, 0x10);
            const auto map = reinterpret_cast<Map>(word(pointer(word(context)), 0x10));
            const auto input = word(pointer(inputs), index * 4u);
            word(frame, -12) = input;
            const auto mapped = map(context, input, add(frame, 0x20), 0x20);
            const auto count = word(target, 0xc) + mapped;
            ++index;
            word(target, 0xc) = count;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0xc)));
    }
    const auto indices = allocate_count_at(add(frame, -4), word(target, 0xc), 4);
    word(target, 0x10) = indices;
    if (!indices) {
        word(target, 0xc) = 0;
        return 0;
    }
    for (U offset = 0x14; offset != 0x20; offset += 4) {
        if (word(source, offset)) {
            const auto output = allocate_count_at(add(frame, -4), word(target, 0xc), 8);
            word(target, offset) = output;
            if (!output) return 0;
        }
    }
    index = 0;
    const auto source_count = word(source, 0xc);
    word(frame, 0x14) = 0;
    if (!positive(source_count)) return 1;
    do {
        auto* context = pointer(home[1]);
        word(frame, -4) = 0x20;
        word(frame, -8) = address(add(frame, 0x20));
        const auto inputs = word(source, 0x10);
        const auto map = reinterpret_cast<Map>(word(pointer(word(context)), 0x10));
        const auto input = word(pointer(inputs), index * 4u);
        word(frame, -12) = input;
        const auto mapped = map(context, input, add(frame, 0x20), 0x20);
        auto* destination = pointer(word(frame, 0x1c));
        const auto start = word(frame, 0x14);
        word(frame, 0x10) = mapped;
        const auto output = word(destination, 0x10);
        copy_words(output + start * 4u, address(add(frame, 0x20)), mapped);
        if (word(destination, 0x14) && word(destination, 0x18) && word(destination, 0x1c) && positive(word(frame, 0x10))) {
            const auto start_vertex = word(frame, 0x14) * 8u;
            word(frame, 0x18) = word(frame, 0x10);
            U cursor = start_vertex + 8u;
            do {
                for (U offset = 0x14; offset != 0x20; offset += 4) {
                    auto* fresh_source = pointer(home[0]);
                    const auto to = word(destination, offset);
                    const auto from = word(fresh_source, offset);
                    const auto lower = word(pointer(from), index * 8u);
                    word(pointer(to + cursor - 8u)) = lower;
                    const auto upper = word(pointer(from), index * 8u + 4u);
                    word(pointer(to + cursor - 4u)) = upper;
                }
                cursor += 8u;
                const auto remaining = word(frame, 0x18) - 1u;
                word(frame, 0x18) = remaining;
                if (!remaining) break;
            } while (true);
        }
        const auto mapped_count = word(frame, 0x10);
        const auto next = word(frame, 0x14) + mapped_count;
        ++index;
        word(frame, 0x14) = next;
        source = pointer(home[0]);
    } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(source, 0xc)));
    return 1;
}
}

// Main 005DCE10.
U __fastcall copy_region_morph_record_005dce10(void* target, void*, void* source) {
    alignas(8) U scratch[0x40]{};
    volatile U home[1] = { address(source) };
    return region_morph_detail::copy_record_body(target, home, &scratch[0x10]);
}

// Main 005DCBF0.
U __fastcall remap_region_morph_record_005dcbf0(void* target, void*, void* source, void* context) {
    alignas(8) U scratch[0x50]{};
    volatile U home[2] = { address(source), address(context) };
    return region_morph_detail::remap_record_body(target, home, &scratch[0x10]);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/track_model_region_morph_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_region_morph_registration_005d8290() {
    region_morph_registration_00f6e344.name = region_morph_registration_name_00754754;
    region_morph_registration_00f6e344.factory = create_region_morph_005d8240;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    region_morph_registration_00f6e344.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&region_morph_registration_00f6e344);
    return head;
}
// Main 005D8280, 5 bytes. Return the real registration result.
void** __cdecl start_region_morph_registration_005d8280() {
    return initialize_region_morph_registration_005d8290();
}
}

// === src/physics/track_model_lod_morph_data.cpp ===
namespace nr::physics {
void* const lod_morph_table_006f87b0[9] = {
    reinterpret_cast<void*>(archive_lod_morph_005e2170),
    reinterpret_cast<void*>(lod_morph_class_005e4110),
    reinterpret_cast<void*>(delete_lod_morph_005e4120),
    reinterpret_cast<void*>(describe_model_morph_vertices_005dc790),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_lod_morph_005dd520),
    reinterpret_cast<void*>(build_model_morph_vertices_005dba00),
    reinterpret_cast<void*>(morph_vertices_coordinates_005dbae0),
    reinterpret_cast<void*>(morph_vertices_count_005dbad0)
};
char lod_morph_registration_name_00754790[29] = "LodMorphVertexListDescriptor";
char lod_morph_class_name_00755064[29] = "LodMorphVertexListDescriptor";
}

// === src/physics/track_model_lod_morph_startup.cpp ===
namespace nr::physics {
void** __cdecl initialize_lod_morph_registration_005d8390() {
    lod_morph_registration_00f5e898.name = lod_morph_registration_name_00754790;
    lod_morph_registration_00f5e898.factory = create_lod_morph_005d8340;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    lod_morph_registration_00f5e898.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&lod_morph_registration_00f5e898);
    return head;
}
// Main 005D8380, 5 bytes. Return the real registration result.
void** __cdecl start_lod_morph_registration_005d8380() {
    return initialize_lod_morph_registration_005d8390();
}
}

// === src/physics/track_model_descriptor_startup_data.cpp ===
namespace nr::physics {
char group_registration_name_00754688[16] = "GroupDescriptor";
char lod_registration_name_00754698[20] = "LodSwitchDescriptor";
}

// === src/physics/track_model_release.cpp ===
namespace nr::physics {
// NR2003.exe 0040ECF0..0040ECF5.
std::int32_t __cdecl track_model_group_count_0040ecf0() {
    return 11;
}
}

// === src/physics/track_model_group_profile_startup.cpp ===
namespace nr::physics {

#pragma pack(push, 1)
struct TrackProfileInitializationWord {
    volatile std::uint32_t value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TrackProfileInitializationWord) == 4), "");
static_assert(alignof(TrackProfileInitializationWord) == 1);

void __cdecl initialize_track_model_profiles_00525b50() {
    for (unsigned index = 0; index != 51; ++index) {
        auto* profile = track_model_profiles_00bd2388 + index * 0xa6;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 8)->value = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 0xc)->value = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 0x10)->value = 0;
        *reinterpret_cast<volatile std::uint8_t*>(profile + 0x1c) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(profile + 0x1d) = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 0x1e)->value = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile)->value =
            reinterpret_cast<std::uintptr_t>(track_model_profile_table_006efa4c);
    }
}

void __cdecl destroy_track_model_profiles_00525b90() {
    for (unsigned index = 51; index != 0; --index) {
        auto* profile = track_model_profiles_00bd2388 + (index - 1) * 0xa6;
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(profile)->destroy_005cfcd2();
    }
}

std::int32_t __cdecl register_track_model_profiles_00525b80() {
    return nr2003::core::register_exit_006c4f40(destroy_track_model_profiles_00525b90);
}

std::int32_t __cdecl start_track_model_profiles_00525b40() {
    initialize_track_model_profiles_00525b50();
    return register_track_model_profiles_00525b80();
}
}

// === src/physics/track_model_name_profile.cpp ===
namespace nr::physics {
TrackModelNameProfile* __fastcall delete_track_model_name_profile_00451800(
    TrackModelNameProfile* profile, void*, std::uint8_t flags) {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(profile)->destroy_005cfcd2();
    const auto current_flags = *static_cast<volatile std::uint8_t*>(&flags);
    if ((current_flags & 1u) != 0 && profile != nullptr) ::_memFree(profile);
    return profile;
}

}

// === src/physics/track_model_binding.cpp ===
namespace nr::physics {
void __fastcall initialize_track_model_binding_0051fdc0(
    std::uint8_t* model, void*, std::uint8_t* parent, std::uint32_t index) {
    track_model_detail::initialize_binding(model, parent, index, track_model_groups_00761080);
}
}
