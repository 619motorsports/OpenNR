#include "../platform/msvc_alias.h"
#include "ogl_renderer_factories.h"

#include "ogl_compiled_state.h"
#include "ogl_crt_error.h"
#include "ogl_depth_atlas.h"
#include "ogl_named_resource_virtuals.h"
#include "ogl_profile_export_leaves.h"
#include "ogl_resource_partition.h"
#include <intrin.h>

namespace nr::graphics {

std::uint8_t __stdcall ogl_constant_byte_10022850(std::uint32_t);
const char* __cdecl ogl_compiled_name_100229e0();

alignas(void*) std::uint8_t ogl_scene_default_object_1007a540[sizeof(void*)]{};
alignas(void*) std::uint8_t ogl_scene_cache_1007a560[0x48]{};
alignas(void*) std::uint8_t ogl_scene_cache_1007a5f8[0x48]{};

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

using VoidMethod = void (__thiscall*)(void*);
using SetMethod = void (__thiscall*)(void*, void*);
using LookupMethod = Word (__thiscall*)(void*, const char*, void**);
using DeleteMethod = void* (__thiscall*)(void*, Word);

Byte* at(void* object, std::size_t offset) {
    return static_cast<Byte*>(object) + offset;
}

template<class Method> Method method_at(void* object, std::size_t offset) {
    return ogl_module_field<Method>(ogl_module_field<void*>(object, 0), offset);
}

void* scene_owner(void* scene) { return ogl_module_field<void*>(scene, 0x46c); }
void* scene_transform(void* scene) { return ogl_module_field<void*>(scene, 0x474); }

extern void* const ogl_scene_cache_table_100661d0[6];
volatile Byte scene_cache_exit_flags_1007a53c;

// rend_ogl.dll 10022830
void* __fastcall delete_ogl_scene_cache_10022830(void* cache, void*, Byte flags) {
    ogl_module_store(cache, 0, ogl_scene_cache_table_100661d0);
    if (flags & 1u) ogl_mem_free_10057d08(cache);
    return cache;
}

// The default object uses the address point one cell into this table.
void* const ogl_scene_cache_table_100661d0[6] = {
    reinterpret_cast<void*>(&delete_ogl_scene_cache_10022830),
    reinterpret_cast<void*>(&ogl_shared_exit_callback_10057a30),
    reinterpret_cast<void*>(&ogl_default_false_10005b00),
    reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
    reinterpret_cast<void*>(&ogl_constant_byte_10022850),
    reinterpret_cast<void*>(&ogl_constant_byte_10022850),
};

template<Byte Bit, std::uint8_t* Cache>
void __cdecl restore_scene_cache_table() {
    const auto flags = scene_cache_exit_flags_1007a53c;
    if (flags & Bit) return;
    ogl_module_store(Cache, 0, ogl_scene_cache_table_100661d0);
    scene_cache_exit_flags_1007a53c = flags | Bit;
}

template<Byte Bit, std::uint8_t* Cache>
void prepare_scene_cache() {
    ogl_module_store<Word>(Cache, 0x44, 0);
    ogl_module_store(Cache, 0, ogl_scene_cache_table_100661d0);
    register_ogl_exit_callback_100595d3(restore_scene_cache_table<Bit, Cache>);
}

Word __fastcall clone_ogl_scene_10022130(void* source, void*, void** output) {
    void* copy;
    if (ogl_mem_allocate_10057d0e(&copy, 0x4d3) && copy) {
        ogl_module_store<void**>(copy, 0, ogl_named_resource_table_10065550);
        ogl_module_store<Word>(copy, 8, 1);
        ogl_module_store<void**>(copy, 4, ogl_named_resource_table_100656d8);
        ogl_module_store<void*>(copy, 0x0c, nullptr);
        ogl_module_store<void*>(copy, 0x10, nullptr);
        ogl_module_store<Word>(copy, 0x54, 0xffffffffu);
        ogl_module_store<void*>(copy, 0x468, nullptr);
        ogl_module_store<void*>(copy, 0x46c, nullptr);
        ogl_module_store<void*>(copy, 0x470, ogl_scene_default_object_1007a540);
        ogl_module_store<void*>(copy, 0x474, nullptr);
        ogl_module_store<Byte>(copy, 0x4d2, 0);
        ogl_module_store<void**>(copy, 0, ogl_scene_table_100661f8);
        ogl_module_store<void**>(copy, 4, ogl_scene_reference_table_100661e8);
        std::memset(at(copy, 0x14), 0, 0x30);
        auto* const owner = scene_owner(source);
        ogl_module_store<Byte>(copy, 0x4d0, 0);
        if (bind_scene_transform_10022240(copy, owner)) {
            method_at<SetMethod>(copy, 0x0c)(copy, ogl_module_field<void*>(source, 0x470));
            method_at<SetMethod>(copy, 0x10)(copy, ogl_module_field<void*>(source, 0x0c));
            method_at<SetMethod>(copy, 0x18)(copy, ogl_module_field<void*>(source, 0x10));
            ogl_module_store(copy, 0x4d2, ogl_module_field<Byte>(source, 0x4d2));
            auto* const current_owner = scene_owner(source);
            method_at<VoidMethod>(current_owner, 0)(current_owner);
            *output = copy;
            return 1;
        }
        method_at<VoidMethod>(copy, 4)(copy);
    }
    *output = nullptr;
    return 0;
}

void replace_scene_interface(void* scene, std::size_t offset, void* replacement) {
    if (replacement) method_at<VoidMethod>(replacement, 0)(replacement);
    if (auto* const old = ogl_module_field<void*>(scene, offset)) method_at<VoidMethod>(old, 4)(old);
    ogl_module_store(scene, offset, replacement);
}

void __fastcall set_ogl_scene_provider_100228a0(void* scene, void*, void* replacement) {
    if (!replacement) replacement = ogl_scene_default_object_1007a540;
    method_at<VoidMethod>(replacement, 0)(replacement);
    auto* const old = ogl_module_field<void*>(scene, 0x470);
    method_at<VoidMethod>(old, 4)(old);
    ogl_module_store(scene, 0x470, replacement);
}

void __fastcall set_ogl_scene_callback_100228d0(void* scene, void*, void* replacement) {
    replace_scene_interface(scene, 0x0c, replacement);
}

void __fastcall set_ogl_scene_second_callback_10022910(void* scene, void*, void* replacement) {
    replace_scene_interface(scene, 0x10, replacement);
}

// Named lookups all use the same tree search, but the type-0 view has a
// different adjustment and the type-2 path retains before returning.
template<Word Type>
Word find_named_scene_view(void* owner, const char* input, void** name_home, void** volatile* output_home) {
    char name[32];
    ogl_strncpy_10059c00(name, input, 32);
    auto* tree = ogl_module_field<void*>(ogl_shader_registry_1007a660, 0);
    if (!tree) tree = at(owner, 0x0c);

    void* iterator;
    if (ogl_module_field<Word>(tree, 0)) {
        struct Key { char name[32]; void* value; } key;
        NR_ASSERT_LAYOUT_32((sizeof(Key) == 36), "");
        auto* const root = ogl_module_field<void*>(tree, 0x0c);
        ogl_strncpy_10059c00(key.name, name, 32);
        key.value = ogl_module_field<void*>(root, 0x30);
        iterator = find_ogl_scalar_registry_10023150(tree, nullptr, name_home, &key);
    } else {
        iterator = end_ogl_texture_cache_10006140(tree, nullptr, name_home);
    }
    auto* const node = ogl_module_field<void*>(iterator, 0);
    if (node != at(tree, 4)) {
        auto* const entry = ogl_module_field<void*>(node, 0x30);
        if (ogl_module_field<Word>(entry, 4) == Type) {
            constexpr Word owner_offset = Type == 0 ? 0x30 : 0x2c;
            constexpr Word view_offset = Type == 0 ? 0x2c : 0x34;
            const auto identity = reinterpret_cast<std::uintptr_t>(entry) - owner_offset;
            auto* const view = identity ? reinterpret_cast<void*>(identity + view_offset) : nullptr;
            if constexpr (Type == 2) {
                const auto retain = method_at<VoidMethod>(view, 0);
                **output_home = view;
                retain(view);
            } else {
                **output_home = view;
            }
            return 1;
        }
    }
    **output_home = nullptr;
    return 0;
}

__declspec(noinline) Word __fastcall find_ogl_scene_transform_10022940(void* scene, void*,
    const char* volatile name, void** volatile output) {
    if (!name) {
        auto* const transform = scene_transform(scene);
        *output = transform ? at(transform, 0x2c) : nullptr;
        return 1;
    }
    auto* const home = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    return find_named_scene_view<0>(scene_owner(scene), name, home,
        reinterpret_cast<void** volatile*>(home + 1));
}

template<Word Type>
__declspec(noinline) Word __fastcall find_ogl_scene_named_view(void* scene, void*,
    const char* volatile name, void** volatile) {
    auto* const home = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    return find_named_scene_view<Type>(scene_owner(scene), name, home,
        reinterpret_cast<void** volatile*>(home + 1));
}

Word __attribute__((thiscall)) find_ogl_scene_scalar_100229a0(void* scene, const char* name, void** output) {
    auto* const owner = scene_owner(scene);
    const auto method = method_at<LookupMethod>(owner, 0x0c);
    [[clang::musttail]] return method(owner, name, output);
}

// These two tail thunks forward the native stack and return registers unchanged.
// Their dispatch targets, not the thunks, own the public stack cleanup.
void __attribute__((thiscall)) forward_ogl_archive_owner_10022860(void* owner) {
    auto* const resource = ogl_module_field<void*>(owner, 8);
    const auto method = method_at<VoidMethod>(resource, 0x40);
    [[clang::musttail]] return method(resource);
}

void __attribute__((thiscall)) forward_ogl_scene_owner_100229d0(void* scene) {
    auto* const owner = scene_owner(scene);
    const auto method = method_at<VoidMethod>(owner, 0x10);
    [[clang::musttail]] return method(owner);
}

template<std::size_t Slot>
void __attribute__((thiscall)) forward_ogl_scene_transform_three(void* scene, Word first, Word second, Word third) {
    auto* const transform = scene_transform(scene);
    if (!transform) return;
    using Method = void (__thiscall*)(void*, Word, Word, Word);
    if constexpr (Slot == 0x28) {
        auto& home = static_cast<volatile Word&>(third);
        const auto captured = home;
        const auto method = method_at<Method>(transform, Slot);
        home = captured;
        [[clang::musttail]] return method(transform, first, second, captured);
    } else {
        const auto method = method_at<Method>(transform, Slot);
        [[clang::musttail]] return method(transform, first, second, third);
    }
}

void __attribute__((thiscall)) forward_ogl_scene_transform_pair_100222f0(void* scene, Word first, Word second) {
    auto* const transform = scene_transform(scene);
    if (!transform) return;
    using Method = void (__thiscall*)(void*, Word, Word);
    const auto method = method_at<Method>(transform, 0x30);
    [[clang::musttail]] return method(transform, first, second);
}

template<std::size_t AddressPoint>
__declspec(noinline) void* __fastcall delete_ogl_partition_suffix(void* node, void*, Word flags) {
    const auto left_leaf = ogl_module_field<Byte>(node, 0x3c);
    ogl_module_store(node, 0, ogl_scene_partition_table_100673a8 + AddressPoint);
    if (!left_leaf) {
        if (auto* const left = ogl_module_field<void*>(node, 0x40)) method_at<DeleteMethod>(left, 0)(left, 1);
    }
    const auto right_leaf = ogl_module_field<Byte>(node, 0x3d);
    ogl_module_store<Byte>(node, 0x3c, 1);
    ogl_module_store<void*>(node, 0x40, nullptr);
    if (!right_leaf) {
        if (auto* const right = ogl_module_field<void*>(node, 0x44)) method_at<DeleteMethod>(right, 0)(right, 1);
    }
    const auto free_node = flags & 1u;
    ogl_module_store<Byte>(node, 0x3d, 1);
    ogl_module_store<void*>(node, 0x44, nullptr);
    if (free_node) ogl_mem_free_10057d08(node);
    return node;
}
} // namespace

void __cdecl initialize_ogl_scene_default_1001d390() {
    // 1006A184 -> 1001D390 -> 1001D3A0. Only the vptr is initialized.
    ogl_module_store(ogl_scene_default_object_1007a540, 0, ogl_scene_cache_table_100661d0 + 1);
}

// rend_ogl.dll 1001D2D0 and 1001D330.
void __cdecl initialize_ogl_static_1001d2d0() { prepare_scene_cache<1, ogl_scene_cache_1007a560>(); }
void __cdecl initialize_ogl_static_1001d330() { prepare_scene_cache<2, ogl_scene_cache_1007a5f8>(); }

// 100661F4 is the nonrelocated zero before the independent 100661F8 table.
__declspec(allocate(".rdata")) void* ogl_scene_reference_table_100661e8[3] = {
    reinterpret_cast<void*>(&retain_ogl_named_secondary_100317b0),
    reinterpret_cast<void*>(&release_ogl_named_secondary_10057d00),
    reinterpret_cast<void*>(&delete_ogl_scene_reference_100229f0),
};

__declspec(allocate(".rdata")) void* ogl_scene_table_100661f8[18] = {
    reinterpret_cast<void*>(&retain_ogl_named_resource_10055410),
    reinterpret_cast<void*>(&release_ogl_named_resource_10055420),
    reinterpret_cast<void*>(&clone_ogl_scene_10022130),
    reinterpret_cast<void*>(&set_ogl_scene_provider_100228a0),
    reinterpret_cast<void*>(&set_ogl_scene_callback_100228d0),
    reinterpret_cast<void*>(&ogl_profile_KeyName_10022900),
    reinterpret_cast<void*>(&set_ogl_scene_second_callback_10022910),
    reinterpret_cast<void*>(&find_ogl_scene_transform_10022940),
    reinterpret_cast<void*>(&find_ogl_scene_named_view<2>), // 10022990 -> 100217E0
    reinterpret_cast<void*>(&find_ogl_scene_scalar_100229a0),
    reinterpret_cast<void*>(&find_ogl_scene_named_view<3>), // 100229B0 -> 10021660
    reinterpret_cast<void*>(&find_ogl_scene_named_view<4>), // 100229C0 -> 10021720
    reinterpret_cast<void*>(&forward_ogl_scene_owner_100229d0),
    reinterpret_cast<void*>(&forward_ogl_scene_transform_three<0x2c>), // 100222D0
    reinterpret_cast<void*>(&forward_ogl_scene_transform_pair_100222f0),
    reinterpret_cast<void*>(&forward_ogl_scene_transform_three<0x28>), // 100222B0
    reinterpret_cast<void*>(&capture_ogl_instance_100224d0),
    reinterpret_cast<void*>(&ogl_compiled_name_100229e0),
};

__declspec(allocate(".rdata")) void* ogl_archive_owner_table_10066240[5] = {
    reinterpret_cast<void*>(&retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(&release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(&delete_ogl_archive_owner_10022870),
    reinterpret_cast<void*>(&read_ogl_scalar_interface_100215a0),
    reinterpret_cast<void*>(&forward_ogl_archive_owner_10022860),
};

__declspec(allocate(".rdata")) void* ogl_scene_partition_table_100673a8[5] = {
    reinterpret_cast<void*>(&delete_ogl_scene_partition_10056f50),
    reinterpret_cast<void*>(&delete_ogl_resource_partition_10056dd0),
    reinterpret_cast<void*>(&delete_ogl_partition_suffix<2>), // 10056E30
    reinterpret_cast<void*>(&delete_ogl_partition_suffix<3>), // 10056E90
    reinterpret_cast<void*>(&delete_ogl_partition_suffix<4>), // 10056EF0
};

} // namespace nr::graphics
