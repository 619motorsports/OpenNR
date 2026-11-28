#include "ogl_track_section_builder.h"

#include "ogl_named_resource_destroy.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_residency.h"
#include "ogl_texture_upload.h"
#include "ogl_white_resource.h"
#include "../core/x87_trig.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {

void* __fastcall construct_ogl_resource_list_node_10043030(void*, void*, void*, std::uint32_t, std::uint32_t);
extern char ogl_resource_list_node_label_100723e8[];

volatile std::uint8_t ogl_track_list_guard_1018eded;
volatile std::uint8_t ogl_track_list_guard_1018edee;
alignas(16) std::uint8_t ogl_track_list_allocator_1018edf0[0x10];
alignas(16) std::uint8_t ogl_track_list_allocator_1018ee00[0x0d];

namespace {

using Link = OglTrackTreeLink;
using ListLink = OglTrackListLink;
using List = OglTrackList;
using Builder = OglTrackSectionBuilder;
using Field = std::uint8_t;

#pragma pack(push, 1)
struct TrackTreeNode {
    Link link;
    OglTrackTreeEntry entry;
};

struct ComponentBounds {
    float minimum[3];
    float maximum[3];
    std::uint8_t valid;
};
#pragma pack(pop)

static_assert(sizeof(TrackTreeNode) == 0x1c && offsetof(TrackTreeNode, entry) == 0x10);
static_assert(sizeof(ComponentBounds) == 0x19 && offsetof(ComponentBounds, maximum) == 0xc);

volatile std::uint8_t tree_guard_1018ee0d;
alignas(16) std::uint8_t tree_allocator_1018ee20[0x1d];

const Field* offset(const void* object, std::size_t bytes) {
    return static_cast<const Field*>(object) + bytes;
}

void register_allocator(volatile std::uint8_t& guard) {
    const auto observed = guard;
    if (!(observed & 1u)) {
        guard = static_cast<std::uint8_t>(observed | 1u);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
}

void initialize_list(List& list, volatile std::uint8_t& guard, void* allocator) {
    list.end.previous = &list.end;
    list.end.next = &list.end;
    list.count = 0;
    register_allocator(guard);
    list.allocator = allocator;
}

void* list_payload(ListLink* node) {
    return reinterpret_cast<OglTrackListNode*>(node)->payload;
}

void __cdecl free_component_payload(void* component) {
    clear_ogl_track_component_1003e1d0(component);
    ogl_mem_free_10057d08(component);
}

using FreePayload = void (__cdecl*)(void*);
template<FreePayload free_payload, bool remove_links>
void drain_list(List& list) {
    for (auto* node = list.end.next; node != &list.end;) {
        if constexpr (free_payload != nullptr) {
            if (auto* payload = list_payload(node)) free_payload(payload);
        }
        if constexpr (remove_links) {
            if (list.count != 0) {
                auto* next = node->next;
                node->previous->next = next;
                node->next->previous = node->previous;
                node->next = nullptr;
                node->previous = nullptr;
                ogl_mem_free_10057d08(node);
                --list.count;
                node = next;
            }
        } else {
            node = node->next;
        }
    }
}

// The sum stays extended until the binary64 tree key store.
void store_interval_end(OglTrackTreeEntry* entry, const void* descriptor) {
    const auto end = ogl_module_field<float>(descriptor, 0x10);
    const auto start = ogl_module_field<float>(descriptor, 0x0c);
    entry->key = static_cast<double>(static_cast<long double>(end) + start);
}

bool ordered_float_equal(const void* a, const void* b) {
    std::uint16_t status;
    const auto left = static_cast<long double>(ogl_module_field<float>(a, 0));
    const auto right = ogl_module_field<float>(b, 0);
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return (status & 0x4500u) == 0x4000u;
}

// 10042B10: tree predecessor. 1002DDC0 supplies the symmetric native successor.
Link* previous_node(Link* node) {
    if (auto* child = node->left) {
        while (child->right) child = child->right;
        return child;
    }
    auto* parent = node->parent;
    while (node == parent->left) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

Link* next_node(Link* node) {
    return static_cast<Link*>(next_ogl_named_node_1002ddc0(node));
}

void* descriptor_of(Link* node) {
    return ogl_frame_field<void*>(node, 0x18);
}

using DescriptorSlot = void* (__thiscall*)(void*);
void* descriptor_slot(void* descriptor, std::size_t slot) {
    auto* table = ogl_frame_field<void*>(descriptor, 0);
    return ogl_frame_field<DescriptorSlot>(table, slot)(descriptor);
}

void* section_descriptor(Link* node) {
    return descriptor_slot(descriptor_of(node), 0x18);
}

void* edge_descriptor(Link* node) {
    return descriptor_slot(descriptor_of(node), 0x1c);
}

bool same_interval(const void* a, const void* b) {
    return ordered_float_equal(offset(a, 0xc), offset(b, 0xc)) &&
           ordered_float_equal(offset(a, 0x10), offset(b, 0x10));
}

bool same_interval(Link* a, Link* b) {
    const auto* left = descriptor_of(a);
    const auto* right = descriptor_of(b);
    return same_interval(left, right);
}

// 1003ECE0/1003EDC0: prefer the requested direction; turn around at end.
using Step = Link* (*)(Link*);
template<Step preferred, Step fallback>
Link* find_section(Builder& builder) {
    auto* const end = &builder.tree.end;
    auto scan = [end](Link* node, Step step) {
        if (section_descriptor(node)) node = step(node);
        while (node != end && !section_descriptor(node)) node = step(node);
        return node;
    };
    auto* found = scan(builder.cursor, preferred);
    return found != end ? found : scan(builder.cursor, fallback);
}

// 1003EEA0/1003EF80: look for an edge on the requested side, then within the same interval.
template<Step preferred, Step fallback>
Link* find_edge(Builder& builder) {
    auto* const end = &builder.tree.end;
    auto* node = preferred(builder.cursor);
    while (node != end && section_descriptor(node)) node = preferred(node);
    if (node != end) return node;
    node = builder.cursor;
    while (node != end && section_descriptor(node) && same_interval(node, builder.cursor))
        node = fallback(node);
    return node != end && same_interval(node, builder.cursor) ? node : end;
}

// 1003EB60 and 1003EBF0: initial edge, then advance to the next run of equal endpoints.
bool start_cursor(Builder& builder) {
    auto* const end = &builder.tree.end;
    auto* const root = end->left;
    builder.cursor = root ? static_cast<Link*>(leftmost_ogl_node_10011cc0(root)) : end;
    while (builder.cursor != end && section_descriptor(builder.cursor))
        builder.cursor = next_node(builder.cursor);
    return builder.cursor != end;
}

bool advance_cursor(Builder& builder) {
    auto* const end = &builder.tree.end;
    auto* const old = builder.cursor;
    while (builder.cursor != end && same_interval(old, builder.cursor))
        builder.cursor = next_node(builder.cursor);
    builder.grouped = 0;
    auto* last = end;
    for (auto* node = builder.cursor; node != end && same_interval(node, builder.cursor) &&
            section_descriptor(builder.cursor); node = next_node(node))
        last = node;
    if (last != end) {
        builder.grouped = 1;
        builder.cursor = last;
    }
    return builder.cursor != end;
}

void* allocate_payload(std::uint32_t size) {
    void* storage;
    return ogl_mem_allocate_10057d0e(&storage, size) != 0 ? storage : nullptr;
}

// 1003E950/1003EA40: different edge inputs, identical raw gap-constructor ABI.
void* create_gap(Builder& builder, void* left, void* right, void* first_edge, bool initial,
    std::uint8_t grouped, void* prior_boundary) {
    void* const current_edge = edge_descriptor(builder.cursor);
    if (auto* storage = allocate_payload(0x2b9)) {
        auto* const current_material = ogl_frame_field<void*>(current_edge, 0x21);
        auto* const first_material = initial ? current_material : ogl_frame_field<void*>(first_edge, 0x21);
        return construct_ogl_track_gap_1003a740(storage, nullptr,
            ogl_frame_field<std::uint8_t>(current_edge, 0x14),
            ogl_frame_field<float>(current_edge, 0xc), ogl_frame_field<float>(current_edge, 0x10),
            builder.archive, builder.context, first_material, current_material, left, right, grouped,
            prior_boundary, 0.0, 0.0, 1, nullptr);
    }
    return nullptr;
}

// 1003E9D0
void* create_segment(Builder& builder, void* left, void* right, void* first_edge, void* next_edge) {
    void* const current = section_descriptor(builder.cursor);
    if (auto* storage = allocate_payload(0x2b9))
        return construct_ogl_track_segment_1003a400(storage, nullptr,
            ogl_frame_field<std::uint8_t>(current, 0x14), current, builder.archive, builder.context,
            ogl_frame_field<void*>(first_edge, 0x21), left, right, first_edge, next_edge);
    return nullptr;
}

bool append_section(Builder& builder, void* payload) {
    auto* position = builder.sections.end.next;
    void* inserted;
    insert_ogl_resource_list_10042fc0(&builder.sections, nullptr, &inserted, &position, &payload);
    builder.current_section = static_cast<ListLink*>(inserted);
    if (builder.current_section != &builder.sections.end) return true;
    ogl_mem_free_10057d08(payload);
    return false;
}

// 1003E560
bool build_initial_section(Builder& builder) {
    if (!start_cursor(builder)) return false;
    auto* const left = find_section<previous_node, next_node>(builder);
    auto* const right = find_section<next_node, previous_node>(builder);
    if (left == &builder.tree.end || right == &builder.tree.end) return false;
    void* const left_section = section_descriptor(left);
    void* const right_section = section_descriptor(right);
    auto* payload = create_gap(builder, left_section, right_section, nullptr, true, 0, nullptr);
    return payload && append_section(builder, payload);
}

// 1003E620
bool build_next_section(Builder& builder) {
    if (!advance_cursor(builder)) return false;
    auto* const end = &builder.tree.end;
    void* payload = nullptr;
    if (section_descriptor(builder.cursor)) {
        auto* const first = find_edge<previous_node, next_node>(builder);
        auto* const next = find_edge<next_node, previous_node>(builder);
        auto* const left = find_section<previous_node, next_node>(builder);
        auto* const right = find_section<next_node, previous_node>(builder);
        if (first != end && next != end && left != end && right != end) {
            auto* const right_descriptor = descriptor_of(right);
            auto* const left_descriptor = descriptor_of(left);
            auto* const first_descriptor = descriptor_of(first);
            void* const next_edge = edge_descriptor(next);
            void* const first_edge = descriptor_slot(first_descriptor, 0x1c);
            void* const right_section = descriptor_slot(right_descriptor, 0x18);
            void* const left_section = descriptor_slot(left_descriptor, 0x18);
            payload = create_segment(builder, left_section, right_section, first_edge, next_edge);
        }
    } else {
        auto* const first = find_edge<previous_node, next_node>(builder);
        auto* const left = find_section<previous_node, next_node>(builder);
        auto* const right = find_section<next_node, previous_node>(builder);
        if (first != end && left != end && right != end) {
            auto* earlier = end;
            if (builder.grouped) {
                auto* const saved = builder.cursor;
                builder.cursor = left;
                earlier = find_section<previous_node, next_node>(builder);
                builder.cursor = saved;
            }
            auto* const prior_boundary = earlier == end ? nullptr : section_descriptor(earlier);
            const auto grouped = builder.grouped;
            auto* const right_descriptor = descriptor_of(right);
            auto* const left_descriptor = descriptor_of(left);
            void* const first_edge = edge_descriptor(first);
            void* const right_section = descriptor_slot(right_descriptor, 0x18);
            void* const left_section = descriptor_slot(left_descriptor, 0x18);
            payload = create_gap(builder, left_section, right_section, first_edge, false, grouped, prior_boundary);
        }
    }
    if (!payload) return false;
    builder.previous_section = builder.current_section;
    return append_section(builder, payload);
}

// 1003EAD0: raw comparison order includes the end record in its final interval test.
void* component_archive(Builder& builder) {
    auto* const end = &builder.tree.end;
    for (auto* node = previous_node(builder.cursor);; node = previous_node(node)) {
        if ((node == end || edge_descriptor(node)) && !same_interval(node, builder.cursor))
            return node != end ? ogl_frame_field<void*>(edge_descriptor(node), 0x1d) : nullptr;
    }
}

// 1003E830
bool build_component(Builder& builder) {
    auto* const archive = component_archive(builder);
    if (!archive) return false;
    auto& flags = ogl_frame_field<std::uint32_t>(archive, 0x88);
    flags = flags | 0xcu;
    auto* reader = acquire_ogl_resource_reader_10005f70(archive, 1, 0);
    flags = flags & ~0xcu;
    if (reader) {
        if (auto* storage = allocate_payload(0x54)) {
            auto* component = construct_ogl_track_component_1003dd90(storage, nullptr, reader,
                list_payload(builder.previous_section), list_payload(builder.current_section));
            if (component) {
                auto& list = builder.components;
                auto* node = allocate_ogl_texture_node_100063e0(
                    static_cast<Field*>(list.allocator) + 0xc, nullptr, 0xc, 1,
                    ogl_resource_list_node_label_100723e8);
                if (node) node = construct_ogl_resource_list_node_10043030(node, nullptr, &component, 0, 0);
                if (node) {
                    auto* const link = static_cast<ListLink*>(node);
                    auto* const previous = list.end.previous;
                    link->next = &list.end;
                    link->previous = previous;
                    list.end.previous = link;
                    previous->next = link;
                    ++list.count;
                    return true;
                }
                free_component_payload(component);
            }
        }
    }
    release_ogl_object_100060a0(reader);
    return false;
}

// The native sentinel's left link acts as the root slot for rotations.
template<bool left>
void rotate(Link* pivot) {
    auto* const child = left ? pivot->right : pivot->left;
    auto* const inner = left ? child->left : child->right;
    (left ? pivot->right : pivot->left) = inner;
    if (inner) inner->parent = pivot;
    auto* const parent = pivot->parent;
    child->parent = parent;
    (parent->left == pivot ? parent->left : parent->right) = child;
    (left ? child->left : child->right) = pivot;
    pivot->parent = child;
}

void rebalance(Link* node, Link* end) {
    while (node->parent != end && node->parent->color == 1) {
        auto* parent = node->parent;
        auto* const grandparent = parent->parent;
        const bool parent_left = parent == grandparent->left;
        auto* const uncle = parent_left ? grandparent->right : grandparent->left;
        if (uncle && uncle->color == 1) {
            parent->color = 0;
            uncle->color = 0;
            grandparent->color = 1;
            node = grandparent;
        } else {
            if (parent_left && node == parent->right) {
                rotate<true>(parent);
                parent = node;
            } else if (!parent_left && node == parent->left) {
                rotate<false>(parent);
                parent = node;
            }
            parent->color = 0;
            grandparent->color = 1;
            if (parent_left) rotate<false>(grandparent);
            else rotate<true>(grandparent);
            break;
        }
    }
}

float rounded_inverse(const float* w) {
    volatile float inverse = static_cast<float>(static_cast<long double>(ogl_upload_one_100653d0) / *w);
    return inverse;
}

// The inline corners compare each x87 product before any float store.
void accumulate_product(float* minimum, float* maximum, const float* coordinate, float inverse, bool initial) {
    const auto product = static_cast<long double>(*coordinate) * inverse;
    if (initial || product > *maximum) nr2003::core::binding_store_float(maximum, product);
    if (initial || product < *minimum) nr2003::core::binding_store_float(minimum, product);
}

void accumulate_inline_corner(ComponentBounds& bounds, const float* xyz, float inverse) {
    const bool initial = !bounds.valid;
    for (std::size_t i = 0; i < 3; ++i)
        accumulate_product(bounds.minimum + i, bounds.maximum + i, xyz + i, inverse, initial);
    bounds.valid = 1;
}

struct Point { float x, y, z; };

// For the last three corners the reciprocal stays in ST0 while the products spill as floats.
Point project_call_corner(const float* xyzw) {
    const auto inverse = static_cast<long double>(ogl_upload_one_100653d0) / xyzw[3];
    Point point;
    nr2003::core::binding_store_float(&point.z, xyzw[2] * inverse);
    nr2003::core::binding_store_float(&point.y, xyzw[1] * inverse);
    nr2003::core::binding_store_float(&point.x, xyzw[0] * inverse);
    return point;
}

// 10042A50: float arguments, ordered comparisons only.
void accumulate_point(ComponentBounds& bounds, const Point& point) {
    auto update = [&bounds](std::size_t i, float value) {
        if (!bounds.valid || bounds.maximum[i] < value) bounds.maximum[i] = value;
        if (!bounds.valid || value < bounds.minimum[i]) bounds.minimum[i] = value;
    };
    update(0, point.x);
    update(1, point.y);
    update(2, point.z);
    bounds.valid = 1;
}

} // namespace

// 10042D00: allocate and copy the key/payload, insert equal or unordered keys to the right.
void* __fastcall insert_ogl_track_tree_10042d00(void* raw_tree, void*, void* output, const void* key_and_payload) {
    auto& tree = *static_cast<OglTrackTree*>(raw_tree);
    auto& inserted = *static_cast<void**>(output);
    register_allocator(tree_guard_1018ee0d); // 10043050
    auto* node = static_cast<TrackTreeNode*>(allocate_ogl_texture_node_100063e0(
        tree_allocator_1018ee20 + 0x1c, nullptr, 0x1c, 1, ogl_node_label_1006a434));
    if (!node) {
        inserted = &tree.end;
        return output;
    }
    initialize_ogl_texture_node_10006410(node);
    const auto& incoming = *static_cast<const OglTrackTreeEntry*>(key_and_payload);
    node->entry = incoming;
    auto* parent = &tree.end;
    bool left = true;
    for (auto* next = tree.end.left; next;) {
        parent = next;
        left = incoming.key < reinterpret_cast<TrackTreeNode*>(next)->entry.key;
        next = left ? next->left : next->right;
    }
    node->link.parent = parent;
    (left ? parent->left : parent->right) = &node->link;
    node->link.color = 1;
    rebalance(&node->link, &tree.end);
    ++tree.count;
    tree.end.left->color = 0;
    inserted = &node->link;
    return output;
}

// 10042F30: free the subtree, without rewriting the caller's root slot.
void __fastcall clear_ogl_track_tree_10042f30(void* raw_tree, void*, void* root) {
    if (!root) return;
    auto* node = static_cast<Link*>(root);
    if (node->left) clear_ogl_track_tree_10042f30(raw_tree, nullptr, node->left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) clear_ogl_track_tree_10042f30(raw_tree, nullptr, right);
    node->right = nullptr;
    if (!(tree_guard_1018ee0d & 1u)) {
        register_allocator(tree_guard_1018ee0d);
        register_allocator(tree_guard_1018ee0d);
    }
    ogl_mem_free_10057d08(node);
    --static_cast<OglTrackTree*>(raw_tree)->count;
}

void __fastcall destroy_ogl_track_tree_10042b90(void* raw_tree) {
    auto& tree = *static_cast<OglTrackTree*>(raw_tree);
    clear_ogl_track_tree_10042f30(raw_tree, nullptr, tree.end.left);
    tree.end.left = nullptr;
}

// 1003DD90: owns reader and borrows both sections. The first current corner deliberately
// uses the previous section's fourth reciprocal, not its own w.
void* __fastcall construct_ogl_track_component_1003dd90(void* component, void*, void* reader,
    const void* previous_section, const void* current_section) {
    const auto* previous = reinterpret_cast<const float*>(offset(previous_section, 0x1e8));
    const auto* current = reinterpret_cast<const float*>(offset(current_section, 0x1e8));
    auto inverse = rounded_inverse(previous + 3);
    auto& bounds = *reinterpret_cast<ComponentBounds*>(static_cast<Field*>(component) + 0x38);
    ogl_frame_field<void*>(component, 0) = reader;
    ogl_frame_field<const void*>(component, 4) = current_section;
    ogl_frame_field<const void*>(component, 8) = previous_section;
    ogl_frame_field<std::uint8_t>(component, 0xc) = 1;
    ogl_frame_field<std::uint32_t>(component, 0x10) = 0;
    ogl_frame_field<std::uint32_t>(component, 0x1c) = 0;
    ogl_frame_field<std::uint32_t>(component, 0x20) = 0;
    bounds = {};
    ogl_frame_field<void*>(component, 0x30) = nullptr;
    ogl_frame_field<void*>(component, 0x34) = nullptr;
    accumulate_inline_corner(bounds, previous, inverse);
    for (std::size_t i = 4; i < 16; i += 4) {
        inverse = rounded_inverse(previous + i + 3);
        accumulate_inline_corner(bounds, previous + i, inverse);
    }
    accumulate_inline_corner(bounds, current, inverse);
    for (std::size_t i = 4; i < 16; i += 4)
        accumulate_point(bounds, project_call_corner(current + i));
    return component;
}

void __fastcall clear_ogl_track_component_1003e1d0(void* component) {
    release_ogl_object_100060a0(ogl_frame_field<void*>(component, 0));
    ogl_frame_field<void*>(component, 0) = nullptr;
    ogl_frame_field<void*>(component, 8) = nullptr;
    ogl_frame_field<void*>(component, 4) = nullptr;
    for (std::size_t i = 0x30; i <= 0x34; i += 4) {
        auto& slot = ogl_frame_field<void*>(component, i);
        if (auto* record = slot) {
            for (std::size_t j = 4; j <= 0xc; j += 4) {
                if (auto* allocation = ogl_frame_field<void*>(record, j)) ogl_mem_free_10057d08(allocation);
            }
            for (std::size_t j = 0x18; j <= 0x38; j += 4) {
                auto& allocation = ogl_frame_field<void*>(record, j);
                if (allocation) ogl_mem_free_10057d08(allocation);
                allocation = nullptr;
            }
            for (std::size_t j = 0; j <= 8; j += 4) ogl_frame_field<void*>(record, j) = nullptr;
            ogl_mem_free_10057d08(record);
        }
        slot = nullptr;
    }
}

Builder* __fastcall construct_ogl_track_section_builder_1003e290(Builder* builder, void*,
    void* context, void* archive, void* const* first, std::int32_t first_count,
    void* const* second, std::int32_t second_count) {
    builder->archive = archive;
    initialize_list(builder->sections, ogl_track_list_guard_1018eded, ogl_track_list_allocator_1018edf0);
    initialize_list(builder->components, ogl_track_list_guard_1018edee, ogl_track_list_allocator_1018ee00);
    auto& tree = builder->tree;
    tree.count = 0;
    initialize_ogl_texture_node_10006410(&tree.end);
    tree.end.parent = &tree.end;
    builder->cursor = &tree.end;
    builder->grouped = 0;
    builder->previous_section = &builder->sections.end;
    builder->current_section = &builder->sections.end;
    builder->context = context;

    bool complete = true;
    auto insert_all = [&tree, &complete](void* const* descriptors, std::int32_t count) {
        for (std::int32_t i = 0; i < count; ++i) {
            auto* descriptor = descriptors[i];
            OglTrackTreeEntry entry;
            store_interval_end(&entry, descriptor);
            entry.descriptor = descriptor;
            void* inserted;
            insert_ogl_track_tree_10042d00(&tree, nullptr, &inserted, &entry);
            if (inserted == &tree.end) complete = false;
        }
    };
    insert_all(first, first_count);
    insert_all(second, second_count);
    if (complete) {
        void* cursor;
        begin_ogl_texture_cache_10042cd0(&tree, nullptr, &cursor);
        builder->cursor = static_cast<Link*>(cursor);
    } else {
        destroy_ogl_track_tree_10042b90(&tree);
    }
    return builder;
}

std::uint32_t __fastcall build_ogl_track_section_1003e450(Builder* builder) {
    if (!build_initial_section(*builder)) return 0;
    while (build_next_section(*builder)) {
        if (!build_component(*builder)) {
            drain_list<free_component_payload, true>(builder->components);
            drain_list<ogl_mem_free_10057d08, true>(builder->sections);
            return 0;
        }
    }
    return 1;
}

std::uint32_t __fastcall count_ogl_track_sections_1003f060(const Builder* builder) {
    return builder->sections.count;
}

void** __fastcall first_ogl_track_section_1003f070(Builder* builder, void*, void** out) {
    *out = builder->sections.end.next;
    return out;
}

void** __fastcall end_ogl_track_sections_1003f080(Builder* builder, void*, void** out) {
    *out = &builder->sections.end;
    return out;
}

std::uint32_t __fastcall count_ogl_track_components_1003f090(const Builder* builder) {
    return builder->components.count;
}

void** __fastcall first_ogl_track_component_1003f0a0(Builder* builder, void*, void** out) {
    *out = builder->components.end.next;
    return out;
}

void** __fastcall end_ogl_track_components_1003f0b0(Builder* builder, void*, void** out) {
    *out = &builder->components.end;
    return out;
}

void discard_ogl_track_section_payloads(Builder* builder) {
    drain_list<free_component_payload, false>(builder->components);
    drain_list<ogl_mem_free_10057d08, false>(builder->sections);
}

void destroy_ogl_track_section_builder(Builder* builder) {
    destroy_ogl_track_tree_10042b90(&builder->tree);
    builder->tree.count = 0;
    drain_list<nullptr, true>(builder->components);
    drain_list<nullptr, true>(builder->sections);
}

} // namespace nr::graphics
