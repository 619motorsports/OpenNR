#include "rts_tree_lifecycle.h"

// === src/physics/rts_tree_leftmost.cpp ===
namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 100024A0, 19 bytes. ECX supplies the initial node; EAX returns the result.
void* __fastcall rts_profile_leftmost_node_100024a0(void* node) {
    auto* child = field<void*>(node, 8);
    while (child != nullptr) {
        node = child;
        child = field<void*>(node, 8);
    }
    return node;
}
}

// === src/physics/rts_tree_lifecycle.cpp ===
namespace nr::physics {

// rts.dll 10010350, 73 bytes. The embedded end node starts at the second word.
void* __cdecl rts_profile_file_tree_10010350() {
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_file_tree_guard_1004ce6c);
    const auto flags = guard;
    if ((flags & 1) == 0) {
        guard = flags | 1;
        volatile auto* tree = rts_profile_file_tree_storage_1004ce58;
        tree[0] = 0;
        tree[1] = 0;
        tree[3] = 0;
        tree[4] = 0;
        tree[2] = reinterpret_cast<std::uintptr_t>(rts_profile_file_tree_storage_1004ce58 + 1);
        rts_register_exit_100167b9(rts_profile_file_tree_exit_100103a0);
    }
    return rts_profile_file_tree_storage_1004ce58;
}

// rts.dll 100103A0, 13 bytes. This callback only clears the root and count.
void __cdecl rts_profile_file_tree_exit_100103a0() {
    volatile auto* tree = rts_profile_file_tree_storage_1004ce58;
    tree[3] = 0;
    tree[0] = 0;
}

// rts.dll 100126A0, 41 bytes. The returned storage extent is not proven.
void* __cdecl rts_profile_section_pool_100126a0() {
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_guard_10058f36);
    const auto flags = guard;
    if ((flags & 1) == 0) {
        guard = flags | 1;
        rts_register_exit_100167b9(rts_profile_teardown_10012750);
    }
    return rts_profile_section_pool_storage_10058f20;
}

// rts.dll 100126D0, 41 bytes.
void* __cdecl rts_profile_file_pool_100126d0() {
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_file_pool_guard_10058f35);
    const auto flags = guard;
    if ((flags & 1) == 0) {
        guard = flags | 1;
        rts_register_exit_100167b9(rts_profile_file_pool_exit_10012740);
    }
    return rts_profile_file_pool_storage_10058f00;
}

// rts.dll 10012700, 41 bytes.
void* __cdecl rts_profile_node_pool_10012700() {
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_node_pool_guard_10058f37);
    const auto flags = guard;
    if ((flags & 1) == 0) {
        guard = flags | 1;
        rts_register_exit_100167b9(rts_profile_node_pool_exit_10012730);
    }
    return rts_profile_node_pool_storage_10058ee0;
}

// rts.dll 10012730, 10012740, and 10012750 are three distinct one-byte RET bodies.
void __cdecl rts_profile_node_pool_exit_10012730() {}
void __cdecl rts_profile_file_pool_exit_10012740() {}
void __cdecl rts_profile_teardown_10012750() {}

}
