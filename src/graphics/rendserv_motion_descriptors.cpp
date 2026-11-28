#include "rendserv_descriptor_registry.h"
#include "../core/x87_trig.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr::graphics {

extern "C" {
RendservControlService* __cdecl rendserv_acquire_state_variable_10013a60(const char*);
void __fastcall rendserv_copy_archive_bounds_10013710(void*, void*, const void*);
void* __fastcall rendserv_initialize_transform_100121f0(void*);
void __fastcall rendserv_destroy_transform_10012550(void*);
void __fastcall rendserv_set_transform_translation_10012460(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall rendserv_set_transform_words_10014370(void*, void*, std::uint32_t, std::uint32_t);
void* __fastcall rendserv_set_transform_angles_10012480(void*, void*, float, float, float);
volatile float* __fastcall rendserv_set_transform_quaternion_100124c0(void*, void*, float, float, float, float);
void __fastcall rendserv_get_transform_angles_100124a0(const void*, void*, float*, float*, float*);
void __fastcall rendserv_get_transform_translation_10014390(void*, void*, volatile std::uint32_t*);
void* __fastcall rendserv_retain_transform_child_100143b0(void*);
void __fastcall rendserv_set_transform_child_100143d0(void*, void*, void*);
void* __cdecl rendserv_euler_matrix_10028370(void*, float, float, float);
volatile float* __cdecl rendserv_quaternion_matrix_10028290(volatile float*, const volatile float*);
volatile float* __cdecl rendserv_normalize_quaternion_10028440(volatile float*);
void __cdecl rendserv_normalize_vector_10027ec0(volatile void*);
void __fastcall rendserv_control_retain_secondary_10014280(void*);
bool __fastcall rendserv_control_release_secondary_10014290(void*);
void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);
}

namespace {

using Word = std::uint32_t;
using Table = const void* const*;
using nr2003::core::binding_store_float;

struct Bounds {
    float lower[3], upper[3];
    std::uint8_t valid;
    std::byte padding[3];
};

struct CompiledBounds {
    RendservRefCounted root;
    Table volatile archive;
    volatile Word type;
    volatile Bounds bounds;
};

struct MotionKey {
    float time;
    float quaternion[4];
    float translation[3];
};

struct ArchiveMotionKey {
    std::int32_t time;
    std::byte pose[0x1c];
};

#pragma pack(push, 1)
struct MotionDescriptor {
    std::byte prefix[0xc];
    double bounds[6];
    double translation[3];
    double rotation_or_axis[3];
    void* child;
};

struct AnimatedTransformDescriptor {
    MotionDescriptor motion;
    const char* control_name;
    std::int32_t key_count;
    const ArchiveMotionKey* keys;
};
#pragma pack(pop)

struct CompiledAnimatedTransform {
    // CompiledTransform owns the types and tables inside this prefix.
    alignas(RendservRefCounted) std::byte transform[0x74];
    RendservControlService* volatile control;
    volatile std::int32_t key_count;
    MotionKey* volatile keys;
};

struct CompiledBillboard {
    CompiledBounds base;
    volatile float translation[3];
    volatile float axis[3];
    volatile std::uint8_t has_axis;
    std::byte padding[3];
    RendservRefCounted* volatile child;
};

#pragma pack(push, 1)
struct SelfLightingDescriptor {
    std::byte prefix[0xc];
    double bounds[6];
    std::uint8_t flags[3];
    double lighting[9];
    void* child;
};

struct CompiledSelfLighting {
    CompiledBounds base;
    volatile std::uint8_t flags[3];
    volatile float lighting[9];
    RendservRefCounted* volatile child;
};
#pragma pack(pop)

static_assert(sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18);
static_assert(sizeof(CompiledBounds) == 0x2c && offsetof(CompiledBounds, bounds) == 0x10);
static_assert(sizeof(MotionDescriptor) == 0x70 && offsetof(MotionDescriptor, bounds) == 0xc &&
              offsetof(MotionDescriptor, translation) == 0x3c && offsetof(MotionDescriptor, rotation_or_axis) == 0x54 &&
              offsetof(MotionDescriptor, child) == 0x6c);
static_assert(sizeof(AnimatedTransformDescriptor) == 0x7c && offsetof(AnimatedTransformDescriptor, control_name) == 0x70 &&
              offsetof(AnimatedTransformDescriptor, key_count) == 0x74 && offsetof(AnimatedTransformDescriptor, keys) == 0x78);
static_assert(sizeof(MotionKey) == 0x20 && sizeof(ArchiveMotionKey) == 0x20 &&
              offsetof(MotionKey, quaternion) == 4 && offsetof(MotionKey, translation) == 0x14);
static_assert(sizeof(CompiledAnimatedTransform) == 0x80 && offsetof(CompiledAnimatedTransform, control) == 0x74 &&
              offsetof(CompiledAnimatedTransform, key_count) == 0x78 && offsetof(CompiledAnimatedTransform, keys) == 0x7c);
static_assert(sizeof(CompiledBillboard) == 0x4c && offsetof(CompiledBillboard, translation) == 0x2c &&
              offsetof(CompiledBillboard, axis) == 0x38 && offsetof(CompiledBillboard, has_axis) == 0x44 &&
              offsetof(CompiledBillboard, child) == 0x48);
static_assert(sizeof(SelfLightingDescriptor) == 0x8b && offsetof(SelfLightingDescriptor, bounds) == 0xc &&
              offsetof(SelfLightingDescriptor, flags) == 0x3c && offsetof(SelfLightingDescriptor, lighting) == 0x3f &&
              offsetof(SelfLightingDescriptor, child) == 0x87);
static_assert(sizeof(CompiledSelfLighting) == 0x57 && offsetof(CompiledSelfLighting, flags) == 0x2c &&
              offsetof(CompiledSelfLighting, lighting) == 0x2f && offsetof(CompiledSelfLighting, child) == 0x53);

constexpr std::size_t transform_view_offset = 0x2c;
constexpr std::size_t transform_delete_offset = 0x30;
constexpr std::size_t transform_child_offset = 0x40;
constexpr std::size_t transform_translation_offset = 0x44;
constexpr std::size_t transform_matrix_offset = 0x50;

RendservDescriptorRegistration animated_registration_100429bc;
RendservDescriptorRegistration billboard_registration_10042a34;
RendservDescriptorRegistration self_lighting_registration_10042ac8;

std::byte* at(void* object, std::size_t offset) {
    return reinterpret_cast<std::byte*>(object) + offset;
}

template<class T>
volatile T& field(void* object, std::size_t offset) {
    return *reinterpret_cast<volatile T*>(at(object, offset));
}

template<class R, class... Args>
R call(void* receiver, unsigned slot, Args... args) {
    using Method = R (__thiscall*)(void*, Args...);
    const auto table = field<Table>(receiver, 0);
    return reinterpret_cast<Method>(const_cast<void*>(table[slot]))(receiver, args...);
}

void* allocate(Word size) {
    void* storage;
    return static_cast<int>(::_memAlloc(&storage, size)) ? storage : nullptr;
}

void initialize_bounds(volatile Bounds& bounds) {
    for (auto& value : bounds.lower) value = 0;
    for (auto& value : bounds.upper) value = 0;
    bounds.valid = 0;
}

std::uint16_t compare_float(long double left, const float& right) {
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

long double box_surface(const volatile Bounds& bounds, bool round_z) {
    const auto x = static_cast<long double>(bounds.upper[0]) - bounds.lower[0];
    const auto y = static_cast<long double>(bounds.upper[1]) - bounds.lower[1];
    auto z = static_cast<long double>(bounds.upper[2]) - bounds.lower[2];
    if (round_z) {
        float rounded;
        binding_store_float(&rounded, z);
        z = rounded;
    }
    return (z * y + z * x) + y * x;
}

bool smaller_bounds(const Bounds& proposed, const volatile Bounds& current) {
    if (!current.valid) return true;
    const auto current_surface = box_surface(current, false);
    const auto proposed_surface = box_surface(proposed, true);
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status)
                     : "t"(proposed_surface), "u"(current_surface) : "st", "st(1)");
    return (status & 0x0500u) == 0x0100u;
}

void apply_motion_bounds(void* object, RendservRefCounted* child, const void* archive_bounds) {
    auto& type = field<Word>(object, offsetof(CompiledBounds, type));
    type = type | field<Word>(child, offsetof(CompiledBounds, type));
    Bounds proposed;
    initialize_bounds(proposed);
    rendserv_copy_archive_bounds_10013710(&proposed, nullptr, archive_bounds);
    auto& current = field<Bounds>(child, offsetof(CompiledBounds, bounds));
    if (proposed.valid && smaller_bounds(proposed, current)) {
        // The three bytes after the validity flag were uninitialized in the native stack record.
        std::memcpy(const_cast<Bounds*>(&current), &proposed, offsetof(Bounds, valid));
        current.valid = proposed.valid;
    }
    field<Bounds>(object, offsetof(CompiledBounds, bounds)).valid = 0;
}

bool compile_motion_child(void* object, RendservRefCounted* volatile& destination,
                          const volatile MotionDescriptor& input) {
    const auto depth = rendserv_descriptor_depth_1003e4fc + 1;
    if (depth >= 32) return false;
    rendserv_descriptor_depth_1003e4fc = depth;
    auto* const child = rendserv_compile_descriptor_10005130(input.child);
    destination = child;
    rendserv_descriptor_depth_1003e4fc = rendserv_descriptor_depth_1003e4fc - 1;
    if (!child) return false;

    apply_motion_bounds(object, child, const_cast<const double*>(input.bounds));
    return true;
}

template<std::size_t ChildOffset>
RendservRefCounted* __fastcall finalize_motion(void* receiver) {
    auto& child = field<RendservRefCounted*>(receiver, ChildOffset);
    if (auto* const previous = child) {
        auto* const replacement = call<RendservRefCounted*>(previous, 2);
        child = replacement;
        if (!replacement) {
            rendserv_ref_release_10005260(static_cast<RendservRefCounted*>(receiver));
            return nullptr;
        }
    }
    return static_cast<RendservRefCounted*>(receiver);
}

void set_animated_tables(CompiledAnimatedTransform&);

CompiledAnimatedTransform* initialize_animated_10014440(void* storage) {
    auto* const object = ::new (storage) CompiledAnimatedTransform;
    rendserv_initialize_transform_100121f0(object->transform);
    object->control = nullptr;
    object->key_count = 0;
    object->keys = nullptr;
    set_animated_tables(*object);
    return object;
}

CompiledAnimatedTransform* __fastcall delete_animated_10014490(
    CompiledAnimatedTransform* object, void*, Word flags) {
    auto* const control = object->control;
    set_animated_tables(*object);
    object->key_count = 0;
    rendserv_ref_release_10005260(control ? &control->root : nullptr);
    auto* const keys = object->keys;
    object->control = nullptr;
    if (keys) ::_memFree(keys);
    object->keys = nullptr;
    rendserv_destroy_transform_10012550(object->transform);
    if (flags & 1u) ::_memFree(object);
    return object;
}

CompiledAnimatedTransform* __fastcall delete_animated_view_10014ab0(void* view, void*, Word flags) {
    return delete_animated_10014490(reinterpret_cast<CompiledAnimatedTransform*>(
        reinterpret_cast<std::uintptr_t>(view) - transform_delete_offset), nullptr, flags);
}

const char* __fastcall animated_name_10014480() { return "CompiledAnimatedTransform"; }

// The squared distance selects the quaternion hemisphere. Normalize the blended result.
void blend_quaternion_10012970(const float* first, const float* second, float fraction, float* output) {
    const auto complement = 1.0L - fraction;
    const auto x = static_cast<long double>(second[0]) - first[0];
    const auto y = static_cast<long double>(second[1]) - first[1];
    const auto z = static_cast<long double>(second[2]) - first[2];
    const auto w = static_cast<long double>(second[3]) - first[3];
    const auto distance = ((z * z + x * x) + y * y) + w * w;
    const bool subtract = (compare_float(distance, 1.0f) & 0x0100u) == 0;
    for (unsigned i = 0; i != 4; ++i) {
        const auto a = complement * first[i];
        const auto b = static_cast<long double>(fraction) * second[i];
        binding_store_float(&output[i], subtract ? a - b : a + b);
    }
    rendserv_normalize_quaternion_10028440(output);
}

__declspec(noinline) volatile float* __fastcall update_animation_10012810(CompiledAnimatedTransform* object) {
    const Word time_bits = object->control->rate.word_04;
    const auto time = __builtin_bit_cast(float, time_bits);
    const auto* const keys = object->keys;
    std::int32_t upper = 1;
    float fraction = 0.0f;
    if (!(compare_float(time, keys[0].time) & 0x4100u)) {
        const auto count = object->key_count;
        while (upper < count && (compare_float(time, keys[upper].time) & 0x0500u) != 0x0100u) ++upper;
        if (upper == count) {
            fraction = 1.0f;
            upper = count - 1;
        } else {
            const auto elapsed = static_cast<long double>(time) - keys[upper - 1].time;
            const auto duration = static_cast<long double>(keys[upper].time) - keys[upper - 1].time;
            binding_store_float(&fraction, elapsed / duration);
        }
    }

    const auto& first = keys[upper - 1];
    const auto& second = keys[upper];
    for (unsigned axis = 0; axis != 3; ++axis) {
        const auto delta = static_cast<long double>(second.translation[axis]) - first.translation[axis];
        binding_store_float(at(object, transform_translation_offset + axis * sizeof(float)),
                            delta * fraction + first.translation[axis]);
    }

    auto* const matrix = &field<float>(object, transform_matrix_offset);
    const auto zero_status = compare_float(fraction, 0.0f) & 0x4100u;
    if (zero_status == 0x0100u || zero_status == 0x4000u)
        return rendserv_quaternion_matrix_10028290(matrix, first.quaternion);
    if (!(compare_float(fraction, 1.0f) & 0x0100u))
        return rendserv_quaternion_matrix_10028290(matrix, second.quaternion);
    float quaternion[4];
    blend_quaternion_10012970(first.quaternion, second.quaternion, fraction, quaternion);
    return rendserv_quaternion_matrix_10028290(matrix, quaternion);
}

volatile float* __fastcall animate_pass_10012a50(CompiledAnimatedTransform* object) { return update_animation_10012810(object); }
volatile float* __fastcall animate_pass_10012a60(CompiledAnimatedTransform* object) { return update_animation_10012810(object); }
volatile float* __fastcall animate_pass_10012a70(CompiledAnimatedTransform* object) { return update_animation_10012810(object); }
volatile float* __fastcall animate_pass_10012a80(CompiledAnimatedTransform* object) { return update_animation_10012810(object); }

#define ENTRY(function) reinterpret_cast<const void*>(function)

const void* const animated_delete_10034d54[] = {ENTRY(delete_animated_view_10014ab0)};
const void* const animated_transform_10034d58[] = {
    ENTRY(rendserv_set_transform_translation_10012460),
    ENTRY(rendserv_set_transform_words_10014370),
    ENTRY(rendserv_set_transform_angles_10012480),
    ENTRY(rendserv_set_transform_quaternion_100124c0),
    ENTRY(rendserv_get_transform_angles_100124a0),
    ENTRY(rendserv_get_transform_translation_10014390),
    ENTRY(rendserv_retain_transform_child_100143b0),
    ENTRY(rendserv_set_transform_child_100143d0),
};
const void* const animated_archive_10034d78[] = {
    ENTRY(rendserv_control_retain_secondary_10014280), ENTRY(rendserv_control_release_secondary_10014290),
};
const void* const animated_root_10034d80[] = {
    ENTRY(animated_name_10014480), ENTRY(delete_animated_10014490), ENTRY(finalize_motion<transform_child_offset>),
    ENTRY(animate_pass_10012a50), ENTRY(animate_pass_10012a60), ENTRY(animate_pass_10012a70), ENTRY(animate_pass_10012a80),
    ENTRY(rendserv_ignore_word_10026f50),
};

void set_animated_tables(CompiledAnimatedTransform& object) {
    field<Table>(&object, 0) = animated_root_10034d80;
    field<Table>(&object, offsetof(CompiledBounds, archive)) = animated_archive_10034d78;
    field<Table>(&object, transform_view_offset) = animated_transform_10034d58;
    field<Table>(&object, transform_delete_offset) = animated_delete_10034d54;
}

bool copy_animation_keys(CompiledAnimatedTransform& object, const volatile AnimatedTransformDescriptor& input) {
    const auto count = input.key_count;
    object.key_count = count;
    // The update always reads a pair. Reject archives that cannot hold that pair.
    if (count < 2 || static_cast<Word>(count) > 0xffffffffu / sizeof(MotionKey)) return false;
    auto* const keys = static_cast<MotionKey*>(allocate(static_cast<Word>(count) * sizeof(MotionKey)));
    object.keys = keys;
    if (!keys) return false;
    const auto* const source = input.keys;
    if (!source) return false;
    for (std::int32_t i = 0; i < count; ++i) {
        auto* const key = ::new (keys + i) MotionKey;
        std::memcpy(at(key, offsetof(MotionKey, quaternion)), source[i].pose, sizeof source[i].pose);
        binding_store_float(&key->time, static_cast<long double>(source[i].time));
    }
    return true;
}

RendservRefCounted* __cdecl compile_animated_10012590(void* descriptor) {
    auto* const storage = allocate(sizeof(CompiledAnimatedTransform));
    if (!storage) return nullptr;
    auto* const object = initialize_animated_10014440(storage);
    auto* const root = reinterpret_cast<RendservRefCounted*>(object->transform);
    const auto& input = *static_cast<const volatile AnimatedTransformDescriptor*>(descriptor);
    if (input.motion.child) {
        for (unsigned axis = 0; axis != 3; ++axis)
            binding_store_float(at(object, transform_translation_offset + axis * sizeof(float)), input.motion.translation[axis]);
        float yaw, pitch, roll;
        binding_store_float(&yaw, input.motion.rotation_or_axis[0]);
        binding_store_float(&pitch, input.motion.rotation_or_axis[1]);
        binding_store_float(&roll, input.motion.rotation_or_axis[2]);
        call<void*>(at(object, transform_view_offset), 2, yaw, pitch, roll);
        rendserv_euler_matrix_10028370(at(object, transform_matrix_offset), yaw, pitch, roll);
        auto& child = field<RendservRefCounted*>(object, transform_child_offset);
        if (compile_motion_child(object, child, input.motion) && copy_animation_keys(*object, input)) {
            if (auto* const control = rendserv_acquire_state_variable_10013a60(input.control_name)) {
                object->control = control;
                return root;
            }
        }
    }
    rendserv_ref_release_10005260(root);
    return nullptr;
}

const char* __fastcall billboard_name_10014520() { return "CompiledBillboard"; }
void set_billboard_tables(CompiledBillboard&);

CompiledBillboard* __fastcall delete_billboard_10014530(CompiledBillboard* object, void*, Word flags) {
    auto* const child = object->child;
    set_billboard_tables(*object);
    rendserv_ref_release_10005260(child);
    object->child = nullptr;
    object->base.root.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(object);
    return object;
}

// All four native Billboard pass entries are bare returns.
void __fastcall billboard_pass_10012d00(CompiledBillboard*) {}
void __fastcall billboard_pass_10012cd0(CompiledBillboard*) {}
void __fastcall billboard_pass_10012cf0(CompiledBillboard*) {}
void __fastcall billboard_pass_10012ce0(CompiledBillboard*) {}

void __fastcall forward_billboard_word_10014510(CompiledBillboard* object, void*, Word word) {
    if (auto* const child = object->child) call<void>(child, 7, word);
}

const void* const billboard_archive_10034da4[] = {
    ENTRY(rendserv_control_retain_secondary_10014280), ENTRY(rendserv_control_release_secondary_10014290),
};
const void* const billboard_root_10034dac[] = {
    ENTRY(billboard_name_10014520), ENTRY(delete_billboard_10014530),
    ENTRY(finalize_motion<offsetof(CompiledBillboard, child)>),
    ENTRY(billboard_pass_10012d00), ENTRY(billboard_pass_10012cd0),
    ENTRY(billboard_pass_10012cf0), ENTRY(billboard_pass_10012ce0), ENTRY(forward_billboard_word_10014510),
};

void set_billboard_tables(CompiledBillboard& object) {
    object.base.root.table = billboard_root_10034dac;
    object.base.archive = billboard_archive_10034da4;
}

CompiledBillboard* initialize_billboard_100144c0(void* storage) {
    auto* const object = ::new (storage) CompiledBillboard;
    object->base.root.references = 1;
    object->base.archive = rendserv_control_table_10034a70;
    object->base.type = 0;
    initialize_bounds(object->base.bounds);
    object->has_axis = 0;
    set_billboard_tables(*object);
    for (auto& value : object->translation) value = 0;
    for (auto& value : object->axis) value = 0;
    // Native leaves +0x48 unwritten until compilation returns. Early failure has no child to release.
    object->child = nullptr;
    return object;
}

RendservRefCounted* __cdecl compile_billboard_10012af0(void* descriptor) {
    auto* const storage = allocate(sizeof(CompiledBillboard));
    if (!storage) return nullptr;
    auto* const object = initialize_billboard_100144c0(storage);
    const auto& input = *static_cast<const volatile MotionDescriptor*>(descriptor);
    if (input.child) {
        object->has_axis = 0;
        for (unsigned axis = 0; axis != 3; ++axis)
            binding_store_float(const_cast<float*>(&object->translation[axis]), input.translation[axis]);
        for (unsigned axis = 0; axis != 3; ++axis)
            binding_store_float(const_cast<float*>(&object->axis[axis]), input.rotation_or_axis[axis]);
        const long double z = object->axis[2], y = object->axis[1], x = object->axis[0];
        constexpr float min_axis_squared = 1.0e-5f; // 10034DA0
        if (!(compare_float((z * z + y * y) + x * x, min_axis_squared) & 0x4100u)) {
            rendserv_normalize_vector_10027ec0(object->axis);
            object->has_axis = 1;
        }
        if (compile_motion_child(object, object->child, input)) return &object->base.root;
    }
    rendserv_ref_release_10005260(&object->base.root);
    return nullptr;
}

const char* __fastcall self_lighting_name_100145e0() { return "CompiledSelfLighting"; }
void set_self_lighting_tables(CompiledSelfLighting&);

CompiledSelfLighting* __fastcall delete_self_lighting_100145f0(
    CompiledSelfLighting* object, void*, Word flags) {
    auto* const child = object->child;
    set_self_lighting_tables(*object);
    rendserv_ref_release_10005260(child);
    object->child = nullptr;
    object->base.root.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(object);
    return object;
}

RendservRefCounted* __fastcall finalize_self_lighting_1000f290(CompiledSelfLighting* object) {
    auto* const root = &object->base.root;
    if (auto* const child = object->child) {
        auto* const replacement = call<RendservRefCounted*>(child, 2);
        object->child = replacement;
        if (!replacement) {
            rendserv_ref_release_10005260(root);
            return nullptr;
        }
    }
    return root;
}

// The dedicated server uses a single RET for each draw/setup slot.
void __fastcall self_lighting_pass_10012f30(CompiledSelfLighting*) {}
void __fastcall self_lighting_pass_10012f00(CompiledSelfLighting*) {}
void __fastcall self_lighting_pass_10012f20(CompiledSelfLighting*) {}
void __fastcall self_lighting_pass_10012f10(CompiledSelfLighting*) {}

void __fastcall forward_self_lighting_word_100145d0(CompiledSelfLighting* object, void*, Word word) {
    if (auto* const child = object->child) call<void>(child, 7, word);
}

const void* const self_lighting_archive_10034dcc[] = {
    ENTRY(rendserv_control_retain_secondary_10014280), ENTRY(rendserv_control_release_secondary_10014290),
};
const void* const self_lighting_root_10034dd4[] = {
    ENTRY(self_lighting_name_100145e0), ENTRY(delete_self_lighting_100145f0),
    ENTRY(finalize_self_lighting_1000f290), ENTRY(self_lighting_pass_10012f30), ENTRY(self_lighting_pass_10012f00),
    ENTRY(self_lighting_pass_10012f20), ENTRY(self_lighting_pass_10012f10), ENTRY(forward_self_lighting_word_100145d0),
};

#undef ENTRY

void set_self_lighting_tables(CompiledSelfLighting& object) {
    object.base.root.table = self_lighting_root_10034dd4;
    object.base.archive = self_lighting_archive_10034dcc;
}

CompiledSelfLighting* initialize_self_lighting_10014560(void* storage) {
    auto* const object = ::new (storage) CompiledSelfLighting;
    object->base.root.references = 1;
    object->base.archive = rendserv_control_table_10034a70;
    object->base.type = 0;
    initialize_bounds(object->base.bounds);
    for (unsigned i = 0; i != 3; ++i) object->flags[i] = 0;
    set_self_lighting_tables(*object);
    for (unsigned i = 0; i != 9; ++i) object->lighting[i] = 1.0f;
    // The native constructor does not set the child. A failed compile has no child to release.
    object->child = nullptr;
    return object;
}

RendservRefCounted* __cdecl compile_self_lighting_10012d40(void* descriptor) {
    auto* const storage = allocate(sizeof(CompiledSelfLighting));
    if (!storage) return nullptr;
    auto* const object = initialize_self_lighting_10014560(storage);
    const auto& input = *static_cast<const volatile SelfLightingDescriptor*>(descriptor);
    if (auto* const child_descriptor = input.child) {
        for (unsigned i = 0; i != 3; ++i) object->flags[i] = input.flags[i];
        for (unsigned i = 0; i != 9; ++i)
            binding_store_float(at(object, offsetof(CompiledSelfLighting, lighting) + i * sizeof(float)),
                                input.lighting[i]);
        const auto depth = rendserv_descriptor_depth_1003e4fc + 1;
        if (depth < 32) {
            rendserv_descriptor_depth_1003e4fc = depth;
            auto* const child = rendserv_compile_descriptor_10005130(child_descriptor);
            object->child = child;
            rendserv_descriptor_depth_1003e4fc = rendserv_descriptor_depth_1003e4fc - 1;
            if (child) {
                apply_motion_bounds(object, child, const_cast<const double*>(input.bounds));
                return &object->base.root;
            }
        }
    }
    rendserv_ref_release_10005260(&object->base.root);
    return nullptr;
}

} // namespace

extern "C" void __cdecl rendserv_register_animated_transform_descriptor_100102e0() {
    rendserv_register_descriptor(&animated_registration_100429bc, "AnimatedTransformDescriptor", compile_animated_10012590);
}

extern "C" void __cdecl rendserv_register_billboard_descriptor_10010320() {
    rendserv_register_descriptor(&billboard_registration_10042a34, "BillboardDescriptor", compile_billboard_10012af0);
}

extern "C" void __cdecl rendserv_register_self_lighting_descriptor_10010360() {
    rendserv_register_descriptor(&self_lighting_registration_10042ac8, "SelfLightingDescriptor",
                                  compile_self_lighting_10012d40);
}

} // namespace nr::graphics
