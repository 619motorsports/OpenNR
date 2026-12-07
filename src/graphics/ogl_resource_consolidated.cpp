#include "../platform/msvc_alias.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_hierarchy.h"
#include "ogl_resource_reader_cache.h"

// === src/graphics/ogl_resource_factory_lists.cpp ===
namespace nr::graphics {
namespace {
using hierarchy_detail::at;
using hierarchy_detail::field;
}

// rend_ogl.dll 1004AC10..1004AC1C: AND EAX,1 defines the full result.
std::uint32_t __fastcall read_ogl_resource_list_flag_1004ac10(const void* resource) {
    auto* state = field<void*>(const_cast<void*>(resource), 0x28);
    return field<std::uint8_t>(state, 0xbc) & 1u;
}

// rend_ogl.dll 10042FC0..1004302F.
void* __fastcall insert_ogl_resource_list_10042fc0(void* receiver, void*, void* output,
    const void* position_word, const void* payload_word) {
    void* raw = nullptr;
    const auto status = ogl_mem_allocate_10057d0e(&raw, 12);
    void* node = status != 0 ? raw : nullptr;
    if (node == nullptr) {
        field<void*>(output, 0) = receiver;
        return output;
    }
    field<std::uint32_t>(node, 0) = 0;
    field<std::uint32_t>(node, 4) = 0;
    const auto payload = field<std::uint32_t>(const_cast<void*>(payload_word), 0);
    field<std::uint32_t>(node, 8) = payload;
    auto* position = field<void*>(const_cast<void*>(position_word), 0);
    field<void*>(node, 4) = position;
    auto* previous = field<void*>(position, 0);
    field<void*>(position, 0) = node;
    auto count = field<std::uint32_t>(receiver, 8);
    field<void*>(node, 0) = previous;
    ++count;
    field<void*>(previous, 4) = node;
    field<std::uint32_t>(receiver, 8) = count;
    field<void*>(output, 0) = node;
    return output;
}

// rend_ogl.dll 100525D0..10052788.
std::uint32_t __fastcall populate_ogl_resource_factory_lists_100525d0(void* receiver, void*, const void* initial_source) {
    const auto first_count = field<std::uint32_t>(const_cast<void*>(initial_source), 0x1c);
    field<const void*>(receiver, 0x10) = initial_source;
    if (static_cast<std::int32_t>(first_count) > 0) {
        auto* list = at(receiver, 0x2bf56);
        for (std::uint32_t index = 0; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(first_count); ++index) {
            auto* source = field<void*>(receiver, 0x10);
            void* pos = list;
            void* item = field<void*>(field<void*>(source, 0x18), index * 4);
            void* inserted = nullptr;
            insert_ogl_resource_list_10042fc0(list, nullptr, &inserted, &pos, &item);
            if (inserted == list) return 0;
            add_reference_ogl_object_100060d0(item);
        }
    }

    auto* source = field<void*>(receiver, 0x10);
    const auto second_count = field<std::uint32_t>(source, 0x24);
    if (static_cast<std::int32_t>(second_count) > 0) {
        auto* list = at(receiver, 0x2bf66);
        for (std::uint32_t index = 0; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(second_count); ++index) {
            source = field<void*>(receiver, 0x10);
            void* pos = list;
            void* item = field<void*>(field<void*>(source, 0x20), index * 4);
            void* inserted = nullptr;
            insert_ogl_resource_list_10042fc0(list, nullptr, &inserted, &pos, &item);
            if (inserted == list) return 0;
            auto* state = field<void*>(item, 0x30);
            const auto flags = field<std::uint32_t>(state, 0x0c);
            if ((flags >> 5) & 1) {
                auto* filtered = at(receiver, 0x2bf76);
                void* fpos = filtered;
                void* finserted = nullptr;
                insert_ogl_resource_list_10042fc0(filtered, nullptr, &finserted, &fpos, &item);
                if (finserted == filtered) return 0;
            }
            add_reference_ogl_object_100060d0(item);
        }
    }

    source = field<void*>(receiver, 0x10);
    const auto third_count = field<std::uint32_t>(source, 0x2c);
    if (static_cast<std::int32_t>(third_count) > 0) {
        auto* list = at(receiver, 0x2bf86);
        for (std::uint32_t index = 0; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(third_count); ++index) {
            source = field<void*>(receiver, 0x10);
            void* pos = list;
            void* item = field<void*>(field<void*>(source, 0x28), index * 4);
            void* inserted = nullptr;
            insert_ogl_resource_list_10042fc0(list, nullptr, &inserted, &pos, &item);
            if (inserted == list) return 0;
            add_reference_ogl_object_100060d0(item);
            if (read_ogl_resource_list_flag_1004ac10(item) != 0) {
                auto* filtered = at(receiver, 0x2bf96);
                void* fpos = filtered;
                void* finserted = nullptr;
                insert_ogl_resource_list_10042fc0(filtered, nullptr, &finserted, &fpos, &item);
                if (finserted == filtered) return 0;
                add_reference_ogl_object_100060d0(item);
            }
        }
    }
    if (rebuild_ogl_resource_hierarchy_10053680(receiver) != 1) return 0;
    return rebuild_ogl_resource_partition_100531e0(receiver) == 1 ? 1u : 0u;
}
}

// === src/graphics/ogl_resource_hierarchy.cpp ===
namespace nr::graphics {

const std::uint8_t ogl_hierarchy_allocation_name_10072470[] = "BBoxTree";
const std::uint8_t ogl_hierarchy_source_path_10072494[] = R"(./h\world.h)";

namespace {
struct HierarchyScratch {
    std::uint32_t payload;
    std::int32_t count;
    std::uint32_t bounds;
    void* resource;
    void* root_output;
    void* payload_output;
    void* bounds_output;
};
NR_ASSERT_LAYOUT_32((sizeof(HierarchyScratch) == 28), "");
NR_ASSERT_LAYOUT_32((offsetof(HierarchyScratch, payload) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(HierarchyScratch, count) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(HierarchyScratch, bounds) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(HierarchyScratch, resource) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(HierarchyScratch, root_output) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(HierarchyScratch, payload_output) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(HierarchyScratch, bounds_output) == 24), "");
}

// rend_ogl.dll 10053680..10053987, including native partial-failure cleanup.
std::uint32_t __fastcall rebuild_ogl_resource_hierarchy_10053680(void* resource) {
    using namespace hierarchy_detail;
    volatile HierarchyScratch scratch;
    scratch.resource = resource;
    auto* old_root = field<void*>(resource, 0x2bfa6);
    if (old_root != nullptr) delete_child(old_root);
    const auto count = field<std::int32_t>(resource, 0x2bf5e);
    field<void*>(resource, 0x2bfa6) = nullptr;
    scratch.count = count;
    if (count <= 0) return 1;

    void* root = nullptr;
    const auto root_status = ogl_mem_allocate_10057d0e(const_cast<void**>(&scratch.root_output), 72);
    if (root_status != 0) {
        root = scratch.root_output;
        if (root != nullptr) {
            field<std::uint32_t>(root, 4) = 0;
            field<std::uint32_t>(root, 8) = 0;
            field<std::uint32_t>(root, 12) = 0;
            field<std::uint32_t>(root, 16) = 0;
            field<std::uint32_t>(root, 20) = 0;
            field<std::uint32_t>(root, 24) = 0;
            field<std::uint8_t>(root, 28) = 0;
            initialize_ogl_pool_state_10015920(static_cast<OglPoolInitialState*>(at(root, 32)));
            field<std::uint8_t>(root, 60) = 1;
            field<std::uint8_t>(root, 61) = 1;
            field<void**>(root, 0) = ogl_resource_hierarchy_table_100673b0;
            field<void*>(root, 64) = nullptr;
            field<void*>(root, 68) = nullptr;
        }
    }
    field<void*>(resource, 0x2bfa6) = root;
    if (root == nullptr) {
        auto* current = field<void*>(resource, 0x2bfa6);
        if (current != nullptr) delete_child(current);
        field<void*>(resource, 0x2bfa6) = nullptr;
        return 0;
    }

    const auto bytes = static_cast<std::uint32_t>(count) * 4;
    void* raw_payload = nullptr;
    void* payload = ogl_mem_allocate_10057d0e(&raw_payload, bytes) ? raw_payload : nullptr;
    scratch.payload = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(payload));
    void* raw_bounds = nullptr;
    void* bounds = ogl_mem_allocate_10057d0e(&raw_bounds, bytes) ? raw_bounds : nullptr;
    scratch.bounds = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bounds));
    if (payload == nullptr || bounds == nullptr) {
        if (payload != nullptr) ogl_mem_free_10057d08(payload);
        if (bounds != nullptr) ogl_mem_free_10057d08(bounds);
        auto* current = field<void*>(resource, 0x2bfa6);
        if (current != nullptr) delete_child(current);
        field<void*>(resource, 0x2bfa6) = nullptr;
        return 0;
    }

    auto remaining = scratch.count;
    auto* list = field<void*>(resource, 0x2bf5a);
    if (remaining > 0) {
        std::uint32_t offset = 0;
        do {
            auto* record = list;
            list = field<void*>(list, 4);
            auto* item = field<void*>(record, 8);
            field<void*>(payload, offset) = item;
            field<void*>(bounds, offset) = at(item, 68);
            offset += 4;
            --remaining;
        } while (remaining != 0);
        resource = scratch.resource;
    }
    const auto split = scratch.count >> 1;
    root = field<void*>(resource, 0x2bfa6);
    field<std::uint8_t>(root, 28) = 0;
    field<std::uint8_t>(root, 56) = 0;
    std::uint32_t result = 0;
    if (split > 1) {
        field<std::uint8_t>(root, 60) = 0;
        void* child = allocate_ogl_renderer_10001000(0x48, 0x10000,
            reinterpret_cast<const char*>(ogl_hierarchy_allocation_name_10072470),
            reinterpret_cast<const char*>(ogl_hierarchy_source_path_10072494), 0xfa);
        if (child != nullptr) child = construct_ogl_resource_hierarchy_10055f00(child);
        field<void*>(root, 64) = child;
        if (child == nullptr) goto finished;
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, split, payload, bounds) != 1) goto finished;
        merge_ogl_resource_bounds_100218b0(at(root, 4), nullptr, at(field<void*>(root, 64), 4));
        merge_ogl_resource_bounds_100218b0(at(root, 4), nullptr, at(field<void*>(root, 64), 32));
    } else {
        auto* source = field<void*>(bounds, 0);
        field<std::uint8_t>(root, 60) = 1;
        copy_leaf(at(root, 4), source);
        payload = reinterpret_cast<void*>(scratch.payload);
        bounds = reinterpret_cast<void*>(scratch.bounds);
        field<void*>(root, 64) = field<void*>(payload, 0);
    }
    if (scratch.count <= 1) {
        field<void*>(root, 68) = nullptr;
        field<std::uint8_t>(root, 61) = 1;
        result = 1;
        goto finished;
    }
    remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(scratch.count) - static_cast<std::uint32_t>(split));
    scratch.count = remaining;
    if (remaining > 1) {
        field<std::uint8_t>(root, 61) = 0;
        void* child = allocate_ogl_renderer_10001000(0x48, 0x10000,
            reinterpret_cast<const char*>(ogl_hierarchy_allocation_name_10072470),
            reinterpret_cast<const char*>(ogl_hierarchy_source_path_10072494), 0x127);
        if (child != nullptr) child = construct_ogl_resource_hierarchy_10055f00(child);
        field<void*>(root, 68) = child;
        if (child == nullptr) goto finished;
        auto* right_bounds = at(bounds, static_cast<std::uint32_t>(split) * 4);
        auto* right_payload = at(payload, static_cast<std::uint32_t>(split) * 4);
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, scratch.count, right_payload, right_bounds) != 1) goto finished;
        merge_ogl_resource_bounds_100218b0(at(root, 32), nullptr, at(field<void*>(root, 68), 4));
        merge_ogl_resource_bounds_100218b0(at(root, 32), nullptr, at(field<void*>(root, 68), 32));
    } else {
        auto* source = field<void*>(bounds, static_cast<std::uint32_t>(split) * 4);
        copy_leaf(at(root, 32), source);
        payload = reinterpret_cast<void*>(scratch.payload);
        bounds = reinterpret_cast<void*>(scratch.bounds);
        field<void*>(root, 68) = field<void*>(payload, static_cast<std::uint32_t>(split) * 4);
        field<std::uint8_t>(root, 61) = 1;
    }
    result = 1;

finished:
    ogl_mem_free_10057d08(payload);
    ogl_mem_free_10057d08(bounds);
    if (result != 1) {
        resource = scratch.resource;
        auto* current = field<void*>(resource, 0x2bfa6);
        if (current != nullptr) delete_child(current);
        field<void*>(resource, 0x2bfa6) = nullptr;
    }
    return result;
}
}

// === src/graphics/ogl_resource_hierarchy_node.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10055F00..10055F42, including the untouched allocation gaps.
void* __fastcall construct_ogl_resource_hierarchy_10055f00(void* node) {
    hierarchy_detail::initialize_node(node);
    return node;
}

// rend_ogl.dll 10056E30..10056E8D.
void* __fastcall delete_ogl_resource_hierarchy_10056e30(void* node, void*, std::uint32_t flag) {
    using namespace hierarchy_detail;
    const auto left_leaf = field<std::uint8_t>(node, 60);
    field<void**>(node, 0) = ogl_resource_hierarchy_table_100673b0;
    if (left_leaf == 0) {
        auto* left = field<void*>(node, 64);
        if (left != nullptr) delete_child(left);
    }
    const auto right_leaf = field<std::uint8_t>(node, 61);
    field<std::uint8_t>(node, 60) = 1;
    field<void*>(node, 64) = nullptr;
    if (right_leaf == 0) {
        auto* right = field<void*>(node, 68);
        if (right != nullptr) delete_child(right);
    }
    field<std::uint8_t>(node, 61) = 1;
    field<void*>(node, 68) = nullptr;
    if ((flag & 1u) != 0) ogl_mem_free_10057d08(node);
    return node;
}

// rend_ogl.dll 10055F50..10056175.
std::uint32_t __fastcall build_ogl_resource_hierarchy_10055f50(void* node, void*, std::int32_t count, void* payload, void* bounds) {
    using namespace hierarchy_detail;
    const auto split = count >> 1;
    field<std::uint8_t>(node, 28) = 0;
    field<std::uint8_t>(node, 56) = 0;
    if (split > 1) {
        field<std::uint8_t>(node, 60) = 0;
        void* output = nullptr;
        void* child = nullptr;
        if (ogl_mem_allocate_10057d0e(&output, 0x48) != 0 && output != nullptr) {
            child = output;
            initialize_node(child);
        }
        field<void*>(node, 64) = child;
        if (child == nullptr) return 0;
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, split, payload, bounds) != 1) return 0;
        merge_ogl_resource_bounds_100218b0(at(node, 4), nullptr, at(field<void*>(node, 64), 4));
        merge_ogl_resource_bounds_100218b0(at(node, 4), nullptr, at(field<void*>(node, 64), 32));
    } else {
        auto* source = field<void*>(bounds, 0);
        field<std::uint8_t>(node, 60) = 1;
        copy_leaf(at(node, 4), source);
        field<void*>(node, 64) = field<void*>(payload, 0);
    }
    if (count <= 1) {
        field<void*>(node, 68) = nullptr;
        field<std::uint8_t>(node, 61) = 1;
        return 1;
    }
    const auto remaining = count - split;
    if (remaining > 1) {
        field<std::uint8_t>(node, 61) = 0;
        void* output = nullptr;
        void* child = nullptr;
        if (ogl_mem_allocate_10057d0e(&output, 0x48) != 0 && output != nullptr) {
            child = output;
            initialize_node(child);
        }
        field<void*>(node, 68) = child;
        if (child == nullptr) return 0;
        auto* right_bounds = at(bounds, static_cast<std::uint32_t>(split) * 4);
        auto* right_payload = at(payload, static_cast<std::uint32_t>(split) * 4);
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, remaining, right_payload, right_bounds) != 1) return 0;
        merge_ogl_resource_bounds_100218b0(at(node, 32), nullptr, at(field<void*>(node, 68), 4));
        merge_ogl_resource_bounds_100218b0(at(node, 32), nullptr, at(field<void*>(node, 68), 32));
        return 1;
    }
    auto* source = field<void*>(bounds, static_cast<std::uint32_t>(split) * 4);
    field<std::uint8_t>(node, 61) = 1;
    copy_leaf(at(node, 32), source);
    field<void*>(node, 68) = field<void*>(payload, static_cast<std::uint32_t>(split) * 4);
    return 1;
}
}

// === src/graphics/ogl_resource_bounds.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100218B0..10021973; void is bounded by the audited 38 typed callers.
void __fastcall merge_ogl_resource_bounds_100218b0(void* destination, void*, const void* source) {
    using namespace hierarchy_detail;
    auto* input = const_cast<void*>(source);
    if (field<std::uint8_t>(destination, 24) == 0) {
        const auto active = field<std::uint8_t>(input, 24);
        field<std::uint8_t>(destination, 24) = active;
        if (active == 0) return;
        field<std::uint32_t>(destination, 0) = field<std::uint32_t>(input, 0);
        field<std::uint32_t>(destination, 4) = field<std::uint32_t>(input, 4);
        field<std::uint32_t>(destination, 8) = field<std::uint32_t>(input, 8);
        field<std::uint32_t>(destination, 12) = field<std::uint32_t>(input, 12);
        const auto fourth = field<std::uint32_t>(input, 16);
        const auto fifth = field<std::uint32_t>(input, 20);
        field<std::uint32_t>(destination, 16) = fourth;
        field<std::uint32_t>(destination, 20) = fifth;
        return;
    }
    if (field<std::uint8_t>(input, 24) == 0) return;
    for (std::uint32_t offset = 0; offset != 24; offset += 4) {
        const float incoming = field<float>(input, offset);
        const float current = field<float>(destination, offset);
        const bool replace = offset < 12 ? (incoming < current) : (incoming > current);
        if (replace) field<std::uint32_t>(destination, offset) = field<std::uint32_t>(input, offset);
    }
}
}

// === src/graphics/ogl_resource_reader_cache.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10006090, 6 bytes.
void* __cdecl get_ogl_resource_reader_registry_10006090() {
    return ogl_resource_reader_registry_10075c5c;
}

// rend_ogl.dll 10006150, 67 bytes.
void** __fastcall find_ogl_resource_reader_10006150(void* tree, void*, void** output, const void* source) {
    auto* node = ogl_frame_field<void*>(tree, 12);
    void* candidate = nullptr;
    if (node != nullptr) {
        const auto key = ogl_frame_field<std::uint32_t>(const_cast<void*>(source), 0);
        do {
            if (ogl_frame_field<std::uint32_t>(node, 16) < key) node = ogl_frame_field<void*>(node, 12);
            else {
                candidate = node;
                node = ogl_frame_field<void*>(node, 8);
            }
        } while (node != nullptr);
        if (candidate != nullptr && key >= ogl_frame_field<std::uint32_t>(candidate, 16)) {
            ogl_frame_field<void*>(output, 0) = candidate;
            return output;
        }
    }
    ogl_frame_field<void*>(output, 0) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
    return output;
}

// rend_ogl.dll 10005F70, 284 bytes.
__declspec(noinline) void* __cdecl acquire_ogl_resource_reader_10005f70(void* reader, std::uint32_t second, std::uint32_t third) {
    using Name = const char* (__thiscall*)(void*);
    const auto table = ogl_frame_field<void*>(reader, 0);
    const auto name_method = ogl_frame_field<Name>(table, 4);
    const auto name = name_method(reader);
    struct Pair { void* key; void* value; } pair;
    NR_ASSERT_LAYOUT_32((sizeof(Pair) == 8), "");
    void* output = nullptr;
    void* found;
    if (ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 0) != 0) {
        auto* root = ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 12);
        pair.key = reader;
        pair.value = ogl_frame_field<void*>(root, 20);
        found = ogl_frame_field<void*>(find_ogl_resource_reader_10006150(
            ogl_resource_reader_cache_10075c44, nullptr, &output, &pair), 0);
    } else {
        found = ogl_frame_field<void*>(end_ogl_texture_cache_10006140(
            ogl_resource_reader_cache_10075c44, nullptr, &output), 0);
    }
    auto* sentinel = ogl_resource_reader_cache_10075c44 + 4;
    if (found != sentinel) {
        auto* object = ogl_frame_field<void*>(found, 20);
        add_reference_ogl_object_100060d0(object);
        return object;
    }
    auto* entry = ogl_frame_field<void*>(get_ogl_resource_reader_registry_10006090(), 0);
    while (entry != nullptr) {
        auto* registered = ogl_frame_field<const char*>(entry, 4);
        auto* cursor = name;
        bool equal;
        for (;;) {
            const auto first = ogl_frame_field<std::uint8_t>(const_cast<char*>(cursor), 0);
            const auto other = ogl_frame_field<std::uint8_t>(const_cast<char*>(registered), 0);
            if (first != other) { equal = false; break; }
            if (first == 0) { equal = true; break; }
            const auto second_byte = ogl_frame_field<std::uint8_t>(const_cast<char*>(cursor), 1);
            const auto next = ogl_frame_field<std::uint8_t>(const_cast<char*>(registered), 1);
            if (second_byte != next) { equal = false; break; }
            cursor += 2;
            registered += 2;
            if (second_byte == 0) { equal = true; break; }
        }
        if (equal) {
            using Create = void* (__cdecl*)(void*, std::uint32_t, std::uint32_t);
            const auto create = ogl_frame_field<Create>(entry, 8);
            auto* object = create(reader, second, third);
            if (object == nullptr) return nullptr;
            pair.key = reader;
            pair.value = object;
            if (ogl_frame_field<void*>(insert_ogl_resource_reader_100061a0(
                    ogl_resource_reader_cache_10075c44, nullptr, &output, &pair), 0) != sentinel) return object;
            release_ogl_object_100060a0(object);
            return nullptr;
        }
        entry = ogl_frame_field<void*>(entry, 0);
    }
    return nullptr;
}

}

// === src/graphics/ogl_resource_reader_data.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10075C44..10075C57, 10075C58, and 10075C5C..10075C5F.
alignas(4) std::uint8_t ogl_resource_reader_cache_10075c44[20]{};
std::uint8_t ogl_resource_reader_cleanup_guard_10075c58[1]{};
alignas(4) std::uint8_t ogl_resource_reader_registry_10075c5c[4]{};
alignas(4) std::uint8_t ogl_resource_reader_allocator_10194120[0x1a]{};

}

// === src/graphics/ogl_resource_reader_insert.cpp ===
namespace nr::graphics {
namespace {

void rotate_left(void* node) {
    auto* child = ogl_frame_field<void*>(node, 12);
    ogl_frame_field<void*>(node, 12) = ogl_frame_field<void*>(child, 8);
    auto* link = ogl_frame_field<void*>(child, 8);
    if (link != nullptr) ogl_frame_field<void*>(link, 4) = node;
    ogl_frame_field<void*>(child, 4) = ogl_frame_field<void*>(node, 4);
    auto* parent = ogl_frame_field<void*>(node, 4);
    if (node == ogl_frame_field<void*>(parent, 8)) ogl_frame_field<void*>(parent, 8) = child;
    else ogl_frame_field<void*>(parent, 12) = child;
    ogl_frame_field<void*>(child, 8) = node;
    ogl_frame_field<void*>(node, 4) = child;
}

void rotate_right(void* node) {
    auto* child = ogl_frame_field<void*>(node, 8);
    ogl_frame_field<void*>(node, 8) = ogl_frame_field<void*>(child, 12);
    auto* link = ogl_frame_field<void*>(child, 12);
    if (link != nullptr) ogl_frame_field<void*>(link, 4) = node;
    ogl_frame_field<void*>(child, 4) = ogl_frame_field<void*>(node, 4);
    auto* parent = ogl_frame_field<void*>(node, 4);
    if (node == ogl_frame_field<void*>(parent, 8)) ogl_frame_field<void*>(parent, 8) = child;
    else ogl_frame_field<void*>(parent, 12) = child;
    ogl_frame_field<void*>(child, 12) = node;
    ogl_frame_field<void*>(node, 4) = child;
}

}

// rend_ogl.dll 100061A0, 564 bytes.
void** __fastcall insert_ogl_resource_reader_100061a0(void* tree, void*, void** output, const void* pair_in) {
    const auto allocator = reinterpret_cast<std::uintptr_t>(get_ogl_resource_reader_allocator_100064b0()) + 24u;
    auto* node = allocate_ogl_texture_node_100063e0(reinterpret_cast<void*>(allocator), nullptr, 24, 1, ogl_node_label_1006a434);
    if (node == nullptr) {
        ogl_frame_field<void*>(output, 0) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
        return output;
    }
    initialize_ogl_texture_node_10006410(node);
    auto* pair = const_cast<void*>(pair_in);
    auto* parent = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
    bool left = true;
    const auto key = ogl_frame_field<std::uint32_t>(pair, 0);
    auto* payload = ogl_frame_field<void*>(pair, 4);
    ogl_frame_field<std::uint32_t>(node, 16) = key;
    auto* cursor = ogl_frame_field<void*>(tree, 12);
    ogl_frame_field<void*>(node, 20) = payload;
    if (cursor != nullptr) {
        const auto compared_key = ogl_frame_field<std::uint32_t>(pair, 0);
        do {
            const auto current_key = ogl_frame_field<std::uint32_t>(cursor, 16);
            parent = cursor;
            left = compared_key < current_key;
            cursor = ogl_frame_field<void*>(cursor, left ? 8u : 12u);
        } while (cursor != nullptr);
    }
    ogl_frame_field<void*>(node, 4) = parent;
    ogl_frame_field<void*>(parent, left ? 8u : 12u) = node;
    ogl_frame_field<std::uint32_t>(node, 0) = 1;
    auto* current = node;
    parent = ogl_frame_field<void*>(current, 4);
    auto* sentinel = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4u);
    while (parent != sentinel) {
        parent = ogl_frame_field<void*>(current, 4);
        if (ogl_frame_field<std::uint32_t>(parent, 0) != 1) break;
        auto* grand = ogl_frame_field<void*>(parent, 4);
        if (parent == ogl_frame_field<void*>(grand, 8)) {
            auto* uncle = ogl_frame_field<void*>(grand, 12);
            if (uncle != nullptr && ogl_frame_field<std::uint32_t>(uncle, 0) == 1) {
                ogl_frame_field<std::uint32_t>(parent, 0) = 0;
                ogl_frame_field<std::uint32_t>(uncle, 0) = 0;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                ogl_frame_field<std::uint32_t>(grand, 0) = 1;
                parent = ogl_frame_field<void*>(current, 4);
                current = ogl_frame_field<void*>(parent, 4);
            } else {
                if (current == ogl_frame_field<void*>(parent, 12)) {
                    current = parent;
                    rotate_left(current);
                }
                parent = ogl_frame_field<void*>(current, 4);
                ogl_frame_field<std::uint32_t>(parent, 0) = 0;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                ogl_frame_field<std::uint32_t>(grand, 0) = 1;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                rotate_right(grand);
            }
        } else {
            auto* uncle = ogl_frame_field<void*>(grand, 8);
            if (uncle != nullptr && ogl_frame_field<std::uint32_t>(uncle, 0) == 1) {
                ogl_frame_field<std::uint32_t>(parent, 0) = 0;
                ogl_frame_field<std::uint32_t>(uncle, 0) = 0;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                ogl_frame_field<std::uint32_t>(grand, 0) = 1;
                parent = ogl_frame_field<void*>(current, 4);
                current = ogl_frame_field<void*>(parent, 4);
            } else {
                if (current == ogl_frame_field<void*>(parent, 8)) {
                    current = parent;
                    rotate_right(current);
                }
                parent = ogl_frame_field<void*>(current, 4);
                ogl_frame_field<std::uint32_t>(parent, 0) = 0;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                ogl_frame_field<std::uint32_t>(grand, 0) = 1;
                parent = ogl_frame_field<void*>(current, 4);
                grand = ogl_frame_field<void*>(parent, 4);
                rotate_left(grand);
            }
        }
        parent = ogl_frame_field<void*>(current, 4);
    }
    const auto count = ogl_frame_field<std::uint32_t>(tree, 0);
    auto* root = ogl_frame_field<void*>(tree, 12);
    ogl_frame_field<std::uint32_t>(tree, 0) = count + 1u;
    ogl_frame_field<void*>(output, 0) = node;
    ogl_frame_field<std::uint32_t>(root, 0) = 0;
    return output;
}

}

// === src/graphics/ogl_resource_reader_lifecycle.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10005E60, 33 bytes. These stores do not establish a complete owner.
std::uint32_t __cdecl initialize_ogl_resource_reader_cache_10005e60() {
    ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 8) = ogl_resource_reader_cache_10075c44 + 4;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 16) = 0;
    return 0;
}

// rend_ogl.dll 10005E90, 12 bytes.
std::int32_t __cdecl register_ogl_resource_reader_cleanup_10005e90() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_resource_reader_cache_10005ea0);
}

// rend_ogl.dll 100064B0, 41 bytes.
void* __cdecl get_ogl_resource_reader_allocator_100064b0() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_resource_reader_allocator_10194120;
}

// rend_ogl.dll 10006420, 139 bytes. The typed callers do not consume residual EAX.
void __fastcall clear_ogl_resource_reader_subtree_10006420(void* tree, void*, void* node) {
    if (node == nullptr) return;
    auto* left = ogl_frame_field<void*>(node, 8);
    if (left != nullptr) clear_ogl_resource_reader_subtree_10006420(tree, nullptr, left);
    auto* right = ogl_frame_field<void*>(node, 12);
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    if (right != nullptr) clear_ogl_resource_reader_subtree_10006420(tree, nullptr, right);
    auto guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
    ogl_frame_field<std::uint32_t>(node, 12) = 0;
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
        if ((guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
    }
    ogl_mem_free_10057d08(node);
    const auto count = ogl_frame_field<std::uint32_t>(tree, 0);
    ogl_frame_field<std::uint32_t>(tree, 0) = count - 1u;
}

// rend_ogl.dll 10005EA0, 140 bytes. Retain the exit callback's native guard and late reads.
void __cdecl destroy_ogl_resource_reader_cache_10005ea0() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_cleanup_guard_10075c58, 0);
    if ((guard & 1) != 0) return;
    auto* root = ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 12);
    ogl_frame_field<std::uint8_t>(ogl_resource_reader_cleanup_guard_10075c58, 0) = guard | 1;
    if (root != nullptr) {
        auto* left = ogl_frame_field<void*>(root, 8);
        if (left != nullptr) clear_ogl_resource_reader_subtree_10006420(ogl_resource_reader_cache_10075c44, nullptr, left);
        auto* right = ogl_frame_field<void*>(root, 12);
        ogl_frame_field<std::uint32_t>(root, 8) = 0;
        if (right != nullptr) clear_ogl_resource_reader_subtree_10006420(ogl_resource_reader_cache_10075c44, nullptr, right);
        ogl_frame_field<std::uint32_t>(root, 12) = 0;
        get_ogl_resource_reader_allocator_100064b0();
        const auto allocator_guard = ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset);
        if ((allocator_guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_resource_reader_allocator_10194120, ogl_resource_reader_allocator_guard_offset) = allocator_guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
        ogl_mem_free_10057d08(root);
    }
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_resource_reader_cache_10075c44, 0) = 0;
}

}

// === src/graphics/ogl_resource_reader_startup.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10194110, one loader-zero byte.
std::uint8_t ogl_resource_reader_startup_guard_10194110{};

// rend_ogl.dll 10005E50, 10 bytes. The initializer caller ignores EAX.
void __cdecl initialize_ogl_resource_reader_10005e50() {
    initialize_ogl_resource_reader_cache_10005e60();
    register_ogl_resource_reader_cleanup_10005e90();
}

// rend_ogl.dll 100060E0, 25 bytes. Registration also runs when the guard is set.
void __cdecl initialize_ogl_resource_reader_startup_100060e0() {
    auto& guard = static_cast<volatile std::uint8_t&>(ogl_resource_reader_startup_guard_10194110);
    const auto value = guard;
    if ((value & 1) == 0) guard = value | 1;
    register_ogl_resource_reader_startup_10006100();
}

// rend_ogl.dll 10006100, 12 bytes.
std::int32_t __cdecl register_ogl_resource_reader_startup_10006100() {
    return register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
}

}
