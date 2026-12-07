#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_scene_lighting.h"
#include "core/x87_trig.h"

#include <GL/gl.h>
#include <cstddef>
#include <cstdint>
#include <intrin.h>
#include <new>

NR_ASSERT_X87_80();
#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)

namespace nr::graphics {

extern std::uint32_t ogl_descriptor_depth_10071748;
const char* __cdecl ogl_compiled_name_10022ea0();
void __fastcall copy_ogl_archive_bounds_10021b60(void*, void*, const void*);
bool __cdecl ogl_archive_bounds_smaller(const void*, const void*);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Table = const void* const*;
using nr2003::core::binding_store_float;

struct Vector {
    float components[3];
    float& x() { return components[0]; }
    float& y() { return components[1]; }
    float& z() { return components[2]; }
    const float& x() const { return components[0]; }
    const float& y() const { return components[1]; }
    const float& z() const { return components[2]; }
};
struct Bounds {
    float lower[3], upper[3];
    Byte valid, padding[3];
};
struct Billboard {
    Table volatile methods;
    Word references;
    Table volatile archive;
    volatile Word flags;
    Bounds bounds;
    Vector translation, axis;
    Byte has_axis, padding[3];
    void* volatile child;
};
#pragma pack(push, 1)
struct BillboardDescriptor {
    Byte header[0x0c];
    double bounds[6], translation[3], axis[3];
    void* child;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(Vector) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(Billboard) == 0x4c && offsetof(Billboard, references) == 4 &&
              offsetof(Billboard, archive) == 8 && offsetof(Billboard, flags) == 0x0c &&
              offsetof(Billboard, bounds) == 0x10 && offsetof(Billboard, translation) == 0x2c &&
              offsetof(Billboard, axis) == 0x38 && offsetof(Billboard, has_axis) == 0x44 &&
              offsetof(Billboard, child) == 0x48), "");
NR_ASSERT_LAYOUT_32((sizeof(BillboardDescriptor) == 0x70 && offsetof(BillboardDescriptor, bounds) == 0x0c &&
              offsetof(BillboardDescriptor, translation) == 0x3c && offsetof(BillboardDescriptor, axis) == 0x54 &&
              offsetof(BillboardDescriptor, child) == 0x6c), "");

struct BillboardTables {
    const void* archive[2];
    const void* primary[17];
};
NR_ASSERT_LAYOUT_32((sizeof(BillboardTables) == 0x4c && offsetof(BillboardTables, primary) == 8), "");
extern const BillboardTables billboard_tables_100664a8;

constexpr float minimum_axis_squared_100664a4 = 0x1.4f8b58p-17f;
constexpr float minimum_distance_squared_100663dc = 0x1.b7cdfep-34f;
constexpr float camera_up_limit_100664f4 = 0x1.ccccccp-1f;
constexpr double authored_axis_limit_100664f8 = 0x1.ffffdep-1;
constexpr float radians_to_degrees_100661c8 = 0x1.ca5dc2p+5f;

void publish_tables(Billboard& object) {
    object.methods = billboard_tables_100664a8.primary;
    object.archive = billboard_tables_100664a8.archive;
}

__declspec(noinline) Billboard* __fastcall construct_billboard_10022e10(void* storage) {
    auto* const object = ::new (storage) Billboard;
    object->references = 1;
    object->archive = ogl_pool_table_1006597c;
    object->flags = 0;
    for (float& component : object->bounds.lower) component = 0;
    for (float& component : object->bounds.upper) component = 0;
    object->bounds.valid = 0;
    object->has_axis = 0;
    publish_tables(*object);
    object->translation = {};
    object->axis = {};
    // The native constructor leaves both padding regions and the child word untouched.
    return object;
}

__declspec(noinline) void destroy_billboard_10021060(Billboard& object) {
    auto* const child = object.child;
    publish_tables(object);
    release_ogl_object_100060a0(child);
    object.child = nullptr;
    object.methods = ogl_pool_table_100658bc;
}

__declspec(noinline) void* __attribute__((thiscall)) delete_billboard_10022eb0(void* receiver, Word) {
    destroy_billboard_10021060(*static_cast<Billboard*>(receiver));
    const auto* const flags = static_cast<const volatile Byte*>(_AddressOfReturnAddress()) + 4;
    if ((*flags & 1u) && receiver) ogl_mem_free_10057d08(receiver);
    return receiver;
}

template<class Result, class... Args>
Result call_child(void* child, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    const auto method = ogl_module_field<Method>(ogl_module_field<Table>(child, 0), slot);
    return method(child, args...);
}

void* __fastcall finalize_billboard_10016ba0(Billboard* object) {
    if (auto* const child = object->child) {
        auto* const result = call_child<void*>(child, 8);
        object->child = result;
        if (!result) {
            release_ogl_object_100060a0(object);
            return nullptr;
        }
    }
    return object;
}

std::uint16_t compare_x87(long double left, const float& right) {
    const long double rhs = static_cast<long double>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

std::uint16_t compare_x87(long double left, const double& right) {
    const long double rhs = static_cast<long double>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

bool ordered_greater(std::uint16_t status) { return (status & 0x4100u) == 0; }
bool ordered_less(std::uint16_t status) { return (status & 0x0500u) == 0x0100u; }

long double multiply(float left, float right) { return static_cast<long double>(left) * right; }

long double dot(const Vector& first, const Vector& second) {
    return (multiply(first.z(), second.z()) + multiply(first.y(), second.y())) + multiply(first.x(), second.x());
}

void cross(Vector& out, const Vector& left, const Vector& right) {
    binding_store_float(&out.z(), multiply(left.x(), right.y()) - multiply(left.y(), right.x()));
    binding_store_float(&out.x(), multiply(left.y(), right.z()) - multiply(left.z(), right.y()));
    binding_store_float(&out.y(), multiply(left.z(), right.x()) - multiply(left.x(), right.z()));
}

void normalize(Vector& value) { normalize_ogl_vector_10057e50(value.components); }

void remove_component(Vector& target, const Vector& normal, long double projection) {
    binding_store_float(&target.x(), static_cast<long double>(target.x()) - projection * normal.x());
    binding_store_float(&target.y(), static_cast<long double>(target.y()) - projection * normal.y());
    binding_store_float(&target.z(), static_cast<long double>(target.z()) - projection * normal.z());
    normalize(target);
}

// 1004B5F0 and 1004B610 read three raw words from the current frame's basis.
Vector read_camera_basis(std::size_t offset) {
    const auto* const frame = ogl_frame_field<const Byte*>(ogl_frustum_plane_manager_1017a914, 0x1804);
    return ogl_module_field<Vector>(frame, offset);
}

void rotate_degrees(float radians, float x, float y, float z) {
    float degrees;
    binding_store_float(&degrees, multiply(radians_to_degrees_100661c8, radians));
    glRotatef(degrees, x, y, z);
}

// 10020A80. On success the caller owns one pushed frustum frame.
__declspec(noinline) bool __fastcall face_camera_10020a80(Billboard* object) {
    Vector origin, forward;
    read_ogl_atlas_origin_1004b530(ogl_frustum_plane_manager_1017a914, nullptr, &origin);
    binding_store_float(&forward.x(), static_cast<long double>(object->translation.x()) - origin.x());
    binding_store_float(&forward.y(), static_cast<long double>(object->translation.y()) - origin.y());
    const auto dz = static_cast<long double>(object->translation.z()) - origin.z();
    binding_store_float(&forward.z(), dz);
    const auto distance_squared =
        (dz * forward.z() + multiply(forward.y(), forward.y())) + multiply(forward.x(), forward.x());
    if (ordered_less(compare_x87(distance_squared, minimum_distance_squared_100663dc))) return false;

    Vector right, up;
    if (object->has_axis) {
        normalize(forward);
        const auto& axis = object->axis;
        const auto alignment = dot(forward, axis);
        const long double magnitude = __builtin_fabsl(alignment);
        if (ordered_greater(compare_x87(magnitude, authored_axis_limit_100664f8))) return false;
        cross(right, axis, forward);
        normalize(right);
        cross(forward, right, axis);
        up = axis;
    } else {
        up = read_camera_basis(0x18);
        normalize(forward);
        float projection;
        binding_store_float(&projection, dot(up, forward));
        const Word magnitude_bits = ogl_module_field<Word>(&projection, 0) & 0x7fffffffu;
        const auto magnitude = ogl_module_field<float>(&magnitude_bits, 0);
        if (ordered_less(compare_x87(magnitude, camera_up_limit_100664f4))) {
            remove_component(up, forward, projection);
            cross(right, up, forward);
        } else {
            right = read_camera_basis(0x0c);
            remove_component(right, forward, dot(right, forward));
            cross(up, forward, right);
        }
    }

    float matrix[9]{forward.x(), right.x(), up.x(), forward.y(), right.y(), up.y(), forward.z(), right.z(), up.z()};
    push_ogl_frustum_frame_1004c020(ogl_frustum_plane_manager_1017a914, nullptr, &object->translation, matrix);
    float yaw, pitch, roll;
    extract_ogl_light_angles_100588a0(&yaw, &pitch, &roll, matrix);

    const auto& translation = object->translation;
    glTranslatef(translation.x(), translation.y(), translation.z());
    rotate_degrees(yaw, 0, 0, 1);
    rotate_degrees(pitch, 0, 1, 0);
    rotate_degrees(roll, 1, 0, 0);
    return true;
}

template<unsigned Flag, unsigned Slot>
void draw_pass(Billboard* object) {
    if constexpr (Flag != 0) {
        if (!(object->flags & Flag)) return;
    }
    glPushMatrix();
    if (face_camera_10020a80(object)) {
        call_child<void>(object->child, Slot);
        pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
    }
    glPopMatrix();
}

void __fastcall draw_detail_10021010(Billboard* object) { draw_pass<0x10, 0x0c>(object); }
void __fastcall draw_primary_10020ee0(Billboard* object) { draw_pass<0x08, 0x10>(object); }
void __fastcall draw_phase_10020fe0(Billboard* object) { draw_pass<0, 0x20>(object); }
void __fastcall draw_extra_10020fa0(Billboard* object) { draw_pass<0x20, 0x24>(object); }

Byte __fastcall test_draw_10020f20(Billboard* object) {
    Byte result = 0;
    glPushMatrix();
    if (face_camera_10020a80(object)) {
        result = call_child<Byte>(object->child, 0x14);
        pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
    }
    glPopMatrix();
    return result;
}

void __attribute__((thiscall)) capture_10020f60(Billboard* object, void* volatile packet) {
    if (object->flags & 0x80u) {
        glPushMatrix();
        if (face_camera_10020a80(object)) {
            call_child<void>(object->child, 0x18, static_cast<void*>(packet));
            pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
        }
    }
    // This pop is unconditional in the stock capture method, even without a push.
    glPopMatrix();
}

void __attribute__((thiscall)) forward_values_10022e60(void* receiver, Word a, Word b, Word c) {
    auto* const child = static_cast<Billboard*>(receiver)->child;
    if (!child) return;
    using Method = void (__thiscall*)(void*, Word, Word, Word);
    const auto method = ogl_module_field<Method>(ogl_module_field<Table>(child, 0), 0x28);
    [[clang::musttail]] return method(child, a, b, static_cast<volatile Word&>(c));
}

void __fastcall forward_phase_10022e80(Billboard* object) { call_child<void>(object->child, 0x34); }
void __fastcall forward_phase_10022e90(Billboard* object) { call_child<void>(object->child, 0x38); }
Byte __fastcall forward_test_10021050(Billboard* object) {
    auto* const child = object->child;
    return child ? call_child<Byte>(child, 0x3c) : Byte{1};
}

const BillboardTables billboard_tables_100664a8{
    {reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
     reinterpret_cast<const void*>(release_ogl_archive_10023050)},
    {reinterpret_cast<const void*>(ogl_compiled_name_10022ea0),
     reinterpret_cast<const void*>(delete_billboard_10022eb0),
     reinterpret_cast<const void*>(finalize_billboard_10016ba0),
     reinterpret_cast<const void*>(draw_detail_10021010),
     reinterpret_cast<const void*>(draw_primary_10020ee0),
     reinterpret_cast<const void*>(test_draw_10020f20),
     reinterpret_cast<const void*>(capture_10020f60),
     reinterpret_cast<const void*>(ogl_default_true_10005a30),
     reinterpret_cast<const void*>(draw_phase_10020fe0),
     reinterpret_cast<const void*>(draw_extra_10020fa0),
     reinterpret_cast<const void*>(forward_values_10022e60),
     reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
     reinterpret_cast<const void*>(ogl_empty_two_words_10005c80),
     reinterpret_cast<const void*>(forward_phase_10022e80),
     reinterpret_cast<const void*>(forward_phase_10022e90),
     reinterpret_cast<const void*>(forward_test_10021050),
     reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30)},
};

__declspec(noinline) void* __cdecl compile_billboard_100208a0(void* raw_descriptor, Word first, Word second) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(Billboard)) || !storage) return nullptr;
    auto* const object = construct_billboard_10022e10(storage);
    const auto& descriptor = *static_cast<const volatile BillboardDescriptor*>(raw_descriptor);
    if (descriptor.child) {
        object->has_axis = 0;
        binding_store_float(&object->translation.x(), descriptor.translation[0]);
        binding_store_float(&object->translation.y(), descriptor.translation[1]);
        binding_store_float(&object->translation.z(), descriptor.translation[2]);
        binding_store_float(&object->axis.x(), descriptor.axis[0]);
        binding_store_float(&object->axis.y(), descriptor.axis[1]);
        binding_store_float(&object->axis.z(), descriptor.axis[2]);
        if (ordered_greater(compare_x87(dot(object->axis, object->axis), minimum_axis_squared_100664a4))) {
            normalize(object->axis);
            object->has_axis = 1;
        }

        auto& depth = static_cast<volatile Word&>(ogl_descriptor_depth_10071748);
        const auto next = depth + 1u;
        if (static_cast<std::int32_t>(next) < 32) {
            depth = next;
            auto* const child = acquire_ogl_resource_reader_10005f70(descriptor.child, first, second);
            const auto after_acquire = depth;
            object->child = child;
            depth = after_acquire - 1u;
            if (child) {
                object->flags = object->flags | ogl_module_field<Word>(child, 0x0c);
                Bounds proposed;
                for (float& component : proposed.lower) component = 0;
                for (float& component : proposed.upper) component = 0;
                proposed.valid = 0;
                copy_ogl_archive_bounds_10021b60(&proposed, nullptr, static_cast<const Byte*>(raw_descriptor) + 0x0c);
                if (proposed.valid) {
                    auto* const child_bounds = static_cast<Byte*>(object->child) + 0x10;
                    if (ogl_archive_bounds_smaller(&proposed, child_bounds)) {
                        __movsd(reinterpret_cast<unsigned long*>(child_bounds),
                                reinterpret_cast<const unsigned long*>(&proposed), 7);
                    }
                }
                object->bounds.valid = 0;
                return object;
            }
        }
    }
    release_ogl_object_100060a0(object);
    return nullptr;
}
} // namespace

void* __cdecl create_ogl_billboard_descriptor_10022790(void* descriptor, Word first, Word second) {
    [[clang::musttail]] return compile_billboard_100208a0(descriptor, first, second);
}

} // namespace nr::graphics
