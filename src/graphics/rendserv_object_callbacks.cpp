#include "../platform/msvc_alias.h"
#include "rendserv_control_services.h"
#include "rendserv_descriptor_registry.h"
#include "rendserv_renderer_state.h"
#include "../runtime/rts_startup.h"

#include <cmath>
#include <cstring>
#include <new>

NR_ASSERT_X87_80();

namespace nr::graphics {
extern "C" {
void __cdecl rendserv_pure_call_10029160();
void __cdecl rendserv_noop_10004e10();
void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);
void* __fastcall rendserv_control_base_delete_1000c8f0(RendservRefCounted*, void*, std::uint32_t);
void __fastcall rendserv_control_retain_secondary_10014280(void*);
bool __fastcall rendserv_control_release_secondary_10014290(void*);
bool __cdecl rendserv_scene_attach_point_light(void*);
// Only the sink's first table pointer and notification slot are used here.
void* volatile rendserv_scene_light_sink_10042dc8 = nullptr;
}

namespace {
using Table = const void* const*;
constexpr std::uint32_t float_one = 0x3f800000;
constexpr std::uint32_t float_four = 0x40800000;

#pragma pack(push, 1)
struct VectorWords {
    volatile std::uint32_t x, y, z;
};
struct LightDescriptor {
    std::byte prefix[0xc];
    VectorWords first, second;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(LightDescriptor) == 0x24 && offsetof(LightDescriptor, first) == 0xc &&
              offsetof(LightDescriptor, second) == 0x18), "");

struct InfiniteLight {
    Table volatile table;
    RendservRefCounted refs;
    VectorWords first, second, direction;
};

struct PointLight {
    Table volatile table;
    RendservRefCounted refs;
    Table volatile archive;
    volatile std::uint32_t word_10;
    VectorWords lower, upper;
    volatile std::uint8_t bounds_set;
    std::byte untouched_2d[3];
    VectorWords first, second, position;
    volatile std::uint32_t word_54, word_58;
};

struct RendererObject {
    Table volatile table;
    volatile std::uint32_t words_04[9];
    volatile std::uint8_t bytes_28[4];
    ServiceRef refs;
};

NR_ASSERT_LAYOUT_32((sizeof(VectorWords) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(InfiniteLight) == 0x30 && offsetof(InfiniteLight, refs) == 4 &&
              offsetof(InfiniteLight, first) == 0xc && offsetof(InfiniteLight, direction) == 0x24), "");
NR_ASSERT_LAYOUT_32((sizeof(PointLight) == 0x5c && offsetof(PointLight, refs) == 4 &&
              offsetof(PointLight, archive) == 0xc && offsetof(PointLight, lower) == 0x14 &&
              offsetof(PointLight, upper) == 0x20 && offsetof(PointLight, bounds_set) == 0x2c &&
              offsetof(PointLight, first) == 0x30 && offsetof(PointLight, position) == 0x48 &&
              offsetof(PointLight, word_58) == 0x58), "");
NR_ASSERT_LAYOUT_32((sizeof(RendererObject) == 0x34 && offsetof(RendererObject, bytes_28) == 0x28 &&
              offsetof(RendererObject, refs) == 0x2c), "");

extern const void* const infinite_100349ec[5];
extern const void* const infinite_refs_100349e4[2];
extern const void* const point_10034a30[6];
extern const void* const point_refs_10034a10[8];
extern const void* const point_archive_10034a08[2];
extern const void* const point_base_refs_10034a50[2];
extern const void* const point_base_archive_10034a48[2];
extern const void* const object_10034910[2];
extern const void* const object_refs_10034904[3];

RendservDescriptorRegistration infinite_descriptor_10042304;
RendservDescriptorRegistration point_descriptor_10042310;

void copy_vector(VectorWords& destination, const VectorWords& source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}

float vectorComponent(std::uint32_t word) {
    float component;
    std::memcpy(&component, &word, sizeof word);
    return component;
}

std::uint32_t vectorWord(float component) {
    std::uint32_t word;
    std::memcpy(&word, &component, sizeof word);
    return word;
}

} // namespace

extern "C" void __cdecl rendserv_normalize_vector_10027ec0(volatile void* components) {
    auto* const vector = static_cast<volatile VectorWords*>(components);
    constexpr long double epsilon = 1.0e-20f;
    const long double z = vectorComponent(vector->z);
    const long double y = vectorComponent(vector->y);
    const long double x = vectorComponent(vector->x);
#ifdef __clang__
    const auto length = __builtin_elementwise_sqrt((x * x + y * y) + z * z);
#else
    const auto length = std::sqrt((x * x + y * y) + z * z);
#endif
    if (length < epsilon) {
        vector->x = float_one;
        vector->y = 0;
        vector->z = 0;
        return;
    }
    const auto unit = 1.0L / length;
    vector->x = vectorWord(static_cast<float>(vectorComponent(vector->x) * unit));
    vector->y = vectorWord(static_cast<float>(vectorComponent(vector->y) * unit));
    vector->z = vectorWord(static_cast<float>(vectorComponent(vector->z) * unit));
}

namespace {

void __fastcall retain_light_1000c910(void* light) {
    rendserv_ref_retain_10005290(reinterpret_cast<RendservRefCounted*>(
        reinterpret_cast<std::uintptr_t>(light) + 4u));
}

bool __fastcall release_light_1000c9e0(void* light) {
    return rendserv_ref_release_10005260(light ? reinterpret_cast<RendservRefCounted*>(
        reinterpret_cast<std::uintptr_t>(light) + 4u) : nullptr);
}

void __fastcall set_direction_1000c920(InfiniteLight* light, void*,
                                      std::uint32_t x, std::uint32_t y, std::uint32_t z) {
    light->direction.x = x;
    light->direction.y = y;
    light->direction.z = z;
    rendserv_normalize_vector_10027ec0(&light->direction);
}

void __fastcall set_infinite_first_1000c950(InfiniteLight* light, void*, const VectorWords* source) {
    copy_vector(light->first, *source);
}

void __fastcall set_infinite_second_1000c970(InfiniteLight* light, void*, const VectorWords* source) {
    copy_vector(light->second, *source);
}

const char* __fastcall infinite_name_1000c990() { return "InfiniteLight"; }

void* __fastcall delete_infinite_1000c9a0(RendservRefCounted* refs, void*, std::uint32_t flags) {
    auto* const light = reinterpret_cast<InfiniteLight*>(
        reinterpret_cast<std::uintptr_t>(refs) - offsetof(InfiniteLight, refs));
    refs->table = rendserv_control_table_10034a00;
    if ((flags & 1u) && light) ::_memFree(light);
    return light;
}

void __fastcall set_point_position_1000ca00(PointLight* light, void*,
                                            std::uint32_t x, std::uint32_t y, std::uint32_t z) {
    light->position.x = x;
    light->position.y = y;
    light->position.z = z;
}

void __fastcall set_point_first_1000ca20(PointLight* light, void*, const VectorWords* source) {
    copy_vector(light->first, *source);
}

void __fastcall set_point_second_1000ca40(PointLight* light, void*, const VectorWords* source) {
    copy_vector(light->second, *source);
}

VectorWords* __fastcall get_point_position_1000ca60(PointLight* light, void*, VectorWords* output) {
    output->x = light->position.x;
    const auto y = light->position.y;
    const auto z = light->position.z;
    output->y = y;
    output->z = z;
    return output;
}

const char* __fastcall point_name_1000ca80() { return "PointLight"; }

void* __fastcall delete_point_1000ca90(RendservRefCounted* refs, void*, std::uint32_t flags) {
    auto* const light = reinterpret_cast<PointLight*>(
        reinterpret_cast<std::uintptr_t>(refs) - offsetof(PointLight, refs));
    light->table = point_10034a30;
    refs->table = point_refs_10034a10;
    light->archive = point_archive_10034a08;
    refs->table = rendserv_control_table_10034a00;
    if ((flags & 1u) && light) ::_memFree(light);
    return light;
}

void* __fastcall point_reference_1000f2d0(void* refs) {
    return reinterpret_cast<std::uintptr_t>(refs) == 4u ? nullptr : refs;
}

void __fastcall retain_point_archive_1000cb00(void* archive) {
    retain_light_1000c910(reinterpret_cast<void*>(
        reinterpret_cast<std::uintptr_t>(archive) - offsetof(PointLight, archive)));
}

bool __fastcall release_point_archive_1000cb10(void* archive) {
    return release_light_1000c9e0(reinterpret_cast<void*>(
        reinterpret_cast<std::uintptr_t>(archive) - offsetof(PointLight, archive)));
}

void initialize_infinite_base(InfiniteLight* light) {
    light->table = rendserv_service_base_10034370;
    light->refs.references = 1;
    light->refs.table = rendserv_control_table_10034a00;
}

void initialize_infinite_light(InfiniteLight* light) {
    light->table = infinite_100349ec;
    light->refs.table = infinite_refs_100349e4;
    light->direction.x = float_one;
    light->direction.y = 0;
    light->direction.z = 0;
    light->first.z = 0;
    light->first.y = 0;
    light->first.x = 0;
    light->second.z = 0;
    light->second.y = 0;
    light->second.x = 0;
}

void initialize_point_base_1000cac0(PointLight* light) {
    light->refs.references = 1;
    light->archive = rendserv_control_table_10034a70;
    light->word_10 = 0;
    light->lower.x = 0;
    light->lower.y = 0;
    light->lower.z = 0;
    light->upper.x = 0;
    light->upper.y = 0;
    light->upper.z = 0;
    light->bounds_set = 0;
    light->refs.table = point_base_refs_10034a50;
    light->archive = point_base_archive_10034a48;
}

double descriptor_double(const LightDescriptor* descriptor, std::size_t offset) {
    double value;
    std::memcpy(&value, reinterpret_cast<const std::byte*>(descriptor) + offset, sizeof value);
    return value;
}

template <typename Light, std::size_t offset>
void apply_light_descriptor(Light* light, const LightDescriptor* descriptor) {
    using SetVector = void (__fastcall*)(Light*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    using SetColor = void (__fastcall*)(Light*, void*, const VectorWords*);
    const auto z = vectorWord(static_cast<float>(descriptor_double(descriptor, offset + 16)));
    const auto y = vectorWord(static_cast<float>(descriptor_double(descriptor, offset + 8)));
    const auto x = vectorWord(static_cast<float>(descriptor_double(descriptor, offset)));
    reinterpret_cast<SetVector>(const_cast<void*>(light->table[2]))(light, nullptr, x, y, z);
    reinterpret_cast<SetColor>(const_cast<void*>(light->table[3]))(light, nullptr, &descriptor->first);
    reinterpret_cast<SetColor>(const_cast<void*>(light->table[4]))(light, nullptr, &descriptor->second);
}

InfiniteLight* create_infinite_from_descriptor_1000c460(const LightDescriptor* descriptor) {
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(InfiniteLight))) == 0 || !allocation)
        return nullptr;
    auto* const light = ::new (allocation) InfiniteLight;
    initialize_infinite_base(light);
    initialize_infinite_light(light);
    apply_light_descriptor<InfiniteLight, 0x24>(light, descriptor);

    if (void* const sink = rendserv_scene_light_sink_10042dc8) {
        Table table;
        std::memcpy(&table, sink, sizeof table);
        using Notify = void (__thiscall*)(void*, InfiniteLight*);
        reinterpret_cast<Notify>(const_cast<void*>(table[0x2c / sizeof(void*)]))(sink, light);
    }
    return light;
}

RendservRefCounted* __cdecl compile_infinite_light_1000c8b0(void* descriptor) {
    auto* const light = create_infinite_from_descriptor_1000c460(static_cast<LightDescriptor*>(descriptor));
    return light ? &light->refs : nullptr;
}

void include_bound(float component, volatile std::uint32_t& lower, volatile std::uint32_t& upper) {
    if (component > vectorComponent(upper)) upper = vectorWord(component);
    if (component < vectorComponent(lower)) lower = vectorWord(component);
}

void include_point_bound_10013510(PointLight* light, float x, float y, float z) {
    if (!light->bounds_set) {
        light->bounds_set = 1;
        light->upper.x = vectorWord(x);
        light->lower.x = vectorWord(x);
        light->upper.y = vectorWord(y);
        light->lower.y = vectorWord(y);
        light->upper.z = vectorWord(z);
        light->lower.z = vectorWord(z);
        return;
    }
    include_bound(x, light->lower.x, light->upper.x);
    include_bound(y, light->lower.y, light->upper.y);
    include_bound(z, light->lower.z, light->upper.z);
}

void __fastcall retain_object_10009dd0(RendererObject* object) {
    rendserv_service_ref_retain_100050f0(&object->refs);
}

bool __fastcall release_object_10009de0(RendererObject* object) {
    return rendserv_service_ref_release_10005100(&object->refs);
}

void* __fastcall delete_object_10009df0(ServiceRef* refs, void*, std::uint32_t flags) {
    auto* const object = reinterpret_cast<RendererObject*>(
        reinterpret_cast<std::uintptr_t>(refs) - offsetof(RendererObject, refs));
    refs->table = rendserv_ref_base_10034430;
    if ((flags & 1u) && object) ::_memFree(object);
    return object;
}

void __fastcall retain_object_refs_10009e20(ServiceRef* refs) {
    rendserv_service_ref_retain_100050f0(refs);
}

bool __fastcall release_object_refs_10009e30(ServiceRef* refs) {
    return rendserv_service_ref_release_10005100(refs);
}

#define ENTRY(name) reinterpret_cast<const void*>(&name)
const void* const infinite_refs_100349e4[] = {
    ENTRY(infinite_name_1000c990), ENTRY(delete_infinite_1000c9a0),
};
const void* const infinite_100349ec[] = {
    ENTRY(retain_light_1000c910), ENTRY(release_light_1000c9e0), ENTRY(set_direction_1000c920),
    ENTRY(set_infinite_first_1000c950), ENTRY(set_infinite_second_1000c970),
};
const void* const point_archive_10034a08[] = {
    ENTRY(retain_point_archive_1000cb00), ENTRY(release_point_archive_1000cb10),
};
const void* const point_refs_10034a10[] = {
    ENTRY(point_name_1000ca80), ENTRY(delete_point_1000ca90), ENTRY(point_reference_1000f2d0),
    ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_noop_10004e10),
    ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_ignore_word_10026f50),
};
const void* const point_10034a30[] = {
    ENTRY(retain_light_1000c910), ENTRY(release_light_1000c9e0), ENTRY(set_point_position_1000ca00),
    ENTRY(set_point_first_1000ca20), ENTRY(set_point_second_1000ca40), ENTRY(get_point_position_1000ca60),
};
const void* const point_base_archive_10034a48[] = {
    ENTRY(rendserv_control_retain_secondary_10014280), ENTRY(rendserv_control_release_secondary_10014290),
};
const void* const point_base_refs_10034a50[] = {
    ENTRY(rendserv_pure_call_10029160), ENTRY(rendserv_control_base_delete_1000c8f0),
};
const void* const point_descriptor_base_10034a78[] = {
    ENTRY(rendserv_pure_call_10029160), ENTRY(rendserv_pure_call_10029160),
};
const void* const object_10034910[] = {
    ENTRY(retain_object_10009dd0), ENTRY(release_object_10009de0),
};
const void* const object_refs_10034904[] = {
    ENTRY(retain_object_refs_10009e20), ENTRY(release_object_refs_10009e30), ENTRY(delete_object_10009df0),
};
#undef ENTRY
} // namespace

extern "C" void __cdecl rendserv_register_infinite_light_descriptor_1000c360() {
    rendserv_register_descriptor(&infinite_descriptor_10042304, "InfiniteLightDescriptor",
                                 compile_infinite_light_1000c8b0);
}

namespace {
void apply_point_light_descriptor(PointLight* light, const LightDescriptor* descriptor) {
    apply_light_descriptor<PointLight, 0x2c>(light, descriptor);

    light->word_58 = vectorWord(static_cast<float>(descriptor_double(descriptor, 0x24)));
    light->bounds_set = 0;
    const long double radius = descriptor_double(descriptor, 0x24);
    const long double x = descriptor_double(descriptor, 0x2c);
    const long double y = descriptor_double(descriptor, 0x34);
    const long double z = descriptor_double(descriptor, 0x3c);
    const float plus_z = static_cast<float>(radius + z);
    const float plus_y = static_cast<float>(radius + y);
    const float plus_x = static_cast<float>(radius + x);
    include_point_bound_10013510(light, plus_x, plus_y, plus_z);
    const float minus_z = static_cast<float>(z - radius);
    const float minus_y = static_cast<float>(y - radius);
    const float minus_x = static_cast<float>(x - radius);
    include_point_bound_10013510(light, minus_x, minus_y, minus_z);
    light->word_10 = 0;
}

PointLight* create_point_from_descriptor_1000c620(const LightDescriptor* descriptor) {
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(PointLight))) == 0 || !allocation)
        return nullptr;
    auto* const light = ::new (allocation) PointLight;
    light->table = rendserv_service_base_10034370;
    light->table = point_descriptor_base_10034a78;
    initialize_point_base_1000cac0(light);
    light->refs.table = point_refs_10034a10;
    light->position.x = 0;
    light->position.y = 0;
    light->position.z = 0;
    light->word_54 = 0;
    light->word_58 = float_four;
    light->table = point_10034a30;
    light->archive = point_archive_10034a08;
    light->first.z = 0;
    light->first.y = 0;
    light->first.x = 0;
    light->second.z = float_one;
    light->second.y = float_one;
    light->second.x = float_one;
    apply_point_light_descriptor(light, descriptor);

    // The native null-bundle branch returns without releasing this allocation.
    return rendserv_scene_attach_point_light(light) ? light : nullptr;
}

RendservRefCounted* __cdecl compile_point_light_1000c8d0(void* descriptor) {
    auto* const light = create_point_from_descriptor_1000c620(static_cast<LightDescriptor*>(descriptor));
    return light ? &light->refs : nullptr;
}
} // namespace

extern "C" void __cdecl rendserv_register_point_light_descriptor_1000c3a0() {
    rendserv_register_descriptor(&point_descriptor_10042310, "PointLightDescriptor",
                                 compile_point_light_1000c8d0);
}

extern "C" std::uint32_t __fastcall rendserv_create_point_light_1000c520(
    RendservRenderer* renderer, void*, void** output) {
    void* allocation = renderer;
    void* volatile* const published = output;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(PointLight))) == 0 || !allocation) {
        *published = nullptr;
        return 0;
    }

    auto* const light = ::new (allocation) PointLight;
    light->table = rendserv_service_base_10034370;
    initialize_point_base_1000cac0(light);
    light->second.z = float_one;
    light->second.y = float_one;
    light->second.x = float_one;
    light->position.x = 0;
    light->position.y = 0;
    *published = light;
    light->position.z = 0;
    light->word_54 = 0;
    light->word_58 = float_four;
    light->table = point_10034a30;
    light->refs.table = point_refs_10034a10;
    light->archive = point_archive_10034a08;
    light->first.z = 0;
    light->first.y = 0;
    light->first.x = 0;
    return 1;
}

// 10011010..100110DA. The placement sets position after copying these words.
extern "C" void* __cdecl rendserv_copy_tso_point_light_10011010(const void* source) {
    void* storage = nullptr;
    if (!::_memAlloc(&storage, sizeof(PointLight)) || !storage) return nullptr;
    const auto& original = *static_cast<const PointLight*>(source);
    auto* const light = ::new (storage) PointLight;
    light->table = rendserv_service_base_10034370;
    initialize_point_base_1000cac0(light);
    light->table = point_10034a30;
    light->refs.table = point_refs_10034a10;
    light->archive = point_archive_10034a08;
    copy_vector(light->first, original.first);
    copy_vector(light->second, original.second);
    copy_vector(light->position, original.position);
    light->word_54 = original.word_54;
    light->word_58 = original.word_58;
    return light;
}

extern "C" std::uint32_t __fastcall rendserv_create_infinite_light_1000c3d0(
    RendservRenderer* renderer, void*, void** output) {
    void* allocation = renderer;
    void* volatile* const published = output;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(InfiniteLight))) == 0 || !allocation) {
        *published = nullptr;
        return 0;
    }

    auto* const light = ::new (allocation) InfiniteLight;
    initialize_infinite_base(light);
    *published = light;
    initialize_infinite_light(light);
    return 1;
}

extern "C" std::uint32_t __fastcall rendserv_create_object_10009c70(
    RendservRenderer* renderer, void*, void** output) {
    void* allocation = renderer;
    void* volatile* const published = output;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(RendererObject))) == 0 || !allocation) {
        *published = nullptr;
        return 0;
    }

    auto* const object = ::new (allocation) RendererObject;
    object->table = rendserv_service_base_10034370;
    object->words_04[0] = 0;
    object->words_04[1] = 0;
    object->words_04[2] = 0;
    object->words_04[3] = float_one;
    object->words_04[4] = 0;
    object->words_04[5] = 0;
    object->words_04[6] = 0;
    object->words_04[7] = float_one;
    object->words_04[8] = 0;
    object->bytes_28[0] = 0xff;
    object->bytes_28[1] = 0;
    object->bytes_28[2] = 0;
    object->bytes_28[3] = 1;
    object->refs.count = 1;
    object->refs.table = rendserv_ref_base_10034430;
    object->table = object_10034910;
    *published = object;
    object->refs.table = object_refs_10034904;
    return 1;
}
} // namespace nr::graphics
