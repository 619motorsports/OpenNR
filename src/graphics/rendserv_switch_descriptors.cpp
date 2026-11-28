#include "rendserv_descriptor_registry.h"
#include "rendserv_renderer_state.h"
#include "../core/x87_trig.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Byte = std::uint8_t;
using Child = RendservRefCounted*;
using Table = const void* const*;
using ExitCallback = void (__cdecl*)();
} // namespace

extern "C" {
extern void* volatile rendserv_active_scene_bundle_10042ad4;
extern void* volatile rendserv_scene_names_10042ad8;
extern void* volatile rendserv_scene_camera_view_10042dc4;
extern void* volatile rendserv_scene_preview_scratch_10042dcc;
void* __cdecl rendserv_scene_auxiliary_source_10042dbc();
void* __fastcall rendserv_find_scene_name_10012fe0(void*, void*, const char*);
Word __fastcall rendserv_publish_scene_name_10012f70(void*, void*, const char*, void*);
void __fastcall rendserv_copy_archive_bounds_10013710(void*, void*, const void*);
void __fastcall rendserv_derive_bounds_10013bb0(void*, void*, Child const*, Count);
bool __fastcall rendserv_cull_bounds_100244d0(void*, void*, const void*, Byte*);
void __fastcall rendserv_control_retain_secondary_10014280(void*);
bool __fastcall rendserv_control_release_secondary_10014290(void*);
Child __cdecl rendserv_allocate_material_ref_1000f440(const void*, Word, Child, Child);
ExitCallback __cdecl rendserv_append_exit_10029169(ExitCallback);
}

namespace {
struct Bounds {
    float ends[6];
    Byte valid;
    std::byte padding[3];
};

struct SwitchRoot {
    RendservRefCounted ref;
    Table volatile archive;
    Word flags;
    Bounds bounds;
};

#pragma pack(push, 1)
struct LodDescriptor {
    std::byte prefix[0x0c];
    double bounds[6];
    Count count;
    const double* edges;
    void* const* children;
    double point[3];
    Byte alternate_scale;
};

struct StateDescriptor {
    std::byte prefix[0x0c];
    double bounds[6];
    Byte unused_3c;
    const char* state;
    Count count;
    double period;
    const double* edges;
    void* const* children;
};

struct CompiledLodSwitch {
    SwitchRoot root;
    float point[3];
    Count count;
    float* edges;
    Child* children;
    Byte alternate_scale;
};
#pragma pack(pop)

struct CompiledStateSwitch {
    SwitchRoot root;
    RendservControlService* state;
    float period;
    Count count;
    float* edges;
    Child* children;
};

struct SwitchCache {
    Table volatile table;
    volatile float weights[16];
    volatile Word depth;
};

static_assert(sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18);
static_assert(sizeof(SwitchRoot) == 0x2c && offsetof(SwitchRoot, archive) == 8 &&
              offsetof(SwitchRoot, flags) == 0x0c && offsetof(SwitchRoot, bounds) == 0x10);
static_assert(sizeof(LodDescriptor) == 0x61 && offsetof(LodDescriptor, count) == 0x3c &&
              offsetof(LodDescriptor, edges) == 0x40 && offsetof(LodDescriptor, children) == 0x44 &&
              offsetof(LodDescriptor, point) == 0x48 && offsetof(LodDescriptor, alternate_scale) == 0x60);
static_assert(sizeof(StateDescriptor) == 0x55 && offsetof(StateDescriptor, state) == 0x3d &&
              offsetof(StateDescriptor, count) == 0x41 && offsetof(StateDescriptor, period) == 0x45 &&
              offsetof(StateDescriptor, edges) == 0x4d && offsetof(StateDescriptor, children) == 0x51);
static_assert(sizeof(CompiledLodSwitch) == 0x45 && offsetof(CompiledLodSwitch, point) == 0x2c &&
              offsetof(CompiledLodSwitch, count) == 0x38 && offsetof(CompiledLodSwitch, edges) == 0x3c &&
              offsetof(CompiledLodSwitch, children) == 0x40 && offsetof(CompiledLodSwitch, alternate_scale) == 0x44);
static_assert(sizeof(CompiledStateSwitch) == 0x40 && offsetof(CompiledStateSwitch, state) == 0x2c &&
              offsetof(CompiledStateSwitch, period) == 0x30 && offsetof(CompiledStateSwitch, count) == 0x34 &&
              offsetof(CompiledStateSwitch, edges) == 0x38 && offsetof(CompiledStateSwitch, children) == 0x3c);
static_assert(sizeof(SwitchCache) == 0x48 && offsetof(SwitchCache, weights) == 4 &&
              offsetof(SwitchCache, depth) == 0x44);

RendservDescriptorRegistration lod_descriptor_10042a58;
RendservDescriptorRegistration state_descriptor_10042a4c;
SwitchCache lod_cache_100429d8;
SwitchCache state_cache_10042a70;
volatile Byte exit_guard_100429b8;

extern const void* const lod_tables_10034c90[10];
extern const void* const state_tables_10034cbc[10];
extern const void* const cache_table_10034bc8[1];

using nr2003::core::binding_store_float;

constexpr std::uint16_t less = 0x0100;
constexpr std::uint16_t unordered = 0x4500;
constexpr std::uint16_t equal = 0x4000;

// The native branches distinguish unordered from both less and greater.
template<class Right>
std::uint16_t compare_x87(long double left, Right right) {
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status)
                     : "t"(left), "u"(static_cast<long double>(right)) : "st", "st(1)");
    return status & unordered;
}

void* allocate(Word bytes) {
    void* storage = nullptr;
    return static_cast<int>(::_memAlloc(&storage, bytes)) != 0 ? storage : nullptr;
}

void free_if_present(void* address) {
    if (address) ::_memFree(address);
}

void install_tables(SwitchRoot& root, Table archive) {
    root.ref.table = archive + 2;
    root.archive = archive;
}

template<class Node>
Node* allocate_switch(Table archive) {
    auto* const storage = allocate(sizeof(Node));
    if (!storage) return nullptr;
    auto* const node = ::new (storage) Node;
    node->root.ref.references = 1;
    node->root.flags = 0;
    for (auto& axis : node->root.bounds.ends) axis = 0.0f;
    node->root.bounds.valid = 0;
    node->count = 0;
    node->edges = nullptr;
    node->children = nullptr;
    install_tables(node->root, archive);
    return node;
}

template<class T>
T read_field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}

template<class Result, class... Args>
Result call_slot(void* receiver, unsigned slot, Args... args) {
    const auto table = *static_cast<Table volatile*>(receiver);
    using Method = Result (__thiscall*)(void*, Args...);
    return reinterpret_cast<Method>(const_cast<void*>(table[slot]))(receiver, args...);
}

template<class Node>
void release_arrays(Node& node) {
    for (Count i = 0; i < node.count; ++i) rendserv_ref_release_10005260(node.children[i]);
    free_if_present(node.children);
    free_if_present(node.edges);
}

template<class Node>
void clear_arrays(Node& node) {
    node.children = nullptr;
    node.edges = nullptr;
    node.count = 0;
    node.root.ref.table = rendserv_control_table_10034a00;
}

CompiledLodSwitch* __fastcall delete_lod_10014300(CompiledLodSwitch* node, void*, Word flags) {
    install_tables(node->root, lod_tables_10034c90);
    release_arrays(*node);
    clear_arrays(*node);
    if (flags & 1u) ::_memFree(node);
    return node;
}

CompiledStateSwitch* __fastcall delete_state_10014340(CompiledStateSwitch* node, void*, Word flags) {
    install_tables(node->root, state_tables_10034cbc);
    rendserv_ref_release_10005260(node->state ? &node->state->root : nullptr);
    release_arrays(*node);
    node->state = nullptr;
    clear_arrays(*node);
    if (flags & 1u) ::_memFree(node);
    return node;
}

template<class Node, class Input>
bool compile_children(Node& node, const Input& input) {
    for (Count i = 0; i < input.count; ++i) {
        auto* const child = rendserv_compile_descriptor_10005130(input.children[i]);
        if (!child) return false;
        node.root.flags |= read_field<Word>(child, 0x0c);
        binding_store_float(&node.edges[node.count], input.edges[i]);
        node.children[node.count++] = child;
    }
    return true;
}

void sort_switch_children(float* edges, Child* children, Count count) {
    for (Count end = count - 1; end > 0; --end) {
        bool changed = false;
        for (Count i = 0; i < end; ++i) {
            if (compare_x87(edges[i], edges[i + 1]) != 0) continue;
            const auto edge = edges[i];
            const auto child = children[i];
            edges[i] = edges[i + 1];
            binding_store_float(&edges[i + 1], edge);
            children[i] = children[i + 1];
            children[i + 1] = child;
            changed = true;
        }
        if (!changed) break;
    }
}

template<class Node>
void set_bounds(Node& node, const void* bounds) {
    rendserv_copy_archive_bounds_10013710(&node.root.bounds, nullptr, bounds);
    if (!node.root.bounds.valid)
        rendserv_derive_bounds_10013bb0(&node, nullptr, node.children, node.count);
}

bool same_ascii_name(const char* value, const char* lower) {
    for (; *lower; ++lower) {
        auto byte = static_cast<unsigned char>(*value++);
        if (byte >= 'A' && byte <= 'Z') byte += 'a' - 'A';
        if (byte != static_cast<unsigned char>(*lower)) return false;
    }
    return *value == '\0';
}

RendservControlService* new_named_state() {
    auto* const storage = allocate(sizeof(RendservControlService));
    if (!storage) return nullptr;
    auto* const state = ::new (storage) RendservControlService;
    state->root.references = 1;
    state->word_0c = 0;
    rendserv_control_embedded_init_1000f810(&state->embedded);
    state->inner.references = 1;
    state->rate.word_04 = 0;
    state->rate.word_08 = 0;
    state->root.table = rendserv_control_table_10034e08;
    state->secondary_table = rendserv_control_table_10034e00;
    state->inner.table = rendserv_control_table_10034dfc;
    state->rate.table = rendserv_control_table_10034df4;
    return state;
}
} // namespace

// Return an owned reference. The selected scene name tree stores a borrowed inner view.
extern "C" RendservControlService* __cdecl rendserv_acquire_state_variable_10013a60(const char* name) {
    if (auto* const inner = rendserv_find_scene_name_10012fe0(rendserv_active_scene_bundle_10042ad4,
                                                           nullptr, name)) {
        if (read_field<Word>(inner, 4) != 1) return nullptr;
        auto* const state = reinterpret_cast<RendservControlService*>(
            static_cast<std::byte*>(inner) - offsetof(RendservControlService, inner));
        rendserv_ref_retain_10005290(&state->root);
        return state;
    }

    RendservControlService* volatile* builtin = nullptr;
    if (same_ascii_name(name, "hour")) builtin = &rendserv_control_service_10042adc;
    else if (same_ascii_name(name, "minute")) builtin = &rendserv_control_service_10042ae0;
    else if (same_ascii_name(name, "second")) builtin = &rendserv_control_service_10042ae4;
    if (builtin) {
        rendserv_ref_retain_10005290(&(*builtin)->root);
        return *builtin;
    }

    if (!rendserv_scene_names_10042ad8) return nullptr;
    auto* const state = new_named_state();
    if (!state) return nullptr;
    if (rendserv_publish_scene_name_10012f70(rendserv_active_scene_bundle_10042ad4, nullptr,
                                            name, &state->inner) == 1) return state;
    rendserv_ref_release_10005260(&state->root);
    return nullptr;
}

namespace {
bool valid_child_count(Count count) {
    constexpr Word max_edges = static_cast<Word>(-1) / sizeof(float);
    return count > 0 && static_cast<Word>(count) < max_edges;
}

Child __cdecl compile_lod_switch_10011720(void* descriptor) {
    const auto& input = *static_cast<const LodDescriptor*>(descriptor);
    const auto count = input.count;
    if (!valid_child_count(count)) return nullptr;
    auto* const node = allocate_switch<CompiledLodSwitch>(lod_tables_10034c90);
    if (!node) return nullptr;
    node->alternate_scale = input.alternate_scale;
    node->children = static_cast<Child*>(allocate(static_cast<Word>(count) * sizeof(Child)));
    node->edges = static_cast<float*>(allocate((static_cast<Word>(count) + 1) * sizeof(float)));
    for (unsigned i = 0; i != 3; ++i) binding_store_float(&node->point[i], input.point[i]);
    if (node->children && node->edges && compile_children(*node, input)) {
        sort_switch_children(node->edges, node->children, node->count);
        set_bounds(*node, input.bounds);
        return &node->root.ref;
    }
    rendserv_ref_release_10005260(&node->root.ref);
    return nullptr;
}

Child __cdecl compile_state_switch_10011cd0(void* descriptor) {
    const auto& input = *static_cast<const StateDescriptor*>(descriptor);
    const auto count = input.count;
    if (!valid_child_count(count)) return nullptr;
    auto* const state = rendserv_acquire_state_variable_10013a60(input.state);
    if (!state) return nullptr;
    auto* const node = allocate_switch<CompiledStateSwitch>(state_tables_10034cbc);
    if (!node) {
        rendserv_ref_release_10005260(&state->root);
        return nullptr;
    }
    binding_store_float(&node->period, input.period);
    node->state = state;
    node->children = static_cast<Child*>(allocate(static_cast<Word>(count) * sizeof(Child)));
    node->edges = static_cast<float*>(allocate((static_cast<Word>(count) + 1) * sizeof(float)));
    if (node->children && node->edges) {
        const bool compiled = compile_children(*node, input);
        binding_store_float(&node->edges[count], input.edges[count]);
        if (compiled) {
            sort_switch_children(node->edges, node->children, node->count);
            // The final edge has no child. Reject an edge that native sorting would move out of its slot.
            if (compare_x87(node->edges[count - 1], node->edges[count]) != 0) {
                set_bounds(*node, input.bounds);
                return &node->root.ref;
            }
        }
    }
    rendserv_ref_release_10005260(&node->root.ref);
    return nullptr;
}

bool is_material_ref(Child child) {
    return same_ascii_name(call_slot<const char*>(child, 0), "compiledmaterialref");
}

template<class Node>
Child __fastcall finalize_switch(Node* node) {
    for (Count i = 0; i < node->count; ++i) {
        auto& child = node->children[i];
        if (!child) continue;
        child = call_slot<Child>(child, 2);
        if (!child) {
            rendserv_ref_release_10005260(&node->root.ref);
            return nullptr;
        }
    }

    Child material = nullptr;
    for (Count i = 0; i < node->count; ++i) {
        auto* const child = node->children[i];
        if (!child) continue;
        if (!is_material_ref(child)) return &node->root.ref;
        const auto candidate = read_field<Child>(child, 0x2c);
        if (material && material != candidate) return &node->root.ref;
        material = candidate;
    }
    if (!material) return &node->root.ref;
    auto* const wrapper = rendserv_allocate_material_ref_1000f440(
        &node->root.bounds, node->root.flags, material, &node->root.ref);
    if (!wrapper) return &node->root.ref;

    for (Count i = 0; i < node->count; ++i) {
        auto* const child = node->children[i];
        if (!child || !is_material_ref(child)) continue;
        auto* const source = read_field<Child>(child, 0x30);
        node->children[i] = source;
        call_slot<void>(reinterpret_cast<std::byte*>(source) + 8, 0);
        rendserv_ref_release_10005260(child);
    }
    return wrapper;
}

SwitchCache* __fastcall delete_cache_10014080(SwitchCache* cache, void*, Word flags) {
    cache->table = cache_table_10034bc8;
    if (flags & 1u) ::_memFree(cache);
    return cache;
}

const void* const cache_table_10034bc8[]{reinterpret_cast<const void*>(delete_cache_10014080)};

template<SwitchCache& Cache, Byte Bit>
void __cdecl drop_cache() {
    const auto guard = exit_guard_100429b8;
    if (guard & Bit) return;
    Cache.table = cache_table_10034bc8;
    exit_guard_100429b8 = static_cast<Byte>(guard | Bit);
}

template<SwitchCache& Cache, Byte Bit>
void initialize_cache() {
    Cache.depth = 0;
    Cache.table = cache_table_10034bc8;
    rendserv_append_exit_10029169(drop_cache<Cache, Bit>);
}

void push_weight(SwitchCache& cache, long double weight) {
    const Word depth = cache.depth;
    binding_store_float(const_cast<float*>(&cache.weights[depth]), weight);
    cache.depth = depth + 1;
}

void finish_draw(SwitchCache& cache, Byte saved) {
    cache.depth = cache.depth - 1;
    auto* const scratch = static_cast<std::byte*>(rendserv_scene_preview_scratch_10042dcc);
    *reinterpret_cast<volatile Byte*>(scratch + 0x20b0) = saved;
}

// 10024220. This projection uses the current record, not the descriptor bounds.
long double project_lod_point(void* scratch, const float* point) {
    const auto* const record = read_field<const void*>(scratch, 0x2032);
    const auto z = static_cast<long double>(read_field<float>(record, 0x08)) * point[2];
    const auto y = static_cast<long double>(read_field<float>(record, 0x04)) * point[1];
    const auto x = static_cast<long double>(read_field<float>(record, 0x00)) * point[0];
    return ((z + y) + x) + read_field<float>(record, 0x24);
}

Count select_lod_100118e0(CompiledLodSwitch& node, float distance) {
    Count index = 0;
    while (index + 1 < node.count && compare_x87(distance, node.edges[index + 1]) == 0) ++index;
    binding_store_float(&node.edges[node.count], call_slot<long double>(rendserv_scene_camera_view_10042dc4, 10));

    constexpr float minimum_span = __builtin_bit_cast(float, Word{0x2edbe6ff});
    const auto span = static_cast<long double>(node.edges[index + 1]) - node.edges[index];
    long double weight = 1.0L;
    if (compare_x87(span, minimum_span) == 0) {
        weight = (static_cast<long double>(distance) - node.edges[index]) / span;
        if (compare_x87(weight, 0.0f) == less) weight = 0.0L;
        else if (compare_x87(weight, 1.0f) == 0) weight = 1.0L;
    }
    push_weight(lod_cache_100429d8, weight);

    auto limit = [] { return call_slot<Count>(rendserv_active_renderer_10042244, 0x154 / sizeof(void*)); };
    return limit() < node.count && index < limit() ? limit() : index;
}

// 10029B24. The clock and period enter as binary32; FPREM can take several steps.
long double state_remainder(float clock, float period) {
    long double result;
    __asm__ volatile("1: fprem; fstsw %%ax; testw $0x0400, %%ax; jnz 1b; fstp %%st(1)"
                     : "=t"(result) : "0"(static_cast<long double>(clock)), "u"(static_cast<long double>(period))
                     : "ax", "cc", "st(1)");
    return result;
}

Count select_state_10011ec0(CompiledStateSwitch& node) {
    auto value = __builtin_bit_cast(float, static_cast<Word>(node.state->rate.word_04));
    if (compare_x87(node.period, 0.0f) != equal)
        binding_store_float(&value, state_remainder(value, node.period));
    if (compare_x87(value, node.edges[0]) == less || compare_x87(value, node.edges[node.count]) == 0) {
        push_weight(state_cache_10042a70, 1.0L);
        return -1;
    }
    Count index = 0;
    while (index + 1 < node.count && !(compare_x87(value, node.edges[index + 1]) & less)) ++index;
    const auto low = static_cast<long double>(node.edges[index]);
    auto weight = (static_cast<long double>(value) - low) / (static_cast<long double>(node.edges[index + 1]) - low);
    constexpr float upper_margin = __builtin_bit_cast(float, Word{0x3f800347});
    if (compare_x87(weight, 0.0) == less || compare_x87(weight, upper_margin) == 0) weight = 1.0L;
    push_weight(state_cache_10042a70, weight);
    return index;
}

template<unsigned Slot>
void __fastcall draw_lod(CompiledLodSwitch* node) {
    Byte saved = 0;
    if (!rendserv_cull_bounds_100244d0(rendserv_scene_preview_scratch_10042dcc, nullptr,
                                      &node->root.bounds, &saved)) return;
    float distance;
    if constexpr (Slot == 5) {
        distance = read_field<float>(rendserv_scene_auxiliary_source_10042dbc(), 0x14);
    } else {
        binding_store_float(&distance, project_lod_point(rendserv_scene_preview_scratch_10042dcc, node->point));
    }
    const auto scale = call_slot<long double>(rendserv_scene_camera_view_10042dc4, node->alternate_scale ? 9 : 8);
    binding_store_float(&distance, scale * distance);
    const auto index = select_lod_100118e0(*node, distance);
    call_slot<void>(node->children[index], Slot);
    finish_draw(lod_cache_100429d8, saved);
}

template<unsigned Slot>
void __fastcall draw_state(CompiledStateSwitch* node) {
    Byte saved = 0;
    if (!rendserv_cull_bounds_100244d0(rendserv_scene_preview_scratch_10042dcc, nullptr,
                                      &node->root.bounds, &saved)) return;
    const auto index = select_state_10011ec0(*node);
    if (index >= 0) call_slot<void>(node->children[index], Slot);
    finish_draw(state_cache_10042a70, saved);
}

template<class Node>
void __fastcall setup_children(Node* node, void*, Word argument) {
    for (Count i = 0; i < node->count; ++i) call_slot<void>(node->children[i], 7, argument);
}

const char* __fastcall lod_name_100142f0() { return "CompiledLODSwitch"; }
const char* __fastcall state_name_10014330() { return "CompiledStateSwitch"; }

#define ENTRY(function) reinterpret_cast<const void*>(function)
const void* const lod_tables_10034c90[]{
    ENTRY(rendserv_control_retain_secondary_10014280), ENTRY(rendserv_control_release_secondary_10014290),
    ENTRY(lod_name_100142f0), ENTRY(delete_lod_10014300), ENTRY(finalize_switch<CompiledLodSwitch>),
    ENTRY(draw_lod<3>), ENTRY(draw_lod<4>), ENTRY(draw_lod<5>), ENTRY(draw_lod<6>),
    ENTRY(setup_children<CompiledLodSwitch>),
};
const void* const state_tables_10034cbc[]{
    ENTRY(rendserv_control_retain_secondary_10014280), ENTRY(rendserv_control_release_secondary_10014290),
    ENTRY(state_name_10014330), ENTRY(delete_state_10014340), ENTRY(finalize_switch<CompiledStateSwitch>),
    ENTRY(draw_state<3>), ENTRY(draw_state<4>), ENTRY(draw_state<5>), ENTRY(draw_state<6>),
    ENTRY(setup_children<CompiledStateSwitch>),
};
#undef ENTRY
} // namespace

extern "C" void __cdecl rendserv_register_lod_switch_descriptor_100101e0() {
    rendserv_register_descriptor(&lod_descriptor_10042a58, "LodSwitchDescriptor", compile_lod_switch_10011720);
}

extern "C" void __cdecl rendserv_register_state_switch_descriptor_10010220() {
    rendserv_register_descriptor(&state_descriptor_10042a4c, "StateSwitchDescriptor", compile_state_switch_10011cd0);
}

extern "C" void __cdecl rendserv_initialize_lod_switch_cache_100103e0() {
    initialize_cache<lod_cache_100429d8, 1>();
}

extern "C" void __cdecl rendserv_initialize_state_switch_cache_10010440() {
    initialize_cache<state_cache_10042a70, 2>();
}
} // namespace nr::graphics
