#include "session_model_type_tree.h"

#if !defined(NR2003_SESSION_TYPE_PREDICATE_X87)
#include "game_server_session_step.h"
#endif

namespace nr2003::core {
#if !defined(NR2003_SESSION_TYPE_PREDICATE_X87)
// Main 004347B0, 46 bytes. Capture both links before the first store.
__declspec(noinline) void __thiscall SessionModelTypeNode::configure_004347b0(
    SessionModelTypeNode* first_input,SessionModelTypeNode* second_input,
    std::uint32_t mode_input,std::uint32_t index_input,std::uint32_t threshold_input) {
    auto* const first_value=static_cast<SessionModelTypeNode* volatile&>(first_input);
    auto* const second_value=static_cast<SessionModelTypeNode* volatile&>(second_input);
    first=first_value;
    second=second_value;
    const auto mode_value=static_cast<volatile std::uint32_t&>(mode_input);
    result=UINT32_MAX;
    mode=mode_value;
    index=static_cast<volatile std::uint32_t&>(index_input);
    threshold=static_cast<volatile std::uint32_t&>(threshold_input);
}

// Main 004347E0, 54 bytes. Read the second link and release byte after recursion.
__declspec(noinline) SessionModelTypeNode* __thiscall SessionModelTypeNode::destroy_004347e0(std::uint32_t flags) {
    auto* const first_child=first;
    if (first_child) first_child->destroy_004347e0(1);
    auto* const second_child=second;
    if (second_child) second_child->destroy_004347e0(1);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags)&1u)!=0)
        return_session_model_type_node_00547e80(this,24);
    return this;
}

// Main 00434730. Only the first slot owns its tree.
void __cdecl clear_server_model_types_00434730() {
    auto* slots = reinterpret_cast<SessionModelTypeNode* volatile*>(server_model_types_00890490);
    for (unsigned i = 0; i < 6; ++i) {
        auto* root = slots[i];
        if (i == 0 && root) {
            if (auto* first = root->first) first->destroy_004347e0(1);
            if (auto* second = root->second) second->destroy_004347e0(1);
            return_session_model_type_node_00547e80(root, 24);
        }
        slots[i] = nullptr;
    }
}

// Main 00433970, 73 bytes. Each second child is read after the first subtree returns.
// Keep captured values out of mutable public argument homes.
#pragma optimize("", off)
void __cdecl release_session_model_type_nodes_00433970(SessionModelTypeNode** nodes,std::int32_t count) {
    const volatile auto limit=count;
    if (limit<=0) return;
    auto* volatile entries=reinterpret_cast<SessionModelTypeNode* volatile*>(nodes);
    for (std::int32_t index=0;index<limit;++index) {
        auto* node=entries[index];
        if (!node) continue;
        auto* first=node->first;
        if (first) first->destroy_004347e0(1);
        auto* second=node->second;
        if (second) second->destroy_004347e0(1);
        return_session_model_type_node_00547e80(node,24);
    }
}
#pragma optimize("", on)
#endif

#if defined(NR2003_SESSION_TYPE_PREDICATE_X87)
// Main 00547E20, 61 bytes. Ordered comparisons signal for every NaN.
// Negation keeps unordered values on the second-child route in both modes.
#pragma STDC FENV_ACCESS ON
std::uint32_t __thiscall SessionModelTypeNode::evaluate_00547e20(const float* values) {
    static_assert(__LDBL_MANT_DIG__==64 && __LDBL_MAX_EXP__==16384);
    auto* current=this;
    auto* first=current->first;
    while (first) {
        const auto mode=current->mode;
        const auto index=current->index;
        const auto address=reinterpret_cast<std::uintptr_t>(values)+index*4u;
        const long double sample=*reinterpret_cast<const volatile float*>(address);
        const long double threshold=__builtin_bit_cast(float,current->threshold);
        const bool use_second=mode==0 ? !(sample>=threshold) : !(sample<threshold);
        current=use_second?current->second:first;
        first=current->first;
    }
    return current->result;
}
#endif

#if !defined(NR2003_SESSION_TYPE_PREDICATE_X87)
// Main 00547E60, 20 bytes. The size argument is intentionally unread.
__declspec(noinline) SessionModelTypeNode* __cdecl take_session_model_type_node_00547e60(std::uint32_t) {
    auto* const pool=*reinterpret_cast<std::uint8_t* volatile*>(session_model_type_pool_00bf39d4);
    auto& head=*reinterpret_cast<SessionModelTypeNode* volatile*>(pool);
    auto* const node=head;
    if (node) head=node->first;
    return node;
}

// Main 00547E80, 16 bytes. Capture the pool before reading the incoming node.
__declspec(noinline) void __cdecl return_session_model_type_node_00547e80(SessionModelTypeNode* input,std::uint32_t) {
    auto* const pool=*reinterpret_cast<std::uint8_t* volatile*>(session_model_type_pool_00bf39d4);
    auto* const node=static_cast<SessionModelTypeNode* volatile&>(input);
    auto& head=*reinterpret_cast<SessionModelTypeNode* volatile*>(pool);
    auto* const previous=head;
    node->first=previous;
    head=node;
}
#endif
}
