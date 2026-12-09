#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include <cstring>
#include <cstddef>

#include "../core/protected_integer_lifecycle_internal.h"
#include "../core/session_model_geometry.h"
#include "../menus/audio_backend_dispatch.h"
#include "track_coordinates.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "../core/recorded_model_activation.h"
#include "../runtime/rts_startup.h"

namespace nr2003::physics {
void __fastcall collision_no_update_004348d0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall collision_no_remove_004348c0(void*, void*, std::uint32_t);
void __fastcall collision_no_contacts_00434860(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
}

namespace nr2003::server {
void __cdecl pure_call_006c45d0();
extern const std::uint32_t session_collision_base_table_006ed630[6];
extern const std::uint32_t plane_base_table_006ed620[4];
extern std::uint8_t* track_segments_00bce7a4;
void __cdecl normalize_track_vector_005f6580(float *);
void __fastcall transform_collision_query_part_00516dda(void*, void*, const void*);
void* __fastcall query_part_value_00519260(void*, void*, void*);
void* __fastcall delete_collision_query_part_005192b0(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519290(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519270(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519230(void*, void*, std::uint32_t);
void* __fastcall delete_collision_query_part_00519210(void*, void*, std::uint32_t);
extern const void* const collision_query_part_table_006f36b8[4];
extern const void* const collision_query_part_table_006f36c8[4];
extern const void* const collision_query_part_table_006f36d8[4];
extern const void* const collision_query_part_table_006f36e8[4];
extern const void* const collision_query_part_table_006f36f8[4];
}
#else
#include "../core/background_state_release.h"
#include "../core/physical_model_contact_pass.h"
#include "../menus/sound_curves.h"
#include "session_collision_link_lifetime.h"
#include "session_collision_primitive_delete.h"
#include "track_links.h"

namespace nr2003::physics::main_collision_primitives {
void __fastcall collision_no_contacts_00434860(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
}
#endif

namespace SESSION_MODEL_NAMESPACE {
using core::integer_lifecycle_detail::word;
using menus::transform_listener_vector_005f6dc0;
using nr::physics::track_half_006ea44c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_three_halves_006ea494;
using nr::physics::track_zero_006ea454;

#if defined(NR2003_SERVER_FOREGROUND)
using model_bank_property_detail::bank_negative_one_006e94a8;
#else
using menus::exponential_curve_negative_one_006ea4a8;
using physics::collision_base_table_006ee630;
using physics::collision_part_base_table_006ee620;
using nr::physics::normalize_track_vector_005f6a70;
using nr::physics::track_segments_00bcf734;
#endif

namespace {
using Word = std::uint32_t;
NR_ASSERT_LAYOUT_32((sizeof(Word) == sizeof(void*)), "");


__forceinline void* delete_with_base(void* object, const Word& flags, const void* base) {
    const auto mode = reinterpret_cast<const volatile std::uint8_t&>(flags);
    word(object) = nr::platform::ptr_to_u32(base);
    if (mode & 1u) SESSION_MODEL_PROFILE(memory_free_005cfccc, ::_memFree)(object);
    return object;
}

void* __fastcall delete_plane_00434820(void* plane, void*, Word flags) {
    return delete_with_base(plane, flags,
        SESSION_MODEL_PROFILE(collision_part_base_table_006ee620, plane_base_table_006ed620));
}

void* __fastcall delete_holder_004348a0(void* holder, void*, Word flags) {
    return delete_with_base(holder, flags,
        SESSION_MODEL_PROFILE(collision_base_table_006ee630, session_collision_base_table_006ed630));
}

#if defined(NR2003_SERVER_FOREGROUND)
void* __fastcall delete_plane_base_00434840(void* plane, void*, Word flags) {
    return delete_with_base(plane, flags, plane_base_table_006ed620);
}

void* __fastcall delete_holder_base_004348e0(void* holder, void*, Word flags) {
    return delete_with_base(holder, flags, session_collision_base_table_006ed630);
}
#endif

template <class T>
__forceinline T& field(void* base, std::ptrdiff_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

template <class T>
__forceinline const T& field(const void* base, std::ptrdiff_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const std::uint8_t*>(base) + offset);
}

__forceinline double fast_rsqrt_x4(float x) {
    std::uint32_t bits{};
    std::memcpy(&bits, &x, sizeof(bits));
    const std::uint32_t y0_bits = (0xbe7ffffdu - bits) >> 1;
    float y0{};
    std::memcpy(&y0, &y0_bits, sizeof(y0));
    const double half_x = static_cast<double>(x) * static_cast<double>(track_half_006ea44c);
    const double three_halves = static_cast<double>(track_three_halves_006ea494);
    double y = (three_halves - static_cast<double>(y0) * y0 * half_x) * y0;
    y = y * (three_halves - half_x * y * y);
    y = y * (three_halves - half_x * y * y);
    y = y * (three_halves - half_x * y * y);
    return y;
}

__forceinline double eval_quartic_with_deriv(const float* c, float t, float& out_val) {
    const double td = t;
    const double a = td * c[0];
    const double b = a + c[1];
    const float tmp = static_cast<float>(a + b);
    const double q = b * td + c[2];
    const double dq = static_cast<double>(tmp) * td + q;
    const float r = static_cast<float>(q * td + c[3]);
    const double deriv = dq * td + r;
    out_val = static_cast<float>(static_cast<double>(r) * td + c[4]);
    return deriv;
}

__forceinline double eval_quartic_deriv_and_cubic(const float* c, float t, float& out_r) {
    const double td = t;
    const double a = td * c[0];
    const double b = a + c[1];
    const float tmp = static_cast<float>(a + b);
    const double q = b * td + c[2];
    const double dq = static_cast<double>(tmp) * td + q;
    out_r = static_cast<float>(q * td + c[3]);
    return dq * td + out_r;
}

__forceinline double eval_quartic(const float* c, float t) {
    const double td = t;
    return (((td * c[0] + c[1]) * td + c[2]) * td + c[3]) * td + c[4];
}

__forceinline void transform_plane_coefficients(
    void* obj, std::ptrdiff_t src_offset, const float* matrix) {
    const double px = field<float>(obj, src_offset + 0x00);
    const double py = field<float>(obj, src_offset + 0x04);
    const double pz = field<float>(obj, src_offset + 0x08);
    const double pd = field<float>(obj, src_offset + 0x0c);

    field<float>(obj, 0x08) = static_cast<float>((matrix[3] * py + matrix[6] * pz) + px * matrix[0]);
    field<float>(obj, 0x0c) = static_cast<float>((matrix[4] * py + matrix[1] * px) + matrix[7] * pz);
    field<float>(obj, 0x10) = static_cast<float>((matrix[5] * py + matrix[2] * px) + matrix[8] * pz);
    field<float>(obj, 0x14) = static_cast<float>(((matrix[10] * py + matrix[9] * px) + matrix[11] * pz) + pd);
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 005172CA. Store each result as a 32-bit float and return the matrix.
const float* __fastcall
transform_contact_part_plane_005172ca(void* part, void*, const float* matrix) {
    transform_plane_coefficients(part, 0x30, matrix);
    return matrix;
}

// Main 005197C0. Pass only the first stack argument to the transform.
const float* __fastcall forward_contact_part_transform_005197c0(
    void* part, void* unused_edx, const float* matrix, Word, Word) {
    return transform_contact_part_plane_005172ca(part, unused_edx, matrix);
}

// Main 00519750. Return the address of the stored plane coefficients.
void* __fastcall contact_part_plane_coefficients_00519750(void* part, void*, Word) {
    return static_cast<unsigned char*>(part) + 0x30;
}
#endif

// Main 00575560, Server 00575070.
// The arithmetic stays on x87 through each final float store. In particular,
// the first component uses (y + z) + x, unlike the other transform columns.
void __fastcall
SESSION_MODEL_PROFILE(transform_plane_00575560, transform_plane_00575070)(
    void* plane, void*, const float* matrix) {
    field<Word>(plane, 0x50) = 0;
    transform_plane_coefficients(plane, 0x40, matrix);
}

// Main 005755E0, Server 005750F0.
// Both wrappers forward the callee's result without converting it. The
// holder inserts an uninitialized three-word output buffer before arg 3.
void __fastcall
SESSION_MODEL_PROFILE(update_plane_005755e0, update_plane_005750f0)(
    void* plane, void*, const float* matrix, Word, Word) {
    using TransformFn = void(__fastcall*)(void*, void*, const float*);
    const auto* vtable = *reinterpret_cast<const void* const* const*>(plane);
    reinterpret_cast<TransformFn>(const_cast<void*>(vtable[2]))(plane, nullptr, matrix);
}
} // namespace

// Main/Server 00434870.
std::uint8_t __fastcall query_holder_00434870(void* holder, void*, Word arg1, Word arg2, Word arg3) {
    using QueryFn = std::uint8_t(__fastcall*)(void*, void*, Word, Word, Word*, Word);
    Word out[3];
    const auto* vtable = *reinterpret_cast<const void* const* const*>(holder);
    return reinterpret_cast<QueryFn>(const_cast<void*>(vtable[2]))(holder, nullptr, arg1, arg2, out, arg3);
}

namespace {

// Main 005755F0, Server 00575100.
float* __fastcall
SESSION_MODEL_PROFILE(cache_plane_005755f0, cache_plane_00575100)(
    void* plane, void*, const unsigned char* state) {
    if (field<Word>(plane, 0x50) == 0) {
        float projected[3];
        const auto* basis = reinterpret_cast<const float*>(state + 0xf0);
        const auto* origin = reinterpret_cast<const float*>(state + 0x98);
        // Server 005F68D0 and Main 005F6DC0 have the same projection body.
        transform_listener_vector_005f6dc0(projected, basis, origin);

        const double neg_one = SESSION_MODEL_PROFILE(
            exponential_curve_negative_one_006ea4a8, bank_negative_one_006e94a8);
        const double neg_tx = projected[0] * neg_one;
        const double neg_ty = projected[1] * neg_one;
        const double neg_tz = projected[2] * neg_one;

        const double px = field<float>(plane, 0x40);
        const double py = field<float>(plane, 0x44);
        const double pz = field<float>(plane, 0x48);
        const double pd = field<float>(plane, 0x4c);

        field<float>(plane, 0x30) = static_cast<float>((basis[1] * py + basis[2] * pz) + basis[0] * px);
        field<float>(plane, 0x34) = static_cast<float>((basis[4] * py + basis[5] * pz) + basis[3] * px);
        field<Word>(plane, 0x50) = 1;
        field<float>(plane, 0x38) = static_cast<float>((basis[7] * py + basis[8] * pz) + basis[6] * px);
        field<float>(plane, 0x3c) = static_cast<float>(((neg_tz * pz + neg_ty * py) + neg_tx * px) + pd);
    }
    return reinterpret_cast<float*>(static_cast<unsigned char*>(plane) + 0x30);
}
} // namespace

// Main 005756D0, Server 005751E0.
// This holder variant never reports a hit; the native result is AL only.
std::uint8_t __fastcall
SESSION_MODEL_PROFILE(holder_has_hit_005756d0, holder_has_hit_005751e0)(
    void*, void*, Word, Word, void*, Word) {
    return 0;
}

// Main 005756E0, Server 005751F0.
// Load each link after updating its node, and dispatch with the child as
// ECX and only the native thiscall arguments on the stack.
void __fastcall
SESSION_MODEL_PROFILE(set_holder_id_005756e0, set_holder_id_005751f0)(
    void* holder, void*, Word id) {
    for (void* plane = field<void*>(holder, 0x10); plane != nullptr; plane = field<void*>(plane, 0x18)) {
        field<Word>(plane, 0x1c) = id;
    }
    using SetIdFn = void(__fastcall*)(void*, void*, Word);
    for (void* child = field<void*>(holder, 0x0c); child != nullptr; child = field<void*>(child, 0x08)) {
        const auto* vtable = *reinterpret_cast<const void* const* const*>(child);
        reinterpret_cast<SetIdFn>(const_cast<void*>(vtable[4]))(child, nullptr, id);
    }
}

// Main 00575720, Server 00575230.
void __fastcall
SESSION_MODEL_PROFILE(set_holder_contact_00575720, set_holder_contact_00575230)(
    void* holder, void*, Word id, const Word* values, Word tag) {
    for (void* plane = field<void*>(holder, 0x10); plane != nullptr; plane = field<void*>(plane, 0x18)) {
        field<Word>(plane, 0x1c) = id;
        field<Word>(plane, 0x20) = values[0];
        field<Word>(plane, 0x24) = values[1];
        field<Word>(plane, 0x28) = values[2];
        field<Word>(plane, 0x2c) = tag;
    }
    using SetContactFn = void(__fastcall*)(void*, void*, Word, const Word*, Word);
    for (void* child = field<void*>(holder, 0x0c); child != nullptr; child = field<void*>(child, 0x08)) {
        const auto* vtable = *reinterpret_cast<const void* const* const*>(child);
        reinterpret_cast<SetContactFn>(const_cast<void*>(vtable[3]))(child, nullptr, id, values, tag);
    }
}

// Main 0051718A–005171F6, Server 00516C9A–00516D06. Kinds 0 and 1
// store their local plane one word later than kinds 2 through 5.
void __fastcall
SESSION_MODEL_PROFILE(transform_contact_part_plane_0051718a, transform_collision_query_part_00516c9a)(
    void* part, void*, const void* matrix) {
    transform_plane_coefficients(part, 0x34, static_cast<const float*>(matrix));
}

// Kind 1: Main 0051892A–00518BE0, Server 0051843A–005186F0.
void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_0051892a, update_collision_query_part_0051843a)(
    void* part, void*, const void* matrix, Word point_word, Word) {
    const void* track_ctx = field<const void*>(part, 0x44);
    const std::uint32_t seg_idx = field<std::uint32_t>(track_ctx, 0x14);
    const float t = field<float>(track_ctx, 0x18);
    const double td = t;
    const std::uint8_t* seg =
        SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4) + seg_idx * 0x1550u;

    const float d_lat = field<float>(track_ctx, 0x1c);
    const float tan_x = field<float>(track_ctx, 0x20);
    const float tan_y = field<float>(track_ctx, 0x24);
    field<Word>(part, 0x04) = field<Word>(track_ctx, 0x38);

    const std::uint32_t section_idx = field<std::uint32_t>(part, 0x30);
    const std::uint8_t* sec = seg + section_idx * 0x48u + 0x68u;

    const double inv_width = static_cast<double>(track_one_006e97d8) /
                             (td * field<float>(sec, 0x0c) + field<float>(sec, 0x08));
    const float lat_left = static_cast<float>(td * field<float>(sec, 0x04) + field<float>(sec, 0x00));
    const float u = static_cast<float>((static_cast<double>(d_lat) - lat_left) * inv_width);

    const double dz_du = ((td * field<float>(sec, 0x30) + field<float>(sec, 0x34)) * td +
                          field<float>(sec, 0x38)) * td + field<float>(sec, 0x3c);
    const double z_base = ((td * field<float>(sec, 0x18) + field<float>(sec, 0x1c)) * td +
                           field<float>(sec, 0x20)) * td + field<float>(sec, 0x24);
    const float z_point = static_cast<float>((z_base + dz_du * u) + field<float>(track_ctx, 0x34));
    const float slope_lat = static_cast<float>(-(dz_du * inv_width));

    const float lat_right = static_cast<float>(td * field<float>(sec, 0x4c) + field<float>(sec, 0x48));
    const Word seg_type = field<Word>(seg, 0x00);

    double inv_arc = 0.0;
    double dz_dt = 0.0;
    double dlat_dt = 0.0;

    if (d_lat >= lat_right) {
        inv_arc = (seg_type == 1u)
            ? static_cast<double>(field<float>(seg, 0x0c))
            : static_cast<double>(track_one_006e97d8) /
                  ((static_cast<double>(field<float>(seg, 0x44)) - lat_right) * field<float>(seg, 0x50));
        dz_dt = (((td * field<float>(sec, 0x88) + field<float>(sec, 0x8c)) * td +
                  field<float>(sec, 0x80)) * track_zero_006ea454) +
                ((td * field<float>(sec, 0x70) + field<float>(sec, 0x74)) * td +
                 field<float>(sec, 0x68));
        dlat_dt = static_cast<double>(field<float>(sec, 0x54)) * track_zero_006ea454 +
                  field<float>(sec, 0x4c);
    } else if (d_lat <= lat_left) {
        inv_arc = (seg_type == 1u)
            ? static_cast<double>(field<float>(seg, 0x0c))
            : static_cast<double>(track_one_006e97d8) /
                  ((static_cast<double>(field<float>(seg, 0x44)) - lat_left) * field<float>(seg, 0x50));
        dz_dt = (((td * field<float>(sec, 0x40) + field<float>(sec, 0x44)) * td +
                  field<float>(sec, 0x38)) * track_zero_006ea454) +
                ((td * field<float>(sec, 0x28) + field<float>(sec, 0x2c)) * td +
                 field<float>(sec, 0x20));
        dlat_dt = static_cast<double>(field<float>(sec, 0x0c)) * track_zero_006ea454 +
                  field<float>(sec, 0x04);
    } else {
        inv_arc = (seg_type == 1u)
            ? static_cast<double>(field<float>(seg, 0x0c))
            : static_cast<double>(track_one_006e97d8) /
                  ((static_cast<double>(field<float>(seg, 0x44)) - d_lat) * field<float>(seg, 0x50));
        dz_dt = (((td * field<float>(sec, 0x40) + field<float>(sec, 0x44)) * td +
                  field<float>(sec, 0x38)) * u) +
                ((td * field<float>(sec, 0x28) + field<float>(sec, 0x2c)) * td +
                 field<float>(sec, 0x20));
        dlat_dt = static_cast<double>(u) * field<float>(sec, 0x0c) + field<float>(sec, 0x04);
    }

    const double slope_long = -((dlat_dt * slope_lat + dz_dt) * inv_arc);
    const double nx = static_cast<double>(tan_x) * slope_long - static_cast<double>(slope_lat) * tan_y;
    field<float>(part, 0x34) = static_cast<float>(nx);
    const float ny = static_cast<float>(slope_long * tan_y + static_cast<double>(slope_lat) * tan_x);
    field<float>(part, 0x38) = ny;

    const float norm_sq = static_cast<float>(
        (static_cast<double>(ny) * ny + nx * nx) + track_one_006e97d8);
    const float inv_len = static_cast<float>(fast_rsqrt_x4(norm_sq));
    field<float>(part, 0x3c) = inv_len;

    const double nx_n = nx * inv_len;
    field<float>(part, 0x34) = static_cast<float>(nx_n);
    const double ny_n = static_cast<double>(ny) * inv_len;
    field<float>(part, 0x38) = static_cast<float>(ny_n);

    const auto* pt = reinterpret_cast<const float*>(point_word);
    field<float>(part, 0x40) = static_cast<float>(
        -((ny_n * pt[1] + nx_n * pt[0]) + static_cast<double>(inv_len) * z_point));

    SESSION_MODEL_PROFILE(transform_contact_part_plane_0051718a, transform_collision_query_part_00516c9a)(
        part, nullptr, matrix);
}

// Kind 0: Main 00518BEA–00518D03, Server 005186FA–00518813. Normalize the lateral plane.
void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_00518bea, update_collision_query_part_005186fa)(
    void* part, void*, const void* matrix, Word, Word) {
    const void* track_ctx = field<const void*>(part, 0x44);
    const std::uint32_t seg_idx = field<std::uint32_t>(track_ctx, 0x14);
    const float t = field<float>(track_ctx, 0x18);
    const std::uint8_t* seg =
        SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4) + seg_idx * 0x1550u;

    const std::uint32_t section_idx = field<std::uint32_t>(part, 0x30);
    const std::uint8_t* sec = seg + section_idx * 0x48u + 0x68u;
    const float d_lat = static_cast<float>(
        static_cast<double>(t) * field<float>(sec, 0x04) + field<float>(sec, 0x00));

    const double tan_x = field<float>(track_ctx, 0x20);
    const double tan_y = field<float>(track_ctx, 0x24);
    const Word seg_type = field<Word>(seg, 0x00);

    float px = 0.0f;
    float py = 0.0f;
    if (seg_type == 1u) {
        px = static_cast<float>(
            (tan_x * field<float>(seg, 0x08) * t + static_cast<double>(d_lat) * field<float>(seg, 0x40)) +
            field<float>(seg, 0x30));
        py = static_cast<float>(
            (tan_y * field<float>(seg, 0x08) * t + static_cast<double>(d_lat) * field<float>(seg, 0x44)) +
            field<float>(seg, 0x34));
    } else {
        const double radius = static_cast<double>(field<float>(seg, 0x44)) - d_lat;
        px = static_cast<float>(radius * tan_y + field<float>(seg, 0x30));
        py = static_cast<float>(static_cast<double>(field<float>(seg, 0x34)) - radius * tan_x);
    }

    const double inv_arc = (seg_type == 1u)
        ? static_cast<double>(field<float>(seg, 0x0c))
        : static_cast<double>(track_one_006e97d8) /
              ((static_cast<double>(field<float>(seg, 0x44)) - d_lat) * field<float>(seg, 0x50));
    const double s = inv_arc * field<float>(sec, 0x04);

    if (field<Word>(part, 0x48) != 0u) {
        field<float>(part, 0x34) = static_cast<float>(-(s * tan_x) - tan_y);
        field<float>(part, 0x38) = static_cast<float>(tan_x - s * tan_y);
    } else {
        field<float>(part, 0x34) = static_cast<float>(s * tan_x + tan_y);
        field<float>(part, 0x38) = static_cast<float>(s * tan_y - tan_x);
    }
    field<float>(part, 0x3c) = 0.0f;

    auto* normal = reinterpret_cast<float*>(static_cast<std::uint8_t*>(part) + 0x34);
    SESSION_MODEL_PROFILE(normalize_track_vector_005f6a70, normalize_track_vector_005f6580)(normal);

    field<float>(part, 0x40) = static_cast<float>(
        -(static_cast<double>(py) * field<float>(part, 0x38) +
          static_cast<double>(px) * field<float>(part, 0x34)));

    SESSION_MODEL_PROFILE(transform_contact_part_plane_0051718a, transform_collision_query_part_00516c9a)(
        part, nullptr, matrix);
}

// Kind 2: Main 00518D0A–00518F70, Server 0051881A–00518A80.
void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_00518d0a, update_collision_query_part_0051881a)(
    void* part, void*, const void* matrix, Word, Word) {
    const void* track_ctx = field<const void*>(part, 0x40);
    const std::uint32_t seg_idx = field<std::uint32_t>(track_ctx, 0x14);
    const std::uint32_t wall_idx = field<std::uint32_t>(track_ctx, 0x1c);
    const float t = field<float>(track_ctx, 0x20);

    const std::uint8_t* seg =
        SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4) + seg_idx * 0x1550u;
    const std::uint8_t* wall = seg + wall_idx * 0x108u + 0x8d8u;

    float px = 0.0f;
    float py = 0.0f;
    float pz = 0.0f;
    const double dx = eval_quartic_with_deriv(&field<float>(wall, 0x58), t, px);
    const double dy = eval_quartic_with_deriv(&field<float>(wall, 0x6c), t, py);
    const double dz = eval_quartic_with_deriv(&field<float>(wall, 0x80), t, pz);

    const float ux = static_cast<float>(eval_quartic(&field<float>(wall, 0xd0), t));
    const float uy = static_cast<float>(eval_quartic(&field<float>(wall, 0xe4), t));
    const double uz = static_cast<double>(t) * field<float>(wall, 0x104) + field<float>(wall, 0x100);

    float nx = static_cast<float>(static_cast<double>(uy) * dz - uz * dy);
    field<float>(part, 0x30) = nx;
    float ny = static_cast<float>(uz * dx - static_cast<double>(ux) * dz);
    field<float>(part, 0x34) = ny;
    const double nz = static_cast<double>(ux) * dy - static_cast<double>(uy) * dx;
    field<float>(part, 0x38) = static_cast<float>(nz);

    const float norm_sq = static_cast<float>(
        (nz * nz + static_cast<double>(ny) * ny) + static_cast<double>(nx) * nx);
    const double inv_len = fast_rsqrt_x4(norm_sq);

    nx = static_cast<float>(static_cast<double>(nx) * inv_len);
    field<float>(part, 0x30) = nx;
    ny = static_cast<float>(static_cast<double>(ny) * inv_len);
    field<float>(part, 0x34) = ny;
    const double nz_n = nz * inv_len;
    field<float>(part, 0x38) = static_cast<float>(nz_n);
    field<float>(part, 0x3c) = static_cast<float>(
        -((nz_n * pz + static_cast<double>(ny) * py) + static_cast<double>(nx) * px));

    SESSION_MODEL_PROFILE(transform_contact_part_plane_005172ca, transform_collision_query_part_00516dda)(
        part, nullptr, static_cast<const float*>(matrix));
}

// Kind 3: Main 00518F7A–005191FD, Server 00518A8A–00518D0D.
void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_00518f7a, update_collision_query_part_00518a8a)(
    void* part, void*, const void* matrix, Word, Word) {
    const void* track_ctx = field<const void*>(part, 0x40);
    const std::uint32_t seg_idx = field<std::uint32_t>(track_ctx, 0x14);
    const std::uint32_t wall_idx = field<std::uint32_t>(track_ctx, 0x1c);
    const float t = field<float>(track_ctx, 0x20);

    const std::uint8_t* seg =
        SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4) + seg_idx * 0x1550u;
    const std::uint8_t* wall = seg + wall_idx * 0x108u + 0x8d8u;

    float px = 0.0f;
    float py = 0.0f;
    float pz = 0.0f;
    const double dx = eval_quartic_with_deriv(&field<float>(wall, 0x94), t, px);
    const double dy = eval_quartic_with_deriv(&field<float>(wall, 0xa8), t, py);
    const double dz = eval_quartic_with_deriv(&field<float>(wall, 0xbc), t, pz);

    const float ux = static_cast<float>(eval_quartic(&field<float>(wall, 0xd0), t));
    const float uy = static_cast<float>(eval_quartic(&field<float>(wall, 0xe4), t));
    const double uz = static_cast<double>(t) * field<float>(wall, 0x104) + field<float>(wall, 0x100);

    float nx = static_cast<float>(uz * dy - static_cast<double>(uy) * dz);
    field<float>(part, 0x30) = nx;
    float ny = static_cast<float>(static_cast<double>(ux) * dz - uz * dx);
    field<float>(part, 0x34) = ny;
    const double nz = static_cast<double>(uy) * dx - static_cast<double>(ux) * dy;
    field<float>(part, 0x38) = static_cast<float>(nz);

    const float norm_sq = static_cast<float>(
        (nz * nz + static_cast<double>(ny) * ny) + static_cast<double>(nx) * nx);
    const double inv_len = fast_rsqrt_x4(norm_sq);

    nx = static_cast<float>(static_cast<double>(nx) * inv_len);
    field<float>(part, 0x30) = nx;
    ny = static_cast<float>(static_cast<double>(ny) * inv_len);
    field<float>(part, 0x34) = ny;
    const double nz_n = nz * inv_len;
    field<float>(part, 0x38) = static_cast<float>(nz_n);
    field<float>(part, 0x3c) = static_cast<float>(
        -((nz_n * pz + static_cast<double>(ny) * py) + static_cast<double>(nx) * px));

    SESSION_MODEL_PROFILE(transform_contact_part_plane_005172ca, transform_collision_query_part_00516dda)(
        part, nullptr, static_cast<const float*>(matrix));
}

// Kind 4: Main 0051920A–005194FE, Server 00518D1A–0051900E.
void __fastcall
SESSION_MODEL_PROFILE(update_contact_part_plane_0051920a, update_collision_query_part_00518d1a)(
    void* part, void*, const void* matrix, Word, Word) {
    const void* track_ctx = field<const void*>(part, 0x40);
    const std::uint32_t seg_idx = field<std::uint32_t>(track_ctx, 0x14);
    const std::uint32_t wall_idx = field<std::uint32_t>(track_ctx, 0x1c);
    const float t = field<float>(track_ctx, 0x20);

    const std::uint8_t* seg =
        SESSION_MODEL_PROFILE(track_segments_00bcf734, track_segments_00bce7a4) + seg_idx * 0x1550u;
    const std::uint8_t* wall = seg + wall_idx * 0x108u + 0x8d8u;

    double neg_d = 0.0;
    if (field<Word>(wall, 0x00) == 0u) {
        field<float>(part, 0x30) = 0.0f;
        field<float>(part, 0x34) = 0.0f;
        field<float>(part, 0x38) = 1.0f;
        neg_d = field<float>(wall, 0x100);
    } else {
        float rx = 0.0f;
        float ry = 0.0f;
        float rz = 0.0f;
        const double dx = eval_quartic_deriv_and_cubic(&field<float>(wall, 0x58), t, rx);
        const double dy = eval_quartic_deriv_and_cubic(&field<float>(wall, 0x6c), t, ry);
        const double dz = eval_quartic_deriv_and_cubic(&field<float>(wall, 0x80), t, rz);

        const double ux = eval_quartic(&field<float>(wall, 0xd0), t);
        const double uy = eval_quartic(&field<float>(wall, 0xe4), t);
        const double uz = static_cast<double>(t) * field<float>(wall, 0x104) + field<float>(wall, 0x100);

        const float px = static_cast<float>((static_cast<double>(rx) * t + field<float>(wall, 0x68)) + ux);
        const float py = static_cast<float>((static_cast<double>(ry) * t + field<float>(wall, 0x7c)) + uy);
        const float pz = static_cast<float>((static_cast<double>(rz) * t + field<float>(wall, 0x90)) + uz);

        const float ax = static_cast<float>(uy * dz - uz * dy);
        const float ay = static_cast<float>(uz * dx - ux * dz);
        const double az = ux * dy - uy * dx;

        float nx = static_cast<float>(az * dy - static_cast<double>(ay) * dz);
        field<float>(part, 0x30) = nx;
        float ny = static_cast<float>(static_cast<double>(ax) * dz - az * dx);
        field<float>(part, 0x34) = ny;
        const double nz = static_cast<double>(ay) * dx - static_cast<double>(ax) * dy;
        field<float>(part, 0x38) = static_cast<float>(nz);

        const float norm_sq = static_cast<float>(
            (nz * nz + static_cast<double>(ny) * ny) + static_cast<double>(nx) * nx);
        const double inv_len = fast_rsqrt_x4(norm_sq);

        nx = static_cast<float>(static_cast<double>(nx) * inv_len);
        field<float>(part, 0x30) = nx;
        ny = static_cast<float>(static_cast<double>(ny) * inv_len);
        field<float>(part, 0x34) = ny;
        const double nz_n = nz * inv_len;
        field<float>(part, 0x38) = static_cast<float>(nz_n);
        neg_d = (nz_n * pz + static_cast<double>(ny) * py) + static_cast<double>(nx) * px;
    }

    field<float>(part, 0x3c) = static_cast<float>(-neg_d);
    SESSION_MODEL_PROFILE(transform_contact_part_plane_005172ca, transform_collision_query_part_00516dda)(
        part, nullptr, static_cast<const float*>(matrix));
}

// Main 005196F0, Server 00519200. Return the stored plane coefficients for kinds 0 and 1.
void* __fastcall
SESSION_MODEL_PROFILE(contact_part_plane_coefficients_005196f0, query_part_value_00519200)(
    void* part, void*, void*) {
    return static_cast<unsigned char*>(part) + 0x34;
}

#if defined(NR2003_SERVER_FOREGROUND)
const Word plane_base_table_006ed620[4] = {
    nr::platform::ptr_to_u32(&delete_plane_base_00434840),
    nr::platform::ptr_to_u32(&pure_call_006c45d0),
    nr::platform::ptr_to_u32(&pure_call_006c45d0),
    nr::platform::ptr_to_u32(&pure_call_006c45d0),
};
#endif

// The last word closes the physical span; it is not a callable slot.
const Word SESSION_MODEL_PROFILE(session_plane_table_006ee5ec, session_plane_table_006ed5ec)[5] = {
    nr::platform::ptr_to_u32(&delete_plane_00434820),
    nr::platform::ptr_to_u32(&SESSION_MODEL_PROFILE(update_plane_005755e0, update_plane_005750f0)),
    nr::platform::ptr_to_u32(&SESSION_MODEL_PROFILE(transform_plane_00575560, transform_plane_00575070)),
    nr::platform::ptr_to_u32(&SESSION_MODEL_PROFILE(cache_plane_005755f0, cache_plane_00575100)),
    0,
};

const Word SESSION_MODEL_PROFILE(session_plane_holder_table_006ee608, session_plane_holder_table_006ed608)[6] = {
    nr::platform::ptr_to_u32(&delete_holder_004348a0),
    nr::platform::ptr_to_u32(&query_holder_00434870),
    nr::platform::ptr_to_u32(&SESSION_MODEL_PROFILE(holder_has_hit_005756d0, holder_has_hit_005751e0)),
    nr::platform::ptr_to_u32(&SESSION_MODEL_PROFILE(set_holder_contact_00575720, set_holder_contact_00575230)),
    nr::platform::ptr_to_u32(&SESSION_MODEL_PROFILE(set_holder_id_005756e0, set_holder_id_005751f0)),
    nr::platform::ptr_to_u32(&SESSION_MODEL_PROFILE(
        physics::main_collision_primitives::collision_no_contacts_00434860, physics::collision_no_contacts_00434860)),
};

#if defined(NR2003_SERVER_FOREGROUND)
const std::uint32_t session_collision_base_table_006ed630[6] = {
    nr::platform::ptr_to_u32(&delete_holder_base_004348e0),
    nr::platform::ptr_to_u32(&pure_call_006c45d0),
    nr::platform::ptr_to_u32(&pure_call_006c45d0),
    nr::platform::ptr_to_u32(&physics::collision_no_update_004348d0),
    nr::platform::ptr_to_u32(&physics::collision_no_remove_004348c0),
    nr::platform::ptr_to_u32(&physics::collision_no_contacts_00434860),
};

const void *const collision_query_part_table_006f36b8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_005192b0),
    reinterpret_cast<const void *>(&update_collision_query_part_00518d1a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516dda),
    reinterpret_cast<const void *>(&query_part_value_00519260),
};

const void *const collision_query_part_table_006f36c8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519290),
    reinterpret_cast<const void *>(&update_collision_query_part_00518a8a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516dda),
    reinterpret_cast<const void *>(&query_part_value_00519260),
};

const void *const collision_query_part_table_006f36d8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519270),
    reinterpret_cast<const void *>(&update_collision_query_part_0051881a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516dda),
    reinterpret_cast<const void *>(&query_part_value_00519260),
};

const void *const collision_query_part_table_006f36e8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519230),
    reinterpret_cast<const void *>(&update_collision_query_part_005186fa),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516c9a),
    reinterpret_cast<const void *>(&query_part_value_00519200),
};

const void *const collision_query_part_table_006f36f8[4] = {
    reinterpret_cast<const void *>(&delete_collision_query_part_00519210),
    reinterpret_cast<const void *>(&update_collision_query_part_0051843a),
    reinterpret_cast<const void *>(&transform_collision_query_part_00516c9a),
    reinterpret_cast<const void *>(&query_part_value_00519200),
};
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 006F46A8. All four entries are callable.
const void* const contact_part_table_006f46a8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_005197d0),
    reinterpret_cast<const void*>(&forward_contact_part_transform_005197c0),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46b8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_005197a0),
    reinterpret_cast<const void*>(&update_contact_part_plane_0051920a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46c8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519780),
    reinterpret_cast<const void*>(&update_contact_part_plane_00518f7a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46d8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519760),
    reinterpret_cast<const void*>(&update_contact_part_plane_00518d0a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_005172ca),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_00519750),
};

const void* const contact_part_table_006f46e8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519720),
    reinterpret_cast<const void*>(&update_contact_part_plane_00518bea),
    reinterpret_cast<const void*>(&transform_contact_part_plane_0051718a),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_005196f0),
};

const void* const contact_part_table_006f46f8[4] = {
    reinterpret_cast<const void*>(&physics::delete_collision_query_part_00519700),
    reinterpret_cast<const void*>(&update_contact_part_plane_0051892a),
    reinterpret_cast<const void*>(&transform_contact_part_plane_0051718a),
    reinterpret_cast<const void*>(&contact_part_plane_coefficients_005196f0),
};
#endif
} // namespace SESSION_MODEL_NAMESPACE
