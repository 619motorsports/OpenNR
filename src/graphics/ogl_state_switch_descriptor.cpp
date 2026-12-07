#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_resource_reader_cache.h"

#include <cstddef>
#include <cstdint>
#include <intrin.h>
#include <new>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {

void __fastcall construct_ogl_vertex_base_10016d50(void*);
void* __fastcall construct_material_ref_10016dd0(void*);
void initialize_ogl_descriptor_bounds(void*, const void*, void* const*, std::int32_t);
bool finalize_ogl_descriptor_children(void* volatile*, std::int32_t);
bool is_ogl_material_reference(void*);
OglPoolStorage* __cdecl acquire_ogl_state_variable_10021e90(const char*);
float __cdecl state_remainder_1005a23a(float, float);
extern char ogl_value_name_10071910[];
extern std::uint8_t ogl_scene_cache_1007a5f8[0x48];

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Byte = std::uint8_t;
using Table = const void* const*;
using Child = void*;

#pragma pack(push, 1)
struct StateSwitch {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    Byte bounds[0x1c];
    Byte dispatch_selected_only;
    OglPoolStorage* volatile state;
    float period;
    volatile Count count;
    float* volatile edges;
    Child volatile* volatile children;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(StateSwitch) == 0x41 && offsetof(StateSwitch, bounds) == 0x10 &&
    offsetof(StateSwitch, dispatch_selected_only) == 0x2c && offsetof(StateSwitch, state) == 0x2d &&
    offsetof(StateSwitch, period) == 0x31 && offsetof(StateSwitch, count) == 0x35 &&
    offsetof(StateSwitch, edges) == 0x39 && offsetof(StateSwitch, children) == 0x3d), "");

extern const void* const state_switch_methods_100663e8[17];
const void* const state_switch_archive_100663e0[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
};

template<class Result, class... Args>
Result invoke(Child object, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(Child, Args...);
    const auto* table = ogl_module_field<Table>(object, 0);
    return reinterpret_cast<Method>(const_cast<void*>(table[slot]))(object, args...);
}

template<class T>
T* allocate(Word bytes) {
    void* storage;
    return ogl_mem_allocate_10057d0e(&storage, bytes) ? static_cast<T*>(storage) : nullptr;
}

std::uint16_t compare(long double value, const float& bound) {
    const long double rhs = static_cast<long double>(bound);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

void push_state_weight(long double value) {
    const auto depth = ogl_module_field<Word>(ogl_scene_cache_1007a5f8, 0x44);
    ogl_module_store(ogl_scene_cache_1007a5f8, 4u + 4u * depth, static_cast<float>(value));
    ogl_module_store(ogl_scene_cache_1007a5f8, 0x44, depth + 1u);
}

void pop_state_weight() {
    const auto depth = ogl_module_field<Word>(ogl_scene_cache_1007a5f8, 0x44);
    ogl_module_store(ogl_scene_cache_1007a5f8, 0x44, depth - 1u);
}

// 1001F730. The last edge is inclusive.
Count select_state_1001f730(StateSwitch& object) {
    constexpr float zero = 0.0f;
    constexpr float margin = __builtin_bit_cast(float, Word{0x3f800347});
    auto value = ogl_module_field<float>(object.state, 0x38);
    const auto period = object.period;
    if ((compare(period, zero) & 0x4400u) != 0x4000u)
        value = state_remainder_1005a23a(value, period);
    const auto* edges = object.edges;
    const auto count = object.count;
    if ((compare(value, edges[0]) & 0x0500u) == 0x0100u ||
            !(compare(value, edges[count]) & 0x4100u) || count <= 0) {
        push_state_weight(1.0L);
        return -1;
    }
    Count selected = 0;
    while (selected + 1 < count && !(compare(value, edges[selected + 1]) & 0x0100u)) ++selected;
    const auto first = static_cast<long double>(edges[selected]);
    auto weight = (static_cast<long double>(value) - first) /
        (static_cast<long double>(edges[selected + 1]) - first);
    if ((compare(weight, zero) & 0x0500u) == 0x0100u || !(compare(weight, margin) & 0x4100u))
        weight = 1.0L;
    push_state_weight(weight);
    return selected;
}

template<unsigned Slot, class Result = void, class... Args>
Result draw_selected(StateSwitch& object, Args... args) {
    Byte saved = 0;
    if (!track_ogl_atlas_bounds_1004b7c0(ogl_frustum_plane_manager_1017a914, nullptr,
                                        object.bounds, &saved)) return Result();
    const auto selected = select_state_1001f730(object);
    if constexpr (sizeof...(Args) == 0 && Slot == 5) {
        const auto result = selected >= 0 ? invoke<Byte>(object.children[selected], Slot) : Byte{0};
        pop_state_weight();
        static_cast<volatile Byte*>(ogl_frustum_plane_manager_1017a914)[0x186a] = saved;
        return result;
    } else {
        if (selected >= 0) invoke<void>(object.children[selected], Slot, args...);
        pop_state_weight();
        static_cast<volatile Byte*>(ogl_frustum_plane_manager_1017a914)[0x186a] = saved;
    }
}

void __fastcall draw_detail_1001fa10(StateSwitch* object) { draw_selected<3>(*object); }
void __fastcall draw_primary_1001f830(StateSwitch* object) { draw_selected<4>(*object); }
Byte __fastcall draw_ready_1001f890(StateSwitch* object) { return draw_selected<5, Byte>(*object); }
void __fastcall capture_1001f8f0(StateSwitch* object, void*, Word arg) { draw_selected<6>(*object, arg); }
void __fastcall draw_combined_1001f9b0(StateSwitch* object) { draw_selected<8>(*object); }
void __fastcall draw_extra_1001f950(StateSwitch* object) { draw_selected<9>(*object); }

template<unsigned Slot, class... Args>
void forward_all(StateSwitch* object, Args... args) {
    for (Count i = 0; i < object->count; ++i) invoke<void>(object->children[i], Slot, args...);
}

void __fastcall forward_packets_1001faf0(StateSwitch* object, void*, Word a, Word b, Word c) {
    forward_all<10>(object, a, b, c);
}
void __fastcall forward_change_1001fb30(StateSwitch* object, void*, void* property, Word a, Word b) {
    auto* owner = property ? static_cast<Byte*>(property) - 0x34 : nullptr;
    if (static_cast<void*>(object->state) == owner) invoke<void>(object, 12, a, b);
    forward_all<11>(object, property, a, b);
}
void __fastcall forward_state_1001fb90(StateSwitch* object, void*, Word a, Word b) { forward_all<12>(object, a, b); }
void __fastcall forward_prepare_1001fa70(StateSwitch* object) { forward_all<13>(object); }
void __fastcall forward_update_1001faa0(StateSwitch* object) {
    if (!object->dispatch_selected_only) {
        forward_all<14>(object);
        return;
    }
    const auto selected = select_state_1001f730(*object);
    if (selected >= 0) invoke<void>(object->children[selected], 14);
    pop_state_weight();
}
Byte __fastcall test_state_1001fbd0(StateSwitch* object) {
    const auto selected = select_state_1001f730(*object);
    pop_state_weight();
    return selected >= 0 ? invoke<Byte>(object->children[selected], 15) : 0;
}
void __fastcall forward_finish_1001fc00(StateSwitch* object) {
    const auto selected = select_state_1001f730(*object);
    if (selected >= 0) invoke<void>(object->children[selected], 16);
    pop_state_weight();
}

void destroy_state_switch_1001fc30(StateSwitch* object) {
    auto* state = object->state;
    object->methods = state_switch_methods_100663e8;
    object->archive = state_switch_archive_100663e0;
    release_ogl_object_100060a0(state);
    for (Count i = 0; i < object->count; ++i) release_ogl_object_100060a0(object->children[i]);
    if (auto* children = object->children) ogl_mem_free_10057d08(const_cast<Child*>(children));
    if (auto* edges = object->edges) ogl_mem_free_10057d08(edges);
    object->state = nullptr;
    object->edges = nullptr;
    object->children = nullptr;
    object->count = 0;
    object->methods = ogl_pool_table_100658bc;
}

Child __fastcall delete_state_switch_10022ce0(StateSwitch* object, void*, Word flags) {
    destroy_state_switch_1001fc30(object);
    if ((flags & 1u) && object) ogl_mem_free_10057d08(object);
    return object;
}

Child __fastcall finalize_state_switch_10016910(StateSwitch* object) {
    if (!finalize_ogl_descriptor_children(object->children, object->count)) {
        release_ogl_object_100060a0(object);
        return nullptr;
    }
    if (object->count <= 1) return object;
    Child material = nullptr;
    for (Count i = 0; i < object->count; ++i) {
        if (auto* child = object->children[i]) {
            if (!is_ogl_material_reference(child)) return object;
            auto* candidate = ogl_module_field<Child>(object->children[i], 0x2c);
            if (material && candidate != material) return object;
            material = candidate;
        }
    }
    if (!material) return object;
    auto* storage = allocate<void>(0x3c);
    if (!storage) return object;
    auto* wrapper = construct_material_ref_10016dd0(storage);
    if (!wrapper) return object;
    __movsd(reinterpret_cast<unsigned long*>(static_cast<Byte*>(wrapper) + 0x10),
            reinterpret_cast<const unsigned long*>(object->bounds), 7);
    ogl_module_store<Child>(wrapper, 0x30, object);
    ogl_module_store(wrapper, 0xc, object->flags);
    ogl_module_store(wrapper, 0x2c, material);
    invoke<void>(static_cast<Byte*>(material) + 8, 0);
    for (Count i = 0; i < object->count; ++i) {
        if (!is_ogl_material_reference(object->children[i])) continue;
        auto* reference = object->children[i];
        auto* child = ogl_module_field<Child>(reference, 0x30);
        object->children[i] = child;
        invoke<void>(static_cast<Byte*>(child) + 8, 0);
        release_ogl_object_100060a0(reference);
    }
    return wrapper;
}

const char* __fastcall state_switch_name_10022cd0(void*) { return ogl_value_name_10071910; }

#define METHOD(fn) reinterpret_cast<const void*>(fn)
const void* const state_switch_methods_100663e8[17]{
    METHOD(state_switch_name_10022cd0), METHOD(delete_state_switch_10022ce0), METHOD(finalize_state_switch_10016910),
    METHOD(draw_detail_1001fa10), METHOD(draw_primary_1001f830), METHOD(draw_ready_1001f890),
    METHOD(capture_1001f8f0), METHOD(ogl_default_true_10005a30), METHOD(draw_combined_1001f9b0),
    METHOD(draw_extra_1001f950), METHOD(forward_packets_1001faf0), METHOD(forward_change_1001fb30),
    METHOD(forward_state_1001fb90), METHOD(forward_prepare_1001fa70), METHOD(forward_update_1001faa0),
    METHOD(test_state_1001fbd0), METHOD(forward_finish_1001fc00),
};
#undef METHOD

bool sort_state_edges(StateSwitch& object) {
    auto* edges = object.edges;
    const auto count = object.count;
    for (auto end = count; end > 0; --end) {
        bool swapped = false;
        for (Count i = 0; i < end; ++i) {
            if (compare(edges[i], edges[i + 1]) & 0x4100u) continue;
            // The last edge has no child slot to swap.
            if (i + 1 == count) return false;
            const auto edge = static_cast<long double>(edges[i]);
            const auto child = object.children[i];
            ogl_module_store(edges + i, 0, ogl_module_field<Word>(edges + i + 1, 0));
            object.children[i] = object.children[i + 1];
            edges[i + 1] = static_cast<float>(edge);
            object.children[i + 1] = child;
            swapped = true;
        }
        if (!swapped) break;
    }
    return true;
}

void* compile_state_switch_1001f520(void* descriptor, Word first, Word second) {
    auto* state = acquire_ogl_state_variable_10021e90(ogl_module_field<const char*>(descriptor, 0x3d));
    if (!state) return nullptr;
    auto* storage = allocate<void>(sizeof(StateSwitch));
    if (!storage) return nullptr;
    auto* object = ::new (storage) StateSwitch;
    construct_ogl_vertex_base_10016d50(object);
    object->dispatch_selected_only = 0;
    object->state = nullptr;
    object->period = 0;
    object->count = 0;
    object->edges = nullptr;
    object->children = nullptr;
    object->methods = state_switch_methods_100663e8;
    object->archive = state_switch_archive_100663e0;
    object->period = static_cast<float>(ogl_module_field<double>(descriptor, 0x45));
    object->dispatch_selected_only = ogl_module_field<Byte>(descriptor, 0x3c);
    object->state = state;
    const auto count = [&] { return ogl_module_field<Count>(descriptor, 0x41); };
    object->children = allocate<Child>(Word(count()) * 4u);
    object->edges = allocate<float>(Word(count()) * 4u + 4u);
    bool loaded = object->children && object->edges;
    if (loaded) {
        for (Count i = 0; i < count(); ++i) {
            if (object->dispatch_selected_only) first &= ~Word{0xff};
            auto* entries = ogl_module_field<Child const*>(descriptor, 0x51);
            auto* child = acquire_ogl_resource_reader_10005f70(entries[i], first, second);
            if (!child) {
                loaded = false;
                break;
            }
            object->flags |= ogl_module_field<Word>(child, 0xc);
            const auto* keys = ogl_module_field<const Byte*>(descriptor, 0x4d);
            object->edges[object->count] = static_cast<float>(ogl_module_field<double>(keys, 8u * Word(i)));
            object->children[object->count] = child;
            object->count = object->count + 1;
        }
        const auto end = Word(count());
        const auto* keys = ogl_module_field<const Byte*>(descriptor, 0x4d);
        object->edges[end] = static_cast<float>(ogl_module_field<double>(keys, 8u * end));
    }
    if (!loaded || !sort_state_edges(*object)) {
        release_ogl_object_100060a0(object);
        return nullptr;
    }
    initialize_ogl_descriptor_bounds(object->bounds, static_cast<const Byte*>(descriptor) + 0xc,
                                      const_cast<Child const*>(object->children), object->count);
    return object;
}
} // namespace

void* __cdecl create_ogl_state_switch_descriptor_10022730(void* descriptor, Word first, Word second) {
    return compile_state_switch_1001f520(descriptor, first, second);
}
} // namespace nr::graphics
