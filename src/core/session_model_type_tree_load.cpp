#include "session_model_type_tree.h"
#include "game_server_session_step.h"

namespace nr2003::core {
namespace {
using Node=SessionModelTypeNode;
template<class T=std::uint32_t> volatile T& slot(std::uint8_t* scratch,std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(scratch+offset);
}
void initialize(Node* node,std::uint32_t index) {
    node->first=nullptr;node->second=nullptr;
    node->mode=UINT32_MAX;node->index=UINT32_MAX;
    node->threshold=0;node->result=index;
}
void wire(Node* node,Node* first,Node* second,std::uint32_t mode,std::uint32_t index,std::uint32_t threshold) {
    node->first=first;node->second=second;node->result=UINT32_MAX;
    node->mode=mode;node->index=index;node->threshold=threshold;
}
void* __cdecl load_tree(std::uint8_t* scratch) {
    auto* branches=reinterpret_cast<Node* volatile*>(scratch+0x10);
    auto* leaves=reinterpret_cast<Node* volatile*>(scratch+0x38);
    for (std::uint32_t index=0;index<11;++index) {
        auto* node=take_session_model_type_node_00547e60(24);
        if (node) initialize(node,index);
        leaves[index]=node;
        if (!node) {
            release_session_model_type_nodes_00433970(const_cast<Node**>(leaves),index);
            return nullptr;
        }
    }
    for (std::uint32_t index=0;index<10;++index) {
        auto* node=take_session_model_type_node_00547e60(24);
        if (node) initialize(node,index);
        branches[index]=node;
        if (!node) {
            // Keep the first cleanup arguments pending through the second cleanup.
            auto* branch_array=const_cast<Node**>(branches);
            auto* leaf_array=const_cast<Node**>(leaves);
            __asm {
                push index
                push branch_array
                call release_session_model_type_nodes_00433970
                push 0bh
                push leaf_array
                call release_session_model_type_nodes_00433970
                add esp,10h
            }
            return nullptr;
        }
    }
    slot(scratch,0x84)=0x3f4ccccd;slot(scratch,0x90)=0xbfc00000;
    auto* root=branches[9];
    root->first=branches[2];root->second=branches[8];root->result=UINT32_MAX;root->mode=0;
    slot(scratch,0xa8)=0x3f000000;slot(scratch,0x78)=0x3e4ccccd;
    root->index=0;slot(scratch,0x9c)=0;slot(scratch,0x6c)=0x3f400000;
    root->threshold=slot(scratch,0x84);
    slot(scratch,4)=0;slot(scratch,8)=1;slot(scratch,12)=0xbf400000;
    wire(branches[8],branches[3],branches[7],0,0,slot(scratch,0x90));
    wire(branches[3],leaves[10],branches[4],0,2,slot(scratch,0xa8));
    wire(branches[4],leaves[7],leaves[8],0,1,slot(scratch,0x9c));
    wire(branches[2],leaves[0],branches[1],0,1,slot(scratch,0x6c));
    wire(branches[1],branches[0],leaves[1],slot(scratch,4),slot(scratch,8),slot(scratch,12));
    wire(branches[0],leaves[4],leaves[5],0,2,slot(scratch,0x78));
    wire(branches[7],leaves[2],branches[6],0,1,slot(scratch,0x6c));
    auto* branch=branches[6];
    branch->second=leaves[3];branch->first=branches[5];branch->result=UINT32_MAX;
    branch->mode=slot(scratch,4);branch->index=slot(scratch,8);branch->threshold=slot(scratch,12);
    branches[5]->configure_004347b0(leaves[9],leaves[6],0,2,slot(scratch,0x78));
    return branches[9];
}
}

// Main 00433660, 771 bytes. Preserve the native 172-byte public scratch and its two pointer arrays.
__declspec(naked) void* __cdecl load_session_model_types_00433660() {
    __asm {
        sub esp,0ach
        push ebx
        push ebp
        push esi
        push edi
        lea eax,[esp+10h]
        push eax
        call load_tree
        add esp,4
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,0ach
        ret
    }
}
}
