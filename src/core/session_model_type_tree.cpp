#include "session_model_type_tree.h"

namespace nr2003::core {
// Main 004347B0, 46 bytes. Later values read their actual public words after earlier stores.
__declspec(naked) void __thiscall SessionModelTypeNode::configure_004347b0(SessionModelTypeNode*,SessionModelTypeNode*,std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {
        mov eax,[esp+4]
        mov edx,[esp+8]
        mov [ecx],eax
        mov [ecx+4],edx
        mov edx,[esp+0ch]
        lea eax,[ecx+8]
        mov dword ptr [ecx+14h],-1
        mov [eax],edx
        mov edx,[esp+10h]
        mov [eax+4],edx
        mov edx,[esp+14h]
        mov [eax+8],edx
        ret 14h
    }
}

// Main 004347E0, 54 bytes. The release flag stays in its public word through both recursive calls.
__declspec(naked) SessionModelTypeNode* __thiscall SessionModelTypeNode::destroy_004347e0(std::uint32_t) {
    __asm {
        push esi
        mov esi,ecx
        mov ecx,[esi]
        test ecx,ecx
        jz second_child
        push 1
        call destroy_004347e0
    second_child:
        mov ecx,[esi+4]
        test ecx,ecx
        jz release_node
        push 1
        call destroy_004347e0
    release_node:
        test byte ptr [esp+8],1
        jz finish
        push 18h
        push esi
        call return_session_model_type_node_00547e80
        add esp,8
    finish:
        mov eax,esi
        pop esi
        ret 4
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

// Main 00547E20, 61 bytes. Preserve the x87 unordered paths for both predicate modes.
std::uint32_t __thiscall SessionModelTypeNode::evaluate_00547e20(const float* values) {
    auto* current=this;
    auto* first=current->first;
    while (first) {
        const auto mode=current->mode;
        const auto index=current->index;
        const auto address=reinterpret_cast<std::uintptr_t>(values)+index*4u;
        const volatile std::uint32_t* threshold=&current->threshold;
        std::uint16_t status;
        __asm {
            mov eax,address
            mov edx,threshold
            fld dword ptr [eax]
            fcomp dword ptr [edx]
            fnstsw ax
            mov status,ax
        }
        const auto condition=status&0x500u;
        const bool second=mode==0 ? (status&0x100u)!=0 : condition==0 || condition==0x500u;
        current=second?current->second:first;
        first=current->first;
    }
    return current->result;
}

// Main 00547E60, 20 bytes; 00547E80, 16 bytes. The size argument is intentionally unread.
__declspec(naked) SessionModelTypeNode* __cdecl take_session_model_type_node_00547e60(std::uint32_t) {
    __asm {
        mov ecx,dword ptr [session_model_type_pool_00bf39d4]
        mov eax,[ecx]
        test eax,eax
        jz empty_pool
        mov edx,[eax]
        mov [ecx],edx
        ret
    empty_pool:
        xor eax,eax
        ret
    }
}
__declspec(naked) void __cdecl return_session_model_type_node_00547e80(SessionModelTypeNode*,std::uint32_t) {
    __asm {
        mov eax,dword ptr [session_model_type_pool_00bf39d4]
        mov ecx,[esp+4]
        mov edx,[eax]
        mov [ecx],edx
        mov [eax],ecx
        ret
    }
}
}
