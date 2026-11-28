#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_scene_lighting.h"
#include "core/x87_trig.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <new>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");
#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)

namespace nr::graphics {

extern std::uint32_t ogl_descriptor_depth_10071748;
extern void* ogl_resource_transform_table_10066254[1];
extern void* ogl_resource_transform_table_10066258[8];
extern void* ogl_resource_transform_table_10066278[2];
extern void* ogl_resource_transform_table_10066280[17];
extern void* ogl_resource_transform_table_100662c4[8];

void* __fastcall construct_ogl_resource_transform_10022a20(void*);
void __fastcall destroy_ogl_resource_transform_10020280(void*);
void* __fastcall clone_ogl_resource_transform_10016b60(void*);
const char* __cdecl ogl_compiled_name_10022dd0();
void __fastcall copy_ogl_archive_bounds_10021b60(void*, void*, const void*);
OglPoolStorage* __cdecl acquire_ogl_state_variable_10021e90(const char*);
void* __cdecl set_ogl_resource_quaternion_matrix_10058220(void*, const void*);

std::uint32_t __fastcall set_ogl_resource_transform_vector_10022ab0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall set_ogl_resource_transform_pair_10022ad0(void*, void*, std::uint32_t, std::uint32_t);
void* __fastcall set_ogl_transform_euler_1001fea0(void*, void*, float, float, float);
void* __fastcall set_ogl_transform_quaternion_1001ff30(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall get_ogl_resource_transform_angles_1001ff10(void*, void*, void*, void*, void*);
void* __fastcall get_ogl_resource_transform_vector_10022af0(void*, void*, void*);
void* __fastcall acquire_ogl_resource_transform_child_10022b10(void*);
void __fastcall replace_ogl_resource_transform_child_10022b30(void*, void*, void*);

void __fastcall draw_ogl_compiled_pass_10020160(void*);
void __fastcall draw_ogl_compiled_pass32_100200f0(void*);
void __attribute__((thiscall)) capture_ogl_compiled_instance_10020080(void*, void* volatile);
void __attribute__((thiscall)) set_ogl_compiled_child_vector_10020230(void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_ogl_compiled_child_values_10020250(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_ogl_compiled_child_pair_10020260(void*, void*, std::uint32_t, std::uint32_t);
void __attribute__((thiscall)) forward_ogl_transform_phase34_10022b60(void*);
void __attribute__((thiscall)) forward_ogl_transform_phase38_10022b70(void*);
bool __fastcall test_ogl_compiled_child_10020270(void*);

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Byte = std::uint8_t;
using Table = const void* const*;
using nr2003::core::binding_store_float;

struct Bounds {
    float lower[3], upper[3];
    Byte valid, padding[3];
};
struct Transform {
    Table volatile methods;
    Word references;
    Table volatile archive;
    volatile Word flags;
    Bounds bounds;
    Table volatile transform_view, delete_view;
    Word reserved[3];
    void* volatile child;
    float translation[3], angle, axis[3], matrix[9];
};
struct Quaternion { float xyzw[4]; };
struct KeyPose {
    Quaternion rotation;
    float translation[3];
};
struct ArchiveKey { Count time; KeyPose pose; };
struct Key { float time; KeyPose pose; };
struct AnimatedTransform {
    Transform base;
    OglPoolStorage* volatile scalar;
    volatile Count key_count;
    Key* volatile keys;
};

#pragma pack(push, 1)
struct TransformDescriptor {
    Byte archive_header[8];
    const char* name;
    double bounds[6], translation[3], euler[3];
    void* child;
};
struct AnimatedDescriptor {
    TransformDescriptor base;
    const char* scalar_name;
    Count key_count;
    const ArchiveKey* keys;
};
#pragma pack(pop)

static_assert(sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18);
static_assert(sizeof(Transform) == 0x84 && offsetof(Transform, archive) == 8 &&
              offsetof(Transform, flags) == 0x0c && offsetof(Transform, bounds) == 0x10 &&
              offsetof(Transform, transform_view) == 0x2c && offsetof(Transform, delete_view) == 0x30 &&
              offsetof(Transform, child) == 0x40 && offsetof(Transform, translation) == 0x44 &&
              offsetof(Transform, angle) == 0x50 && offsetof(Transform, axis) == 0x54 &&
              offsetof(Transform, matrix) == 0x60);
static_assert(sizeof(AnimatedTransform) == 0x90 && offsetof(AnimatedTransform, scalar) == 0x84 &&
              offsetof(AnimatedTransform, key_count) == 0x88 && offsetof(AnimatedTransform, keys) == 0x8c);
static_assert(sizeof(TransformDescriptor) == 0x70 && offsetof(TransformDescriptor, name) == 8 &&
              offsetof(TransformDescriptor, bounds) == 0x0c && offsetof(TransformDescriptor, translation) == 0x3c &&
              offsetof(TransformDescriptor, euler) == 0x54 && offsetof(TransformDescriptor, child) == 0x6c);
static_assert(sizeof(AnimatedDescriptor) == 0x7c && offsetof(AnimatedDescriptor, scalar_name) == 0x70 &&
              offsetof(AnimatedDescriptor, key_count) == 0x74 && offsetof(AnimatedDescriptor, keys) == 0x78);
static_assert(sizeof(Key) == 0x20 && sizeof(ArchiveKey) == 0x20 &&
              offsetof(Key, pose) == 4 && offsetof(KeyPose, translation) == 0x10);

struct AnimatedTables {
    const void* deletion[1];
    const void* transform[8];
    const void* archive[3];
    const void* primary[17];
};
static_assert(sizeof(AnimatedTables) == 0x74 && offsetof(AnimatedTables, transform) == 4 &&
              offsetof(AnimatedTables, archive) == 0x24 && offsetof(AnimatedTables, primary) == 0x30);
extern const AnimatedTables animated_tables_10066430;

void* allocate(Word size) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, size)) return nullptr;
    return storage;
}

void publish_animated_tables(Transform& base) {
    base.methods = animated_tables_10066430.primary;
    base.archive = animated_tables_10066430.archive;
    base.transform_view = animated_tables_10066430.transform;
    base.delete_view = animated_tables_10066430.deletion;
}

// 10022D10 uses the base tables before the identity matrix call.
AnimatedTransform* construct_animated_10022d10(void* storage) {
    auto* const object = ::new (storage) AnimatedTransform;
    auto& base = object->base;
    base.references = 1;
    base.archive = ogl_pool_table_1006597c;
    base.flags = 0;
    for (float& value : base.bounds.lower) value = 0;
    for (float& value : base.bounds.upper) value = 0;
    base.bounds.valid = 0;
    base.transform_view = ogl_resource_transform_table_100662c4;
    base.reserved[0] = 0;
    base.delete_view = ogl_pool_table_10065ef4;
    base.reserved[1] = 0;
    base.reserved[2] = 0;
    base.child = nullptr;
    base.angle = 0;
    base.methods = ogl_resource_transform_table_10066280;
    base.archive = ogl_resource_transform_table_10066278;
    base.transform_view = ogl_resource_transform_table_10066258;
    base.delete_view = ogl_resource_transform_table_10066254;
    for (float& value : base.translation) value = 0;
    for (float& value : base.axis) value = 0;
    set_ogl_resource_rotation_10058300(base.matrix, 0, 0, 0);
    object->scalar = nullptr;
    object->key_count = 0;
    object->keys = nullptr;
    publish_animated_tables(base);
    return object;
}

// 10020830 drops the scalar, then the key buffer, before base teardown.
void destroy_animated_10020830(AnimatedTransform& object) {
    auto* const scalar = object.scalar;
    publish_animated_tables(object.base);
    object.key_count = 0;
    release_ogl_object_100060a0(scalar);
    auto* const keys = object.keys;
    object.scalar = nullptr;
    if (keys) ogl_mem_free_10057d08(keys);
    object.keys = nullptr;
    destroy_ogl_resource_transform_10020280(&object.base);
}

// The deletion flag belongs to the caller and is read after teardown.
__declspec(noinline) void* __attribute__((thiscall)) delete_animated_10022de0(void* object, Word) {
    destroy_animated_10020830(*static_cast<AnimatedTransform*>(object));
    const auto* const flag_home = static_cast<const volatile Byte*>(_AddressOfReturnAddress()) + 4;
    if ((*flag_home & 1u) && object) ogl_mem_free_10057d08(object);
    return object;
}

void* __attribute__((thiscall)) delete_animated_view_10023540(void* view, Word flags) {
    auto* const owner = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(view) - 0x30u);
    [[clang::musttail]] return delete_animated_10022de0(owner, static_cast<volatile Word&>(flags));
}

void* __fastcall finalize_animated_10016b90(void* object) {
    [[clang::musttail]] return clone_ogl_resource_transform_10016b60(object);
}

std::uint16_t compare_float(long double left, const float& right) {
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

long double bounds_extent(const void* bounds, unsigned axis) {
    return static_cast<long double>(ogl_module_field<float>(bounds, 12 + 4 * axis)) -
        ogl_module_field<float>(bounds, 4 * axis);
}

} // namespace

bool __cdecl ogl_archive_bounds_smaller(const void* proposed, const void* current) {
    if (!ogl_module_field<Byte>(current, offsetof(Bounds, valid))) return true;
    const auto cx = bounds_extent(current, 0), cy = bounds_extent(current, 1), cz = bounds_extent(current, 2);
    const auto ax = bounds_extent(proposed, 0), ay = bounds_extent(proposed, 1);
    float az;
    binding_store_float(&az, bounds_extent(proposed, 2));
    const auto current_area = (cz * cy + cz * cx) + cy * cx;
    const auto proposed_z = static_cast<long double>(az);
    const auto proposed_area = (proposed_z * ay + proposed_z * ax) + ay * ax;
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status)
                     : "t"(proposed_area), "u"(current_area) : "st", "st(1)");
    return (status & 0x0500u) == 0x0100u;
}

namespace {

// Shared factory block: 1001FD0F..1001FE82 and 10020300..1002046B.
bool install_child(Transform& object, const volatile TransformDescriptor& descriptor, Word first, Word second) {
    if (!descriptor.child) return false;
    const auto table = object.transform_view;
    for (unsigned i = 0; i != 3; ++i) binding_store_float(object.translation + i, descriptor.translation[i]);
    float yaw, pitch, roll;
    binding_store_float(&yaw, descriptor.euler[0]);
    binding_store_float(&pitch, descriptor.euler[1]);
    binding_store_float(&roll, descriptor.euler[2]);
    using SetEuler = void* (__thiscall*)(void*, float, float, float);
    const auto set_euler = ogl_module_field<SetEuler>(table, 8);
    set_euler(const_cast<Table*>(&object.transform_view), yaw, pitch, roll);
    set_ogl_resource_rotation_10058300(object.matrix, yaw, pitch, roll);

    auto& depth = static_cast<volatile Word&>(ogl_descriptor_depth_10071748);
    const auto next = depth + 1u;
    if (static_cast<Count>(next) >= 32) return false;
    depth = next;
    auto* const child = acquire_ogl_resource_reader_10005f70(descriptor.child, first, second);
    const auto after_acquire = depth;
    object.child = child;
    depth = after_acquire - 1u;
    if (!child) return false;

    object.flags = object.flags | ogl_module_field<Word>(child, offsetof(Transform, flags));
    Bounds archive;
    for (float& value : archive.lower) value = 0;
    for (float& value : archive.upper) value = 0;
    archive.valid = 0;
    const auto* const coordinates = const_cast<const Byte*>(reinterpret_cast<const volatile Byte*>(&descriptor)) +
        offsetof(TransformDescriptor, bounds);
    copy_ogl_archive_bounds_10021b60(&archive, nullptr, coordinates);
    if (ogl_module_field<Byte>(&archive, offsetof(Bounds, valid))) {
        auto* const live_child = static_cast<Byte*>(object.child);
        auto* const bounds = live_child + offsetof(Transform, bounds);
        // The native seven-word copy includes the scratch record's unspecified padding.
        if (ogl_archive_bounds_smaller(&archive, bounds)) {
            __movsd(reinterpret_cast<unsigned long*>(bounds), reinterpret_cast<const unsigned long*>(&archive), 7);
        }
    }
    object.bounds.valid = 0;
    return true;
}

bool install_keys(AnimatedTransform& object, const volatile AnimatedDescriptor& descriptor) {
    const auto count = descriptor.key_count;
    object.key_count = count;
    auto* const keys = static_cast<Key*>(allocate(static_cast<Word>(count) << 5));
    object.keys = keys;
    if (!keys) return false;
    if (const auto rows = object.key_count; rows > 0) {
        const auto* const input = descriptor.keys;
        for (Count i = 0; i < rows; ++i) {
            auto& key = *::new (keys + i) Key;
            __movsd(reinterpret_cast<unsigned long*>(&key.pose),
                    reinterpret_cast<const unsigned long*>(&input[i].pose), sizeof(KeyPose) / sizeof(Word));
            binding_store_float(&key.time, input[i].time);
        }
    }
    auto* const scalar = acquire_ogl_state_variable_10021e90(descriptor.scalar_name);
    if (!scalar) return false;
    object.scalar = scalar;
    return true;
}

// 100583D0 normalizes all four components, with no zero-length branch.
void normalize_quaternion_100583d0(Quaternion& rotation) {
    auto& q = rotation.xyzw;
    const long double w = q[3], z = q[2], y = q[1], x = q[0];
    auto length = ((x * x + y * y) + z * z) + w * w;
    __asm__ volatile("fsqrt" : "=t"(length) : "0"(length));
    const auto inverse = 1.0L / length;
    for (float& component : q) binding_store_float(&component, inverse * component);
}

// 100206E0 chooses the sign by squared distance to the next key, not by dot product.
void blend_quaternion_100206e0(const Quaternion& lower, const Quaternion& upper, float factor, Quaternion& output) {
    const auto remaining = 1.0L - factor;
    const auto dx = static_cast<long double>(upper.xyzw[0]) - lower.xyzw[0];
    const auto dy = static_cast<long double>(upper.xyzw[1]) - lower.xyzw[1];
    const auto dz = static_cast<long double>(upper.xyzw[2]) - lower.xyzw[2];
    const auto dw = static_cast<long double>(upper.xyzw[3]) - lower.xyzw[3];
    const auto distance = ((dz * dz + dx * dx) + dy * dy) + dw * dw;
    const bool add = (compare_float(distance, ogl_upload_one_100653d0) & 0x0100u) != 0;
    for (unsigned i = 0; i != 4; ++i) {
        const auto left = remaining * lower.xyzw[i];
        const auto right = static_cast<long double>(factor) * upper.xyzw[i];
        binding_store_float(output.xyzw + i, add ? left + right : left - right);
    }
    normalize_quaternion_100583d0(output);
}

// 10020550 samples the scalar on every draw or capture, even before a pass gate.
void sample_animated_10020550(AnimatedTransform& object) {
    const auto* const scalar = object.scalar;
    const auto* const keys = object.keys;
    const auto time = ogl_module_field<float>(scalar, 0x38);
    float factor = 0;
    Count next = 1;
    if (!(compare_float(time, keys[0].time) & 0x4100u)) {
        const auto count = object.key_count;
        for (; next < count; ++next) {
            if ((compare_float(time, keys[next].time) & 0x0500u) != 0x0100u) continue;
            const auto prior = keys[next - 1].time;
            binding_store_float(&factor, (static_cast<long double>(time) - prior) /
                (static_cast<long double>(keys[next].time) - prior));
            break;
        }
        if (next >= count) {
            factor = 1;
            next = count - 1;
        }
    }
    const auto& lower = keys[next - 1].pose;
    const auto& upper = keys[next].pose;
    auto& base = object.base;
    for (unsigned i = 0; i != 3; ++i) {
        binding_store_float(base.translation + i, (static_cast<long double>(upper.translation[i]) -
            lower.translation[i]) * factor + lower.translation[i]);
    }

    Quaternion rotation;
    const auto low_status = compare_float(factor, ogl_image_zero_10065820) & 0x4100u;
    if (low_status == 0x0100u || low_status == 0x4000u) {
        std::memcpy(&rotation, &lower.rotation, sizeof(rotation));
    } else if (!(compare_float(factor, ogl_upload_one_100653d0) & 0x0100u)) {
        std::memcpy(&rotation, &upper.rotation, sizeof(rotation));
    } else {
        blend_quaternion_100206e0(lower.rotation, upper.rotation, factor, rotation);
    }

    set_ogl_resource_quaternion_matrix_10058220(base.matrix, &rotation);
    constexpr float to_degrees = 0x1.ca5dc2p+5f; // 100661C8
    const auto half_angle = acos_ogl_float_bits(__builtin_bit_cast(Word, rotation.xyzw[3]));
    ogl_module_store(&base, offsetof(Transform, axis) + 4, __builtin_bit_cast(Word, rotation.xyzw[1]));
    const auto angle = (half_angle + half_angle) * to_degrees;
    ogl_module_store(&base, offsetof(Transform, axis), __builtin_bit_cast(Word, rotation.xyzw[0]));
    ogl_module_store(&base, offsetof(Transform, axis) + 8, __builtin_bit_cast(Word, rotation.xyzw[2]));
    binding_store_float(&base.angle, angle);
    normalize_ogl_vector_10057e50(base.axis);
}

void __fastcall draw_animated_detail_100207c0(void* object) {
    sample_animated_10020550(*static_cast<AnimatedTransform*>(object));
    [[clang::musttail]] return draw_ogl_compiled_pass16_100201c0(object);
}
void __fastcall draw_animated_primary_100207d0(void* object) {
    sample_animated_10020550(*static_cast<AnimatedTransform*>(object));
    [[clang::musttail]] return draw_ogl_compiled_pass8_1001ffa0(object);
}
bool __fastcall draw_animated_instance_100207e0(void* object) {
    sample_animated_10020550(*static_cast<AnimatedTransform*>(object));
    [[clang::musttail]] return draw_ogl_compiled_instance_10020010(object);
}
void __attribute__((thiscall)) capture_animated_100207f0(void* object, void* volatile rectangle) {
    sample_animated_10020550(*static_cast<AnimatedTransform*>(object));
    capture_ogl_compiled_instance_10020080(object, rectangle);
}
void __fastcall draw_animated_combined_10020810(void* object) {
    sample_animated_10020550(*static_cast<AnimatedTransform*>(object));
    [[clang::musttail]] return draw_ogl_compiled_pass_10020160(object);
}
void __fastcall draw_animated_extra_10020820(void* object) {
    sample_animated_10020550(*static_cast<AnimatedTransform*>(object));
    [[clang::musttail]] return draw_ogl_compiled_pass32_100200f0(object);
}

const AnimatedTables animated_tables_10066430{
    {reinterpret_cast<const void*>(delete_animated_view_10023540)},
    {
        reinterpret_cast<const void*>(set_ogl_resource_transform_vector_10022ab0),
        reinterpret_cast<const void*>(set_ogl_resource_transform_pair_10022ad0),
        reinterpret_cast<const void*>(set_ogl_transform_euler_1001fea0),
        reinterpret_cast<const void*>(set_ogl_transform_quaternion_1001ff30),
        reinterpret_cast<const void*>(get_ogl_resource_transform_angles_1001ff10),
        reinterpret_cast<const void*>(get_ogl_resource_transform_vector_10022af0),
        reinterpret_cast<const void*>(acquire_ogl_resource_transform_child_10022b10),
        reinterpret_cast<const void*>(replace_ogl_resource_transform_child_10022b30),
    },
    {
        reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
        reinterpret_cast<const void*>(release_ogl_archive_10023050),
        nullptr, // 1006645C is padding.
    },
    {
        reinterpret_cast<const void*>(ogl_compiled_name_10022dd0),
        reinterpret_cast<const void*>(delete_animated_10022de0),
        reinterpret_cast<const void*>(finalize_animated_10016b90),
        reinterpret_cast<const void*>(draw_animated_detail_100207c0),
        reinterpret_cast<const void*>(draw_animated_primary_100207d0),
        reinterpret_cast<const void*>(draw_animated_instance_100207e0),
        reinterpret_cast<const void*>(capture_animated_100207f0),
        reinterpret_cast<const void*>(ogl_default_true_10005a30),
        reinterpret_cast<const void*>(draw_animated_combined_10020810),
        reinterpret_cast<const void*>(draw_animated_extra_10020820),
        reinterpret_cast<const void*>(set_ogl_compiled_child_vector_10020230),
        reinterpret_cast<const void*>(set_ogl_compiled_child_values_10020250),
        reinterpret_cast<const void*>(set_ogl_compiled_child_pair_10020260),
        reinterpret_cast<const void*>(forward_ogl_transform_phase34_10022b60),
        reinterpret_cast<const void*>(forward_ogl_transform_phase38_10022b70),
        reinterpret_cast<const void*>(test_ogl_compiled_child_10020270),
        reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    },
};
} // namespace

// 10022750 tail-enters 1001FCB0 with the three original cdecl words.
void* __cdecl create_ogl_transform_descriptor_10022750(void* descriptor, Word first, Word second) {
    auto* const storage = allocate(sizeof(Transform));
    if (!storage) return nullptr;
    auto* const object = static_cast<Transform*>(construct_ogl_resource_transform_10022a20(::new (storage) Transform));
    if (!object) return nullptr;
    const auto& input = *static_cast<const volatile TransformDescriptor*>(descriptor);
    const auto* const name = input.name;
    if ((!name || find_ogl_shader_100213e0(name, const_cast<Table*>(&object->delete_view)) == 1) &&
        install_child(*object, input, first, second)) return object;
    release_ogl_object_100060a0(object);
    return nullptr;
}

// 10022770 tail-enters 100202C0. It does not publish a name from descriptor+08.
void* __cdecl create_ogl_animated_transform_descriptor_10022770(void* descriptor, Word first, Word second) {
    auto* const storage = allocate(sizeof(AnimatedTransform));
    if (!storage) return nullptr;
    auto* const object = construct_animated_10022d10(storage);
    const auto& input = *static_cast<const volatile AnimatedDescriptor*>(descriptor);
    if (install_child(object->base, input.base, first, second) && install_keys(*object, input)) return object;
    release_ogl_object_100060a0(object);
    return nullptr;
}
} // namespace nr::graphics
