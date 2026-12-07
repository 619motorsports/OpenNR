#include "../platform/msvc_alias.h"
#include "session_collision_helpers.h"
#include "core/session_model_geometry.h"
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts_startup.h"

namespace nr2003::server {
extern const std::uint32_t session_collision_base_table_006ed630[6];
}
#else
#include "session_collision_primitive_delete.h"
#include "track_coordinates.h"
#include "core/game_server_track_updates.h"
#include "menus/resource_objects.h"
#endif

namespace nr2003::physics {
using U = CollisionWord;
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

// Both profile objects enter the same archive; keep their bare-tail exports distinct.
#if !defined(NR2003_SERVER_FOREGROUND)
namespace main_collision_primitives {
#endif

void __fastcall collision_no_update_004348d0(void*, void*, U, U, U) {}
void __fastcall collision_no_remove_004348c0(void*, void*, U) {}
void __fastcall collision_no_contacts_00434860(void*, void*, U, U, U, U, U) {}
#if !defined(NR2003_SERVER_FOREGROUND)
} // namespace main_collision_primitives
#endif

#if defined(NR2003_SERVER_FOREGROUND)
using server::session_zero_006e9454;
#else
using core::track_lower_limit_006e981c;
using nr::physics::track_zero_006ea454;
#endif

namespace {
// Both images read these little-endian m32real words from .rdata.
const U opposed_006ee368_006ed368 = 0xbf000000u;
struct Plane {
    const void* const* table;
    U flags;
    float normal[3];
    float offset;
    Plane* next;
    void* attachment;
    float attachment_point[3];
    int attachment_index;
};
struct PlaneLists {
    U unused[4];
    Plane* secondary;
};
NR_ASSERT_LAYOUT_32((sizeof(Plane) == 0x30), "");

template<class T> T& field(void* object, U offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(object) + offset);
}

#if defined(NR2003_SERVER_FOREGROUND)
const U aligned_006e881c = 0x3f333333u;

void* delete_primitive(void* object, U flags) {
    field<const U*>(object, 0) = server::session_collision_base_table_006ed630;
    if (flags & 1) ::_memFree(object); // Server 005CF7DC.
    return object;
}

#endif
} // namespace

// Main 00579900 / Server 00579410: detach through vtable slot 1/2 and clear fields.
void __fastcall
SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)(void* self, void*) {
    auto* const bytes = static_cast<std::uint8_t*>(self);
    auto* const attachment = *reinterpret_cast<void**>(bytes + 0x1c);
    if (!attachment) return;
    auto* const vtbl = *reinterpret_cast<void* const* const*>(bytes);
    const std::int32_t idx = *reinterpret_cast<std::int32_t*>(bytes + 0x2c);
    if (idx >= 0) {
        using DetachIndexed = void(__thiscall*)(void*, void*, void*, std::int32_t);
        reinterpret_cast<DetachIndexed>(vtbl[1])(self, attachment, bytes + 0x20, idx);
        *reinterpret_cast<std::int32_t*>(bytes + 0x2c) = -1;
        *reinterpret_cast<void**>(bytes + 0x1c) = nullptr;
    } else {
        using DetachPlain = void(__thiscall*)(void*, void*);
        reinterpret_cast<DetachPlain>(vtbl[2])(self, attachment);
        *reinterpret_cast<void**>(bytes + 0x1c) = nullptr;
    }
}

// Main 00577280 / Server 00576D90: sphere/normal vs plane chains collision query.
bool __fastcall
SESSION_MODEL_PROFILE(query_collision_normal_00577280, query_collision_normal_00576d90)(
    void* self, void*, U lists_word, U selected_word, U hit_point_word, U out_distance_word) {
    const auto* const lists = reinterpret_cast<const PlaneLists*>(static_cast<std::uintptr_t>(lists_word));
    auto** const selected = reinterpret_cast<Plane**>(static_cast<std::uintptr_t>(selected_word));
    auto* const hit_point = reinterpret_cast<float*>(static_cast<std::uintptr_t>(hit_point_word));
    auto* const out_distance = reinterpret_cast<float*>(static_cast<std::uintptr_t>(out_distance_word));
    auto* const obj = static_cast<std::uint8_t*>(self);
    if (obj[0x40] != 0u) return false;

    auto rf = [](const void* base, std::size_t off) {
        float v{};
        std::memcpy(&v, static_cast<const std::uint8_t*>(base) + off, sizeof(v));
        return v;
    };
    auto wf = [](void* base, std::size_t off, float v) {
        std::memcpy(static_cast<std::uint8_t*>(base) + off, &v, sizeof(v));
    };
    float ox = rf(obj, 0x24);
    float oy = rf(obj, 0x28);
    float oz = rf(obj, 0x2c);
    float orad = rf(obj, 0x30);
    auto reset_if_attached = [&](Plane* p) {
        if (p->attachment != nullptr) {
            SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)(
                p, nullptr);
            ox = rf(obj, 0x24);
            oy = rf(obj, 0x28);
            oz = rf(obj, 0x2c);
            orad = rf(obj, 0x30);
        }
    };
    auto dot_plane = [&](const Plane* p) {
        return rf(p, 0x08) * ox + rf(p, 0x0c) * oy +
               rf(p, 0x10) * oz + rf(p, 0x14) - orad;
    };
    auto dot_normals = [&](const Plane* a, const Plane* b) {
        return rf(a, 0x10) * rf(b, 0x10) + rf(a, 0x0c) * rf(b, 0x0c) +
               rf(a, 0x08) * rf(b, 0x08);
    };
    float opposed_f{};
    std::memcpy(&opposed_f, &opposed_006ee368_006ed368, sizeof(opposed_f));
    float aligned_f{};
    std::memcpy(&aligned_f, &SESSION_MODEL_PROFILE(track_lower_limit_006e981c, aligned_006e881c), sizeof(aligned_f));

    Plane* cached = *selected;
    if (cached != nullptr && static_cast<std::int32_t>(field<U>(cached, 4)) < 0) {
        reset_if_attached(cached);
        const float cached_d = dot_plane(cached);
        if (cached_d > 0.0f) return false;

        float best_d = cached_d;
        Plane* best_plane = cached;
        Plane* sentinel = nullptr;
        Plane* cur = cached->next;
        for (int chain = 0; chain < 2; ++chain) {
            while (cur != sentinel) {
                reset_if_attached(cur);
                const float d = dot_plane(cur);
                if (d > 0.0f && dot_normals(*selected, cur) > opposed_f) {
                    *selected = cur;
                    return false;
                }
                if (d > best_d) {
                    best_d = d;
                    best_plane = cur;
                }
                cur = cur->next;
            }
            sentinel = *selected;
            cur = lists->secondary;
        }
        if (best_plane != *selected && dot_normals(*selected, best_plane) <= aligned_f) {
            *out_distance = cached_d;
        } else {
            *selected = best_plane;
            *out_distance = best_d;
        }
    } else {
        float best_d{};
        const U neg_large = 0xce6e6b28u;
        std::memcpy(&best_d, &neg_large, sizeof(best_d));
        Plane* best_plane = cached;
        Plane* sentinel = nullptr;
        Plane* cur = cached;
        for (int chain = 0; chain < 2; ++chain) {
            while (cur != sentinel) {
                reset_if_attached(cur);
                const float d = dot_plane(cur);
                if (d > 0.0f) {
                    *selected = cur;
                    return false;
                }
                if (d > best_d) {
                    best_d = d;
                    best_plane = cur;
                }
                cur = cur->next;
            }
            sentinel = *selected;
            cur = lists->secondary;
        }
        *out_distance = best_d;
        *selected = best_plane;
    }

    Plane* hit = *selected;
    if (hit == nullptr) return false;
    if ((field<U>(hit, 4) & 0x40000000u) != 0u) return false;

    const float proj = orad + *out_distance;
    wf(hit_point, 0, ox - proj * rf(hit, 0x08));
    wf(hit_point, 4, oy - proj * rf(hit, 0x0c));
    wf(hit_point, 8, oz - proj * rf(hit, 0x10));
    return true;
}

// Main 00579870 / Server 00579380: forward scratch point to slot 2.
bool __fastcall
SESSION_MODEL_PROFILE(query_collision_normal_distance_00579870, query_collision_normal_distance_00579380)(void* self, void*, U a, U b, U c) {
    float scratch[3];
    auto* const vtbl = *reinterpret_cast<void* const* const*>(self);
    using QuerySlot2 = bool(__thiscall*)(void*, U, U, float*, U);
    return reinterpret_cast<QuerySlot2>(vtbl[2])(self, a, b, scratch, c);
}

// Main 005775B0 / Server 005770C0: walk the two chains in order.
// The corner index uses raw words; x87 rereads the chosen operands.
bool __fastcall
SESSION_MODEL_PROFILE(query_collision_bounds_005775b0, query_collision_bounds_005770c0)(
    void* object, void*, const PlaneLists* lists, Plane** selected, float* distance) {
    auto* const selected_slot = static_cast<Plane* volatile*>(selected);
    auto* current = *selected_slot;
    const U best_init_bits = 0xc9742400u;
    float best_f{};
    std::memcpy(&best_f, &best_init_bits, sizeof(best_f));
    Plane* winner = nullptr;
    Plane* sentinel = nullptr;
    const float* box = field<const float* const volatile>(object, 0x40);
    for (int chain = 0; chain != 2; ++chain) {
        for (; current != sentinel; current = static_cast<const volatile Plane*>(current)->next) {
            if (current->attachment != nullptr) {
                SESSION_MODEL_PROFILE(reset_collision_plane_attachment_00579900, reset_collision_plane_attachment_00579410)(
                    current, nullptr);
                box = field<const float* const volatile>(object, 0x40);
            }
            const U x = field<const volatile U>(current, 8);
            const U y = field<const volatile U>(current, 12);
            const U z = field<const volatile U>(current, 16);
            const U corner = ((((y & 0xbfffffffu) | (z >> 1)) >> 1) | (x & 0x9fffffffu)) >> 29;
            const float px = (corner & 4u) ? box[0] : box[1];
            const float py = (corner & 2u) ? box[2] : box[3];
            const float pz = (corner & 1u) ? box[4] : box[5];
            float nx{}, ny{}, nz{}, plane_d{};
            std::memcpy(&nx, &x, sizeof(nx));
            std::memcpy(&ny, &y, sizeof(ny));
            std::memcpy(&nz, &z, sizeof(nz));
            std::memcpy(&plane_d, reinterpret_cast<const std::uint8_t*>(current) + 0x14, sizeof(plane_d));
            const float d = px * nx + py * ny + pz * nz + plane_d;
            if (!(d < 0.0f)) {
                *distance = d;
                *selected_slot = current;
                return false;
            }
            if (d > best_f) {
                best_f = d;
                winner = current;
            }
        }
        // Both chain exits reload the live sentinel and secondary head.
        sentinel = *selected_slot;
        current = static_cast<const volatile PlaneLists*>(lists)->secondary;
    }
    *distance = best_f;
    *selected_slot = winner;
    return true;
}

// Main 00579940 / Server 00579450: omit the point when forwarding to bounds slot 1.
bool __fastcall
SESSION_MODEL_PROFILE(query_collision_bounds_without_point_00579940, query_collision_bounds_without_point_00579450)(
    void* self, void*, U a, U b, U, U d) {
    auto* const vtbl = *reinterpret_cast<void* const* const*>(self);
    using QuerySlot1 = bool(__thiscall*)(void*, U, U, U);
    return reinterpret_cast<QuerySlot1>(vtbl[1])(self, a, b, d);
}

#if defined(NR2003_SERVER_FOREGROUND)
void* __fastcall delete_collision_normal_005793b0(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}
void* __fastcall delete_collision_variant_a_005793d0(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}
void* __fastcall delete_collision_variant_b_005793f0(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}
void* __fastcall delete_collision_bounds_00579470(void* object, void*, U flags) {
    return delete_primitive(object, flags);
}

void __fastcall solve_normal_contact_00575430(void*, void*, U, U, U, U, U);
void __fastcall solve_variant_a_contact_00576910(void*, void*, U, U, U, U, U);
void __fastcall solve_variant_b_contact_00575ff0(void*, void*, U, U, U, U, U);

extern const void* const server_collision_normal_table_006f509c[6] = {
    reinterpret_cast<const void*>(&delete_collision_normal_005793b0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579380),
    reinterpret_cast<const void*>(&query_collision_normal_00576d90),
    reinterpret_cast<const void*>(&collision_no_update_004348d0),
    reinterpret_cast<const void*>(&collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_normal_contact_00575430),
};

// server.exe 006F50B4: variant A contact vtable (6 entries).
extern const void* const server_collision_variant_a_table_006f50b4[6] = {
    reinterpret_cast<const void*>(&delete_collision_variant_a_005793d0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579380),
    reinterpret_cast<const void*>(&query_collision_normal_00576d90),
    reinterpret_cast<const void*>(&collision_no_update_004348d0),
    reinterpret_cast<const void*>(&collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_variant_a_contact_00576910),
};

extern const void* const server_collision_variant_b_table_006f50cc[6] = {
    reinterpret_cast<const void*>(&delete_collision_variant_b_005793f0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579380),
    reinterpret_cast<const void*>(&query_collision_normal_00576d90),
    reinterpret_cast<const void*>(&collision_no_update_004348d0),
    reinterpret_cast<const void*>(&collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_variant_b_contact_00575ff0),
};

extern const void* const server_collision_bounds_table_006f5100[6] = {
    reinterpret_cast<const void*>(&delete_collision_bounds_00579470),
    reinterpret_cast<const void*>(&query_collision_bounds_005770c0),
    reinterpret_cast<const void*>(&query_collision_bounds_without_point_00579450),
    reinterpret_cast<const void*>(&collision_no_update_004348d0),
    reinterpret_cast<const void*>(&collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&collision_no_contacts_00434860),
};
#else
void __fastcall solve_normal_contact_00575920(void*, void*, U, U, U, U, U);
void __fastcall solve_variant_b_contact_005764e0(void*, void*, U, U, U, U, U);

const void* const collision_normal_table_006f609c[6] = {
    reinterpret_cast<const void*>(&delete_collision_normal_005798a0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579870),
    reinterpret_cast<const void*>(&query_collision_normal_00577280),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_normal_contact_00575920),
};

const void* const collision_variant_b_table_006f60cc[6] = {
    reinterpret_cast<const void*>(&delete_collision_variant_b_005798e0),
    reinterpret_cast<const void*>(&query_collision_normal_distance_00579870),
    reinterpret_cast<const void*>(&query_collision_normal_00577280),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&solve_variant_b_contact_005764e0),
};

const void* const collision_bounds_table_006f6100[6] = {
    reinterpret_cast<const void*>(&delete_collision_bounds_00579960),
    reinterpret_cast<const void*>(&query_collision_bounds_005775b0),
    reinterpret_cast<const void*>(&query_collision_bounds_without_point_00579940),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_contacts_00434860),
};

const void* const collision_base_table_006ee630[6] = {
    reinterpret_cast<const void*>(&delete_collision_base_004348e0),
    reinterpret_cast<const void*>(&menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(&menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_update_004348d0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_remove_004348c0),
    reinterpret_cast<const void*>(&main_collision_primitives::collision_no_contacts_00434860),
};
#endif
} // namespace nr2003::physics
