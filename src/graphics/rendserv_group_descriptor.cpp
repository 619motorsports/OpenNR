#include "rendserv_descriptor_registry.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

namespace nr::graphics {
extern "C" {
void __fastcall rendserv_control_retain_secondary_10014280(void*);
bool __fastcall rendserv_control_release_secondary_10014290(void*);
void __fastcall rendserv_copy_archive_bounds_10013710(void*, void*, const void*);
RendservRefCounted* __cdecl rendserv_allocate_material_ref_1000f440(
    const void*, std::uint32_t, RendservRefCounted*, RendservRefCounted*);
extern void* volatile rendserv_scene_preview_scratch_10042dcc;
}

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Child = RendservRefCounted*;
using Table = const void* const*;

struct Bounds {
    float ends[6];
    std::uint8_t valid;
};

struct CompiledGroup {
    RendservRefCounted ref;
    Table volatile archive;
    Word flags;
    Bounds bounds;
    Count draw_count;
    Count detail_count;
    Child* draw;
    Child* detail;
};

static_assert(sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18);
static_assert(sizeof(CompiledGroup) == 0x3c && offsetof(CompiledGroup, ref) == 0 &&
              offsetof(CompiledGroup, archive) == 0x08 && offsetof(CompiledGroup, flags) == 0x0c &&
              offsetof(CompiledGroup, bounds) == 0x10 && offsetof(CompiledGroup, draw_count) == 0x2c &&
              offsetof(CompiledGroup, detail_count) == 0x30 && offsetof(CompiledGroup, draw) == 0x34 &&
              offsetof(CompiledGroup, detail) == 0x38);

constexpr Word draw_pass = 0x08;
constexpr Word detail_pass = 0x10;
constexpr Word extra_draw_pass = 0x20;
constexpr Word draw_mask = draw_pass | extra_draw_pass;

RendservDescriptorRegistration group_descriptor_10042a40;
extern const void* const group_tables_10034aa8[10];

template<class T>
T read_at(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}

template<class Result, class... Args>
Result call_child(Child child, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(Child, Args...);
    return reinterpret_cast<Method>(const_cast<void*>(child->table[slot]))(child, args...);
}

void call_archive(Child child, unsigned slot) {
    auto* const archive = reinterpret_cast<Table volatile*>(reinterpret_cast<std::byte*>(child) + 8);
    using Method = void (__thiscall*)(Table volatile*);
    reinterpret_cast<Method>(const_cast<void*>((*archive)[slot]))(archive);
}

Word child_flags(Child child) { return read_at<Word>(child, 0x0c); }

template<class T>
T* allocate(std::size_t count) {
    if (count > static_cast<std::size_t>(-1) / sizeof(T)) return nullptr;
    void* home = nullptr;
    if (static_cast<int>(::_memAlloc(&home, static_cast<unsigned long>(count * sizeof(T)))) == 0)
        return nullptr;
    return static_cast<T*>(home);
}

void free_if_present(void* storage) {
    if (storage) ::_memFree(storage);
}

CompiledGroup* allocate_group() {
    auto* const storage = allocate<CompiledGroup>(1);
    if (!storage) return nullptr;
    auto* const group = ::new (storage) CompiledGroup;
    group->ref.references = 1;
    group->flags = 0;
    for (auto& end : group->bounds.ends) end = 0.0f;
    group->bounds.valid = 0;
    group->draw_count = 0;
    group->detail_count = 0;
    group->draw = nullptr;
    group->detail = nullptr;
    group->ref.table = group_tables_10034aa8 + 2;
    group->archive = group_tables_10034aa8;
    return group;
}

void merge_bounds_10013440(Bounds& target, const float* source, std::uint8_t valid) {
    if (!target.valid) {
        target.valid = valid;
        std::memcpy(target.ends, source, sizeof target.ends);
        return;
    }
    for (unsigned i = 0; i != 6; ++i) {
        std::uint16_t status;
        __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                         : "=a"(status) : "m"(source[i]), "m"(target.ends[i]) : "st");
        if (i < 3 ? (status & 0x0500u) == 0x0100u : (status & 0x4100u) == 0)
            std::memcpy(&target.ends[i], &source[i], sizeof(float));
    }
}

void derive_bounds_10013bb0(Bounds& target, Child const* children, Count count) {
    constexpr char empty_name[] = "CompiledEmptyNode";
    for (Count i = 0; i < count; ++i) {
        auto* const child = children[i];
        if (const auto valid = read_at<std::uint8_t>(child, 0x28)) {
            const auto* source = reinterpret_cast<const float*>(reinterpret_cast<const std::byte*>(child) + 0x10);
            merge_bounds_10013440(target, source, valid);
        } else if (std::strncmp(call_child<const char*>(child, 0), empty_name, sizeof empty_name) != 0) {
            target.valid = 0;
            return;
        }
    }
}

bool install_children_10011330(CompiledGroup& group, Child const* children, Count count) {
    Count draw_count = 0, detail_count = 0;
    Word flags = group.flags;
    for (Count i = 0; i < count; ++i) {
        const auto child = child_flags(children[i]);
        flags |= child;
        if (child & draw_mask) ++draw_count;
        if (child & detail_pass) ++detail_count;
    }
    group.flags = flags;
    if (!group.bounds.valid) derive_bounds_10013bb0(group.bounds, children, count);

    if (draw_count) group.draw = allocate<Child>(draw_count);
    if (detail_count) group.detail = allocate<Child>(detail_count);
    if ((draw_count && !group.draw) || (detail_count && !group.detail)) {
        free_if_present(group.detail);
        free_if_present(group.draw);
        group.detail = nullptr;
        group.draw = nullptr;
        return false;
    }
    for (Count i = 0; i < count; ++i) {
        auto* const child = children[i];
        if (child_flags(child) & draw_mask) {
            group.draw[group.draw_count] = child;
            rendserv_ref_retain_10005290(child);
            ++group.draw_count;
        }
        if (child_flags(child) & detail_pass) {
            group.detail[group.detail_count] = child;
            rendserv_ref_retain_10005290(child);
            ++group.detail_count;
        }
    }
    return true;
}

void release_children(Child* children, Count count) {
    for (Count i = 0; i < count; ++i) rendserv_ref_release_10005260(children[i]);
}

const char* __fastcall group_name_1000f3e0() { return "CompiledGroup"; }

CompiledGroup* __fastcall delete_group_1000f3f0(CompiledGroup* group, void*, Word flags) {
    group->ref.table = group_tables_10034aa8 + 2;
    group->archive = group_tables_10034aa8;
    for (Count i = 0; i < group->draw_count; ++i) rendserv_ref_release_10005260(group->draw[i]);
    for (Count i = 0; i < group->detail_count; ++i) rendserv_ref_release_10005260(group->detail[i]);
    free_if_present(group->draw);
    free_if_present(group->detail);
    group->draw_count = group->detail_count = 0;
    group->draw = group->detail = nullptr;
    group->ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(group);
    return group;
}

bool finalize_children_1000e9d0(Child* children, Count count) {
    for (Count i = 0; i < count; ++i) {
        if (auto* const child = children[i]) {
            // Slot 2 takes the reference the array already owns.
            children[i] = call_child<Child>(child, 2);
            if (!children[i]) return false;
        }
    }
    return true;
}

bool is_material_ref(Child child) {
    const auto* name = call_child<const char*>(child, 0);
    for (const unsigned char expected : "compiledmaterialref") {
        auto actual = static_cast<unsigned char>(*name++);
        if (actual >= 'A' && actual <= 'Z') actual += 'a' - 'A';
        if (actual != expected) return false;
    }
    return true;
}

struct RegroupWorkspace {
    Child* pending;
    Child** partitions;
    Child* collected;
    Count* lengths;
    Count pending_count = 0;
    Count partition_count = 0;

    explicit RegroupWorkspace(std::size_t capacity)
        : pending(allocate<Child>(capacity)), partitions(allocate<Child*>(capacity)),
          collected(allocate<Child>(capacity)), lengths(allocate<Count>(capacity)) {}

    ~RegroupWorkspace() {
        for (Count i = 0; i < partition_count; ++i) release_children(partitions[i], length(i));
        for (Count i = 0; i < pending_count; ++i) {
            if (auto* const child = pending[i]) rendserv_ref_release_10005260(child);
        }
        for (Count i = 0; i < partition_count; ++i) ::_memFree(partitions[i]);
        free_if_present(partitions);
        free_if_present(pending);
        free_if_present(collected);
        free_if_present(lengths);
    }

    Count length(Count i) const { return lengths[i] < 0 ? -lengths[i] : lengths[i]; }

    void append(Child child) {
        pending[pending_count++] = child;
        call_archive(child, 0);
    }

    bool save_partition(Count count, bool same_material) {
        auto* const copy = allocate<Child>(count);
        if (!copy) {
            release_children(collected, count);
            return false;
        }
        std::memcpy(copy, collected, count * sizeof(Child));
        partitions[partition_count] = copy;
        lengths[partition_count++] = same_material ? count : -count;
        return true;
    }
};

bool split_materials_1000ea10(RegroupWorkspace& work) {
    for (Count i = 0; i < work.pending_count; ++i) {
        auto* const anchor = work.pending[i];
        if (!anchor || !is_material_ref(anchor)) continue;
        const auto material = read_at<Child>(anchor, 0x2c);
        Count matches = 0;
        for (Count j = i + 1; j < work.pending_count; ++j) {
            auto* const other = work.pending[j];
            if (other && is_material_ref(other) && read_at<Child>(other, 0x2c) == material) {
                work.collected[matches++] = other;
                work.pending[j] = nullptr;
            }
        }
        if (matches) {
            work.collected[matches++] = anchor;
            work.pending[i] = nullptr;
            if (!work.save_partition(matches, true)) return false;
        }
    }

    Count rest = 0;
    for (Count i = 0; i < work.pending_count; ++i) {
        if (auto* const child = work.pending[i]) {
            work.collected[rest++] = child;
            work.pending[i] = nullptr;
        }
    }
    work.pending_count = 0;
    return rest == 0 || work.save_partition(rest, false);
}

Child wrap_material_group_1000ed60(CompiledGroup& group) {
    const auto first = group.draw_count ? group.draw[0] : group.detail[0];
    auto* const wrapper = rendserv_allocate_material_ref_1000f440(
        &group.bounds, group.flags, read_at<Child>(first, 0x2c), &group.ref);
    if (!wrapper) return &group.ref;

    auto unwrap = [](Child* children, Count count) {
        for (Count i = 0; i < count; ++i) {
            auto* const material_ref = children[i];
            auto* const source = read_at<Child>(material_ref, 0x30);
            children[i] = source;
            call_archive(source, 0);
            call_archive(material_ref, 1);
        }
    };
    unwrap(group.draw, group.draw_count);
    unwrap(group.detail, group.detail_count);
    return wrapper;
}

Child build_group(Child const* children, Count count) {
    auto* const group = allocate_group();
    if (!group) return nullptr;
    if (install_children_10011330(*group, children, count)) return &group->ref;
    rendserv_ref_release_10005260(&group->ref);
    return nullptr;
}

Child rebuild_groups_1000ec60(RegroupWorkspace& work, Child fallback) {
    const auto count = work.partition_count;
    auto* const groups = allocate<Child>(count);
    if (!groups) return fallback;
    Count built = 0;
    while (built < count) {
        auto* const group = build_group(work.partitions[built], work.length(built));
        if (!group) break;
        groups[built++] = group;
    }

    auto* result = fallback;
    if (built == count) {
        for (Count i = 0; i < count; ++i) {
            if (work.lengths[i] > 0) groups[i] = wrap_material_group_1000ed60(*reinterpret_cast<CompiledGroup*>(groups[i]));
        }
        if (count == 1) {
            result = groups[0];
            built = 0; // The returned pointer takes this reference.
        } else if (auto* const wrapper = build_group(groups, count)) {
            result = wrapper;
        }
    }
    release_children(groups, built);
    ::_memFree(groups);
    return result;
}

Child regroup(CompiledGroup& group) {
    RegroupWorkspace work(static_cast<std::size_t>(group.draw_count) + group.detail_count);
    if (!work.pending || !work.partitions || !work.collected || !work.lengths) return &group.ref;

    for (Count i = 0; i < group.draw_count; ++i) work.append(group.draw[i]);
    for (Count i = 0; i < group.detail_count; ++i) {
        auto* const child = group.detail[i];
        if (!(child_flags(child) & draw_pass)) work.append(child);
    }
    if (!split_materials_1000ea10(work)) return &group.ref;
    return rebuild_groups_1000ec60(work, &group.ref);
}

Child __fastcall finalize_group_1000e650(CompiledGroup* group) {
    if (!finalize_children_1000e9d0(group->draw, group->draw_count) ||
        !finalize_children_1000e9d0(group->detail, group->detail_count)) {
        rendserv_ref_release_10005260(&group->ref);
        return nullptr;
    }
    auto* const result = regroup(*group);
    if (result != &group->ref) rendserv_ref_release_10005260(&group->ref);
    return result;
}

#pragma pack(push, 1)
struct PlaneComponent { float value; };
#pragma pack(pop)

bool behind_plane(const float* box, const PlaneComponent* plane, bool far_corner) {
    const unsigned signs = ((read_at<Word>(plane, 0) >> 29) & 4u) |
                           ((read_at<Word>(plane, 4) >> 30) & 2u) |
                            (read_at<Word>(plane, 8) >> 31);
    const unsigned corner = far_corner ? signs ^ 7u : signs;
    const auto& x = box[(corner & 4) ? 3 : 0];
    const auto& y = box[(corner & 2) ? 4 : 1];
    const auto& z = box[(corner & 1) ? 5 : 2];
    const bool y_first = (corner & 3) == 2;
    const auto& first = y_first ? y : z;
    const auto& second = y_first ? z : y;
    const auto& first_normal = plane[y_first ? 1 : 2];
    const auto& second_normal = plane[y_first ? 2 : 1];
    const auto first_product = static_cast<long double>(first) * first_normal.value;
    const auto second_product = static_cast<long double>(second) * second_normal.value;
    const auto yz = first_product + second_product;
    const auto dot = yz + static_cast<long double>(x) * plane[0].value;
    const auto edge = -static_cast<long double>(plane[3].value);
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(edge), "u"(dot) : "st", "st(1)");
    return (status & 0x0500u) == 0x0100u;
}

volatile std::uint8_t& cull_state(void* scratch) {
    return *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::byte*>(scratch) + 0x20b0);
}

bool cull_100244d0(void* scratch, const Bounds& bounds, std::uint8_t& saved) {
    auto& state = cull_state(scratch);
    saved = state;
    if (!bounds.valid || saved) return true;

    const auto* const record = read_at<const std::byte*>(scratch, 0x2032);
    for (unsigned i = 0; i != 6; ++i) {
        const auto* plane = reinterpret_cast<const PlaneComponent*>(record + 0x64 + i * 0x14);
        if (behind_plane(bounds.ends, plane, false)) {
            state = 0;
            return false;
        }
    }
    for (unsigned i = 0; i != 6; ++i) {
        const auto* plane = reinterpret_cast<const PlaneComponent*>(record + 0x64 + i * 0x14);
        if (behind_plane(bounds.ends, plane, true)) {
            state = 0;
            return true;
        }
    }
    state = 1;
    return true;
}

bool cull_100244d0(const Bounds& bounds, std::uint8_t& saved) {
    return cull_100244d0(rendserv_scene_preview_scratch_10042dcc, bounds, saved);
}

void __fastcall draw_group_detail_100115f0(CompiledGroup* group) {
    std::uint8_t saved;
    if (!cull_100244d0(group->bounds, saved)) return;
    auto* child = group->detail;
    for (auto count = group->detail_count; count > 0; --count) call_child<void>(*child++, 3);
    cull_state(rendserv_scene_preview_scratch_10042dcc) = saved;
}

void __fastcall draw_group_primary_100114c0(CompiledGroup* group) {
    std::uint8_t saved;
    if (!cull_100244d0(group->bounds, saved)) return;
    auto* child = group->draw;
    for (auto count = group->draw_count; count > 0; --count) call_child<void>(*child++, 4);
    cull_state(rendserv_scene_preview_scratch_10042dcc) = saved;
}

void __fastcall draw_group_combined_10011570(CompiledGroup* group) {
    std::uint8_t saved;
    if (!cull_100244d0(group->bounds, saved)) return;
    auto* child = group->draw;
    for (auto count = group->draw_count; count > 0; --count) call_child<void>(*child++, 5);

    child = group->detail;
    for (auto count = group->detail_count; count > 0; --count) {
        // The native detail cursor advances only when the child is drawn.
        if (!(child_flags(*child) & draw_pass)) call_child<void>(*child++, 5);
    }
    cull_state(rendserv_scene_preview_scratch_10042dcc) = saved;
}

void __fastcall draw_group_extra_10011510(CompiledGroup* group) {
    std::uint8_t saved;
    if (!cull_100244d0(group->bounds, saved)) return;
    auto* child = group->draw;
    for (auto count = group->draw_count; count > 0; --count, ++child) {
        if (child_flags(*child) & extra_draw_pass) call_child<void>(*child, 6);
    }
    cull_state(rendserv_scene_preview_scratch_10042dcc) = saved;
}

void __fastcall setup_group_10011640(CompiledGroup* group, void*, Word value) {
    for (Count i = 0; i < group->draw_count; ++i) call_child<void>(group->draw[i], 7, value);
    for (Count i = 0; i < group->detail_count; ++i) call_child<void>(group->detail[i], 7, value);
}

const void* const group_tables_10034aa8[]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
    reinterpret_cast<const void*>(group_name_1000f3e0),
    reinterpret_cast<const void*>(delete_group_1000f3f0),
    reinterpret_cast<const void*>(finalize_group_1000e650),
    reinterpret_cast<const void*>(draw_group_detail_100115f0),
    reinterpret_cast<const void*>(draw_group_primary_100114c0),
    reinterpret_cast<const void*>(draw_group_combined_10011570),
    reinterpret_cast<const void*>(draw_group_extra_10011510),
    reinterpret_cast<const void*>(setup_group_10011640),
};

Child __cdecl compile_group_100111f0(void* descriptor) {
    if (read_at<Count>(descriptor, 0x3c) <= 0) return nullptr;
    auto* const group = allocate_group();
    if (!group) return nullptr;
    rendserv_copy_archive_bounds_10013710(&group->bounds, nullptr, static_cast<std::byte*>(descriptor) + 0x0c);
    auto* const children = allocate<Child>(read_at<Count>(descriptor, 0x3c));
    if (!children) {
        rendserv_ref_release_10005260(&group->ref);
        return nullptr;
    }

    Count compiled = 0;
    bool ok = true;
    while (compiled < read_at<Count>(descriptor, 0x3c)) {
        auto* const child_descriptor = read_at<void**>(descriptor, 0x40)[compiled];
        auto* const child = rendserv_compile_descriptor_10005130(child_descriptor);
        if (!child) {
            ok = false;
            break;
        }
        children[compiled++] = child;
    }
    ok = ok && install_children_10011330(*group, children, compiled);
    release_children(children, compiled);
    ::_memFree(children);
    if (ok) return &group->ref;
    rendserv_ref_release_10005260(&group->ref);
    return nullptr;
}

} // namespace

extern "C" void __fastcall rendserv_derive_bounds_10013bb0(void* root, void*, Child const* children, Count count) {
    auto* const bounds = reinterpret_cast<Bounds*>(static_cast<std::byte*>(root) + 0x10);
    derive_bounds_10013bb0(*bounds, children, count);
}

extern "C" bool __fastcall rendserv_cull_bounds_100244d0(void* scratch, void*, const void* bounds, std::uint8_t* saved) {
    return cull_100244d0(scratch, *static_cast<const Bounds*>(bounds), *saved);
}

extern "C" void __cdecl rendserv_register_group_descriptor_10010160() {
    rendserv_register_descriptor(&group_descriptor_10042a40, "GroupDescriptor", compile_group_100111f0);
}

} // namespace nr::graphics
