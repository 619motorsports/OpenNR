#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "background_state_acquire.h"
#include "menus/resource_balance.h"
#include "network/context_protected.h"
#include "physics/rts_archive_transfer_data.h"
#include "physics/rts_loading_head.h"
#include "runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <intrin.h>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const void* const persistent_object_table_006e87e4[3];
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t track_range_directory_00bdae08[];
extern void* selected_model_0075fba8;

struct StartupTrackRules;
StartupTrackRules* __cdecl race_interface_005385f0();
std::int32_t __cdecl race_mode_005094c0();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
bool __cdecl is_socket_context_005c2800(const void*);
std::int32_t __cdecl context_index_005c2920(const std::uint8_t*);

// These slots still need dedicated providers. The Main methods use different data.
void __fastcall prepare_embedded_car_004f5ca0(void* car);
void __fastcall update_embedded_car_004f5d10(void* car);

namespace {
using Word = std::uint32_t;
using network::ProtectedPool;

#pragma pack(push, 1)
template<class T> struct PackedField { T value; };
#pragma pack(pop)

template<class T = Word>
volatile T& field(void* object, std::size_t offset = 0) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    return reinterpret_cast<volatile PackedField<T>*>(bytes + offset)->value;
}

std::uint8_t* server_cell(Word address) {
    return server_zero_state_00760000 + (address - 0x00760000u);
}

ProtectedPool* float_pool() { return reinterpret_cast<ProtectedPool*>(server_cell(0x00f6db6c)); }
ProtectedPool* double_pool() { return reinterpret_cast<ProtectedPool*>(server_cell(0x00f6e178)); }

// Server 004F62E0. Only the first call creates the pool and sets its mask.
void initialize_float_pool_004f62e0() {
    auto& ready = field<std::uint8_t>(server_cell(0x00f7119a));
    if (ready) return;
    network::initialize_protected_pool_004f6a80(float_pool(), nullptr, server_cell(0x00f6f988), 0x1800, 5);
    ready = 1;
    field(server_cell(0x00f71188)) = static_cast<Word>(__rdtsc());
}

void allocate_record_cells(void* record, ProtectedPool* pool) {
    field<Word*>(record, 8) = network::allocate_protected_cell_004f6900(pool);
    field<Word*>(record, 0) = network::allocate_protected_cell_004f6900(pool);
    field<Word*>(record, 4) = network::allocate_protected_cell_004f6900(pool);
}

void initialize_record_lock(std::uint8_t* record) {
    // Server 005F5380 forwards only the lock address to Windows.
    InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(record + 0xc));
}

void destroy_record_lock(std::uint8_t* record) {
    // Server 005F5390.
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(record + 0xc));
}

// Server 004F5E30. The second float record uses a direct timestamp for its key.
void construct_float_record_004f5e30(std::uint8_t* record) {
    initialize_float_pool_004f62e0();
    allocate_record_cells(record, float_pool());
    field(field<Word*>(record, 8)) = static_cast<Word>(__rdtsc());
    field(field<Word*>(record, 0)) = field(field<Word*>(record, 8));
    field(field<Word*>(record, 4)) = field(field<Word*>(record, 0)) ^ field(server_cell(0x00f71188));
    initialize_record_lock(record);
}

// Server 004F6070. The double record has its own pool, guard and two-word mask.
void construct_double_record_004f6070(std::uint8_t* record) {
    auto* const pool = double_pool();
    auto* const mask = server_cell(0x00f71190);
    auto& ready = field<std::uint8_t>(server_cell(0x00f7119b));
    if (!ready) {
        core::initialize_background_double_pool_0040c1f0(pool, nullptr, server_cell(0x00f6e188), 0x1800, 5);
        ready = 1;
        field(mask, 0) = static_cast<Word>(__rdtsc());
        field(mask, 4) = static_cast<Word>(__rdtsc());
    }
    allocate_record_cells(record, pool);
    auto* const key = field<Word*>(record, 8);
    field(key, 0) = static_cast<Word>(__rdtsc());
    field(key, 4) = static_cast<Word>(__rdtsc());
    auto* const plain = field<Word*>(record, 0);
    field(plain, 0) = field(key, 0);
    field(plain, 4) = field(key, 4);
    auto* const encoded = field<Word*>(record, 4);
    field(encoded, 0) = field(plain, 0) ^ field(mask, 0);
    field(encoded, 4) = field(plain, 4) ^ field(mask, 4);
    initialize_record_lock(record);
}

void destroy_float_record_0054f390(std::uint8_t* record) {
    for (unsigned offset : {8u, 0u, 4u})
        network::free_protected_cell_004f69a0(float_pool(), nullptr, field<Word*>(record, offset));
    destroy_record_lock(record);
}

// These two copies advance one word at a time, even if the ranges overlap.
void copy_words(void* destination, void* source, std::size_t size) {
    for (std::size_t offset = 0; offset != size; offset += sizeof(Word))
        field(destination, offset) = field(source, offset);
}

std::uint8_t* model_damage(Word index) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                                           index * 0x2214u + 0x1327u);
}

// Server 004F5DC0 / 00567120.
void* __fastcall embedded_car_damage_004f5dc0(void* car) {
    return model_damage(field(car, 0x5b2));
}

// Server 004F5DD0 / 00567140. EAX carries the address of the copy.
void* __fastcall snapshot_embedded_car_damage_004f5dd0(void* car) {
    const Word index = field(car, 0x5b2);
    auto* const copy = server_cell(0x00c52570) + index * 0x68u;
    copy_words(copy, model_damage(index), 0x68);
    return copy;
}

// Server 004F5DE0 / 00567170.
Word __fastcall restore_embedded_car_damage_004f5de0(void* car) {
    const Word index = field(car, 0x5b2);
    auto* const damage = model_damage(index);
    auto* const model = damage - 0x1327;
    copy_words(damage, server_cell(0x00c52570) + index * 0x68u, 0x68);
    field(model, 0x1323) = interrupt_count_005f77e0();
    field(model, 0x131b) = 0;
    field(model, 0x131f) = 0;
    if (is_socket_context_005c2800(field<void*>(model, 0x138f))) {
        const Word context = context_index_005c2920(field<std::uint8_t*>(model, 0x138f));
        const Word bit = 1u << (context & 31u);
        auto& bits = field(model, 0x131b + (context >> 5u) * 4u);
        bits = bits | bit;
        return bit;
    }
    return 0;
}
bool __fastcall embedded_car_false_004f5da0(void*) { return false; }
float __fastcall embedded_car_zero_004f5db0(void*) { return 0.0f; } // 006E9454

std::uint8_t* auxiliary_record(void* car) {
    return server_cell(0x00b31e90) + field(car, 0x5b2) * 0x32cu;
}

// Server 004F5DF0 / 005A0F40 and 004F5E10 / 005A0F50.
void* __fastcall embedded_car_position_004f5df0(void* car) {
    auto* const record = auxiliary_record(car);
    return (field<std::uint8_t>(record, 0x324) & 2u) ? record + 4 : nullptr;
}
void* __fastcall embedded_car_motion_004f5e10(void* car) {
    auto* const record = auxiliary_record(car);
    return (field<std::uint8_t>(record, 0x324) & 4u) ? record + 0xb4 : nullptr;
}

// Server 004FFA60 / 00535C90. The selected model uses the special segment.
void* pit_lane_record_004ffa60(std::int32_t lane) {
    auto* const directory = track_range_directory_00bdae08;
    Word segment;
    if (lane == 0x7fffffff) {
        segment = field(directory, 8);
    } else {
        segment = 0;
        auto* entry = directory + 0xc;
        while (field<std::int32_t>(entry, 4) <= lane) {
            lane = static_cast<std::int32_t>(static_cast<Word>(lane) - field(entry, 4));
            ++segment;
            entry += 0x394;
        }
    }
    return server_cell(0x00b6e4f0) + segment * 0x40u;
}

void* __fastcall select_embedded_car_lane_0052e330(void* car) {
    auto* const selected = static_cast<void* volatile&>(selected_model_0075fba8);
    auto lane = field<std::int32_t>(car, 0x1397);
    if (car == selected) lane = 0x7fffffff;
    else if (race_mode_005094c0() == 5 || (race_mode_005094c0() == 7 && field<std::int32_t>(car, 0x139b) < 0))
        lane = 0;
    auto* const record = pit_lane_record_004ffa60(lane);
    field<void*>(car, 0x21e8) = record;
    return record;
}

// Server 0059F580 is a return-only virtual method with one stack argument.
void __fastcall embedded_car_ignore_lane_0059f580(void*, void*, std::int32_t) {}

// Server 0059F590 replaces the receiver and forwards the lane to race slot +0x28.
void __fastcall notify_embedded_car_lane_0059f590(void*, void*, std::int32_t lane) {
    auto* const race = race_interface_005385f0();
    auto* const table = field<void*>(race);
    using Notify = void (__thiscall*)(StartupTrackRules*, std::int32_t);
    field<Notify>(table, 0x28)(race, lane);
}

struct EmbeddedCarTable {
    decltype(&prepare_embedded_car_004f5ca0) prepare;
    decltype(&embedded_car_damage_004f5dc0) damage;
    decltype(&snapshot_embedded_car_damage_004f5dd0) snapshot_damage;
    decltype(&restore_embedded_car_damage_004f5de0) restore_damage;
    decltype(&update_embedded_car_004f5d10) update;
    decltype(&embedded_car_false_004f5da0) query_flag;
    decltype(&embedded_car_zero_004f5db0) query_scalar;
    decltype(&embedded_car_position_004f5df0) position;
    decltype(&embedded_car_motion_004f5e10) motion;
    decltype(&select_embedded_car_lane_0052e330) select_lane;
    decltype(&embedded_car_ignore_lane_0059f580) ignore_lane;
    decltype(&notify_embedded_car_lane_0059f590) notify_lane;
};
static_assert(sizeof(EmbeddedCarTable) == 0x30);
}

extern const EmbeddedCarTable svcar_embedded_table_006f2dc4{
    prepare_embedded_car_004f5ca0, embedded_car_damage_004f5dc0, snapshot_embedded_car_damage_004f5dd0,
    restore_embedded_car_damage_004f5de0, update_embedded_car_004f5d10, embedded_car_false_004f5da0,
    embedded_car_zero_004f5db0, embedded_car_position_004f5df0, embedded_car_motion_004f5e10,
    select_embedded_car_lane_0052e330, embedded_car_ignore_lane_0059f580, notify_embedded_car_lane_0059f590,
};

namespace {
struct CarTreeNode {
    menus::ResourceNodeBase links;
    void* snapshot;
};
static_assert(offsetof(CarTreeNode, snapshot) == 0x10 && sizeof(CarTreeNode) == 0x14);

// Native exit callback 0059CFD0 contains only RET.
void __cdecl first_car_tree_pool_exit_0059cfd0() {}

// Server 0059CA50 and its 0059CF60 pool guard. The allocator at 0045BAA0
// ignores its receiver, count and label. It calls the Server _memAlloc thunk.
menus::ResourceNodeBase* insert_car_tree_0059ca50(menus::ResourceTree& tree, void* snapshot) {
    auto& guard = field<std::uint8_t>(server_cell(0x00fa8c36));
    const auto previous = guard;
    if (!(previous & 1u)) {
        guard = previous | 1u;
        register_exit_006c4a50(first_car_tree_pool_exit_0059cfd0);
    }
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(CarTreeNode))) == 0 || !allocation)
        return &tree.sentinel;
    auto* const node = static_cast<CarTreeNode*>(allocation);
    menus::initialize_node_base_0045b1f0(&node->links);
    node->snapshot = snapshot;

    auto* parent = &tree.sentinel;
    auto* link = &parent->left;
    while (*link) {
        parent = *link;
        const auto key = reinterpret_cast<std::uintptr_t>(reinterpret_cast<CarTreeNode*>(parent)->snapshot);
        link = reinterpret_cast<std::uintptr_t>(snapshot) < key ? &parent->left : &parent->right;
    }
    node->links.parent = parent;
    *link = &node->links;
    node->links.color = 1;
    menus::rebalance_resource_node(tree, &node->links);
    return &node->links;
}

// Server 0059B880. The tree stores the pointer itself, not a lane ID. It
// does not add a reference. Service clear at 0059B5F0 releases each entry.
bool publish_svcar_descriptor_0059b880(core::BackgroundStateServicePrefix* service, void* snapshot) {
    auto& tree = *reinterpret_cast<menus::ResourceTree*>(reinterpret_cast<std::uint8_t*>(service) + 0xf);
    const auto requested = reinterpret_cast<std::uintptr_t>(snapshot);
    menus::ResourceNodeBase* candidate = nullptr;
    for (auto* node = tree.sentinel.left; node;) {
        const auto key = reinterpret_cast<std::uintptr_t>(reinterpret_cast<CarTreeNode*>(node)->snapshot);
        if (key < requested) {
            node = node->right;
        } else {
            candidate = node;
            node = node->left;
        }
    }
    if (candidate && reinterpret_cast<std::uintptr_t>(reinterpret_cast<CarTreeNode*>(candidate)->snapshot) <= requested)
        return true;
    return insert_car_tree_0059ca50(tree, snapshot) != &tree.sentinel;
}
}

// Server 005BEDA0. Refresh the prior cache before the archive sees either range.
std::uint32_t __fastcall archive_svcar_descriptor_005beda0(void* object, void*, void* archive) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    auto* const cache = bytes + 0x19e6;
    if (auto* const prior = field<void*>(object, 0x1a7e)) copy_words(cache, prior, 0x98);
    field(object, 0x0c) = 0;
    field(object, 0x10) = 0;
    if (!nr::physics::rts_archive_transfer_bytes_10001e20(archive, nullptr, bytes + 8, 0x2214)) return 0;
    if (!nr::physics::rts_archive_transfer_bytes_10001e20(archive, nullptr, bytes + 0x221c, 1)) return 0;
    field<void*>(object, 0x1a7e) = cache;
    return publish_svcar_descriptor_0059b880(acquire_background_state_service_0059b2b0(), object);
}

char svcar_descriptor_name_0075201c[] = "SVCarDescriptor";
const char* __fastcall svcar_descriptor_class_005c0e30(void*) {
    return svcar_descriptor_name_0075201c;
}

// Server 005C0E40. Return each record's cells before deleting its lock.
void* __fastcall delete_svcar_descriptor_005c0e40(void* object, void*, std::uint32_t flags) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    for (unsigned offset : {0x528u, 0x520u, 0x524u})
        core::return_background_double_cell_0040c120(double_pool(), nullptr, field<Word*>(object, offset));
    destroy_record_lock(bytes + 0x520);
    destroy_float_record_0054f390(bytes + 0x4e8);
    destroy_float_record_0054f390(bytes + 0x4b8);
    field<const void*>(object) = persistent_object_table_006e87e4;
    if (flags & 1u) ::_memFree(object);
    return object;
}

extern const void* const svcar_descriptor_table_006f666c[3]{
    reinterpret_cast<const void*>(archive_svcar_descriptor_005beda0),
    reinterpret_cast<const void*>(svcar_descriptor_class_005c0e30),
    reinterpret_cast<const void*>(delete_svcar_descriptor_005c0e40),
};

// Server 005BEAF0. Leave the bytes outside the original stores untouched.
void* __fastcall construct_svcar_descriptor_005beaf0(void* object) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    field(object, 4) = 0;
    field<const void*>(object) = persistent_object_table_006e87e4;
    field(object, 0x10) = 0;
    field(object, 0x0c) = 0;

    auto* const record = bytes + 0x4b8;
    initialize_float_pool_004f62e0();
    allocate_record_cells(record, float_pool());
    refill_key_004f63d0(record, nullptr, field<Word*>(record, 8), 4);
    field(field<Word*>(record, 0)) = field(field<Word*>(record, 8));
    auto* const plain = field<Word*>(record, 0);
    auto* const encoded = field<Word*>(record, 4);
    field(encoded) = field(plain) ^ field(server_cell(0x00f71188));
    initialize_record_lock(record);
    construct_float_record_004f5e30(bytes + 0x4e8);
    construct_double_record_004f6070(bytes + 0x520);

    field(object, 0x1323) = 0xffffffffu;
    field(object, 0x1327) = 0xffffffffu;
    std::memset(bytes + 0x132f, 0, 0x68);
    field<const EmbeddedCarTable*>(object, 8) = &svcar_embedded_table_006f2dc4;
    field<std::uint8_t>(object, 0x221c) = 0;
    field<const void*>(object) = svcar_descriptor_table_006f666c;
    field<void*>(object, 0x1a7e) = nullptr;
    return object;
}

// Server 005BEA70. The factory's caller owns one reference.
void* __cdecl create_background_car_005bea70() {
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation, 0x221d)) == 0 || !allocation) return nullptr;
    auto* const object = construct_svcar_descriptor_005beaf0(allocation);
    if (object) field(object, 4) = field(object, 4) + 1u;
    return object;
}

// Server 005BEAB0 tail-jumps to 005BEAC0. Register the factory for archive reads.
void __cdecl cpp_initializer_005beab0() {
    static char registration_name_00751f9c[] = "SVCarDescriptor";
    auto* const entry = server_cell(0x00ee0100);
    field<const char*>(entry, 4) = registration_name_00751f9c;
    field<decltype(&create_background_car_005bea70)>(entry, 8) = create_background_car_005bea70;
    auto* const head = nr::physics::rts_loading_info_head_10001ac0();
    field<void*>(entry) = field<void*>(head);
    field<void*>(head) = entry;
}
}
