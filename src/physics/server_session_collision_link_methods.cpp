#include "session_collision_helpers.h"
#include "session_collision_link_lifetime.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_track_wrap.h"
#include "core/physical_model_bank_visit.h"
#include "core/physical_model_contact_pass.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

// Server-profile dependencies of the bank callbacks. The Main equivalents
// transitively use Main pools, contact trees, or frame publication cells.
void* __fastcall erase_physical_tree_node_00519620(void*, void*, void**, void*);
std::int32_t __fastcall query_physical_contact_candidates_005179aa(
    void*, void*, std::uint32_t*, std::uint32_t*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t*, std::uint32_t, void*);
void __fastcall end_model_bank_session_00578140(void*);
std::uint32_t __cdecl transform_replay_vector_005f6830(float*, const float*, const float*);

namespace {
using U = std::uint32_t;
using Byte = std::uint8_t;
using Iterator = core::PhysicalContactIterator;

template<class T = U>
volatile T& field(void* object, U offset = 0) {
    return *reinterpret_cast<volatile T*>(static_cast<Byte*>(object) + offset);
}

Byte* cell(U address) {
    return server_zero_state_00760000 + (address - 0x00760000u);
}

U* home_word(volatile U& value) { return const_cast<U*>(&value); }
U address(void* p) { return reinterpret_cast<U>(p); }
void* pointer(U p) { return reinterpret_cast<void*>(p); }

// The shared provider is separate from Main's contact pass. These begin/end
// pairs are Server 005794E0/00579500 and 00579520/00579540.
U traverse_slot(void* bank, U cursor, bool second, U phase) {
    Iterator first, last;
    auto* slot = pointer(cursor);
    if (second) {
        core::second_contact_links_end_00579a30(field<void*>(slot), nullptr, &last);
        core::second_contact_links_00579a10(field<void*>(slot), nullptr, &first);
    } else {
        core::first_contact_links_end_005799f0(field<void*>(slot), nullptr, &last);
        core::first_contact_links_005799d0(field<void*>(slot), nullptr, &first);
    }
    // Server 00577C50 uses the same five stack words as Main 00578140.
    return core::traverse_physical_contacts_00578140(bank, nullptr, first, last, phase);
}

U active_queue(void* bank) {
    return address(bank) + 0x138cu + field(bank, 0x6c14) * 0x2c44u;
}

#pragma float_control(except, off, push)
#pragma float_control(precise, off)
#pragma optimize("gt", on)
// 0051684A keeps the corrected signed distance in the x87 stack. The
// 00578DE0 predicate consumes it without rounding to a 32-bit float.
__declspec(noinline) bool track_neighbors(U first, U second) {
    static const float limit = 30.0f; // Server .rdata 006F5094.
    Byte result;
    __asm {
        push second
        push first
        call track_pair_wrap_0051684a
        fabs
        fld dword ptr [limit]
        fcompp
        add esp, 8
        fnstsw ax
        test ah, 41h
        setz result
    }
    return result != 0;
}

__declspec(noinline) bool positions_close(const volatile float* a, const volatile float* b) {
    const float dx = a[0] - b[0];
    const float dy = a[1] - b[1];
    const float dz = a[2] - b[2];
    return (dz * dz + dy * dy) + dx * dx <= field<float>(cell(0x00c73e88));
}
#pragma float_control(pop)
#pragma optimize("", off)

U neighbor(void* bank, U input, void* record, U index) {
    U candidate;
    U position;
    if (index == field(bank, 0x9938)) {
        candidate = field(bank, 0x993c);
        if (candidate == input) return 0;
        position = field(pointer(candidate), 12) + 0x98u;
    } else {
        candidate = field(bank, 0x9870u + index * 4u);
        if (!candidate || candidate == input) return 0;
        position = field(record, 0x5ae);
    }
    const U origin = field(pointer(input), 12) + 0x98u;
    return positions_close(reinterpret_cast<const volatile float*>(position),
                           reinterpret_cast<const volatile float*>(origin)) ? candidate : 0;
}

// 005775C0 / 005775E0: the live bank payload pool pointer is bank+9980,
// not the primitive link pool at bank+9968.
void* take_payload() {
    auto* pool = field<void*>(cell(0x00c7d810));
    auto* payload = field<void*>(pool);
    if (payload) field<void*>(pool) = field<void*>(payload);
    return payload;
}

U recycle_payload(void* payload) {
    auto* pool = field<void*>(cell(0x00c7d810));
    field(payload) = field(pool);
    field<void*>(pool) = payload;
    return address(pool);
}

// 00577370: sibling links are captured before recursion.
void release_payload(void* payload) {
    auto* child = field<void*>(payload, 8);
    while (child) {
        auto* current = child;
        child = field<void*>(current, 12);
        release_payload(current);
        recycle_payload(current);
    }
    field(payload, 8) = 0;
    field(payload, 12) = 0;
}

// 00577590 and its in-bank record initializer 00577340.
__declspec(noinline) void* __cdecl create_payload(U, U) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* result = take_payload();
    if (!result) return nullptr;
    const U second = home[1];
    const U first = home[0];
    field(result) = first;
    field(result, 4) = second;
    field(result, 8) = 0;
    field(result, 16) = 0;
    field(result, 12) = 0;
    field(result, 44) = 0;
    field(result, 40) = 0;
    return result;
}

void* find_pair(void* owner, void* other, bool right_first) {
    auto* link = field<void*>(owner, 0x10);
    while (link) {
        auto* right = field<void*>(link, 4);
        if ((right == other && field<void*>(link) == owner) ||
            (right == owner && field<void*>(link) == other)) return link;
        if (right_first && right == owner) link = field<void*>(link, 0x4a);
        else if (field<void*>(link) == owner) link = field<void*>(link, 0x42);
        else if (right == owner) link = field<void*>(link, 0x4a);
        else break;
    }
    return nullptr;
}

U clear_payload_children(void* payload, U result) {
    auto* child = field<void*>(payload, 8);
    while (child) {
        auto* current = child;
        child = field<void*>(current, 12);
        release_payload(current);
        result = recycle_payload(current);
    }
    return result;
}

#pragma float_control(except, off, push)
#pragma float_control(precise, off)
#pragma optimize("gt", on)
__declspec(noinline) void add_position(float* dest, const volatile float* a, const volatile float* b) {
    const float x = a[0] + b[0];
    const float y = a[1] + b[1];
    const float z = a[2] + b[2];
    volatile float* output = dest;
    output[0] = x;
    output[1] = y;
    output[2] = z;
}
#pragma float_control(pop)
#pragma optimize("", off)

// 005773B0, with all pool and frame cells bound to the Server image.
U update_payload(void* payload) {
    using Query = U (__fastcall*)(void*, void*, U, void*, float*, void*);
    using Apply = U (__fastcall*)(void*, void*, U, U, float*, U, void*);
    auto* flag = pointer(address(payload) + 0x28);
    auto* kind_cell = pointer(address(payload) + 0x10);
    float position[3];
    auto* first = field<void*>(payload);
    auto* table = field<void*>(first);
    const U second = field(payload, 4);
    U result = field<Query>(table, 8)(first, nullptr, second, kind_cell, position, flag);
    if (!(result & 0xffu)) {
        result = clear_payload_children(payload, result);
        field(payload, 8) = 0;
        field(flag) = 0;
        return result;
    }
    if (!field(payload, 8)) {
        auto* candidate = field<void*>(field<void*>(payload, 4), 12);
        const bool reverse = !candidate;
        if (reverse) candidate = field<void*>(field<void*>(payload), 12);
        while (candidate) {
            auto* child = reverse ? create_payload(address(candidate), field(payload, 4))
                                  : create_payload(field(payload), address(candidate));
            if (child) {
                field(child, 12) = field(payload, 8);
                field<void*>(payload, 8) = child;
            }
            candidate = field<void*>(candidate, 8);
        }
    }
    auto* child = field<void*>(payload, 8);
    if (child) {
        do {
            result = update_payload(child);
            child = field<void*>(child, 12);
        } while (child);
        return result;
    }
    auto* point = reinterpret_cast<float*>(address(payload) + 0x14);
    if (!field(payload, 44)) {
        const U frame = field(cell(0x00d34964));
        transform_replay_vector_005f6830(point, reinterpret_cast<float*>(frame), position);
        const U current = field(cell(0x00d34964));
        add_position(point, reinterpret_cast<float*>(current + 0x24), point);
        field(payload, 32) = 0;
        field(payload, 36) = 0;
        field(payload, 44) = 1;
    }
    first = field<void*>(payload);
    const U count = field(flag);
    table = field<void*>(first);
    const U kind = field(kind_cell);
    const U right = field(payload, 4);
    return field<Apply>(table, 0x14)(first, nullptr, right, kind, position, count, point);
}

// 00577530 changes AL only; the recycle return supplies high EAX on failure.
U validate_payload(void* payload) {
    using Query = U (__fastcall*)(void*, void*, U, void*, void*);
    auto* flag = pointer(address(payload) + 0x28);
    auto* first = field<void*>(payload);
    auto* table = field<void*>(first);
    const U second = field(payload, 4);
    U result = field<Query>(table, 4)(first, nullptr, second,
        pointer(address(payload) + 0x10), flag);
    if (result & 0xffu) return (result & 0xffffff00u) | 1u;
    result = clear_payload_children(payload, result);
    field(flag) = 0;
    field(payload, 8) = 0;
    return result & 0xffffff00u;
}
} // namespace

// 00577F60. The constructor 00577950 and Main 00577E40 are identical
// and relocation-free; allocation uses the separate Server bank link pool.
__declspec(noinline) U __cdecl create_physical_contact_link_00577f60(U, U, U) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* first = pointer(home[0]);
    auto* second = pointer(home[1]);
    auto* found = find_pair(first, second, false);
    if (!found) found = find_pair(second, first, true);
    if (found) {
        field(found, 0x3e) = home[2];
        return 0;
    }
    const U second_data = field(second, 8);
    const U first_data = field(first, 4);
    auto* payload = create_payload(first_data, second_data);
    if (!payload) return 0;
    auto* pool = field<void*>(cell(0x00c7d804));
    auto* link = field<core::ServerSessionLink*>(pool);
    if (link) {
        field<void*>(pool) = field<void*>(link);
        link = link->construct_00577e40(address(first), address(second), address(payload));
        if (link) {
            field(link, 0x3e) = home[2];
            return address(link);
        }
    }
    release_payload(payload);
    recycle_payload(payload);
    return 0;
}

namespace {
void append_link(void* bank, U link) {
    auto* queue = pointer(active_queue(bank));
    const U index = field(queue);
    field(queue, 4u + index * 4u) = link;
    field(queue) = field(queue) + 1u;
}

std::int32_t query_candidates(void* bank, U* output, U* counts, U* excluded, U count, void* node) {
    auto* model = field<void*>(node, 12);
    const U time = field(model, 0xec);
    const U z = field(model, 0xd8);
    const U extent = field(model, 0x40);
    const U x = field(model, 0xd4);
    return query_physical_contact_candidates_005179aa(
        bank, nullptr, output, counts, x, extent, z, 0x40533333u, time, excluded, count, node);
}

// 005791F0. The geometry callback borrows both public argument homes.
__declspec(noinline) U __fastcall collect_contact_candidates(void* bank, void*, U*, void*) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U output = home[0];
    const U node = home[1];
    U count = 0;
    if (node != field(bank, 0x993c) && node)
        count = static_cast<U>(query_candidates(bank, reinterpret_cast<U*>(output),
            home_word(home[0]), home_word(home[1]), 0, pointer(node)));
    using Collect = U (__fastcall*)(void*, void*, U*, void*);
    const auto collect = field<Collect>(field<void*>(bank), 0x1c);
    return collect(bank, nullptr, reinterpret_cast<U*>(output + count * 4u), pointer(node)) + count;
}

#pragma float_control(except, off, push)
#pragma float_control(precise, off)
#pragma optimize("gt", on)
__declspec(noinline) void snapshot_speed(void* model, void* bank, U* frame, volatile float* speed) {
    const auto* v = static_cast<const volatile float*>(model);
    const float subtotal = v[75] * v[75] + v[74] * v[74];
    *static_cast<volatile U*>(frame) = field(bank, 0x9934);
    *speed = subtotal + v[73] * v[73];
}

__declspec(noinline) bool faster(void* model, const volatile float* speed) {
    const auto* v = static_cast<const volatile float*>(model);
    return (v[75] * v[75] + v[74] * v[74]) + v[73] * v[73] > *speed;
}
#pragma float_control(pop)
#pragma optimize("", off)
} // namespace

// 00578A90. The frame is captured during the initial speed calculation.
__declspec(noinline) U __fastcall expand_physical_contacts_00578a90(void* bank, void*, U*, U*) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    U end = home[1];
    U cursor = home[0];
    struct { volatile std::int32_t count; volatile float speed; volatile U records[624]; } scratch;
    while (cursor != end) {
        auto* original = field<void*>(pointer(cursor));
        auto* model = field<void*>(original, 12);
        if (model) {
            U frame;
            snapshot_speed(model, bank, &frame, &scratch.speed);
            scratch.count = static_cast<std::int32_t>(collect_contact_candidates(
                bank, nullptr, const_cast<U*>(scratch.records), original));
            for (std::int32_t i = 0; i < scratch.count; ++i) {
                const U candidate = scratch.records[i];
                auto* other = pointer(candidate);
                auto* other_model = field<void*>(other, 12);
                const bool reverse = other_model && (!field(other, 8) || faster(other_model, &scratch.speed));
                const U current = field(pointer(cursor));
                const U link = reverse ? create_physical_contact_link_00577f60(candidate, current, frame)
                                       : create_physical_contact_link_00577f60(current, candidate, frame);
                if (link) append_link(bank, link);
            }
        }
        end = home[1];
        cursor += 4u;
    }
    return end;
}

// 00578BD0. The final candidate batch uses one captured frame.
__declspec(noinline) void __fastcall build_selected_physical_contacts_00578bd0(void* bank, void*, U) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* selected = field<void*>(bank, 0x993c);
    if (!selected) return;
    auto* excluded = reinterpret_cast<U*>(address(bank) + 0x9940u);
    struct { volatile U counts[6], records[624]; } scratch;
    const auto total = query_candidates(bank, const_cast<U*>(scratch.records),
        const_cast<U*>(scratch.counts), excluded, 5, selected);
    if (total > 0) {
        U index = 0;
        for (U group = 0; group < 5; ++group) {
            const auto length = static_cast<std::int32_t>(scratch.counts[group]);
            const U first = field(excluded, group * 4u);
            if (length > 0) {
                std::int32_t within = 0;
                do {
                    const U frame = home[0];
                    const U second = scratch.records[index];
                    const U link = create_physical_contact_link_00577f60(first, second, frame);
                    if (link) append_link(bank, link);
                    ++within;
                    ++index;
                } while (within < static_cast<std::int32_t>(scratch.counts[group]));
            }
        }
        while (static_cast<std::int32_t>(index) < total) {
            const U frame = home[0];
            const U second = scratch.records[index];
            const U first = field(bank, 0x993c);
            const U link = create_physical_contact_link_00577f60(first, second, frame);
            if (link) append_link(bank, link);
            ++index;
        }
    }
    const U current = field(bank, 0x993c);
    auto* cursor = reinterpret_cast<U*>(reinterpret_cast<U>(scratch.records) + static_cast<U>(total) * 4u);
    auto count = static_cast<std::int32_t>(collect_contact_candidates(bank, nullptr, cursor, pointer(current)));
    if (count > 0) {
        const U frame = home[0];
        do {
            const U second = field(cursor);
            const U first = field(bank, 0x993c);
            const U link = create_physical_contact_link_00577f60(first, second, frame);
            if (link) append_link(bank, link);
            ++cursor;
        } while (--count);
    }
}

// 0051838A. Unlike Main's geometry-link deletion path, stock Server
// decrements the refcount and dispatches through the object's first slot.
void __fastcall clear_unused_physical_contacts_0051838a(void* bank) {
    auto* tree = pointer(address(bank) + 0x985cu);
    auto* end = pointer(address(bank) + 0x9860u);
    auto* node = field<void*>(bank, 0x9868);
    auto minimum = [](void* root) {
        while (auto* left = field<void*>(root, 8)) root = left;
        return root;
    };
    node = node ? minimum(node) : end;
    while (node != end) {
        if (!field(node, 28)) {
            auto* link = field<void*>(node, 24);
            const U refs = field(link, 60) - 1u;
            field(link, 60) = refs;
            if (static_cast<std::int32_t>(refs) <= 0) {
                using Delete = void (__fastcall*)(void*, void*, U);
                field<Delete>(field<void*>(link))(link, nullptr, 1);
            }
            void* output;
            node = field<void*>(erase_physical_tree_node_00519620(tree, nullptr, &output, node));
        } else {
            field(node, 28) = 0;
            if (auto* right = field<void*>(node, 12)) {
                node = minimum(right);
            } else {
                auto* parent = field<void*>(node, 4);
                while (node == field<void*>(parent, 12)) {
                    node = parent;
                    parent = field<void*>(parent, 4);
                }
                node = parent;
            }
        }
    }
}

namespace {
void unlink_active_model(void* model, U next) {
    field(field<void*>(model, 0x54)) = next;
    auto* current = field<void*>(model, 0x50);
    if (current) field(current, 0x54) = field(model, 0x54);
    field(model, 0x50) = 0;
    field(model, 0x54) = 0;
}

// 005779F0 / 00578060. Bank links do not use the primitive-link pool.
void release_bank_link(void* link) {
    auto* payload = field<void*>(link, 0x3a);
    if (payload) {
        release_payload(payload);
        recycle_payload(payload);
    }
    auto* backlink = field<void*>(link, 0x46);
    const U successor = field(link, 0x42);
    field(link, 0x3a) = 0;
    field(backlink) = successor;
    auto* next = field<void*>(link, 0x42);
    if (next) {
        const U owner = field(link);
        if (owner == field(next)) field(next, 0x46) = field(link, 0x46);
        else if (owner == field(next, 4)) field(next, 0x4e) = field(link, 0x46);
    }
    backlink = field<void*>(link, 0x4e);
    const U right_successor = field(link, 0x4a);
    field(link, 0x46) = 0;
    field(backlink) = right_successor;
    next = field<void*>(link, 0x4a);
    if (next) {
        const U owner = field(link, 4);
        if (owner == field(next, 4)) field(next, 0x4e) = field(link, 0x4e);
        else if (owner == field(next)) field(next, 0x46) = field(link, 0x4e);
    }
    auto* owner = field<void*>(link);
    field(link, 0x4e) = 0;
    for (U side = 0; side != 8; side += 4) {
        if (owner) {
            const U refs = field(owner, 0x3c) - 1u;
            field(owner, 0x3c) = refs;
            if (static_cast<std::int32_t>(refs) <= 0) {
                using Delete = void (__fastcall*)(void*, void*, U);
                field<Delete>(field<void*>(owner))(owner, nullptr, 1);
            }
            field(link, side) = 0;
        }
        if (!side) owner = field<void*>(link, 4);
    }
    auto* pool = field<void*>(cell(0x00c7d804));
    field(link) = field(pool);
    field(pool) = address(link);
}

#pragma float_control(except, off, push)
#pragma float_control(precise, off)
#pragma optimize("gt", on)
__declspec(noinline) void capture_speed(void* model, volatile float* speed) {
    const auto* v = static_cast<const volatile float*>(model);
    *speed = (v[75] * v[75] + v[74] * v[74]) + v[73] * v[73];
}
#pragma float_control(pop)
#pragma optimize("", off)
} // namespace

// 00578210. Queue end pointers are snapshots, not live loop bounds.
__declspec(noinline) U __fastcall build_physical_contact_lists_00578210(void* bank, void*, U) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    for (auto* node = field<void*>(bank, 0x9930); node;) {
        const U next = field(node, 0x50);
        if (!field<Byte>(node, 0x59) && !field<Byte>(node, 0x5a))
            unlink_active_model(node, next);
        node = pointer(next);
    }
    volatile float speed;
    volatile U records[624];
    for (auto* node = field<void*>(bank, 0x9930); node;) {
        const Byte retained = field<Byte>(node, 0x5a);
        const U next = field(node, 0x50);
        field<Byte>(node, 0x59) = 0;
        if (!retained) unlink_active_model(node, next);
        const auto index = field<std::int32_t>(field<void*>(node, 12), 0x1a4);
        if (index < 0 || field(field<core::PhysicalBankLookup>(bank, 0x9954)(index), 4)) {
            capture_speed(field<void*>(node, 12), &speed);
            const auto count = static_cast<std::int32_t>(collect_contact_candidates(
                bank, nullptr, const_cast<U*>(records), node));
            for (std::int32_t i = 0; i < count; ++i) {
                const U candidate = records[i];
                auto* model = field<void*>(pointer(candidate), 12);
                const bool reverse = model && faster(model, &speed);
                const U frame = home[0];
                const U link = reverse ? create_physical_contact_link_00577f60(candidate, address(node), frame)
                                       : create_physical_contact_link_00577f60(address(node), candidate, frame);
                if (link) append_link(bank, link);
            }
        }
        node = pointer(next);
    }
    clear_unused_physical_contacts_0051838a(bank);
    auto previous = [bank] {
        return address(bank) + 0x138cu + (field(bank, 0x6c14) ^ 1u) * 0x2c44u;
    };
    U queue = previous();
    U cursor = queue + 4u;
    U end = cursor + field(pointer(queue)) * 4u;
    for (; cursor != end; cursor += 4u) {
        const U link = field(pointer(cursor));
        if (home[0] == field(pointer(link), 0x3e)) append_link(bank, link);
        else if (link) release_bank_link(pointer(link));
    }
    auto* count = pointer(previous());
    if (field(count)) field(count) = 0;
    queue = active_queue(bank);
    cursor = queue + 4u;
    end = cursor + field(pointer(queue)) * 4u;
    for (; cursor != end; cursor += 4u)
        field<std::uint16_t>(field<void*>(pointer(cursor)), 8) = 0;
    const U models = field(bank, 4);
    cursor = address(bank) + 8u;
    end = cursor + models * 4u;
    for (; cursor != end; cursor += 4u)
        field<Byte>(field<void*>(pointer(cursor)), 0x58) = 0;
    return cursor;
}

// The two stock solve branches use the same dispatch and publish the same
// Server frame after dispatch; only their position source changes.
U __fastcall solve_contact_link_00577b60(void* link, void*) {
    using Solve = void (__fastcall*)(void*, void*, void*, const float*, U);
    const U frame = address(link) + 0xau;
    auto* first = field<void*>(link);
    const U point = field(first, 0x14);
    auto* position = reinterpret_cast<const float*>(address(link) + 0x2eu);
    float transformed[3];
    void* receiver;
    U value;
    if (point) {
        transform_replay_vector_005f6830(transformed, reinterpret_cast<float*>(frame),
                                        reinterpret_cast<float*>(point));
        add_position(transformed, position, transformed);
        position = transformed;
        first = field<void*>(link);
        auto* right = field<void*>(link, 4);
        auto* model = field<void*>(first, 12);
        receiver = field<void*>(right, 8);
        value = field(model, 0xec);
    } else {
        auto* model = field<void*>(first, 12);
        auto* right = field<void*>(link, 4);
        value = field(model, 0xec);
        receiver = field<void*>(right, 8);
    }
    field<Solve>(field<void*>(receiver), 12)(receiver, nullptr, pointer(frame), position, value);
    field(cell(0x00d34964)) = frame;
    return update_payload(field<void*>(link, 0x3a));
}

U __fastcall apply_contact_link_00577c20(void* link, void*) {
    using Apply = void (__fastcall*)(void*, void*, void*);
    const U frame = address(link) + 0xau;
    auto* receiver = field<void*>(field<void*>(link, 4), 8);
    field<Apply>(field<void*>(receiver), 0x10)(receiver, nullptr, pointer(frame));
    field(cell(0x00d34964)) = frame;
    return update_payload(field<void*>(link, 0x3a));
}

U __fastcall query_contact_link_00577ea0(void* link, void*) {
    using Query = void (__fastcall*)(void*, void*, void*, const float*, U);
    const U frame = address(link) + 0xau;
    auto* first = field<void*>(link);
    const U point = field(first, 0x14);
    U model = field(first, 12);
    float transformed[3];
    void* receiver;
    const float* position;
    U value;
    if (point) {
        transform_replay_vector_005f6830(transformed, reinterpret_cast<float*>(model + 0xf0u),
                                        reinterpret_cast<float*>(point));
        model = field(field<void*>(link), 12);
        add_position(transformed, reinterpret_cast<float*>(model + 0x98u), transformed);
        receiver = field<void*>(field<void*>(link, 4), 8);
        model = field(field<void*>(link), 12);
        value = field(pointer(model), 0xec);
        position = transformed;
    } else {
        auto* right = field<void*>(link, 4);
        value = field(pointer(model), 0xec);
        position = reinterpret_cast<float*>(model + 0x98u);
        receiver = field<void*>(right, 8);
    }
    field<Query>(field<void*>(receiver), 12)(receiver, nullptr, pointer(frame), position, value);
    field(cell(0x00d34964)) = frame;
    return validate_payload(field<void*>(link, 0x3a));
}

// Slot 1, Server 00578120. Both absolute operands are Server zero-state cells.
void __fastcall begin_model_bank_session_00578120(void* bank, void*) {
    field(bank, 0x6c14) = 0;
    field(cell(0x00d34964)) = 0;
    field<Byte>(cell(0x00cb6368)) = 0;
    field<Byte>(bank, 0x995c) = 0;
}

// Slot 3, Server 005784D0, ret 8. Read the second home after publishing the frame number.
U __fastcall begin_physical_contact_pass_005784d0(void* bank, void*,
                                                core::PhysicalBankLookup, core::PhysicalBankNext) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U lookup = home[0];
    const U previous = field(bank, 0x9934);
    field(bank, 0x9954) = lookup;
    const U active = field(bank, 0x6c14) ^ 1u;
    field(bank, 0x9934) = previous + 1u;
    const U next = home[1];
    field(bank, 0x6c14) = active;
    field(bank, 0x9958) = next;
    auto* count = pointer(address(bank) + 0x138cu + active * 0x2c44u);
    if (field(count)) field(count) = 0;
    const auto selected = field<std::int32_t>(bank, 0x9938);
    if (selected >= 0) {
        auto lookup_model = reinterpret_cast<core::PhysicalBankLookup>(field(bank, 0x9954));
        if (field(lookup_model(selected), 4))
            build_selected_physical_contacts_00578bd0(bank, nullptr, field(bank, 0x9934));
    }
    return build_physical_contact_lists_00578210(bank, nullptr, field(bank, 0x9934));
}

// Slot 4, Server 00578570. The queue cursor survives expansion rounds.
U __fastcall prepare_physical_contacts_00578570(void* bank, void*) {
    const U self = address(bank);
    if (field(bank, 0x6c18)) field(bank, 0x6c18) = 0;
    if (field(bank, 4)) field(bank, 4) = 0;
    volatile U item, model_item;
    for (U category = 0x9940; category != 0x9954; category += 4) {
        const U owner = field(bank, category);
        auto* node = field<void*>(pointer(owner), 0x10);
        while (node) {
            item = address(node);
            if (!field<std::uint16_t>(node, 8)) {
                field<std::uint16_t>(node, 8) = 1;
                core::append_contact_link_00579a90(pointer(self + 0x6c18), nullptr, home_word(item));
                model_item = field(pointer(item));
                if (!field<Byte>(pointer(model_item), 0x58)) {
                    core::append_contact_model_00579a70(pointer(self + 4), nullptr, home_word(model_item));
                    field<Byte>(pointer(model_item), 0x58) = 1;
                }
                auto* right = field<void*>(pointer(item), 4);
                if (field(right, 12)) core::queue_contact_model_00579a50(bank, nullptr, right);
            }
            if (owner == field(node)) node = field<void*>(node, 0x42);
            else if (owner == field(node, 4)) node = field<void*>(node, 0x4a);
        }
    }
    U queue = active_queue(bank);
    U cursor = queue + 4u;
    U end = cursor + field(pointer(queue)) * 4u;
    while (cursor != end) {
        auto* slot = pointer(cursor);
        core::update_contact_link_frame_00577fa0(field<void*>(slot), nullptr);
        if (query_contact_link_00577ea0(field<void*>(slot), nullptr) & 0xffu) {
            auto* link = field<void*>(slot);
            auto* left = field<void*>(link);
            const bool phase = field<Byte>(left, 0x5a) || field<Byte>(field<void*>(link, 4), 0x5a);
            if (!field<std::uint16_t>(link, 8)) {
                field<std::uint16_t>(link, 8) = 1;
                const U used = field(bank, 0x6c18);
                field(bank, 0x6c1c + used * 4u) = address(link);
                field(bank, 0x6c18) = field(bank, 0x6c18) + 1u;
                core::queue_contact_model_00579a50(bank, nullptr, field<void*>(link));
                auto* right = field<void*>(link, 4);
                if (field(right, 12)) core::queue_contact_model_00579a50(bank, nullptr, right);
            }
            left = field<void*>(field<void*>(slot));
            if (!field<Byte>(left, 0x59) && !field<Byte>(left, 0x5a)) {
                field<Byte>(left, 0x59) = 1;
                core::link_active_contact_model_005799a0(left, nullptr, reinterpret_cast<U*>(self + 0x9930));
                const U used = field(bank, 0x9c8);
                field(bank, 0x9cc + used * 4u) = address(left);
                field(bank, 0x9c8) = field(bank, 0x9c8) + 1u;
            }
            traverse_slot(bank, cursor, false, phase);
            auto* right = field<void*>(field<void*>(slot), 4);
            if (field(right, 12)) {
                model_item = address(right);
                if (!field<Byte>(right, 0x59) && !field<Byte>(right, 0x5a)) {
                    field<Byte>(right, 0x59) = 1;
                    auto* previous = field<void*>(bank, 0x9930);
                    auto* current = pointer(model_item);
                    if (previous) field(previous, 0x54) = address(current) + 0x50u;
                    const U head = field(bank, 0x9930);
                    field(current, 0x50) = head;
                    field(current, 0x54) = self + 0x9930u;
                    field(bank, 0x9930) = address(current);
                    core::append_contact_model_00579a70(pointer(self + 0x9c8), nullptr, home_word(model_item));
                }
                traverse_slot(bank, cursor, true, phase);
            }
        }
        cursor += 4u;
    }
    for (U rounds = 2; rounds;) {
        const U count = field(bank, 0x9c8);
        if (!count) return 0;
        --rounds;
        auto* first = reinterpret_cast<U*>(self + 0x9ccu);
        expand_physical_contacts_00578a90(bank, nullptr, first, first + count);
        if (field(bank, 0x9c8)) field(bank, 0x9c8) = 0;
        queue = active_queue(bank);
        end = queue + 4u + field(pointer(queue)) * 4u;
        U result = queue;
        while (cursor != end) {
            traverse_slot(bank, cursor, false, rounds);
            auto* right = field<void*>(field<void*>(pointer(cursor)), 4);
            result = field(right, 12);
            if (result) result = traverse_slot(bank, cursor, true, rounds);
            cursor += 4u;
        }
        if (!rounds) return result;
    }
    __assume(0);
}

namespace {
template<U (__fastcall *Step)(void*, void*)>
U process_links(void* bank) {
    U result = field(bank, 0x6c18);
    U cursor = address(bank) + 0x6c1cu;
    const U end = cursor + result * 4u;
    while (cursor != end) {
        auto* slot = pointer(cursor);
        core::update_contact_link_frame_00577fa0(field<void*>(slot), nullptr);
        result = Step(field<void*>(slot), nullptr);
        cursor += 4u;
    }
    return result;
}
} // namespace

// Slots 5 and 6: Server 005788B0 and 005788F0. The frame step can replace the link.
U __fastcall solve_physical_contact_links_005788b0(void* bank, void*) {
    return process_links<solve_contact_link_00577b60>(bank);
}
U __fastcall apply_physical_contact_links_005788f0(void* bank, void*) {
    return process_links<apply_contact_link_00577c20>(bank);
}

// Slot 7: 00578930 and Main 00578E20 are byte-identical, with no relocations.
// Use core::visit_other_model_payloads_00578e20 directly in the table.

// Slot 8, Server 00578DE0, ret 8. Capture output at the observed callback epoch.
U __fastcall collect_physical_neighbors_00578de0(void* bank, void*, U*, void*) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U input = home[1];
    auto* model = field<void*>(pointer(input), 12);
    struct { U iterator, count; Byte seen[48]; } volatile scratch;
    scratch.iterator = 0;
    scratch.count = 0;
    U total = 0;
    const auto initial = field<std::int32_t>(model, 0x1a4);
    bool linked = false;
    if (initial >= 0 && !field<Byte>(bank, 0x995c)) {
        auto lookup = reinterpret_cast<core::PhysicalBankLookup>(field(bank, 0x9954));
        linked = field(lookup(initial), 0x596) != 0;
    }
    if (linked) {
        auto* seen = const_cast<Byte*>(scratch.seen);
        field<Byte>(seen) = 0;
        for (U i = 0; i != 11; ++i) field(seen, 1 + i * 4) = 0;
        model = field<void*>(pointer(input), 12);
        field<std::uint16_t>(seen, 45) = 0;
        const auto index = field<std::int32_t>(model, 0x1a4);
        field<Byte>(seen, 47) = 0;
        auto lookup = reinterpret_cast<core::PhysicalBankLookup>(field(bank, 0x9954));
        auto* record = lookup(index);
        scratch.iterator = address(record);
        const U identity = field(record, 0x5b2);
        U edge = field(record, 8);
        field<Byte>(seen, identity) = 1;
        for (U direction = 0; direction != 2; ++direction) {
            if (direction) edge = field(pointer(scratch.iterator), 4);
            while (edge) {
                auto* node = pointer(edge - 4u);
                U id = field(node, 0x5b2);
                if (field<Byte>(seen, id)) break;
                model = field<void*>(pointer(input), 12);
                auto* position = field<void*>(node, 0x5ae);
                const U second = field(model, 0xd4);
                const U first = field(position, 0x3c);
                if (!track_neighbors(first, second)) break;
                id = field(node, 0x5b2);
                const U active = field(node, 0x596);
                field<Byte>(seen, id) = 1;
                if (active) {
                    const U candidate = neighbor(bank, input, node, id);
                    if (candidate) field(pointer(home[0]), total++ * 4u) = candidate;
                }
                edge = field(node, direction ? 4u : 8u);
            }
        }
        return total;
    }
    model = field<void*>(pointer(input), 12);
    if (field<std::int32_t>(model, 0x1a4) >= 0) return 0;
    auto** cursor = reinterpret_cast<void**>(home_word(scratch.iterator));
    auto next = reinterpret_cast<core::PhysicalBankNext>(field(bank, 0x9958));
    if (!next(cursor)) return 0;
    const U output = home[0];
    bool more;
    do {
        auto* record = pointer(scratch.iterator);
        if (field(record, 4)) {
            const U candidate = neighbor(bank, input, record, field(record, 0x5b2));
            if (candidate) {
                field(pointer(output), total * 4u) = candidate;
                scratch.count = ++total;
            }
        }
        next = reinterpret_cast<core::PhysicalBankNext>(field(bank, 0x9958));
        more = next(cursor);
        total = scratch.count;
    } while (more);
    return total;
}
} // namespace nr2003::server

namespace nr2003::physics {
// Geometry links use slot 0. The model bank points at slot 1 (006F511C).
const void* const server_collision_link_table_006f5118[10] = {
    reinterpret_cast<const void*>(&server::delete_collision_link_00579490),
    reinterpret_cast<const void*>(&server::begin_model_bank_session_00578120),
    reinterpret_cast<const void*>(&server::end_model_bank_session_00578140),
    reinterpret_cast<const void*>(&server::begin_physical_contact_pass_005784d0),
    reinterpret_cast<const void*>(&server::prepare_physical_contacts_00578570),
    reinterpret_cast<const void*>(&server::solve_physical_contact_links_005788b0),
    reinterpret_cast<const void*>(&server::apply_physical_contact_links_005788f0),
    reinterpret_cast<const void*>(&core::visit_other_model_payloads_00578e20), // Server 00578930.
    reinterpret_cast<const void*>(&server::collect_physical_neighbors_00578de0),
    nullptr,
};
static_assert(sizeof(server_collision_link_table_006f5118) == 0x28);
} // namespace nr2003::physics

#pragma optimize("", on)
#pragma runtime_checks("", restore)
