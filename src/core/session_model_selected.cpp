#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "game_server_session_step.h"
#include "session_model_lifetime.h"
#include "session_model_geometry.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "game_server_track_response.h"
#include "protected_integer_lifecycle_internal.h"
#include "physics/session_collision_helpers.h"
#include "physics/track_coordinates.h"
#include <cstring>

namespace {
template <class To, class From>
inline To bit_cast_u32(From src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst;
    std::memcpy(&dst, &src, sizeof(To));
    return dst;
}
}

#define MODEL_HALF SESSION_MODEL_PROFILE(track_half_006ea44c, session_half_006e944c)
#define MODEL_ZERO SESSION_MODEL_PROFILE(track_zero_006ea454, session_zero_006e9454)
#define MASS_BIAS SESSION_MODEL_PROFILE(session_mass_bias_006ee508, session_mass_bias_006ed508)
#define HEIGHT_DIVISOR SESSION_MODEL_PROFILE(session_height_divisor_006ee4e4, session_height_divisor_006ed4e4)
#define CONTACT_MARGIN SESSION_MODEL_PROFILE(session_contact_margin_006ee5dc, session_contact_margin_006ed5dc)
#define RESPONSE_BASELINE SESSION_MODEL_PROFILE(track_response_baseline_006ee5e0, session_response_baseline_006ed5e0)
#define MAKE_BOUNDS SESSION_MODEL_PROFILE(initialize_collision_bounds_00577520, initialize_collision_bounds_00577030)
#define MAKE_NORMAL SESSION_MODEL_PROFILE(initialize_collision_normal_00575780, initialize_collision_normal_00575290)
#define MAKE_VARIANT SESSION_MODEL_PROFILE(initialize_collision_variant_a_00575810, initialize_collision_variant_a_00575320)
#define MAKE_LINK SESSION_MODEL_PROFILE(initialize_collision_link_00577b80, initialize_collision_link_00577690)
#define TAKE_LINK SESSION_MODEL_PROFILE(take_collision_link_00577c80, take_collision_link_00577790)

namespace SESSION_MODEL_NAMESPACE {
using U = std::uint32_t;
using core::integer_lifecycle_detail::word;
using core::expand_session_model_bounds_004339c0;
using core::initialize_session_model_bounds_00433ae0;
#if !defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::physics;
using nr::physics::track_half_006ea44c;
using nr::physics::track_zero_006ea454;

// Borrowed native views; no enclosing storage extent is claimed.
extern std::uint8_t session_selected_normals_008842a0[];
extern std::uint8_t session_selected_variants_008833e8[];
extern std::uint8_t session_selected_inner_bounds_00893868[];
extern std::uint8_t session_selected_outer_bounds_00894570[];
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* model_objects = server_zero_state_00760000 + (0x00882570 - 0x00760000);
constexpr auto* model_states = server_zero_state_00760000 + (0x0088f438 - 0x00760000);
constexpr auto* selected_normals = server_zero_state_00760000 + (0x00883310 - 0x00760000);
constexpr auto* selected_variants = server_zero_state_00760000 + (0x00882458 - 0x00760000);
constexpr auto* selected_inner = server_zero_state_00760000 + (0x008928d8 - 0x00760000);
constexpr auto* selected_outer = server_zero_state_00760000 + (0x008935e0 - 0x00760000);
constexpr auto* selected_parts = server_zero_state_00760000 + (0x008937ec - 0x00760000);
constexpr auto* selected_model = server_zero_state_00760000 + (0x00893800 - 0x00760000);
constexpr auto* model_bank = server_zero_state_00760000 + (0x00c73e90 - 0x00760000);
#endif

float height(void* geometry, U index) {
    void* record = session_model_bank_record(geometry, index);
    return word<float>(record, 0) - word<float>(geometry, 0x5c);
}

float weight(void* geometry, U index) {
    void* record = session_model_bank_record(geometry, index);
    return word<float>(record, 0x10);
}
}

// Main and Server 00432D90. The profiles differ in their storage and providers.
U __cdecl copy_selected_session_model_00432d90(U model, U context, U initial_kind, void* auxiliary) {
    if (!prepare_session_model_type_00433610(initial_kind)) return 0;

    auto* previous = word<void*>(SESSION_MODEL_PROFILE(server_model_objects_00883500, model_objects), model * 4u);
    if (previous) {
        const U count = word<U>(previous, 0x3c) - 1u;
        word(previous, 0x3c) = count;
        if (static_cast<std::int32_t>(count) <= 0) {
            using Delete = void (__fastcall*)(void*, void*, U);
            word<Delete>(word<void*>(previous))(previous, nullptr, 1);
        }
        word(SESSION_MODEL_PROFILE(server_model_objects_00883500, model_objects), model * 4u) = 0;
        word(SESSION_MODEL_PROFILE(server_model_states_008903c8, model_states), model * 4u) = 0;
    }
    release_selected_session_model_00432d30();

    auto* geometry = word<std::uint8_t*>(
        SESSION_MODEL_PROFILE(car_configuration_map_00725ab8, car_configuration_map_00724ab8),
        (initial_kind + context * 6u) * 4u);
    auto* const rows = reinterpret_cast<std::uint8_t*>(
        SESSION_MODEL_PROFILE(session_contact_rows_00725b30, session_contact_rows_00724b30));
    auto* const parts_slots = SESSION_MODEL_PROFILE(selected_collision_parts_0089477c, selected_parts);
    auto* const selected_slot = SESSION_MODEL_PROFILE(selected_collision_model_00894790, selected_model);

    const float half = *reinterpret_cast<const float*>(&MODEL_HALF);
    const float zero = *reinterpret_cast<const float*>(&MODEL_ZERO);
    const float mass_bias = *reinterpret_cast<const float*>(&MASS_BIAS);
    const float height_divisor = *reinterpret_cast<const float*>(&HEIGHT_DIVISOR);
    const float contact_margin = *reinterpret_cast<const float*>(&CONTACT_MARGIN);
    const float response_baseline = *reinterpret_cast<const float*>(&RESPONSE_BASELINE);

    const float front_long = word<float>(geometry, 0x48) * word<float>(geometry, 0x38);
    const float front_half = word<float>(geometry, 0x3c) * half;
    const float h0 = height(geometry, 0);
    const float h1 = height(geometry, 1);
    const float rear_long = word<float>(geometry, 0x38) - front_long;
    const float rear_half = word<float>(geometry, 0x40) * half;
    const float h2 = height(geometry, 2);
    const float h3 = height(geometry, 3);
    const float w0 = weight(geometry, 0);
    const float w2 = weight(geometry, 2);
    const float w1 = weight(geometry, 1);
    void* last_bank = session_model_bank_record(geometry, 3);
    const float w3 = word<float>(last_bank, 0x10);

    const float rh2 = rear_half * rear_half;
    const float rl2 = rear_long * rear_long;
    const float fh2 = front_half * front_half;
    const float fl2 = front_long * front_long;
    const float mass = word<float>(geometry, 0x24) * half + word<float>(geometry, 0x08) + mass_bias;
    const float h0_2 = h0 * h0;
    const float h1_2 = h1 * h1;
    const float h2_2 = h2 * h2;
    const float h3_2 = h3 * h3;

    const float inertia_z =
        (rl2 + rh2) * (w3 + w2) + (fl2 + fh2) * (w1 + w0) + mass * word<float>(geometry, 0x18);
    const float inertia_y =
        (h0_2 + fl2) * w0 + (fl2 + h1_2) * w1 + (rl2 + h2_2) * w2 + (rl2 + h3_2) * w3 +
        mass * word<float>(geometry, 0x14);
    const float inertia_x =
        (fh2 + h0_2) * w0 + (fh2 + h1_2) * w1 + (rh2 + h2_2) * w2 + (rh2 + h3_2) * w3 +
        mass * word<float>(geometry, 0x10);

    SESSION_MODEL_PROFILE(initialize_model_reciprocals_005f5fa0, initialize_model_reciprocals_005f5ab0)(
        auxiliary, bit_cast_u32<U>(mass), bit_cast_u32<U>(inertia_x),
        bit_cast_u32<U>(inertia_y), bit_cast_u32<U>(inertia_z));

    U parts[9] = {};
    U lower_x, upper_x, lower_y, upper_y, lower_z, upper_z;
    const float z_offset = response_baseline / height_divisor - word<float>(geometry, 0x5c);
    initialize_session_model_bounds_00433ae0(&lower_x, &upper_x, &lower_y, &upper_y, &lower_z, &upper_z, rows, 16);
    upper_z = bit_cast_u32<U>(bit_cast_u32<float>(upper_z) + z_offset);
    lower_z = bit_cast_u32<U>(bit_cast_u32<float>(lower_z) + z_offset);

    void* inner = MAKE_BOUNDS(
        SESSION_MODEL_PROFILE(session_selected_inner_bounds_00893868, selected_inner), nullptr,
        upper_x, lower_x, upper_y, lower_y, upper_z, lower_z, nr::platform::ptr_to_u32(auxiliary));
    U tail = word<U>(inner, 12);
    for (U index = 0; index < 16; ++index) {
        auto* row = rows + index * 20u;
        const U z = bit_cast_u32<U>(z_offset + word<float>(row, 8));
        void* normal = MAKE_NORMAL(
            SESSION_MODEL_PROFILE(session_selected_normals_008842a0, selected_normals) + index * 0x41u,
            nullptr, word<U>(row), word<U>(row, 4), z, word<U>(row, 12), word<U>(row, 16),
            nr::platform::ptr_to_u32(auxiliary), 0x11);
        const float row_flag = word<float>(row, 0x10);
        word(normal, 8) = tail;
        tail = nr::platform::ptr_to_u32(normal);
        if (row_flag > zero) {
            const auto selected = SESSION_MODEL_PROFILE(session_contact_parts_006ee520, session_contact_parts_006ed520)[index];
            if (selected != -1) parts[4 + selected] = nr::platform::ptr_to_u32(normal);
        }
    }
    word(inner, 12) = tail;
    write_session_model_geometry_rows_00433b40(rows, context, initial_kind);

    U special[4][5];
    for (U index = 0; index < 4; ++index) {
        special[index][0] = word<U>(rows, 0x140 + index * 20u);
        float y = (index < 2 ? word<float>(geometry, 0x3c) : word<float>(geometry, 0x40)) * half - contact_margin;
        if (index & 1u) y = -y;
        special[index][1] = bit_cast_u32<U>(y);
        special[index][2] = bit_cast_u32<U>(height(geometry, index));
        special[index][3] = word<U>(rows, 0x190 + index * 4u);
        special[index][4] = 0;
    }

    expand_session_model_bounds_004339c0(&lower_x, &upper_x, &lower_y, &upper_y, &lower_z, &upper_z, special, 4);
    void* outer = MAKE_BOUNDS(
        SESSION_MODEL_PROFILE(session_selected_outer_bounds_00894570, selected_outer), nullptr,
        upper_x, lower_x, upper_y, lower_y, upper_z, lower_z, nr::platform::ptr_to_u32(auxiliary));
    word(inner, 8) = word<U>(outer, 12);
    word(outer, 12) = nr::platform::ptr_to_u32(inner);

    for (U index = 0; index < 4; ++index) {
        const auto* row = special[index];
        void* variant = MAKE_VARIANT(
            SESSION_MODEL_PROFILE(session_selected_variants_008833e8, selected_variants) + index * 0x45u,
            nullptr, row[0], row[1], row[2], row[3], nr::platform::ptr_to_u32(auxiliary), 0x13, index);
        parts[index] = nr::platform::ptr_to_u32(variant);
        word(variant, 8) = word<U>(outer, 12);
        word(outer, 12) = nr::platform::ptr_to_u32(variant);
    }

    void* selected = TAKE_LINK(0x5b);
    if (selected) selected = MAKE_LINK(selected, nullptr, outer, nullptr, nullptr, 0);
    word(selected_slot) = nr::platform::ptr_to_u32(selected);
    if (!selected) return 0;

    for (U index = 0; index < 9; ++index) word(selected, 0x18 + index * 4u) = parts[index];
    word(selected, 0x3c) = word<U>(selected, 0x3c) + 1u;

    const U order[] = {4, 0, 1, 2, 3};
    U acquired = 0;
    for (; acquired < 5; ++acquired) {
        const U index = order[acquired];
        void* node = TAKE_LINK(0x5b);
        if (node) {
            node = MAKE_LINK(
                node, nullptr,
                index == 4 ? inner : reinterpret_cast<void*>(parts[index]),
                nullptr, index == 4 ? nullptr : special[index], 0);
        }
        word(parts_slots, index * 4u) = nr::platform::ptr_to_u32(node);
        if (!node) break;
        word(node, 0x3c) = word<U>(node, 0x3c) + 1u;
    }

    if (acquired == 5) {
        SESSION_MODEL_PROFILE(attach_selected_session_model_00578e80, attach_selected_session_model_00578990)(
            SESSION_MODEL_PROFILE(server_model_bank_00c74e20, model_bank),
            nullptr, model, word<void*>(selected_slot), parts_slots);
        return 1;
    }

    while (acquired) {
        const U index = order[--acquired];
        void* node = word<void*>(parts_slots, index * 4u);
        const U count = word<U>(node, 0x3c) - 1u;
        word(node, 0x3c) = count;
        if (static_cast<std::int32_t>(count) <= 0) {
            using Delete = void (__fastcall*)(void*, void*, U);
            word<Delete>(word<void*>(node))(node, nullptr, 1);
        }
        word(parts_slots, index * 4u) = 0;
    }

    selected = word<void*>(selected_slot);
    const U count = word<U>(selected, 0x3c) - 1u;
    word(selected, 0x3c) = count;
    if (static_cast<std::int32_t>(count) <= 0) {
        using Delete = void (__fastcall*)(void*, void*, U);
        word<Delete>(word<void*>(selected))(selected, nullptr, 1);
    }
    word(selected_slot) = 0;
    return 0;
}
}
