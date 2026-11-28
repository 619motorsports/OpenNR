#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_material_light.h"
#include "ogl_resource_reader_cache.h"

#include <cstddef>
#include <cstdint>
#include <intrin.h>
#include <new>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {

void __fastcall copy_ogl_archive_bounds_10021b60(void*, void*, const void*);
void __cdecl push_ogl_self_lighting_10052240(const void*, const void*, const void*);
void __cdecl pop_ogl_self_lighting_100523b0();
extern std::uint8_t ogl_saved_light_vector_1017a8a0[16];
extern std::uint8_t ogl_saved_light_vector_1017a88c[16];

std::uint32_t ogl_descriptor_depth_10071748 = 1;

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Table = const void* const*;

void copy_words(void* output, const void* input, unsigned words) {
    __movsd(static_cast<unsigned long*>(output), static_cast<const unsigned long*>(input), words);
}

bool exceeds_one(long double value) {
    constexpr float one = 1.0f;
    std::uint16_t status;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(one));
    return !(status & 0x4100u);
}

long double light_sum(unsigned offset) {
    return static_cast<long double>(ogl_module_field<float>(ogl_stored_ambient_1017a82c, offset))
        + ogl_module_field<float>(ogl_stored_diffuse_1017a804, offset);
}

struct Bounds {
    float low[3];
    float high[3];
    Byte valid;
    Byte padding[3];
};

#pragma pack(push, 1)
struct SelfLighting {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    Bounds bounds;
    Byte enabled[3];
    float colors[9];
    void* child;
};
#pragma pack(pop)

static_assert(sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18);
static_assert(sizeof(SelfLighting) == 0x57 && offsetof(SelfLighting, bounds) == 0x10 &&
              offsetof(SelfLighting, enabled) == 0x2c && offsetof(SelfLighting, colors) == 0x2f &&
              offsetof(SelfLighting, child) == 0x53);

extern const void* const self_lighting_methods_10066508[17];
const void* const self_lighting_archive_10066500[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
};

template<class Result, class... Args>
Result call_child(void* child, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return reinterpret_cast<Method>(const_cast<void*>(ogl_module_field<Table>(child, 0)[slot]))(child, args...);
}

SelfLighting* __fastcall construct_self_lighting_10022ee0(void* storage) {
    auto* const object = ::new (storage) SelfLighting;
    object->references = 1;
    object->archive = ogl_pool_table_1006597c;
    object->flags = 0;
    for (unsigned i = 0; i != 3; ++i) {
        object->bounds.low[i] = 0;
        object->bounds.high[i] = 0;
    }
    object->bounds.valid = 0;
    for (unsigned i = 0; i != 3; ++i) object->enabled[i] = 0;
    object->methods = self_lighting_methods_10066508;
    object->archive = self_lighting_archive_10066500;
    for (float& component : object->colors) component = 1.0f;
    // Neither the child word nor the bounds padding is initialized here.
    return object;
}

void destroy_self_lighting_100213b0(SelfLighting* object) {
    object->methods = self_lighting_methods_10066508;
    object->archive = self_lighting_archive_10066500;
    release_ogl_object_100060a0(ogl_module_field<void*>(object, 0x53));
    object->child = nullptr;
    object->methods = ogl_pool_table_100658bc;
}

void* __fastcall delete_self_lighting_10022fa0(SelfLighting* object, void*, Word flags) {
    destroy_self_lighting_100213b0(object);
    if ((flags & 1u) && object) ogl_mem_free_10057d08(object);
    return object;
}

void* __fastcall finalize_self_lighting_10016bd0(SelfLighting* object) {
    if (auto* child = object->child) {
        object->child = call_child<void*>(child, 2);
        if (!object->child) {
            release_ogl_object_100060a0(object);
            return nullptr;
        }
    }
    return object;
}

const char* __fastcall self_lighting_name_10022f90(SelfLighting*) { return "CompiledSelfLighting"; }

void scoped_draw(SelfLighting* object, Word flag, unsigned slot) {
    if (!(object->flags & flag)) return;
    const auto* bytes = reinterpret_cast<const Byte*>(object);
    push_ogl_self_lighting_10052240(object->enabled[0] ? bytes + 0x2f : nullptr,
        object->enabled[1] ? bytes + 0x3b : nullptr, object->enabled[2] ? bytes + 0x47 : nullptr);
    call_child<void>(object->child, slot);
    pop_ogl_self_lighting_100523b0();
}

void __fastcall draw_detail_10021340(SelfLighting* object) { scoped_draw(object, 0x10, 3); }
void __fastcall draw_primary_10021250(SelfLighting* object) { scoped_draw(object, 0x08, 4); }
bool __fastcall self_lighting_false_100212b0(SelfLighting*) { return false; }
void __fastcall self_lighting_empty_100212c0(SelfLighting*, void*, Word) {}
void __fastcall forward_slot_eight_10021330(SelfLighting* object) { call_child<void>(object->child, 8); }
void __fastcall draw_extra_100212d0(SelfLighting* object) { scoped_draw(object, 0x20, 9); }

void __fastcall forward_three_words_10022f50(SelfLighting* object, void*, Word a, Word b, Word c) {
    if (auto* child = object->child) call_child<void>(child, 10, a, b, c);
}
void __fastcall forward_slot_thirteen_10022f70(SelfLighting* object) {
    if (auto* child = object->child) call_child<void>(child, 13);
}
void __fastcall forward_slot_fourteen_10022f80(SelfLighting* object) {
    if (auto* child = object->child) call_child<void>(child, 14);
}
Byte __fastcall forward_slot_fifteen_100213a0(SelfLighting* object) {
    if (auto* child = object->child) return call_child<Byte>(child, 15);
    return 1;
}

const void* const self_lighting_methods_10066508[17]{
    reinterpret_cast<const void*>(self_lighting_name_10022f90),
    reinterpret_cast<const void*>(delete_self_lighting_10022fa0),
    reinterpret_cast<const void*>(finalize_self_lighting_10016bd0),
    reinterpret_cast<const void*>(draw_detail_10021340),
    reinterpret_cast<const void*>(draw_primary_10021250),
    reinterpret_cast<const void*>(self_lighting_false_100212b0),
    reinterpret_cast<const void*>(self_lighting_empty_100212c0),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(forward_slot_eight_10021330),
    reinterpret_cast<const void*>(draw_extra_100212d0),
    reinterpret_cast<const void*>(forward_three_words_10022f50),
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
    reinterpret_cast<const void*>(ogl_empty_two_words_10005c80),
    reinterpret_cast<const void*>(forward_slot_thirteen_10022f70),
    reinterpret_cast<const void*>(forward_slot_fourteen_10022f80),
    reinterpret_cast<const void*>(forward_slot_fifteen_100213a0),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
};

long double extent(const void* bounds, unsigned axis) {
    return static_cast<long double>(ogl_module_field<float>(bounds, 12 + axis * 4))
        - ogl_module_field<float>(bounds, axis * 4);
}

bool archive_bounds_are_smaller(const void* archive, const void* child) {
    const auto cx = extent(child, 0);
    const auto cy = extent(child, 1);
    const auto cz = extent(child, 2);
    const auto ax = extent(archive, 0);
    const auto ay = extent(archive, 1);
    // Native spills only the archive Z extent to binary32.
    const volatile float az = extent(archive, 2);
    const auto child_area = (cz * cy + cz * cx) + cy * cx;
    const auto archive_area = (static_cast<long double>(az) * ay + static_cast<long double>(az) * ax) + ay * ax;
    std::uint16_t status;
    __asm__ volatile("fcom %%st(1); fnstsw %%ax" : "=a"(status) : "t"(archive_area), "u"(child_area));
    return (status & 0x4500u) == 0x0100u;
}

void* compile_self_lighting_10021090(void* descriptor, Word first, Word second) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(SelfLighting)) || !storage) return nullptr;
    auto* const object = construct_self_lighting_10022ee0(storage);
    auto* const child_descriptor = ogl_module_field<void*>(descriptor, 0x87);
    if (child_descriptor) {
        for (unsigned i = 0; i != 3; ++i)
            object->enabled[i] = ogl_module_field<Byte>(descriptor, 0x3c + i);
        for (unsigned i = 0; i != 9; ++i)
            object->colors[i] = static_cast<float>(ogl_module_field<double>(descriptor, 0x3f + 8 * i));
        const auto depth = ogl_descriptor_depth_10071748 + 1u;
        if (static_cast<std::int32_t>(depth) < 32) {
            ogl_descriptor_depth_10071748 = depth;
            object->child = acquire_ogl_resource_reader_10005f70(child_descriptor, first, second);
            --ogl_descriptor_depth_10071748;
            if (auto* child = object->child) {
                object->flags |= ogl_module_field<Word>(child, 0x0c);
                alignas(4) Byte archive_bounds[sizeof(Bounds)];
                copy_ogl_archive_bounds_10021b60(archive_bounds, nullptr, static_cast<const Byte*>(descriptor) + 0x0c);
                auto* const child_bounds = static_cast<Byte*>(child) + 0x10;
                if (archive_bounds[0x18] && (!child_bounds[0x18] || archive_bounds_are_smaller(archive_bounds, child_bounds)))
                    copy_words(child_bounds, archive_bounds, sizeof(Bounds) / sizeof(Word));
                object->bounds.valid = 0;
                return object;
            }
        }
    }
    // Both branches before acquisition use the normal release path, including its
    // read of the allocator's untouched child word at +0x53.
    release_ogl_object_100060a0(object);
    return nullptr;
}
} // namespace

// 10052240. Each push replaces the one saved light bank.
void __cdecl push_ogl_self_lighting_10052240(const void* diffuse, const void*, const void* ambient) {
    copy_words(ogl_saved_light_vector_1017a8a0, ogl_stored_ambient_1017a82c, 4);
    copy_words(ogl_saved_light_vector_1017a88c, ogl_stored_diffuse_1017a804, 4);
    if (diffuse) copy_words(ogl_stored_diffuse_1017a804, diffuse, 4);
    if (ambient) copy_words(ogl_stored_ambient_1017a82c, ambient, 4);
    auto* rgb = ogl_lighting_inputs_10072430 + 4;
    copy_words(ogl_lighting_inputs_10072430 + 0x20, rgb, 3);

    // Y is compared live; X and Z are read after binary32 rounding.
    ogl_module_store(rgb, 0, static_cast<float>(light_sum(0)));
    const auto y = light_sum(4);
    ogl_module_store(rgb, 4, static_cast<float>(y));
    ogl_module_store(rgb, 8, static_cast<float>(light_sum(8)));
    if (exceeds_one(ogl_module_field<float>(rgb, 0))) ogl_module_store(rgb, 0, 1.0f);
    if (exceeds_one(y)) ogl_module_store(rgb, 4, 1.0f);
    const bool clamp_z = exceeds_one(ogl_module_field<float>(rgb, 8));
    ogl_module_store(ogl_depth_atlas_view_1017a91c, 0, Word{1});
    if (clamp_z) ogl_module_store(rgb, 8, 1.0f);
}

// 100523B0. Restore the saved vectors and RGB as raw words.
void __cdecl pop_ogl_self_lighting_100523b0() {
    copy_words(ogl_stored_ambient_1017a82c, ogl_saved_light_vector_1017a8a0, 4);
    copy_words(ogl_stored_diffuse_1017a804, ogl_saved_light_vector_1017a88c, 4);
    copy_words(ogl_lighting_inputs_10072430 + 4, ogl_lighting_inputs_10072430 + 0x20, 3);
    ogl_module_store(ogl_depth_atlas_view_1017a91c, 0, Word{1});
}

void* __cdecl create_ogl_self_lighting_descriptor_100227b0(void* descriptor, Word first, Word second) {
    return compile_self_lighting_10021090(descriptor, first, second);
}

} // namespace nr::graphics
