#include "../platform/msvc_alias.h"
#include "rendserv_descriptor_registry.h"
#include "../runtime/rts_startup.h"

#include <cstddef>
#include <cstring>
#include <new>

extern "C" {
void** __fastcall rendserv_segment_list_insert_10023690(void*, void*, void**, void* const*, void* const*);
void** __fastcall rendserv_segment_list_erase_100233d0(void*, void*, void**, void*);
void** __fastcall rendserv_segment_tree_begin_10023780(void*, void*, void**);
void** __fastcall rendserv_segment_tree_insert_10023810(void*, void*, void**, const void*);
void* __fastcall rendserv_segment_tree_initialize_10023c00(void*, void*);
void __fastcall rendserv_segment_tree_free_branch_10023c40(void*, void*, void*);
void* __fastcall rendserv_segment_tree_next_10016ea0(void*, void*);
void* __fastcall rendserv_segment_tree_previous_10023150(void*, void*);
void* __fastcall rendserv_segment_patch_construct_1001cf60(void*, void*, std::uint8_t, double, double,
    void*, void*, void*, void*, void*, double, double, bool);
void* __fastcall rendserv_segment_boundary_patch_construct_1001d750(void*, void*, std::uint8_t,
    void*, void*, void*, void*, void*);
void* __cdecl rendserv_init_segment_wall_1001fb80(void*, nr::graphics::RendservRefCounted*, void*, void*);
void __cdecl rendserv_destroy_segment_wall_1001fbf0(void*);
}

namespace nr::graphics {
extern "C" RendservRefCounted* __cdecl rendserv_compile_appearance_100150d0(void*);

namespace {
struct BankNode {
    void* previous;
    void* next;
    void* payload;
};

struct Bank {
    void* previous;
    void* next;
    int count;
    void* allocator_token;

    Bank() : previous(this), next(this), count(0), allocator_token(nullptr) {}
};

struct TreeHead {
    int color;
    void* parent;
    void* root;
    void* right;
};

struct Tree {
    int count;
    TreeHead end;
};

struct PartitionContext {
    void* segment;
    Bank patches;
    Bank walls;
    Tree sections;
    void* current;
    void* previous_patch;
    void* current_patch;
};

#pragma pack(push, 4)
struct SectionKey {
    double station;
    void* descriptor;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(SectionKey) == 0xc && offsetof(SectionKey, descriptor) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(BankNode) == 0xc && offsetof(BankNode, next) == 4 && offsetof(BankNode, payload) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(Bank) == 0x10 && offsetof(Bank, count) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(Tree) == 0x14 && offsetof(Tree, end) == 4 && offsetof(TreeHead, root) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(PartitionContext) == 0x44 && alignof(PartitionContext) == 4 &&
              offsetof(PartitionContext, patches) == 4 && offsetof(PartitionContext, walls) == 0x14 &&
              offsetof(PartitionContext, sections) == 0x24 && offsetof(PartitionContext, current) == 0x38 &&
              offsetof(PartitionContext, previous_patch) == 0x3c && offsetof(PartitionContext, current_patch) == 0x40), "");

constexpr std::size_t patch_size = 0x1a0;
constexpr std::size_t strip_size = 0x24;
constexpr std::size_t section_left = 0xc;
constexpr std::size_t section_right = 0x10;
constexpr std::size_t section_kind = 0x14;
constexpr std::size_t section_appearance = 0x1d;
constexpr std::size_t section_profile = 0x21;
constexpr std::size_t appearance_flags = 0x88;
constexpr std::uint32_t strip_mode = 0xc;

// Section subtypes share the first six virtual slots and both coordinates.
template<class T> T field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof(value));
    return value;
}

void set_appearance_flags(void* descriptor, std::uint32_t value) {
    std::memcpy(static_cast<std::byte*>(descriptor) + appearance_flags, &value, sizeof(value));
}

void* allocate(std::size_t bytes) {
    void* storage;
    if (static_cast<int>(::_memAlloc(&storage, bytes)) == 0) return nullptr;
    return storage;
}

void* section(void* node) { return field<void*>(node, 0x18); }

void* section_subtype(void* node, std::size_t index) {
    using Query = void* (__fastcall*)(void*);
    auto* descriptor = section(node);
    const auto* table = field<const Query*>(descriptor, 0);
    return table[index](descriptor);
}

void* boundary(void* node) { return section_subtype(node, 6); }
void* partition(void* node) { return section_subtype(node, 7); }
void* next(void* node) { return rendserv_segment_tree_next_10016ea0(node, nullptr); }
void* previous(void* node) { return rendserv_segment_tree_previous_10023150(node, nullptr); }

bool same_station(void* lhs, void* rhs) {
    const auto* first = section(lhs);
    const auto* second = section(rhs);
    return field<float>(first, section_left) == field<float>(second, section_left) &&
           field<float>(first, section_right) == field<float>(second, section_right);
}

void clear_sections(Tree& tree) {
    if (tree.end.root) rendserv_segment_tree_free_branch_10023c40(&tree, nullptr, tree.end.root);
    tree.end.root = nullptr;
}

bool add_sections(Tree& tree, void* const* array, int count) {
    bool success = true;
    for (int i = 0; i < count; ++i) {
        auto* descriptor = array[i];
        const auto station = static_cast<double>(static_cast<long double>(field<float>(descriptor, section_right)) +
                                                field<float>(descriptor, section_left));
        const SectionKey key{station, descriptor};
        void* inserted;
        rendserv_segment_tree_insert_10023810(&tree, nullptr, &inserted, &key);
        if (inserted == &tree.end) success = false;
    }
    return success;
}

void* insert(Bank& bank, void* before, void* payload) {
    void* inserted;
    rendserv_segment_list_insert_10023690(&bank, nullptr, &inserted, &before, &payload);
    return inserted;
}

bool add_patch(PartitionContext& state, void* patch) {
    if (!patch) return false;
    state.current_patch = insert(state.patches, state.patches.next, patch);
    if (state.current_patch != &state.patches) return true;
    ::_memFree(patch);
    return false;
}

void clear_bank(Bank& bank, bool release_payloads, bool strips) {
    void* node = bank.next;
    while (node != &bank) {
        if (release_payloads) {
            void* payload = static_cast<const BankNode*>(node)->payload;
            if (payload) {
                if (strips) rendserv_destroy_segment_wall_1001fbf0(payload);
                ::_memFree(payload);
            }
        }
        rendserv_segment_list_erase_100233d0(&bank, nullptr, &node, node);
    }
}

void clear_banks(PartitionContext& state, bool release_payloads) {
    clear_bank(state.walls, release_payloads, true);
    clear_bank(state.patches, release_payloads, false);
    state.previous_patch = &state.patches;
    state.current_patch = &state.patches;
}

// 10020470 selects the first partition. 10020500 advances past that station.
// If the new station starts with a boundary, select its last coincident record.
bool first_station(PartitionContext& state) {
    rendserv_segment_tree_begin_10023780(&state.sections, nullptr, &state.current);
    while (state.current != &state.sections.end && boundary(state.current)) state.current = next(state.current);
    return state.current != &state.sections.end;
}

bool next_station(PartitionContext& state) {
    const auto* end = &state.sections.end;
    auto* old = state.current;
    while (state.current != end && same_station(old, state.current)) state.current = next(state.current);
    void* last_boundary = nullptr;
    for (auto* node = state.current; node != end && same_station(node, state.current) && boundary(state.current);
         node = next(node)) {
        last_boundary = node;
    }
    if (last_boundary) state.current = last_boundary;
    return state.current != end;
}

using TreeStep = void* (*)(void*);

// 10020690 and 100205F0: prefer the closest boundary in the requested direction.
template<TreeStep preferred, TreeStep other>
void* find_boundary(PartitionContext& state) {
    const auto* end = &state.sections.end;
    for (auto* node = state.current; node != end; node = preferred(node)) {
        if (boundary(node)) return node;
    }
    for (auto* node = state.current; node != end; node = other(node)) {
        if (boundary(node)) return node;
    }
    return &state.sections.end;
}

// 10020810 and 10020730: if no partition exists in that direction, only accept
// a partition in the other direction when it has the same two coordinates.
template<TreeStep preferred, TreeStep other>
void* find_partition(PartitionContext& state) {
    const auto* end = &state.sections.end;
    auto* node = preferred(state.current);
    while (node != end && boundary(node)) node = preferred(node);
    if (node != end) return node;
    for (node = state.current; node != end && boundary(node) && same_station(node, state.current);
         node = other(node)) {}
    if (node != end && same_station(node, state.current)) return node;
    return &state.sections.end;
}

// 10020280 and 10020360 use the same patch constructor with different profiles.
template<bool initial>
void* make_partition_patch(PartitionContext& state, void* left_boundary, void* right_boundary,
                           void* left_partition) {
    auto* current_partition = partition(state.current);
    if (auto* storage = allocate(patch_size)) {
        auto* start = initial ? current_partition : left_partition;
        return rendserv_segment_patch_construct_1001cf60(storage, nullptr,
            field<std::uint8_t>(current_partition, section_kind), field<float>(current_partition, section_left),
            field<float>(current_partition, section_right), state.segment,
            field<void*>(start, section_profile),
            field<void*>(current_partition, section_profile), left_boundary, right_boundary, 0.0, 0.0, true);
    }
    return nullptr;
}

// 10020300 samples a boundary between the two neighboring partition profiles.
void* make_boundary_patch(PartitionContext& state, void* left_partition, void* right_partition) {
    auto* current_boundary = boundary(state.current);
    if (auto* storage = allocate(patch_size)) {
        return rendserv_segment_boundary_patch_construct_1001d750(storage, nullptr,
            field<std::uint8_t>(current_boundary, section_kind), current_boundary, state.segment,
            field<void*>(left_partition, section_profile), left_partition, right_partition);
    }
    return nullptr;
}

bool sample_first(PartitionContext& state) {
    if (!first_station(state)) return false;
    auto* left = find_boundary<previous, next>(state);
    auto* right = find_boundary<next, previous>(state);
    if (left == &state.sections.end || right == &state.sections.end) return false;
    auto* left_descriptor = boundary(left);
    auto* right_descriptor = boundary(right);
    return add_patch(state, make_partition_patch<true>(state, left_descriptor, right_descriptor, nullptr));
}

bool sample_next(PartitionContext& state) {
    if (!next_station(state)) return false;
    const auto* end = &state.sections.end;
    void* patch;
    if (boundary(state.current)) {
        auto* left = find_partition<previous, next>(state);
        auto* right = find_partition<next, previous>(state);
        if (left == end || right == end) return false;
        auto* right_descriptor = partition(right);
        auto* left_descriptor = partition(left);
        patch = make_boundary_patch(state, left_descriptor, right_descriptor);
    } else {
        auto* start = find_partition<previous, next>(state);
        auto* left = find_boundary<previous, next>(state);
        auto* right = find_boundary<next, previous>(state);
        if (start == end || left == end || right == end) return false;
        auto* start_descriptor = partition(start);
        auto* right_descriptor = boundary(right);
        auto* left_descriptor = boundary(left);
        patch = make_partition_patch<false>(state, left_descriptor, right_descriptor, start_descriptor);
    }
    if (!patch) return false;
    state.previous_patch = state.current_patch;
    return add_patch(state, patch);
}

void* strip_appearance(PartitionContext& state) {
    for (auto* node = previous(state.current); node != &state.sections.end; node = previous(node)) {
        if (partition(node) && !same_station(node, state.current)) {
            return field<void*>(partition(node), section_appearance);
        }
    }
    return nullptr;
}

bool emit_strip(PartitionContext& state) {
    auto* descriptor = strip_appearance(state);
    if (!descriptor) return false;
    set_appearance_flags(descriptor, field<std::uint32_t>(descriptor, appearance_flags) | strip_mode);
    auto* compiled = rendserv_compile_appearance_100150d0(descriptor);
    set_appearance_flags(descriptor, field<std::uint32_t>(descriptor, appearance_flags) & ~strip_mode);
    if (!compiled) return false;

    if (auto* storage = allocate(strip_size)) {
        auto* first = static_cast<const BankNode*>(state.previous_patch)->payload;
        auto* second = static_cast<const BankNode*>(state.current_patch)->payload;
        // The constructor returns its storage and takes the one owned material reference.
        auto* strip = rendserv_init_segment_wall_1001fb80(storage, compiled, first, second);
        if (insert(state.walls, &state.walls, strip) != &state.walls) return true;
        rendserv_destroy_segment_wall_1001fbf0(strip);
        ::_memFree(strip);
    } else {
        rendserv_ref_release_10005260(compiled);
    }
    return false;
}
} // namespace

extern "C" void* __fastcall rendserv_segment_partition_construct_1001fc90(void* storage, void*, void* segment,
    void* const* boundaries, int boundary_count, void* const* partitions, int partition_count) {
    auto& state = *::new (storage) PartitionContext;
    state.segment = segment;
    rendserv_segment_tree_initialize_10023c00(&state.sections, nullptr);
    state.previous_patch = &state.patches;
    state.current_patch = &state.patches;
    state.current = &state.sections.end;
    const bool have_boundaries = add_sections(state.sections, boundaries, boundary_count);
    const bool have_partitions = add_sections(state.sections, partitions, partition_count);
    if (have_boundaries && have_partitions) {
        rendserv_segment_tree_begin_10023780(&state.sections, nullptr, &state.current);
    } else {
        clear_sections(state.sections);
    }
    return storage;
}

extern "C" int __fastcall rendserv_segment_partition_build_1001fe40(void* storage) {
    auto& state = *static_cast<PartitionContext*>(storage);
    if (!sample_first(state)) return 0;
    while (sample_next(state)) {
        if (!emit_strip(state)) {
            clear_banks(state, true);
            return 0;
        }
    }
    // The stock driver treats any false result from the later sampler as end of sweep.
    return 1;
}

extern "C" void __cdecl rendserv_init_segment_partition_1001fc90(void* storage, void* segment,
    void* const* boundaries, int boundary_count, void* const* partitions, int partition_count) {
    rendserv_segment_partition_construct_1001fc90(storage, nullptr, segment, boundaries, boundary_count,
                                                  partitions, partition_count);
}

extern "C" bool __cdecl rendserv_build_segment_partition_1001fe40(void* storage) {
    return rendserv_segment_partition_build_1001fe40(storage) != 0;
}

extern "C" void __cdecl rendserv_cleanup_segment_partition(void* storage, bool release_payloads) {
    auto& state = *static_cast<PartitionContext*>(storage);
    if (release_payloads) {
        clear_banks(state, true);
        clear_sections(state.sections);
    } else {
        clear_sections(state.sections);
        clear_banks(state, false);
    }
    state.~PartitionContext();
}

extern "C" int __fastcall rendserv_segment_partition_count_patches_100208f0(const void* storage) {
    return static_cast<const PartitionContext*>(storage)->patches.count;
}

extern "C" const void** __fastcall rendserv_segment_partition_begin_patches_10020900(
    const void* storage, void*, const void** out) {
    *out = static_cast<const PartitionContext*>(storage)->patches.next;
    return out;
}

extern "C" const void** __fastcall rendserv_segment_partition_end_patches_10020910(
    const void* storage, void*, const void** out) {
    *out = &static_cast<const PartitionContext*>(storage)->patches;
    return out;
}

extern "C" int __fastcall rendserv_segment_partition_count_walls_10020920(const void* storage) {
    return static_cast<const PartitionContext*>(storage)->walls.count;
}

extern "C" const void** __fastcall rendserv_segment_partition_begin_walls_10020930(
    const void* storage, void*, const void** out) {
    *out = static_cast<const PartitionContext*>(storage)->walls.next;
    return out;
}

extern "C" const void** __fastcall rendserv_segment_partition_end_walls_10020940(
    const void* storage, void*, const void** out) {
    *out = &static_cast<const PartitionContext*>(storage)->walls;
    return out;
}

extern "C" int __cdecl rendserv_segment_partition_patch_count_100208f0(const void* storage) {
    return rendserv_segment_partition_count_patches_100208f0(storage);
}

extern "C" const void* __cdecl rendserv_segment_partition_patch_begin_10020900(const void* storage) {
    return static_cast<const PartitionContext*>(storage)->patches.next;
}

extern "C" const void* __cdecl rendserv_segment_partition_patch_end_10020910(const void* storage) {
    return &static_cast<const PartitionContext*>(storage)->patches;
}

extern "C" int __cdecl rendserv_segment_partition_wall_count_10020920(const void* storage) {
    return rendserv_segment_partition_count_walls_10020920(storage);
}

extern "C" const void* __cdecl rendserv_segment_partition_wall_begin_10020930(const void* storage) {
    return static_cast<const PartitionContext*>(storage)->walls.next;
}

extern "C" const void* __cdecl rendserv_segment_partition_wall_end_10020940(const void* storage) {
    return &static_cast<const PartitionContext*>(storage)->walls;
}
} // namespace nr::graphics
