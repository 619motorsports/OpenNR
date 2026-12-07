#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_material_draw.h"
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
const char* __cdecl ogl_compiled_name_10022c90();
void initialize_ogl_descriptor_bounds(void*, const void*, void* const*, std::int32_t);
bool finalize_ogl_descriptor_children(void* volatile*, std::int32_t);
bool is_ogl_material_reference(void*);
extern std::uint8_t ogl_scene_cache_1007a560[0x48];

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Byte = std::uint8_t;
using Child = void*;
using Table = const void* const*;

#pragma pack(push, 1)
struct CompiledLod {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    Byte bounds[0x1c];
    float origin[3];
    volatile Count count;
    float* volatile thresholds;
    Child volatile* volatile children;
    Byte scale_mode;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(CompiledLod) == 0x45 && offsetof(CompiledLod, archive) == 8 &&
              offsetof(CompiledLod, flags) == 0xc && offsetof(CompiledLod, bounds) == 0x10 &&
              offsetof(CompiledLod, origin) == 0x2c && offsetof(CompiledLod, count) == 0x38 &&
              offsetof(CompiledLod, thresholds) == 0x3c && offsetof(CompiledLod, children) == 0x40 &&
              offsetof(CompiledLod, scale_mode) == 0x44), "");
NR_ASSERT_LAYOUT_32((sizeof(long double) > sizeof(double)), "");

extern const void* const lod_methods_10066398[17];
const void* const lod_archive_10066390[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
};

template<class Result, class... Args>
Result invoke(Child object, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(Child, Args...);
    const auto table = ogl_module_field<Table>(object, 0);
    return reinterpret_cast<Method>(const_cast<void*>(table[slot]))(object, args...);
}

template<class T>
T* allocate(Word size) {
    void* storage;
    return ogl_mem_allocate_10057d0e(&storage, size) ? static_cast<T*>(storage) : nullptr;
}

// Preserve FCOM's signaling behavior and native less/equal/unordered masks.
std::uint16_t compare(long double value, const float& bound) {
    const long double rhs = static_cast<long double>(bound);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

// 1001EE33: stable ascending adjacent sort, with the child moving with its key.
void sort_lods(CompiledLod& lod) {
    auto* const thresholds = lod.thresholds;
    for (Count end = lod.count - 1; end > 0; --end) {
        bool swapped = false;
        for (Count i = 0; i < end; ++i) {
            if (compare(thresholds[i], thresholds[i + 1]) & 0x4100u) continue;
            auto* const children = lod.children;
            const auto child = children[i];
            const auto left = static_cast<long double>(thresholds[i]);
            ogl_module_store(thresholds + i, 0, ogl_module_field<Word>(thresholds + i + 1, 0));
            children[i] = children[i + 1];
            thresholds[i + 1] = static_cast<float>(left);
            children[i + 1] = child;
            swapped = true;
        }
        if (!swapped) break;
    }
}

// 1001F4B0, entered by scalar-deleting 10022CA0.
void destroy_lod_1001f4b0(CompiledLod& lod) {
    lod.methods = lod_methods_10066398;
    lod.archive = lod_archive_10066390;
    for (Count i = 0; i < lod.count; ++i) release_ogl_object_100060a0(lod.children[i]);
    if (auto* children = lod.children) ogl_mem_free_10057d08(const_cast<Child*>(children));
    if (auto* thresholds = lod.thresholds) ogl_mem_free_10057d08(thresholds);
    lod.children = nullptr;
    lod.thresholds = nullptr;
    lod.count = 0;
    lod.methods = ogl_pool_table_100658bc;
}

Child __fastcall delete_lod_10022ca0(CompiledLod* lod, void*, Word flags) {
    destroy_lod_1001f4b0(*lod);
    if ((flags & 1u) && lod) ogl_mem_free_10057d08(lod);
    return lod;
}

Child __fastcall finalize_lod_100167b0(CompiledLod* lod) {
    if (!finalize_ogl_descriptor_children(lod->children, lod->count)) {
        release_ogl_object_100060a0(lod);
        return nullptr;
    }
    Child material = nullptr;
    for (Count i = 0; i < lod->count; ++i) {
        if (auto* child = lod->children[i]) {
            if (!is_ogl_material_reference(child)) return lod;
            auto* const candidate = ogl_module_field<Child>(lod->children[i], 0x2c);
            if (material && candidate != material) return lod;
            material = candidate;
        }
    }
    if (!material) return lod;
    auto* const storage = allocate<void>(0x3c);
    if (!storage) return lod;
    auto* const wrapper = construct_material_ref_10016dd0(storage);
    if (!wrapper) return lod;
    __movsd(reinterpret_cast<unsigned long*>(static_cast<Byte*>(wrapper) + 0x10),
             reinterpret_cast<const unsigned long*>(lod->bounds), 7);
    ogl_module_store<Child>(wrapper, 0x30, lod);
    ogl_module_store(wrapper, 0xc, lod->flags);
    ogl_module_store(wrapper, 0x2c, material);
    invoke<void>(static_cast<Byte*>(material) + 8, 0);
    for (Count i = 0; i < lod->count; ++i) {
        // The native second loop tests names again, with no null guard.
        if (!is_ogl_material_reference(lod->children[i])) continue;
        auto* const reference = lod->children[i];
        auto* const child = ogl_module_field<Child>(reference, 0x30);
        lod->children[i] = child;
        invoke<void>(static_cast<Byte*>(child) + 8, 0);
        release_ogl_object_100060a0(reference);
    }
    return wrapper;
}

Child current_view() { return ogl_module_field<Child>(ogl_material_draw_view_1017a90c, 0); }
Word blend_depth() { return ogl_module_field<Word>(ogl_scene_cache_1007a560, 0x44); }
void store_blend_depth(Word depth) { ogl_module_store(ogl_scene_cache_1007a560, 0x44, depth); }

// 1001EEE0: choose by distance and publish the pre-bias interpolation weight.
Count select_lod_1001eee0(CompiledLod& lod, float distance) {
    Count selected = 0;
    const auto count = lod.count;
    if (count > 1) {
        auto* const thresholds = lod.thresholds;
        for (; selected < count - 1; ++selected) {
            if (compare(distance, thresholds[selected + 1]) & 0x4100u) break;
        }
    }
    const auto sentinel = invoke<float>(current_view(), 9);
    lod.thresholds[lod.count] = sentinel;
    auto* const thresholds = lod.thresholds;
    const auto low = thresholds[selected];
    const auto width = static_cast<long double>(thresholds[selected + 1]) - low;
    constexpr float minimum_width = __builtin_bit_cast(float, Word{0x2edbe6ff}); // 100663DC
    constexpr float zero = 0.0f, one = 1.0f;
    long double blend = one;
    if (!(compare(width, minimum_width) & 0x4100u)) {
        blend = (static_cast<long double>(distance) - low) / width;
        if ((compare(blend, zero) & 0x0500u) == 0x0100u) blend = zero;
        else if (!(compare(blend, one) & 0x4100u)) blend = one;
    }
    ogl_module_store(ogl_scene_cache_1007a560, 4u + blend_depth() * 4u, static_cast<float>(blend));
    store_blend_depth(blend_depth() + 1u);

    const auto bias = static_cast<Count>(invoke<Word>(ogl_renderer_interface_10079e64, 85));
    if (!bias) return selected;
    const auto live_count = lod.count;
    if (bias >= live_count) return selected;
    constexpr float bias_offset = __builtin_bit_cast(float, Word{0x3e4ccccd}); // 100661A4
    const auto scaled = (static_cast<long double>(static_cast<Count>(Word(live_count) - Word(bias))) /
                         live_count) * selected + bias_offset;
    const Word result = static_cast<Word>(static_cast<std::int64_t>(scaled));
    const auto biased = static_cast<Count>(result + Word(bias));
    return biased <= live_count - 1 ? biased : live_count - 1;
}

// 1004B4A0: z/y/x followed by translation; caller rounds the result to binary32.
float distance_from_origin(void* manager, const float* origin) {
    const auto* matrix = ogl_module_field<const float*>(manager, 0x1804);
    return static_cast<float>(((static_cast<long double>(matrix[2]) * origin[2] +
        static_cast<long double>(matrix[1]) * origin[1]) +
        static_cast<long double>(matrix[0]) * origin[0]) + matrix[9]);
}

bool track_bounds(CompiledLod& lod, Byte& saved) {
    return track_ogl_atlas_bounds_1004b7c0(ogl_frustum_plane_manager_1017a914, nullptr, lod.bounds, &saved);
}

void restore_bounds(Byte saved) {
    static_cast<volatile Byte*>(ogl_frustum_plane_manager_1017a914)[0x186a] = saved;
}

template<unsigned Slot, class... Args>
void draw_selected(CompiledLod& lod, Args... args) {
    Byte saved = 0;
    if (!track_bounds(lod, saved)) return;
    float distance;
    if constexpr (Slot == 8) {
        // 1007A68C holds the active scene while this pass is dispatched.
        const auto* scene = reinterpret_cast<const void*>(ogl_scene_matrix_bank_1007a688.matrixIndex);
        distance = ogl_module_field<float>(scene, 0x44);
    } else {
        distance = distance_from_origin(ogl_frustum_plane_manager_1017a914, lod.origin);
    }
    const auto scale = invoke<float>(current_view(), lod.scale_mode ? 8 : 7);
    const auto index = select_lod_1001eee0(lod, static_cast<float>(static_cast<long double>(scale) * distance));
    if constexpr (Slot == 6) {
        if (index <= ogl_module_field<Count>(ogl_renderer_interface_10079e64, 0x6d6))
            invoke<void>(lod.children[index], Slot, args...);
    } else {
        invoke<void>(lod.children[index], Slot, args...);
    }
    store_blend_depth(blend_depth() - 1u);
    restore_bounds(saved);
}

void __fastcall draw_detail_1001f300(CompiledLod* lod) { draw_selected<3>(*lod); }
void __fastcall draw_primary_1001f020(CompiledLod* lod) { draw_selected<4>(*lod); }
void __fastcall capture_1001f130(CompiledLod* lod, void*, Word arg) { draw_selected<6>(*lod, arg); }
void __fastcall draw_combined_1001f270(CompiledLod* lod) { draw_selected<8>(*lod); }
void __fastcall draw_extra_1001f1e0(CompiledLod* lod) { draw_selected<9>(*lod); }

Byte __fastcall draw_all_1001f0b0(CompiledLod* lod) {
    Byte saved = 0;
    if (!track_bounds(*lod, saved)) return 0;
    auto index = lod->count - 1;
    const auto cap = ogl_module_field<Count>(ogl_renderer_interface_10079e64, 0x6d2);
    if (cap < index) index = cap;
    while (index >= 0 && !invoke<Byte>(lod->children[index], 7)) --index;
    const Byte result = index >= 0 ? invoke<Byte>(lod->children[index], 5) : 0;
    restore_bounds(saved);
    return result;
}

template<unsigned Slot, class... Args>
void forward_all(CompiledLod& lod, Args... args) {
    for (Count i = 0; i < lod.count; ++i) invoke<void>(lod.children[i], Slot, args...);
}

void __fastcall forward_1001f3f0(CompiledLod* lod, void*, Word a, Word b, Word c) { forward_all<10>(*lod, a, b, c); }
void __fastcall forward_1001f430(CompiledLod* lod, void*, Word a, Word b, Word c) { forward_all<11>(*lod, a, b, c); }
void __fastcall forward_1001f470(CompiledLod* lod, void*, Word a, Word b) { forward_all<12>(*lod, a, b); }
void __fastcall forward_1001f390(CompiledLod* lod) { forward_all<13>(*lod); }
void __fastcall forward_1001f3c0(CompiledLod* lod) { forward_all<14>(*lod); }

const void* const lod_methods_10066398[]{
    reinterpret_cast<const void*>(ogl_compiled_name_10022c90),
    reinterpret_cast<const void*>(delete_lod_10022ca0),
    reinterpret_cast<const void*>(finalize_lod_100167b0),
    reinterpret_cast<const void*>(draw_detail_1001f300),
    reinterpret_cast<const void*>(draw_primary_1001f020),
    reinterpret_cast<const void*>(draw_all_1001f0b0),
    reinterpret_cast<const void*>(capture_1001f130),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(draw_combined_1001f270),
    reinterpret_cast<const void*>(draw_extra_1001f1e0),
    reinterpret_cast<const void*>(forward_1001f3f0),
    reinterpret_cast<const void*>(forward_1001f430),
    reinterpret_cast<const void*>(forward_1001f470),
    reinterpret_cast<const void*>(forward_1001f390),
    reinterpret_cast<const void*>(forward_1001f3c0),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
};

Child compile_lod_1001ed10(void* descriptor, Word first, Word second) {
    auto* const storage = allocate<void>(sizeof(CompiledLod));
    if (!storage) return nullptr;
    auto* const lod = ::new (storage) CompiledLod;
    construct_ogl_vertex_base_10016d50(lod);
    lod->count = 0;
    lod->thresholds = nullptr;
    lod->children = nullptr;
    lod->scale_mode = 0;
    lod->methods = lod_methods_10066398;
    lod->archive = lod_archive_10066390;
    for (float& coordinate : lod->origin) coordinate = 0;
    const auto count = [&] { return ogl_module_field<Count>(descriptor, 0x3c); };
    lod->children = allocate<Child>(Word(count()) * 4u);
    auto* const thresholds = allocate<float>(Word(count()) * 4u + 4u);
    lod->origin[0] = static_cast<float>(ogl_module_field<double>(descriptor, 0x48));
    lod->scale_mode = ogl_module_field<Byte>(descriptor, 0x60);
    lod->origin[1] = static_cast<float>(ogl_module_field<double>(descriptor, 0x50));
    lod->origin[2] = static_cast<float>(ogl_module_field<double>(descriptor, 0x58));
    lod->thresholds = thresholds;
    if (!lod->children || !thresholds) {
        release_ogl_object_100060a0(lod);
        return nullptr;
    }
    for (Count i = 0; i < count(); ++i) {
        const auto entries = ogl_module_field<void* const*>(descriptor, 0x44);
        auto* const child = acquire_ogl_resource_reader_10005f70(entries[i], first, second);
        if (!child) {
            release_ogl_object_100060a0(lod);
            return nullptr;
        }
        lod->flags |= ogl_module_field<Word>(child, 0xc);
        const auto* keys = ogl_module_field<const Byte*>(descriptor, 0x40);
        thresholds[lod->count] = static_cast<float>(ogl_module_field<double>(keys, 8u * Word(i)));
        lod->children[lod->count] = child;
        lod->count = lod->count + 1;
    }
    sort_lods(*lod);
    initialize_ogl_descriptor_bounds(lod->bounds, static_cast<const Byte*>(descriptor) + 0xc,
                                      const_cast<Child const*>(lod->children), lod->count);
    return lod;
}
} // namespace

// 10022710 is the cdecl tail entry into 1001ED10.
void* __cdecl create_ogl_lod_switch_descriptor_10022710(void* descriptor, Word first, Word second) {
    return compile_lod_1001ed10(descriptor, first, second);
}

} // namespace nr::graphics
