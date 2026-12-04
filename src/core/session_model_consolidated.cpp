#include "session_model_type_tree.h"
#include "game_server_session_step.h"
#include "crt_startup.h"

// === src/core/session_model_type_tree_load.cpp ===
namespace nr2003::core {
namespace {
using Node = SessionModelTypeNode;

void initialize(Node* node, std::uint32_t index) {
    node->first = nullptr;
    node->second = nullptr;
    node->mode = UINT32_MAX;
    node->index = UINT32_MAX;
    node->threshold = 0;
    node->result = index;
}

void wire(Node* node, Node* first, Node* second, std::uint32_t mode, std::uint32_t index, std::uint32_t threshold) {
    node->first = first;
    node->second = second;
    node->result = UINT32_MAX;
    node->mode = mode;
    node->index = index;
    node->threshold = threshold;
}
}

// Main 00433660, 771 bytes.
void* __cdecl load_session_model_types_00433660() {
    Node* branches[10]{};
    Node* leaves[11]{};
    for (std::uint32_t index = 0; index < 11; ++index) {
        auto* node = take_session_model_type_node_00547e60(24);
        if (node) initialize(node, index);
        leaves[index] = node;
        if (!node) {
            release_session_model_type_nodes_00433970(leaves, index);
            return nullptr;
        }
    }
    for (std::uint32_t index = 0; index < 10; ++index) {
        auto* node = take_session_model_type_node_00547e60(24);
        if (node) initialize(node, index);
        branches[index] = node;
        if (!node) {
            release_session_model_type_nodes_00433970(branches, index);
            release_session_model_type_nodes_00433970(leaves, 11);
            return nullptr;
        }
    }

    auto* root = branches[9];
    root->first = branches[2];
    root->second = branches[8];
    root->result = UINT32_MAX;
    root->mode = 0;
    root->index = 0;
    root->threshold = 0x3f4ccccdu;

    wire(branches[8], branches[3], branches[7], 0, 0, 0xbfc00000u);
    wire(branches[3], leaves[10], branches[4], 0, 2, 0x3f000000u);
    wire(branches[4], leaves[7], leaves[8], 0, 1, 0u);
    wire(branches[2], leaves[0], leaves[1], 0, 1, 0x3f400000u);
    wire(branches[1], branches[0], leaves[1], 0, 1, 0xbf400000u);
    wire(branches[0], leaves[4], leaves[5], 0, 2, 0x3e4ccccdu);
    wire(branches[7], leaves[2], branches[6], 0, 1, 0x3f400000u);

    auto* branch = branches[6];
    branch->second = leaves[3];
    branch->first = branches[5];
    branch->result = UINT32_MAX;
    branch->mode = 0;
    branch->index = 1;
    branch->threshold = 0xbf400000u;

    branches[5]->configure_004347b0(leaves[9], leaves[6], 0, 2, 0x3e4ccccdu);
    return branches[9];
}
}

// === src/core/session_model_type_tree_startup.cpp ===
namespace nr2003::core {
// Main 00547D40, 69 bytes. The fixed buffer contains 192 cells, each 24 bytes.
SessionModelTypeNode* __cdecl initialize_session_model_type_pool_00547d40() {
    return model_type_pool::initialize(session_model_type_pool_storage_00bef728);
}

// Main 00547D30, ten bytes; 00547D90, twelve bytes; 00547DA0, one byte.
std::int32_t __cdecl start_session_model_type_pool_00547d30() {
    initialize_session_model_type_pool_00547d40();
    return register_session_model_type_pool_exit_00547d90();
}
std::int32_t __cdecl register_session_model_type_pool_exit_00547d90() {
    return register_exit_006c4f40(finish_session_model_type_pool_00547da0);
}
__declspec(noinline) void __cdecl finish_session_model_type_pool_00547da0() {
}

// Main 00547DB0 / 00547DC0 bind the pool without initializing it again.
void __cdecl start_session_model_type_pool_binding_00547db0() {
    bind_session_model_type_pool_00547dc0();
}
void __cdecl bind_session_model_type_pool_00547dc0() {
    *reinterpret_cast<std::uint8_t* volatile*>(session_model_type_pool_00bf39d4) =
        session_model_type_pool_storage_00bef728;
}
}

// === src/core/session_model_advance.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// NR2003.exe 005A1910..005A1916. Unsigned arithmetic retains DWORD wraparound.
void __thiscall ServerStepModel::advance_005a1910() {
    ++*reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x5B6);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
