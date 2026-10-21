#include "session_race_cleanup.h"
#include "game_session_lifecycle.h"
#include "car_resources.h"
#include "crt_startup.h"

namespace nr2003::core {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(static_cast<std::uint8_t*>(object) + offset);
}
SessionRaceNode* root(SessionRaceTree& tree) {
    return field<SessionRaceNode*>(&tree, 12);
}
void release_payload(SessionRaceNode* node) {
    auto* payload = field<void*>(node, 16);
    if (payload != nullptr) {
        auto* resource = field<ReferenceResource*>(payload, 0x211);
        if (resource != nullptr) release_resource_005d3e60(resource);
        memory_free_005cfccc(payload);
    }
}
}

// Main 00587730 contains only RET.
void __cdecl session_race_allocator_exit_00587730() {}

// Main 00587700..00587728.
void* __cdecl session_race_allocator_00587700() {
    const auto guard = session_race_allocator_guard_00fa9d15;
    if ((guard & 1u) == 0) {
        session_race_allocator_guard_00fa9d15 = guard | 1u;
        register_exit_006c4f40(session_race_allocator_exit_00587730);
    }
    return session_race_allocator_00fa9d00;
}

// Main 00587670..005876FA. The second guard read follows the registration callback.
void __fastcall free_session_race_nodes_00587670(SessionRaceTree* tree, void*, SessionRaceNode* node) {
    if (node == nullptr) return;
    auto* child = field<SessionRaceNode*>(node, 8);
    if (child != nullptr) free_session_race_nodes_00587670(tree, nullptr, child);
    child = field<SessionRaceNode*>(node, 12);
    field<SessionRaceNode*>(node, 8) = nullptr;
    if (child != nullptr) free_session_race_nodes_00587670(tree, nullptr, child);
    field<SessionRaceNode*>(node, 12) = nullptr;
    const auto guard = session_race_allocator_guard_00fa9d15;
    if ((guard & 1u) == 0) {
        session_race_allocator_guard_00fa9d15 = guard | 1u;
        register_exit_006c4f40(session_race_allocator_exit_00587730);
        const auto next_guard = session_race_allocator_guard_00fa9d15;
        if ((next_guard & 1u) == 0) {
            session_race_allocator_guard_00fa9d15 = next_guard | 1u;
            register_exit_006c4f40(session_race_allocator_exit_00587730);
        }
    }
    memory_free_005cfccc(node);
    tree->count = tree->count - 1u;
}

// Main 00586EB0..00587008 retains the two distinct tree cleanup routes.
void __cdecl close_session_race_00586eb0() {
    if (session_race_active_00d7cb5c == 0) return;
    auto* node = root(session_race_primary_00d7cb48);
    auto* end = &session_race_primary_00d7cb48.sentinel;
    if (node != nullptr) {
        for (node = menus::bff_minimum_0045b2b0(node); node != end;
             node = menus::bff_successor_0045b280(node)) release_payload(node);
    }
    free_session_race_nodes_00587670(&session_race_primary_00d7cb48, nullptr, root(session_race_primary_00d7cb48));
    auto* cached_root = root(session_race_secondary_00d7cb34);
    field<SessionRaceNode*>(&session_race_primary_00d7cb48, 12) = nullptr;
    end = &session_race_secondary_00d7cb34.sentinel;
    if (cached_root != nullptr) {
        node = menus::bff_minimum_0045b2b0(cached_root);
        cached_root = root(session_race_secondary_00d7cb34);
    } else node = end;
    while (node != end) {
        auto* payload = field<void*>(node, 16);
        if (payload != nullptr) {
            auto* resource = field<ReferenceResource*>(payload, 0x211);
            if (resource != nullptr) release_resource_005d3e60(resource);
            memory_free_005cfccc(payload);
            cached_root = root(session_race_secondary_00d7cb34);
        }
        auto* child = field<SessionRaceNode*>(node, 12);
        if (child != nullptr) {
            node = child;
            while ((child = field<SessionRaceNode*>(node, 8)) != nullptr) node = child;
        } else {
            auto* parent = field<SessionRaceNode*>(node, 4);
            while (node == field<SessionRaceNode*>(parent, 12)) {
                node = parent;
                parent = field<SessionRaceNode*>(parent, 4);
            }
            node = parent;
        }
    }
    if (cached_root != nullptr) {
        auto* child = field<SessionRaceNode*>(cached_root, 8);
        if (child != nullptr) free_session_race_nodes_00587670(&session_race_secondary_00d7cb34, nullptr, child);
        child = field<SessionRaceNode*>(cached_root, 12);
        field<SessionRaceNode*>(cached_root, 8) = nullptr;
        if (child != nullptr) free_session_race_nodes_00587670(&session_race_secondary_00d7cb34, nullptr, child);
        field<SessionRaceNode*>(cached_root, 12) = nullptr;
        session_race_allocator_00587700();
        session_race_allocator_00587700();
        memory_free_005cfccc(cached_root);
        session_race_secondary_00d7cb34.count = session_race_secondary_00d7cb34.count - 1u;
    }
    field<SessionRaceNode*>(&session_race_secondary_00d7cb34, 12) = nullptr;
    session_race_active_00d7cb5c = 0;
}
}
