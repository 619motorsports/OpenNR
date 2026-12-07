#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

std::int32_t __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
void __cdecl dxg_empty_exit_callback_10027a00();
void* __cdecl acquire_dxg_resource_reader_10007060(void*, std::uint32_t, std::uint32_t);
std::uint8_t __cdecl release_node_100073d0(void*);
void* __fastcall construct_dxg_track_component_10045c70(void*, void*, void*, void*, void*);
void __fastcall clear_component_10045ea0(void*);
void** __fastcall insert_dxg_track_event_1004a780(void*, void*, void**, const void*);
void __fastcall release_dxg_track_event_tree_1004a9b0(void*, void*, void*);

// Both providers construct a 0x249-byte sample in caller-allocated RTS storage.
void* __fastcall construct_dxg_track_transition_sample_10042490(
    void* storage, void* ignored_edx, std::uint8_t flags, void* current_start,
    const void* source, void* association, void* recipe, void* preceding_start,
    void* following_start, void* preceding_end, void* following_end);
void* __fastcall construct_dxg_track_boundary_sample_100427d0(
    void* storage, void* ignored_edx, std::uint8_t flags, double station, double width,
    const void* source, void* association, void* preceding_recipe, void* current_recipe,
    void* preceding_start, void* following_start, std::uint8_t has_overlap,
    void* overlap_start, void* extra_first, void* extra_second, void* extra_third, void* extra_fourth,
    std::uint32_t mode, std::uint32_t reserved);

namespace {

using Byte = std::uint8_t;
using Count = std::int32_t;
using Word = std::uint32_t;

struct ListLink {
    ListLink* previous;
    ListLink* next;
};

struct ListNode {
    ListLink link;
    void* payload;
};

struct List {
    ListLink sentinel;
    Count count;
    void* allocator;
};

struct TreeLink {
    Word red;
    TreeLink* parent;
    TreeLink* left;
    TreeLink* right;
};

#pragma pack(push, 4)
struct EventValue {
    double key;
    void* source;
};
#pragma pack(pop)

struct EventTree {
    Count count;
    TreeLink sentinel; // Left is the root; the parent points back to the sentinel.
};

#pragma pack(push, 1)
struct SectionBuilder {
    const void* source;
    List samples;
    List components;
    EventTree events;
    TreeLink* cursor;
    Byte has_overlap;
    ListLink* preceding_sample;
    ListLink* current_sample;
    void* association;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(ListNode) == 0x0c && offsetof(ListNode, payload) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(List) == 0x10 && offsetof(List, count) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(EventValue) == 0x0c && offsetof(EventValue, source) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(EventTree) == 0x14 && offsetof(EventTree, sentinel) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(SectionBuilder) == 0x49 && offsetof(SectionBuilder, samples) == 0x04 &&
              offsetof(SectionBuilder, components) == 0x14 && offsetof(SectionBuilder, events) == 0x24 &&
              offsetof(SectionBuilder, cursor) == 0x38 && offsetof(SectionBuilder, has_overlap) == 0x3c &&
              offsetof(SectionBuilder, preceding_sample) == 0x3d &&
              offsetof(SectionBuilder, current_sample) == 0x41 && offsetof(SectionBuilder, association) == 0x45), "");

Byte sample_allocator_guard_100dc18d;
Byte component_allocator_guard_100dc18e;
alignas(void*) Byte sample_allocator_100dc190[0x10];
alignas(void*) Byte component_allocator_100dc1a0[0x0c];

void register_allocator(Byte& guard) {
    if (!(guard & 1)) {
        guard |= 1;
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
    }
}

template<class T>
T read_field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

template<class T>
void write_field(void* object, std::size_t offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}

void* allocate(std::size_t size) {
    void* storage = nullptr;
    return _memAlloc(&storage, static_cast<unsigned long>(size)) ? storage : nullptr;
}

void* payload(ListLink* link) { return reinterpret_cast<ListNode*>(link)->payload; }

// 1005F870 / 10007700 + 1005FBD0: the two list types use the same RTS node allocation.
ListLink* insert_before(List& list, ListLink* position, void* value) {
    auto* const storage = allocate(sizeof(ListNode));
    if (!storage) return &list.sentinel;
    auto* const node = ::new (storage) ListNode{{position->previous, position}, value};
    position->previous->next = &node->link;
    position->previous = &node->link;
    ++list.count;
    return &node->link;
}

void clear_failed_list(List& list, bool components) {
    for (auto* link = list.sentinel.next; link != &list.sentinel;) {
        if (auto* const value = payload(link)) {
            if (components) clear_component_10045ea0(value);
            _memFree(value);
        }
        auto* const next = link->next;
        link->previous->next = next;
        next->previous = link->previous;
        link->next = link->previous = nullptr;
        _memFree(link);
        --list.count;
        link = next;
    }
}

TreeLink* first_event(EventTree& tree) {
    auto* node = tree.sentinel.left;
    if (!node) return &tree.sentinel;
    while (node->left) node = node->left;
    return node;
}

// 1004A650 / 10007440.
enum class Direction { backward, forward };

TreeLink* neighbor(TreeLink* node, Direction direction) {
    const auto branch = direction == Direction::forward ? &TreeLink::right : &TreeLink::left;
    const auto opposite = direction == Direction::forward ? &TreeLink::left : &TreeLink::right;
    if (auto* child = node->*branch) {
        while (child->*opposite) child = child->*opposite;
        return child;
    }
    auto* parent = node->parent;
    while (node == parent->*branch) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

void* event_source(const TreeLink* event) { return read_field<void*>(event, 0x18); }

void* event_accessor(const TreeLink* event, unsigned slot) {
    using Accessor = void* (__fastcall*)(void*);
    auto* const source = event_source(event);
    return read_field<const Accessor*>(source, 0)[slot](source);
}

void* start_source(const TreeLink* event) { return event_accessor(event, 6); }
void* end_source(const TreeLink* event) { return event_accessor(event, 7); }

bool same_span(const TreeLink* first, const TreeLink* second) {
    const auto* const a = event_source(first);
    const auto* const b = event_source(second);
    return read_field<float>(a, 0x0c) == read_field<float>(b, 0x0c) &&
           read_field<float>(a, 0x10) == read_field<float>(b, 0x10);
}

// 100469A0 / 10046A80: prefer a start on the selected side, falling back to the other side.
TreeLink* nearest_start(SectionBuilder& builder, Direction preferred) {
    auto* const end = &builder.events.sentinel;
    const auto search = [&](Direction direction) {
        auto* node = builder.cursor;
        if (start_source(node)) node = neighbor(node, direction);
        while (node != end && !start_source(node)) node = neighbor(node, direction);
        return node;
    };
    if (auto* const node = search(preferred); node != end) return node;
    return search(preferred == Direction::forward ? Direction::backward : Direction::forward);
}

// 10046B60 / 10046C40: on the other side, only ends of the current span qualify.
TreeLink* nearest_end(SectionBuilder& builder, Direction preferred) {
    auto* const end = &builder.events.sentinel;
    auto* node = neighbor(builder.cursor, preferred);
    while (node != end && start_source(node)) node = neighbor(node, preferred);
    if (node != end) return node;

    const auto opposite = preferred == Direction::forward ? Direction::backward : Direction::forward;
    node = builder.cursor;
    while (node != end && start_source(node) && same_span(node, builder.cursor))
        node = neighbor(node, opposite);
    return node != end && same_span(node, builder.cursor) ? node : end;
}

// 10046820: start at the minimum key, then skip starts to find the initial cap.
bool seek_first_end(SectionBuilder& builder) {
    auto* const end = &builder.events.sentinel;
    builder.cursor = first_event(builder.events);
    while (builder.cursor != end && start_source(builder.cursor))
        builder.cursor = neighbor(builder.cursor, Direction::forward);
    return builder.cursor != end;
}

// 100468B0: advance past the last span, then prefer the last coincident start.
bool seek_next_span(SectionBuilder& builder) {
    auto* const end = &builder.events.sentinel;
    auto* const previous = builder.cursor;
    while (builder.cursor != end && same_span(previous, builder.cursor))
        builder.cursor = neighbor(builder.cursor, Direction::forward);

    builder.has_overlap = 0;
    if (builder.cursor == end) return false;
    auto* last_start = end;
    for (auto* candidate = builder.cursor;
         candidate != end && same_span(candidate, builder.cursor) && start_source(builder.cursor);
         candidate = neighbor(candidate, Direction::forward)) {
        last_start = candidate;
    }
    if (last_start != end) {
        builder.has_overlap = 1;
        builder.cursor = last_start;
    }
    return true;
}

// 10046610 / 10046700: both end-sample paths share the boundary provider.
void* make_boundary_sample(SectionBuilder& builder, void* preceding_start, void* following_start,
                           void* preceding_end, Byte overlap, void* overlap_start, bool initial) {
    auto* const current_end = end_source(builder.cursor);
    auto* const storage = allocate(0x249);
    if (!storage) return nullptr;
    auto* const current_recipe = read_field<void*>(current_end, 0x21);
    auto* const preceding_recipe = initial ? current_recipe : read_field<void*>(preceding_end, 0x21);
    return construct_dxg_track_boundary_sample_100427d0(
        storage, nullptr, read_field<Byte>(current_end, 0x14), read_field<float>(current_end, 0x0c),
        read_field<float>(current_end, 0x10), builder.source, builder.association, preceding_recipe,
        current_recipe, preceding_start, following_start, overlap, overlap_start,
        nullptr, nullptr, nullptr, nullptr, 1, 0);
}

// 10046690.
void* make_transition_sample(SectionBuilder& builder, void* preceding_start, void* following_start,
                             void* preceding_end, void* following_end) {
    auto* const current_start = start_source(builder.cursor);
    auto* const storage = allocate(0x249);
    if (!storage) return nullptr;
    return construct_dxg_track_transition_sample_10042490(
        storage, nullptr, read_field<Byte>(current_start, 0x14), current_start, builder.source,
        builder.association, read_field<void*>(preceding_end, 0x21), preceding_start, following_start,
        preceding_end, following_end);
}

// 10046220.
bool append_initial_sample(SectionBuilder& builder) {
    if (!seek_first_end(builder)) return false;
    auto* const preceding = nearest_start(builder, Direction::backward);
    auto* const following = nearest_start(builder, Direction::forward);
    auto* const end = &builder.events.sentinel;
    if (preceding == end || following == end) return false;
    auto* const preceding_start = start_source(preceding);
    auto* const following_start = start_source(following);
    auto* const sample = make_boundary_sample(builder, preceding_start, following_start, nullptr, 0, nullptr, true);
    if (!sample) return false;
    builder.current_sample = insert_before(builder.samples, builder.samples.sentinel.next, sample);
    if (builder.current_sample != &builder.samples.sentinel) return true;
    _memFree(sample);
    return false;
}

// 100462E0. A false result terminates sampling; only the component step is fatal after the initial sample.
bool append_next_sample(SectionBuilder& builder) {
    if (!seek_next_span(builder)) return false;
    auto* const end = &builder.events.sentinel;
    void* sample;
    if (start_source(builder.cursor)) {
        auto* const preceding_end = nearest_end(builder, Direction::backward);
        auto* const following_end = nearest_end(builder, Direction::forward);
        auto* const preceding_start = nearest_start(builder, Direction::backward);
        auto* const following_start = nearest_start(builder, Direction::forward);
        if (preceding_end == end || following_end == end || preceding_start == end || following_start == end)
            return false;
        auto* const following_end_source = end_source(following_end);
        auto* const preceding_end_source = end_source(preceding_end);
        auto* const following_start_source = start_source(following_start);
        auto* const preceding_start_source = start_source(preceding_start);
        sample = make_transition_sample(builder, preceding_start_source, following_start_source,
                                        preceding_end_source, following_end_source);
    } else {
        auto* const preceding_end = nearest_end(builder, Direction::backward);
        auto* const preceding_start = nearest_start(builder, Direction::backward);
        auto* const following_start = nearest_start(builder, Direction::forward);
        if (preceding_end == end || preceding_start == end || following_start == end) return false;
        void* overlap_start = nullptr;
        if (builder.has_overlap) {
            auto* const saved = builder.cursor;
            builder.cursor = preceding_start;
            auto* const overlap = nearest_start(builder, Direction::backward);
            builder.cursor = saved;
            if (overlap != end) overlap_start = start_source(overlap);
        }
        auto* const preceding_end_source = end_source(preceding_end);
        auto* const following_start_source = start_source(following_start);
        auto* const preceding_start_source = start_source(preceding_start);
        sample = make_boundary_sample(builder, preceding_start_source, following_start_source,
                                      preceding_end_source, builder.has_overlap, overlap_start, false);
    }
    if (!sample) return false;
    builder.preceding_sample = builder.current_sample;
    builder.current_sample = insert_before(builder.samples, builder.samples.sentinel.next, sample);
    if (builder.current_sample != &builder.samples.sentinel) return true;
    _memFree(sample);
    return false;
}

// 10046790: look backward for the first end from a different span.
void* select_material(SectionBuilder& builder) {
    auto* const end = &builder.events.sentinel;
    auto* node = neighbor(builder.cursor, Direction::backward);
    while ((node != end && !end_source(node)) || same_span(node, builder.cursor))
        node = neighbor(node, Direction::backward);
    return node != end ? read_field<void*>(end_source(node), 0x1d) : nullptr;
}

// 100464F0.
bool append_component(SectionBuilder& builder) {
    auto* const material = select_material(builder);
    if (!material) return false;
    write_field(material, 0x88, read_field<Word>(material, 0x88) | 0x0cu);
    auto* const reader = acquire_dxg_resource_reader_10007060(material, 1, 0);
    write_field(material, 0x88, read_field<Word>(material, 0x88) & ~0x0cu);
    if (reader) {
        if (auto* const storage = allocate(0x54)) {
            if (auto* const component = construct_dxg_track_component_10045c70(
                    storage, nullptr, reader, payload(builder.preceding_sample), payload(builder.current_sample))) {
                auto& list = builder.components;
                if (insert_before(list, &list.sentinel, component) != &list.sentinel) return true;
                clear_component_10045ea0(component);
                _memFree(component);
            }
        }
    }
    release_node_100073d0(reader);
    return false;
}

} // namespace

void* __cdecl dxg_track_sample_list_allocator_100dc190() {
    register_allocator(sample_allocator_guard_100dc18d);
    return sample_allocator_100dc190;
}

void* __cdecl dxg_track_component_list_allocator_100dc1a0() {
    register_allocator(component_allocator_guard_100dc18e);
    return component_allocator_100dc1a0;
}

// 10045F50. The compiler supplies storage and owns tree/list teardown after build.
void* __fastcall construct_dxg_track_sections_10045f50(void* storage, void*, void* association,
                                                      const void* source, void** first, Count first_count,
                                                      void** second, Count second_count) {
    auto& builder = *::new (storage) SectionBuilder;
    builder.source = source;
    const auto initialize_list = [](List& list, void* (__cdecl* allocator)()) {
        list.sentinel.previous = list.sentinel.next = &list.sentinel;
        list.count = 0;
        list.allocator = allocator();
    };
    initialize_list(builder.samples, dxg_track_sample_list_allocator_100dc190);
    initialize_list(builder.components, dxg_track_component_list_allocator_100dc1a0);
    auto& tree = builder.events;
    tree.count = 0;
    tree.sentinel = {0, &tree.sentinel, nullptr, nullptr};
    builder.cursor = &tree.sentinel;
    builder.has_overlap = 0;
    builder.preceding_sample = builder.current_sample = &builder.samples.sentinel;
    builder.association = association;

    bool inserted_all = true;
    const auto insert = [&](void** events, Count count) {
        for (Count i = 0; i < count; ++i) {
            auto* const event = events[i];
            const EventValue value{static_cast<double>(read_field<float>(event, 0x10)) +
                                   read_field<float>(event, 0x0c), event};
            void* result;
            insert_dxg_track_event_1004a780(&tree, nullptr, &result, &value);
            if (result == &tree.sentinel) inserted_all = false;
        }
    };
    insert(first, first_count);
    insert(second, second_count);
    if (inserted_all) {
        builder.cursor = first_event(tree);
    } else {
        release_dxg_track_event_tree_1004a9b0(&tree, nullptr, tree.sentinel.left);
        tree.sentinel.left = nullptr;
    }
    return &builder;
}

// 10046110.
std::uint32_t __fastcall build_dxg_track_sections_10046110(void* storage) {
    auto& builder = *static_cast<SectionBuilder*>(storage);
    if (!append_initial_sample(builder)) return 0;
    while (append_next_sample(builder)) {
        if (append_component(builder)) continue;
        clear_failed_list(builder.components, true);
        clear_failed_list(builder.samples, false);
        return 0;
    }
    return 1;
}

} // namespace nr::graphics
