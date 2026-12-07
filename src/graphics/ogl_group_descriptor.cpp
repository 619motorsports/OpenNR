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
const char* __cdecl ogl_compiled_name_10016d90();

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Child = void*;
using ChildArray = Child volatile*;
using Table = const void* const*;
using Byte = std::uint8_t;

constexpr Word primary_pass = 0x08;
constexpr Word detail_pass = 0x10;
constexpr Word extra_pass = 0x20;
constexpr Word draw_passes = primary_pass | extra_pass;

struct Bounds {
    Word ends[6]; // Raw binary32, including signed zeros and NaN payloads.
    Byte valid;
    Byte padding[3];
};

struct CompiledGroup {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    Bounds bounds;
    volatile Count draw_count, detail_count, all_count;
    ChildArray volatile draw, detail, all;
};

#pragma pack(push, 1)
struct DescriptorCoordinate { double value; };
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledGroup) == 0x44 && offsetof(CompiledGroup, references) == 4 &&
              offsetof(CompiledGroup, archive) == 8 && offsetof(CompiledGroup, flags) == 0x0c &&
              offsetof(CompiledGroup, bounds) == 0x10 && offsetof(CompiledGroup, draw_count) == 0x2c &&
              offsetof(CompiledGroup, detail_count) == 0x30 && offsetof(CompiledGroup, all_count) == 0x34 &&
              offsetof(CompiledGroup, draw) == 0x38 && offsetof(CompiledGroup, detail) == 0x3c &&
              offsetof(CompiledGroup, all) == 0x40), "");

extern const void* const group_methods_10065f70[17];
const void* const group_archive_10065f64[3]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
    nullptr,
};

template<class Result, class... Args>
Result call_child(Child child, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(Child, Args...);
    const auto table = ogl_module_field<Table>(child, 0);
    return reinterpret_cast<Method>(const_cast<void*>(table[slot]))(child, args...);
}

void call_archive(Child child, unsigned slot) {
    auto* const archive = static_cast<Byte*>(child) + 8;
    const auto table = ogl_module_field<Table>(archive, 0);
    using Method = void (__thiscall*)(void*);
    reinterpret_cast<Method>(const_cast<void*>(table[slot]))(archive);
}

Word child_flags(Child child) { return ogl_module_field<Word>(child, 0x0c); }

template<class T>
T* allocate_words(Count count) {
    NR_ASSERT_LAYOUT_32((sizeof(T) == sizeof(Word)), "");
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, static_cast<Word>(count) * 4u)) return nullptr;
    return static_cast<T*>(storage);
}

void free_children(ChildArray children) {
    if (children) ogl_mem_free_10057d08(const_cast<Child*>(children));
}

CompiledGroup* allocate_group() {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(CompiledGroup)) || !storage) return nullptr;
    auto* const group = ::new (storage) CompiledGroup;
    construct_ogl_vertex_base_10016d50(group);
    group->draw_count = 0;
    group->detail_count = 0;
    group->all_count = 0;
    group->draw = nullptr;
    group->detail = nullptr;
    group->all = nullptr;
    group->methods = group_methods_10065f70;
    group->archive = group_archive_10065f64;
    return group;
}

// FCOM, unlike FUCOM, sets invalid for a quiet NaN.
std::uint16_t compare_bound(long double value, const float& limit) {
    const long double rhs = static_cast<long double>(limit);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

// 10021B60 compares the first double with the rounded second coordinate.
void copy_archive_bounds_10021b60(Bounds& out, const volatile DescriptorCoordinate* source) {
    const float zero = 0;
    out.valid = 0;
    for (unsigned i = 0; i != 6; ++i) {
        const auto condition = compare_bound(source[i].value, zero) & 0x4400u;
        if (condition == 0 || condition == 0x4400u) {
            out.valid = 1;
            break;
        }
    }
    if (!out.valid) return;

    for (unsigned i = 0; i != 3; ++i) {
        const auto lower = static_cast<long double>(source[i].value);
        auto& low = static_cast<volatile Word&>(out.ends[i]);
        auto& high = static_cast<volatile Word&>(out.ends[i + 3]);
        low = __builtin_bit_cast(Word, static_cast<float>(lower));
        const auto upper = static_cast<float>(source[i + 3].value);
        const auto status = compare_bound(lower, upper);
        high = __builtin_bit_cast(Word, upper);
        if (!(status & 0x4100u)) {
            high = __builtin_bit_cast(Word, static_cast<float>(lower));
            low = __builtin_bit_cast(Word, upper);
        }
    }
}

void merge_bounds_100218b0(Bounds& target, const Bounds& source) {
    if (!target.valid) {
        target.valid = source.valid;
        if (target.valid) __movsd(reinterpret_cast<unsigned long*>(target.ends),
            reinterpret_cast<const unsigned long*>(source.ends), 6);
        return;
    }
    if (!source.valid) return;
    for (unsigned i = 0; i != 6; ++i) {
        const auto current = __builtin_bit_cast(float, target.ends[i]);
        const auto status = compare_bound(__builtin_bit_cast(float, source.ends[i]), current);
        if (i < 3 ? (status & 0x0500u) == 0x0100u : (status & 0x4100u) == 0)
            target.ends[i] = source.ends[i];
    }
}

bool empty_child(Child child) {
    constexpr char empty_name[] = "CompiledEmptyNode";
    auto* actual = call_child<const char*>(child, 0);
    for (char expected : empty_name) if (*actual++ != expected) return false;
    return true;
}

void derive_bounds_10021fe0(Bounds& target, Child const* children, Count count) {
    for (Count i = 0; i < count; ++i) {
        const auto child = children[i];
        const auto* bounds = reinterpret_cast<const Bounds*>(static_cast<const Byte*>(child) + 0x10);
        if (bounds->valid) merge_bounds_100218b0(target, *bounds);
        else if (!empty_child(child)) {
            target.valid = 0;
            return;
        }
    }
}

bool install_children_1001e610(CompiledGroup& group, Child const* children, Count count) {
    bool ok = true;
    if (count != 0) {
        group.all = allocate_words<Child>(count);
        ok = group.all != nullptr;
    }
    group.all_count = count;
    Count draw_count = 0, detail_count = 0;
    for (Count i = 0; i < count; ++i) {
        const auto child = children[i];
        const auto flags = child_flags(child);
        group.flags |= flags;
        if (flags & draw_passes) ++draw_count;
        if (flags & detail_pass) ++detail_count;
        // The native installer makes these writes before testing allocation status.
        group.all[i] = child;
        add_reference_ogl_object_100060d0(child);
    }
    if (!group.bounds.valid) derive_bounds_10021fe0(group.bounds, children, count);
    if (draw_count > 0) {
        group.draw = allocate_words<Child>(draw_count);
        if (!group.draw) ok = false;
    }
    if (detail_count > 0) {
        group.detail = allocate_words<Child>(detail_count);
        if (!group.detail) ok = false;
    }
    if (!ok) {
        free_children(group.detail);
        free_children(group.draw);
        free_children(group.all);
        group.detail = nullptr;
        group.draw = nullptr;
        group.all = nullptr;
        return false;
    }
    for (Count i = 0; i < count; ++i) {
        const auto child = children[i];
        if (child_flags(child) & draw_passes) {
            const auto index = group.draw_count;
            group.draw[index] = child;
            add_reference_ogl_object_100060d0(group.draw[index]);
            group.draw_count = group.draw_count + 1;
        }
        const auto detail_child = children[i];
        if (child_flags(detail_child) & detail_pass) {
            const auto index = group.detail_count;
            group.detail[index] = detail_child;
            add_reference_ogl_object_100060d0(group.detail[index]);
            group.detail_count = group.detail_count + 1;
        }
    }
    return true;
}

void destroy_group_1001ec50(CompiledGroup& group) {
    group.methods = group_methods_10065f70;
    group.archive = group_archive_10065f64;
    for (Count i = 0; i < group.draw_count; ++i) release_ogl_object_100060a0(group.draw[i]);
    for (Count i = 0; i < group.detail_count; ++i) release_ogl_object_100060a0(group.detail[i]);
    for (Count i = 0; i < group.all_count; ++i) release_ogl_object_100060a0(group.all[i]);
    free_children(group.draw);
    free_children(group.detail);
    free_children(group.all);
    group.draw_count = 0;
    group.detail_count = 0;
    group.all_count = 0;
    group.draw = nullptr;
    group.detail = nullptr;
    group.all = nullptr;
    group.methods = ogl_pool_table_100658bc;
}

void* __fastcall delete_group_10016da0(CompiledGroup* group, void*, Word flags) {
    destroy_group_1001ec50(*group);
    if (flags & 1u) ogl_mem_free_10057d08(group);
    return group;
}

bool finalize_children_100162a0(ChildArray children, Count count) {
    for (Count i = 0; i < count; ++i) {
        if (const auto child = children[i]) {
            const auto result = call_child<Child>(child, 2);
            children[i] = result;
            if (!result) return false;
        }
    }
    return true;
}

bool is_material_ref(Child child) {
    static constexpr char name[] = "CompiledMaterialRef"; // 10070F64, via 10070F78.
    return compare_ogl_name_100641f0(name, call_child<const char*>(child, 0)) == 0;
}

void release_children(Child const* children, Count count) {
    for (Count i = 0; i < count; ++i) release_ogl_object_100060a0(children[i]);
}

// 100162E0: a positive length identifies one material; the final negative
// length identifies the residual partition. Matching successors precede the anchor.
bool split_materials_100162e0(Child* pending, Count count, Child** partitions,
                             Child* collected, Count* lengths, Count& partition_count) {
    auto save = [&](Count length, bool same_material) {
        auto* const copy = allocate_words<Child>(length);
        if (!copy) return false;
        __movsd(reinterpret_cast<unsigned long*>(copy),
                 reinterpret_cast<const unsigned long*>(collected), static_cast<Word>(length) & 0x3fffffffu);
        partitions[partition_count] = copy;
        lengths[partition_count++] = same_material ? length : -length;
        return true;
    };
    auto fail = [&] {
        // Native failure discards partition arrays without releasing their contents.
        for (Count i = 0; i < partition_count; ++i) free_children(partitions[i]);
        partition_count = 0;
        return false;
    };
    for (Count i = 0; i < count; ++i) {
        if (!pending[i] || !is_material_ref(pending[i])) continue;
        const auto material = ogl_module_field<Child>(pending[i], 0x2c);
        Count matches = 0;
        for (Count j = i + 1; j < count; ++j) {
            if (pending[j] && is_material_ref(pending[j]) &&
                ogl_module_field<Child>(pending[j], 0x2c) == material) {
                collected[matches++] = pending[j];
                pending[j] = nullptr;
            }
        }
        if (matches) {
            collected[matches++] = pending[i];
            pending[i] = nullptr;
            if (!save(matches, true)) return fail();
        }
    }
    Count rest = 0;
    for (Count i = 0; i < count; ++i) {
        if (pending[i]) collected[rest++] = pending[i];
    }
    if (rest && !save(rest, false)) return fail();
    return true;
}

Count partition_length(Count size) {
    return size < 0 ? static_cast<Count>(0u - static_cast<Word>(size)) : size;
}

bool build_partitions_10016530(Child* groups, Count count, Child* const* partitions, const Count* lengths) {
    for (Count i = 0; i < count; ++i) {
        auto* const group = allocate_group();
        groups[i] = group;
        if (!group || !install_children_1001e610(*group, partitions[i], partition_length(lengths[i]))) {
            release_children(groups, i);
            if (group) release_ogl_object_100060a0(group);
            return false;
        }
    }
    return true;
}

Child wrap_material_group_10016630(CompiledGroup& group) {
    void* wrapper = nullptr;
    auto unwrap = [&](volatile Count& count, ChildArray volatile& list, bool draw) {
        for (Count i = 0; i < count; ++i) {
            const auto reference = list[i];
            list[i] = ogl_module_field<Child>(reference, 0x30);
            if (!wrapper) {
                void* storage;
                if (draw) {
                    storage = allocate_ogl_renderer_10001000(0x3cu, 0x10000u, "compiledNode", "./h\\shape.h", 0x3c8u);
                } else if (!ogl_mem_allocate_10057d0e(&storage, 0x3c)) {
                    return false;
                }
                if (!storage) return false;
                wrapper = construct_material_ref_10016dd0(storage);
                if (!wrapper) return false;
                const auto material = ogl_module_field<Child>(reference, 0x2c);
                __movsd(reinterpret_cast<unsigned long*>(static_cast<Byte*>(wrapper) + 0x10),
                         reinterpret_cast<const unsigned long*>(&group.bounds), 7);
                ogl_module_store(wrapper, 0x0c, group.flags);
                ogl_module_store(wrapper, 0x30, static_cast<Child>(&group));
                ogl_module_store(wrapper, 0x2c, material);
                call_archive(material, 0);
            }
            call_archive(list[i], 0);
            call_archive(reference, 1);
        }
        return true;
    };
    if (!unwrap(group.draw_count, group.draw, true) || !unwrap(group.detail_count, group.detail, false))
        return &group;
    return wrapper;
}

Child __fastcall finalize_group_10015f20(CompiledGroup* group) {
    if (!finalize_children_100162a0(group->draw, group->draw_count) ||
        !finalize_children_100162a0(group->detail, group->detail_count)) {
        release_ogl_object_100060a0(group);
        return nullptr;
    }

    const auto detail_count = static_cast<Word>(group->detail_count);
    const auto capacity = static_cast<Count>(detail_count + group->draw_count);
    auto* const pending = allocate_words<Child>(capacity);
    auto* const partitions = allocate_words<Child*>(capacity);
    auto* const collected = allocate_words<Child>(capacity);
    auto* const lengths = allocate_words<Count>(capacity);
    Child result = group;
    Count count = 0;
    if (pending && partitions && collected && lengths) {
        Count next = 0;
        for (Count i = 0; i < group->draw_count; ++i) {
            const auto child = group->draw[i];
            pending[next++] = child;
            call_archive(child, 0);
        }
        for (Count i = 0; i < group->detail_count; ++i) {
            const auto child = group->detail[i];
            if (!(child_flags(child) & primary_pass)) {
                pending[next++] = child;
                call_archive(child, 0);
            }
        }
        if (split_materials_100162e0(pending, next, partitions, collected, lengths, count)) {
            if (auto* const groups = allocate_words<Child>(count)) {
                if (build_partitions_10016530(groups, count, partitions, lengths)) {
                    for (Count i = 0; i < count; ++i) {
                        if (lengths[i] > 0) groups[i] = wrap_material_group_10016630(*static_cast<CompiledGroup*>(groups[i]));
                    }
                    if (count == 1) result = groups[0];
                    else {
                        auto* const outer = allocate_group();
                        if (outer && install_children_1001e610(*outer, groups, count)) result = outer;
                        else release_ogl_object_100060a0(outer);
                        release_children(groups, count);
                    }
                }
                ogl_mem_free_10057d08(groups);
            }
            for (Count i = 0; i < count; ++i) release_children(partitions[i], partition_length(lengths[i]));
        }
    }
    for (Count i = 0; i < count; ++i) free_children(partitions[i]);
    if (partitions) ogl_mem_free_10057d08(partitions);
    free_children(pending);
    free_children(collected);
    if (lengths) ogl_mem_free_10057d08(lengths);
    if (result != group) release_ogl_object_100060a0(group);
    return result;
}

bool track_bounds(CompiledGroup* group, Byte& saved) {
    return track_ogl_atlas_bounds_1004b7c0(ogl_frustum_plane_manager_1017a914, nullptr, &group->bounds, &saved);
}

void restore_bounds(Byte saved) {
    *reinterpret_cast<volatile Byte*>(static_cast<Byte*>(ogl_frustum_plane_manager_1017a914) + 0x186a) = saved;
}

template<unsigned Slot, ChildArray volatile CompiledGroup::* List, volatile Count CompiledGroup::* Length>
void draw_filtered_list(CompiledGroup* group) {
    Byte saved = 0;
    if (!track_bounds(group, saved)) return;
    auto* cursor = group->*List;
    for (auto count = group->*Length; count != 0; --count) call_child<void>(*cursor++, Slot);
    restore_bounds(saved);
}

void __fastcall draw_group_detail_1001e9d0(CompiledGroup* group) {
    draw_filtered_list<3, &CompiledGroup::detail, &CompiledGroup::detail_count>(group);
}
void __fastcall draw_group_primary_1001e7e0(CompiledGroup* group) {
    draw_filtered_list<4, &CompiledGroup::draw, &CompiledGroup::draw_count>(group);
}
Byte __fastcall draw_group_all_1001e830(CompiledGroup* group) {
    Byte saved = 0;
    if (!track_bounds(group, saved)) return 0;
    auto* cursor = group->all;
    Byte result = 0;
    for (auto count = group->all_count; count != 0; --count) result |= call_child<Byte>(*cursor++, 5);
    restore_bounds(saved);
    return result;
}
void __fastcall capture_group_1001e890(CompiledGroup* group, void*, Word rectangle) {
    Byte saved = 0;
    if (!track_bounds(group, saved)) return;
    const auto count = group->all_count;
    if (count > 0) {
        auto* cursor = group->all;
        for (Count i = 0; i < count; ++i) call_child<void>(*cursor++, 6, rectangle);
    }
    restore_bounds(saved);
}
void __fastcall draw_group_combined_1001e950(CompiledGroup* group) {
    Byte saved = 0;
    if (!track_bounds(group, saved)) return;
    auto count = group->draw_count;
    auto* cursor = group->draw;
    for (; count != 0; --count) call_child<void>(*cursor++, 8);
    cursor = group->detail;
    for (count = group->detail_count; count != 0; --count) {
        const auto child = *cursor;
        // Native does not advance the detail cursor when it skips a primary child.
        if (!(child_flags(child) & primary_pass)) { ++cursor; call_child<void>(child, 8); }
    }
    restore_bounds(saved);
}
void __fastcall draw_group_extra_1001e8f0(CompiledGroup* group) {
    Byte saved = 0;
    if (!track_bounds(group, saved)) return;
    auto* cursor = group->draw;
    for (auto count = group->draw_count; count != 0; --count) {
        const auto child = *cursor++;
        if (child_flags(child) & extra_pass) call_child<void>(child, 9);
    }
    restore_bounds(saved);
}

template<unsigned Slot, class... Args>
void forward_lists(CompiledGroup* group, Args... args) {
    for (Count i = 0; i < group->draw_count; ++i) call_child<void>(group->draw[i], Slot, args...);
    for (Count i = 0; i < group->detail_count; ++i) call_child<void>(group->detail[i], Slot, args...);
}
void __fastcall forward_group_1001eaa0(CompiledGroup* group, void*, Word x, Word y, Word z) {
    forward_lists<10>(group, x, y, z);
}
void __fastcall forward_group_1001eb00(CompiledGroup* group, void*, Word x, Word y, Word z) {
    forward_lists<11>(group, x, y, z);
}
void __fastcall forward_group_1001eb60(CompiledGroup* group, void*, Word x, Word y) {
    forward_lists<12>(group, x, y);
}
void __fastcall forward_group_1001ea20(CompiledGroup* group) { forward_lists<13>(group); }
void __fastcall forward_group_1001ea60(CompiledGroup* group) { forward_lists<14>(group); }
Byte __fastcall query_group_1001ebc0(CompiledGroup* group) {
    Byte result = 0;
    for (Count i = 0; i < group->draw_count && !result; ++i) result = call_child<Byte>(group->draw[i], 15);
    for (Count i = 0; i < group->detail_count && !result; ++i) result = call_child<Byte>(group->detail[i], 15);
    return result;
}
void __fastcall forward_group_1001ec10(CompiledGroup* group) { forward_lists<16>(group); }

const void* const group_methods_10065f70[]{
    reinterpret_cast<const void*>(ogl_compiled_name_10016d90),
    reinterpret_cast<const void*>(delete_group_10016da0),
    reinterpret_cast<const void*>(finalize_group_10015f20),
    reinterpret_cast<const void*>(draw_group_detail_1001e9d0),
    reinterpret_cast<const void*>(draw_group_primary_1001e7e0),
    reinterpret_cast<const void*>(draw_group_all_1001e830),
    reinterpret_cast<const void*>(capture_group_1001e890),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(draw_group_combined_1001e950),
    reinterpret_cast<const void*>(draw_group_extra_1001e8f0),
    reinterpret_cast<const void*>(forward_group_1001eaa0),
    reinterpret_cast<const void*>(forward_group_1001eb00),
    reinterpret_cast<const void*>(forward_group_1001eb60),
    reinterpret_cast<const void*>(forward_group_1001ea20),
    reinterpret_cast<const void*>(forward_group_1001ea60),
    reinterpret_cast<const void*>(query_group_1001ebc0),
    reinterpret_cast<const void*>(forward_group_1001ec10),
};

Child compile_group_1001e4c0(void* descriptor, Word first, Word second) {
    const auto count = [&] { return ogl_module_field<Count>(descriptor, 0x3c); };
    if (count() <= 0) return nullptr;
    auto* const group = allocate_group();
    if (!group) return nullptr;
    copy_archive_bounds_10021b60(group->bounds,
        reinterpret_cast<const DescriptorCoordinate*>(static_cast<const Byte*>(descriptor) + 0x0c));
    auto* const children = allocate_words<Child>(count());
    // At 1001E53F/1001E54F the native function exits without releasing the group.
    if (!children) return nullptr;

    Count compiled = 0;
    bool compiled_all = true;
    for (; compiled < count(); ++compiled) {
        const auto entries = ogl_module_field<void* const*>(descriptor, 0x40);
        const auto child = acquire_ogl_resource_reader_10005f70(entries[compiled], first, second);
        if (!child) {
            compiled_all = false;
            break;
        }
        children[compiled] = child;
    }
    const bool installed = compiled_all && install_children_1001e610(*group, children, compiled);
    release_children(children, compiled);
    ogl_mem_free_10057d08(children);
    if (installed) return group;
    release_ogl_object_100060a0(group);
    return nullptr;
}
} // namespace

void __fastcall copy_ogl_archive_bounds_10021b60(void* storage, void*, const void* coordinates) {
    auto& bounds = *::new (storage) Bounds;
    copy_archive_bounds_10021b60(bounds, static_cast<const DescriptorCoordinate*>(coordinates));
}

// Internal descriptor helpers shared with CompiledLODSwitch.
void initialize_ogl_descriptor_bounds(void* storage, const void* coordinates,
                                      void* const* children, std::int32_t count) {
    auto& bounds = *::new (storage) Bounds;
    copy_archive_bounds_10021b60(bounds, static_cast<const DescriptorCoordinate*>(coordinates));
    if (!bounds.valid) derive_bounds_10021fe0(bounds, children, count);
}

bool finalize_ogl_descriptor_children(void* volatile* children, std::int32_t count) {
    return finalize_children_100162a0(children, count);
}

bool is_ogl_material_reference(void* child) {
    return is_material_ref(child);
}

// 100226F0 is the cdecl tail entry into 1001E4C0.
void* __cdecl create_ogl_group_descriptor_100226f0(void* descriptor, Word first, Word second) {
    return compile_group_1001e4c0(descriptor, first, second);
}
} // namespace nr::graphics
