#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;
using Methods = const void* const*;

extern const void* const dxg_compiled_root_table_10097670[2];
void* __fastcall construct_dxg_compiled_node_10017710(void*);
Byte __cdecl release_node_100073d0(void*);
Byte __fastcall default_false_10005eb0(void*);
Byte __fastcall default_true_10005ef0(void*);
void __cdecl dxg_empty_exit_callback_10027a00();
void __fastcall default_one_word_10027a10(void*, void*, Word);
void __fastcall default_two_words_10033440(void*, void*, Word, Word);
void __fastcall default_three_words_1001d570(void*, void*, Word, Word, Word);

// These two cells are set by the compiled scene and world owners.
void* volatile dxg_light_scene_100c58a0;
void* volatile dxg_light_parent_100b6a9c;

namespace {
struct Vector { float x, y, z; };
struct InfiniteLight {
    Methods methods, node;
    Word refs;
    Vector first, second, direction;
};
struct PointLight {
    Methods methods, node;
    Word refs;
    Methods archive;
    Word flags;
    Vector lower, upper;
    Byte bounds_valid, padding[3];
    Vector first, second, position;
    Word extra;
    float range;
};
struct PointLightList {
    Int count, capacity;
    Word growth;
    PointLight** entries;
};
NR_ASSERT_LAYOUT_32((sizeof(InfiniteLight) == 0x30 && offsetof(InfiniteLight, direction) == 0x24), "");
NR_ASSERT_LAYOUT_32((sizeof(PointLight) == 0x5c && offsetof(PointLight, archive) == 0x0c &&
              offsetof(PointLight, bounds_valid) == 0x2c && offsetof(PointLight, range) == 0x58), "");
NR_ASSERT_LAYOUT_32((sizeof(PointLightList) == 16), "");

extern const void* const infinite_node_10097654[2];
extern const void* const infinite_methods_1009765c[5];
extern const void* const point_archive_10097678[2];
extern const void* const point_node_10097680[18];
extern const void* const point_methods_100976c8[6];

template<class T> T read_at(const void* base, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(base) + offset, sizeof value);
    return value;
}

// 10017560 / 10017570. The compiled node starts one pointer into either light.
void __fastcall retain_light_10017560(void* light) {
    const Word refs = read_at<Word>(light, 8) + 1;
    std::memcpy(static_cast<Byte*>(light) + 8, &refs, sizeof refs);
}
Byte __fastcall release_light_10017570(void* light) {
    return release_node_100073d0(light ? static_cast<Byte*>(light) + 4 : nullptr);
}

// 10060510. Preserve the native direction when the input length is negligible.
void normalize_direction_10060510(Vector& direction) {
    const auto x = static_cast<long double>(direction.x);
    const auto y = static_cast<long double>(direction.y);
    const auto z = static_cast<long double>(direction.z);
    const auto length = __builtin_sqrtl((x * x + y * y) + z * z);
    if (length < 0x1.79ca1p-67f) {
        direction = {1.f, 0.f, 0.f};
    } else {
        const auto inverse = 1.0L / length;
        direction = {static_cast<float>(x * inverse), static_cast<float>(y * inverse),
                     static_cast<float>(z * inverse)};
    }
}
void __fastcall set_infinite_direction_10017590(InfiniteLight* light, void*, float x, float y, float z) {
    light->direction = {x, y, z};
    normalize_direction_10060510(light->direction);
}
void __fastcall set_infinite_first_100175c0(InfiniteLight* light, void*, const Vector* value) { light->first = *value; }
void __fastcall set_infinite_second_100175e0(InfiniteLight* light, void*, const Vector* value) { light->second = *value; }
const char* __fastcall infinite_name_10017600(void*) { return "InfiniteLight"; }
void* __fastcall delete_infinite_10017610(Byte* node, void*, Word flags) {
    auto* light = reinterpret_cast<InfiniteLight*>(node - 4);
    light->node = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(light);
    return light;
}

void __fastcall set_point_position_10017650(PointLight* light, void*, float x, float y, float z) {
    light->position = {x, y, z};
}
void __fastcall set_point_first_10017670(PointLight* light, void*, const Vector* value) { light->first = *value; }
void __fastcall set_point_second_10017690(PointLight* light, void*, const Vector* value) { light->second = *value; }
void __fastcall get_point_position_100176b0(PointLight* light, void*, Vector* value) { *value = light->position; }
const char* __fastcall point_name_100176d0(void*) { return "PointLight"; }
void* __fastcall delete_point_100176e0(Byte* node, void*, Word flags) {
    auto* light = reinterpret_cast<PointLight*>(node - 4);
    light->methods = point_methods_100976c8;
    light->archive = point_archive_10097678;
    light->node = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(light);
    return light;
}
void* __fastcall get_point_node_10019ee0(void* node) {
    return reinterpret_cast<std::uintptr_t>(node) == 4 ? nullptr : node;
}
void __fastcall retain_point_archive_10017750(Byte* archive) {
    ++reinterpret_cast<PointLight*>(archive - 0x0c)->refs;
}
Byte __fastcall release_point_archive_10017760(Byte* archive) {
    return release_light_10017570(archive - 0x0c);
}

#define LIGHT_SLOT(function) reinterpret_cast<const void*>(function)
const void* const infinite_node_10097654[2]{LIGHT_SLOT(infinite_name_10017600), LIGHT_SLOT(delete_infinite_10017610)};
const void* const infinite_methods_1009765c[5]{
    LIGHT_SLOT(retain_light_10017560), LIGHT_SLOT(release_light_10017570), LIGHT_SLOT(set_infinite_direction_10017590),
    LIGHT_SLOT(set_infinite_first_100175c0), LIGHT_SLOT(set_infinite_second_100175e0),
};
const void* const point_archive_10097678[2]{LIGHT_SLOT(retain_point_archive_10017750), LIGHT_SLOT(release_point_archive_10017760)};
const void* const point_node_10097680[18]{
    LIGHT_SLOT(point_name_100176d0), LIGHT_SLOT(delete_point_100176e0), LIGHT_SLOT(get_point_node_10019ee0),
    LIGHT_SLOT(dxg_empty_exit_callback_10027a00), LIGHT_SLOT(dxg_empty_exit_callback_10027a00), LIGHT_SLOT(default_false_10005eb0),
    LIGHT_SLOT(dxg_empty_exit_callback_10027a00), LIGHT_SLOT(dxg_empty_exit_callback_10027a00), LIGHT_SLOT(dxg_empty_exit_callback_10027a00),
    LIGHT_SLOT(default_one_word_10027a10), LIGHT_SLOT(default_true_10005ef0), LIGHT_SLOT(default_three_words_1001d570),
    LIGHT_SLOT(default_three_words_1001d570), LIGHT_SLOT(default_two_words_10033440), LIGHT_SLOT(dxg_empty_exit_callback_10027a00),
    LIGHT_SLOT(dxg_empty_exit_callback_10027a00), LIGHT_SLOT(default_true_10005ef0), LIGHT_SLOT(dxg_empty_exit_callback_10027a00),
};
const void* const point_methods_100976c8[6]{
    LIGHT_SLOT(retain_light_10017560), LIGHT_SLOT(release_light_10017570), LIGHT_SLOT(set_point_position_10017650),
    LIGHT_SLOT(set_point_first_10017670), LIGHT_SLOT(set_point_second_10017690), LIGHT_SLOT(get_point_position_100176b0),
};
#undef LIGHT_SLOT

// 10026A40. The first accepted bound initializes both corners.
void include_point_bound_10026a40(PointLight& light, const Vector& point) {
    if (!light.bounds_valid) {
        light.bounds_valid = 1;
        light.lower = light.upper = point;
        return;
    }
    if (point.x > light.upper.x) light.upper.x = point.x;
    if (point.x < light.lower.x) light.lower.x = point.x;
    if (point.y > light.upper.y) light.upper.y = point.y;
    if (point.y < light.lower.y) light.lower.y = point.y;
    if (point.z > light.upper.z) light.upper.z = point.z;
    if (point.z < light.lower.z) light.lower.z = point.z;
}

void add_point_light(PointLightList& list, PointLight* light) {
    if (list.count >= list.capacity) {
        const auto capacity = static_cast<Word>(list.capacity) + list.growth;
        void* storage = nullptr;
        if (!::_memAlloc(&storage, capacity * 4u)) return;
        list.capacity = static_cast<Int>(static_cast<Word>(list.capacity) + list.growth);
        auto** entries = static_cast<PointLight**>(storage);
        for (Int i = 0; i < list.count; ++i) {
            const auto address = reinterpret_cast<std::uintptr_t>(entries) + static_cast<Word>(i) * 4u;
            if (address) *reinterpret_cast<PointLight**>(address) = list.entries[i];
        }
        if (list.entries) ::_memFree(list.entries);
        list.entries = entries;
    }
    const auto address = reinterpret_cast<std::uintptr_t>(list.entries) + static_cast<Word>(list.count) * 4u;
    if (address) *reinterpret_cast<PointLight**>(address) = light;
    list.count = static_cast<Int>(static_cast<Word>(list.count) + 1u);
}
} // namespace

// 10017110. Keep the three node-padding bytes from the RTS allocation.
Int __fastcall create_dxg_point_light_10017110(void*, void*, void** result) {
    void* storage;
    if (::_memAlloc(&storage, sizeof(PointLight)) == 0 || !storage) {
        *result = nullptr;
        return 0;
    }

    auto* light = static_cast<PointLight*>(storage);
    construct_dxg_compiled_node_10017710(&light->node);
    light->second = {1.0f, 1.0f, 1.0f};
    light->position.x = 0.0f;
    light->position.y = 0.0f;
    *result = light;
    light->position.z = 0.0f;
    light->extra = 0;
    light->range = 4.0f;
    light->methods = point_methods_100976c8;
    light->node = point_node_10097680;
    light->archive = point_archive_10097678;
    light->first = {0.0f, 0.0f, 0.0f};
    return 1;
}

Int __fastcall create_dxg_infinite_light_10016fb0(void*, void*, void** result) {
    void* storage;
    if (::_memAlloc(&storage, sizeof(InfiniteLight)) == 0 || !storage) {
        *result = nullptr;
        return 0;
    }

    auto* light = static_cast<InfiniteLight*>(storage);
    light->refs = 1;
    light->node = dxg_compiled_root_table_10097670;
    *result = light;
    light->methods = infinite_methods_1009765c;
    light->node = infinite_node_10097654;
    light->direction = {1.0f, 0.0f, 0.0f};
    light->first = light->second = {0.0f, 0.0f, 0.0f};
    return 1;
}

// 10017040. Allocate the two-interface directional light and publish it to the active scene.
void* __cdecl build_dxg_descriptor_10017040(void* source, Word, Word) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(InfiniteLight)) || !storage) return nullptr;
    auto* light = static_cast<InfiniteLight*>(storage);
    light->refs = 1;
    light->methods = infinite_methods_1009765c;
    light->node = infinite_node_10097654;
    light->first = light->second = {0.f, 0.f, 0.f};
    light->direction = {1.f, 0.f, 0.f};
    set_infinite_direction_10017590(light, nullptr, static_cast<float>(read_at<double>(source, 0x24)),
                                  static_cast<float>(read_at<double>(source, 0x2c)),
                                  static_cast<float>(read_at<double>(source, 0x34)));
    light->first = read_at<Vector>(source, 0x0c);
    light->second = read_at<Vector>(source, 0x18);
    if (auto* scene = dxg_light_scene_100c58a0) {
        using AddLight = void (__thiscall*)(void*, InfiniteLight*);
        const auto* table = read_at<Methods>(scene, 0);
        reinterpret_cast<AddLight>(const_cast<void*>(table[0x2c / 4]))(scene, light);
    }
    return light;
}

// 10017210. Store the position and bounding corners before publishing the point light.
void* __cdecl build_dxg_descriptor_10017210(void* source, Word, Word) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(PointLight)) || !storage) return nullptr;
    auto* light = static_cast<PointLight*>(storage);
    construct_dxg_compiled_node_10017710(&light->node);
    light->node = point_node_10097680;
    light->methods = point_methods_100976c8;
    light->archive = point_archive_10097678;
    light->extra = 0;
    light->first = read_at<Vector>(source, 0x0c);
    light->second = read_at<Vector>(source, 0x18);
    const auto range = read_at<double>(source, 0x24);
    const auto x = read_at<double>(source, 0x2c);
    const auto y = read_at<double>(source, 0x34);
    const auto z = read_at<double>(source, 0x3c);
    light->range = static_cast<float>(range);
    light->position = {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
    light->bounds_valid = 0;
    include_point_bound_10026a40(*light, {static_cast<float>(range + static_cast<long double>(x)),
        static_cast<float>(range + static_cast<long double>(y)), static_cast<float>(range + static_cast<long double>(z))});
    include_point_bound_10026a40(*light, {static_cast<float>(static_cast<long double>(x) - range),
        static_cast<float>(static_cast<long double>(y) - range), static_cast<float>(static_cast<long double>(z) - range)});
    light->flags = 0;
    if (!dxg_light_parent_100b6a9c) return nullptr;
    ++light->refs;
    auto* parent = static_cast<Byte*>(dxg_light_parent_100b6a9c);
    add_point_light(*reinterpret_cast<PointLightList*>(parent + 0x20), light);
    return light;
}
} // namespace nr::graphics
