#include "session_collision_contact_profile.h"
#include "core/game_server_model_updates.h"

#if defined(NR2003_MAIN_COLLISION_CONTACTS)
#include "core/session_model_type_tree.h"
#include "graphics/main_model_render_update.h"
#include "track_links.h"
#endif

#include <cstddef>
#include <cstdint>

#if !defined(NR2003_MAIN_COLLISION_CONTACTS)
namespace nr2003::server {
void __cdecl normalize_track_vector_005f6580(float*);
std::uint8_t* __cdecl get_model_damage_00567120(std::int32_t);
std::uint8_t* __cdecl snapshot_model_damage_00567140(std::int32_t);
std::uint32_t __cdecl restore_model_damage_00567170(std::int32_t);
}
#endif

namespace nr2003::physics {
namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;

struct Vector { Word x, y, z; };
struct Contact {
    void* key;
    float strength;
    Word primary_kind;
    Word secondary_kind;
    Vector first;
    Vector primary_point;
    Vector secondary_point;
    Vector fourth;
    float direction[3];
    float signed_speed;
    float speed;
    void* other;
    Contact* hash_next;
    Contact* active_next;
};
static_assert(sizeof(Contact) == 0x60 && offsetof(Contact, direction) == 0x40 &&
              offsetof(Contact, signed_speed) == 0x4c && offsetof(Contact, speed) == 0x50 &&
              offsetof(Contact, hash_next) == 0x58 && offsetof(Contact, active_next) == 0x5c);

struct Response {
    int reaction;
    Word category;
    Word material;
    float threshold;
    float limit;
    float scale;
    float normal;
    float tangent;
};
static_assert(sizeof(Response) == 0x20);

// Main 006F5500 / Server 006F4500: eleven identical rows, then a separate pair table.
constexpr Response response[] = {
    { 0, 2,  0u, 0x1.194p+13f, 200000.f, 1.5f, 1.f, .5f},
    { 1, 3,  1u, 0x1.194p+13f, 200000.f, 1.5f, 1.f, .5f},
    { 2, 4,  2u, 0x1.194p+13f, 200000.f, 1.5f, .6f, 1.f},
    { 3, 5,  3u, 0x1.194p+13f, 200000.f, 1.5f, .6f, 1.f},
    {-1, 6, ~0u, 10000.f, 300000.f, 1.5f, 1.f, .5f},
    {-1, 1,  4u, 16000.f, 300000.f, 1.5f, 1.f, .5f},
    {-1, 0, ~0u, 16000.f, 300000.f, 2.f, .6f, 1.f},
    { 0, 9, ~0u, 0x1.194p+13f, 200000.f, 1.5f, .8f, .7f},
    { 1, 8, ~0u, 0x1.194p+13f, 200000.f, 1.5f, .8f, .7f},
    {-1, 7, ~0u, 10000.f, 100000.f, 1.5f, .6f, 1.f},
    {-1,10, ~0u, 0x1.194p+13f, 100000.f, 1.5f, 5.f, .5f},
};

#if !defined(NR2003_MAIN_COLLISION_CONTACTS)
struct Region {
    const Region* first;
    const Region* second;
    Word less;
    Word axis;
    float threshold;
    int result;
};
#endif

template<class T> T& field(void* base, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<Byte*>(base) + offset);
}

#if !defined(NR2003_MAIN_COLLISION_CONTACTS)
template<class T> T& state(Word va) { return field<T>(contact_profile::cell(va), 0); }
#endif

unsigned compare_x87(const float* left, const float* right) {
    unsigned status;
    __asm {
        mov eax, left
        mov ecx, right
        fld dword ptr [eax]
        fcomp dword ptr [ecx]
        fnstsw ax
        movzx eax, ax
        mov status, eax
    }
    return status;
}

#if !defined(NR2003_MAIN_COLLISION_CONTACTS)
// 00547930: both modes route unordered comparisons to the second child.
int locate_region(const Region* node, const Vector* point) {
    while (node->first) {
        const auto* coordinate = reinterpret_cast<const float*>(
            reinterpret_cast<const Byte*>(point) + sizeof(float) * node->axis);
        const unsigned status = compare_x87(coordinate, &node->threshold);
        const bool first = node->less ? (status & 0x500) == 0x100 : !(status & 0x100);
        node = first ? node->first : node->second;
    }
    return node->result;
}
#endif

void* target_object(Word index, bool selected) {
#if defined(NR2003_MAIN_COLLISION_CONTACTS)
    return selected ? field<void*>(network::model_render_packet_00c7e75c, 0)
                    : field<void*>(core::server_model_objects_00883500, index * 4);
#else
    return selected ? state<void*>(0x00c7d7cc) : state<void*>(0x00882570 + index * 4);
#endif
}
} // namespace

__declspec(noinline) Word __cdecl COLLISION_CONTACT_PROFILE(contact_region_material_00547dd0,
                                                            contact_region_material_005478e0)(Word region) {
    return response[region].material;
}

__declspec(noinline) int __cdecl COLLISION_CONTACT_PROFILE(locate_model_contact_region_0054a710,
                                                           locate_model_contact_region_0054a220)(
    Word index, const void* point) {
    void* model = COLLISION_CONTACT_PROFILE(core::in_background_005f8870, server::in_background_005f8380)()
                      ? COLLISION_CONTACT_PROFILE(core::server_model_interface_00562f70,
                                                  server::model_render_record_00562a80)(index)
                      : contact_profile::model_record(index);
    const Word model_type = field<Word>(model, 0x58e);
#if defined(NR2003_MAIN_COLLISION_CONTACTS)
    auto* root = field<core::SessionModelTypeNode*>(core::server_model_types_00890490, 4 * model_type);
    return root ? static_cast<int>(root->evaluate_00547e20(static_cast<const float*>(point))) : -1;
#else
    const auto* root = state<const Region*>(0x0088f500 + 4 * model_type);
    return root ? locate_region(root, static_cast<const Vector*>(point)) : -1;
#endif
}

// Choose the affected model's region and commit only a modified reaction.
__declspec(noinline) void __cdecl COLLISION_CONTACT_PROFILE(dispatch_model_contact_0054a8d0,
                                                            dispatch_model_contact_0054a3e0)(
    void* record, Word index, bool primary) {
    auto& contact = *static_cast<Contact*>(record);
    const Word kind = primary ? contact.primary_kind : contact.secondary_kind;
    if ((kind & 0xffffffu) != 0x13 && !(kind & 0x02000000u)) return;

    const bool second_point = contact.other && field<Word>(contact.other, 0x1a4) == index;
    const int region = COLLISION_CONTACT_PROFILE(locate_model_contact_region_0054a710,
                                                  locate_model_contact_region_0054a220)(
        index, second_point ? &contact.secondary_point : &contact.primary_point);
    if (region == -1) return;
    const int reaction = response[region].reaction;
    if (reaction == -1) return;

    const auto reaction_applied = COLLISION_CONTACT_PROFILE(apply_contact_reaction_0054aa20,
                                                              apply_contact_reaction_0054a530);
    const auto write_packet = COLLISION_CONTACT_PROFILE(core::write_session_model_packet_0054b0d0,
                                                          server::write_session_model_packet_0054abe0);
    if (COLLISION_CONTACT_PROFILE(core::in_background_005f8870, server::in_background_005f8380)()) {
        auto* model = static_cast<Byte*>(COLLISION_CONTACT_PROFILE(core::server_model_interface_00562f70,
                                                                  server::model_render_record_00562a80)(index));
#if defined(NR2003_MAIN_COLLISION_CONTACTS)
        auto* damage = core::server_model_packet_00592db0(model);
#else
        auto* damage = model + 0x1493; // 005928C0
#endif
        if (!reaction_applied(index, damage, &contact, reaction)) return;
        const auto selected = COLLISION_CONTACT_PROFILE(core::selected_server_model_0055ab00,
                                                         server::selected_model_index_0055a610)();
        void* object = target_object(index, static_cast<Word>(selected) == index);
        COLLISION_CONTACT_PROFILE(network::publish_record_controller_model_00592dc0,
                                  server::notify_render_damage_005928d0)(model, 1);
        write_packet(damage, object, 0);
    } else {
        auto* model = contact_profile::model_record(index);
        auto* damage = COLLISION_CONTACT_PROFILE(nr::physics::snapshot_model_damage_00567630,
                                                  server::snapshot_model_damage_00567140)(static_cast<int>(index));
        if (!reaction_applied(index, damage, &contact, reaction)) return;
        const auto selected_slot = COLLISION_CONTACT_PROFILE(core::selected_server_model_0055ab00,
                                                              server::selected_model_index_0055a610)();
        const bool selected = static_cast<Word>(selected_slot) == index;
        void* object = target_object(index, selected);
        if (!selected && field<Byte>(model, 0x59b)) {
            const auto live = reinterpret_cast<Word>(
                COLLISION_CONTACT_PROFILE(nr::physics::get_model_damage_00567610,
                                          server::get_model_damage_00567120)(static_cast<int>(index)));
            COLLISION_CONTACT_PROFILE(nr::physics::apply_damage_conditions_0052e270,
                                      server::apply_damage_conditions_0052dd80)(model, nullptr, live, damage);
        }
        COLLISION_CONTACT_PROFILE(nr::physics::restore_model_damage_00567660,
                                  server::restore_model_damage_00567170)(static_cast<int>(index));
        write_packet(damage, object, 0);
    }
}

// A key owns one event per reset; only a strictly stronger report replaces its payload.
__declspec(noinline) void __cdecl COLLISION_CONTACT_PROFILE(queue_model_contact_0054a760,
                                                            queue_model_contact_0054a270)(
    void* key, float strength, Word primary_kind, Word secondary_kind, const void* first,
    const void* primary_point, const void* secondary_point, const void* fourth,
    Word, float speed, void* other, const void* direction) {
    const auto bucket_offset = 4 * ((reinterpret_cast<Word>(key) >> 4) & 31);
    auto* buckets = COLLISION_CONTACT_PROFILE(core::server_damage_event_slots_00bf0940,
                                               contact_profile::cell(0x00bef9b0));
    auto& bucket = field<Contact* volatile>(buckets, bucket_offset);
    Contact* entry = bucket;
    while (entry && entry->key != key) entry = entry->hash_next;
    if (!entry) {
        auto* free_head = COLLISION_CONTACT_PROFILE(core::server_damage_free_00bf09c0,
                                                     contact_profile::cell(0x00befa30));
        auto& free = field<Contact* volatile>(free_head, 0);
        entry = free;
        if (!entry) return;
        auto* active_head = COLLISION_CONTACT_PROFILE(core::server_damage_events_00bf39f0,
                                                       contact_profile::cell(0x00bf2a60));
        auto& active = field<Contact* volatile>(active_head, 0);
        auto* next_free = static_cast<Contact*>(entry->key);
        auto* next_active = active;
        free = next_free;
        entry->active_next = next_active;
        auto* next_bucket = bucket;
        active = entry;
        entry->hash_next = next_bucket;
        bucket = entry;
        entry->strength = -1.f;
        entry->key = key;
    }
    if (compare_x87(&strength, &entry->strength) & 0x4100) return;

    entry->primary_kind = primary_kind;
    entry->strength = strength;
    entry->secondary_kind = secondary_kind;
    entry->first = *static_cast<const Vector*>(first);
    entry->primary_point = *static_cast<const Vector*>(primary_point);
    entry->secondary_point = *static_cast<const Vector*>(secondary_point);
    entry->fourth = *static_cast<const Vector*>(fourth);
    field<Vector>(entry, 0x40) = *static_cast<const Vector*>(direction);
    COLLISION_CONTACT_PROFILE(nr::physics::normalize_track_vector_005f6a70,
                              server::normalize_track_vector_005f6580)(entry->direction);

    static constexpr float zero = 0.f;
    // Preserve the raw signed input and the x87 store (including masked SNaNs).
    __asm {
        mov ecx, entry
        fld dword ptr [speed]
        fcomp dword ptr [zero]
        mov edx, dword ptr [speed]
        fld dword ptr [speed]
        mov dword ptr [ecx + 4ch], edx
        fnstsw ax
        test ah, 5
        jp store_speed
        fchs
    store_speed:
        fstp dword ptr [ecx + 50h]
    }
    entry->other = other;
    COLLISION_CONTACT_PROFILE(dispatch_model_contact_0054a8d0, dispatch_model_contact_0054a3e0)(
        entry, field<Word>(field<void*>(key, 4), 0x1a4), true);
    if (other) {
        COLLISION_CONTACT_PROFILE(dispatch_model_contact_0054a8d0, dispatch_model_contact_0054a3e0)(
            entry, field<Word>(other, 0x1a4), false);
    }
}
} // namespace nr2003::physics
