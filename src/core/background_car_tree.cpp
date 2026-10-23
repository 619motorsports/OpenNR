#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "svcar_descriptor.h"
#include "background_state_tree_lifecycle.h"
#include "menus/resource_manager.h"

namespace nr2003::core {
namespace {
using U=std::uint32_t;
volatile U& field(U address,U offset=0) { return *reinterpret_cast<volatile U*>(address+offset); }
void rotate_left(U node) {
    const U pivot=field(node,12);
    field(node,12)=field(pivot,8);
    const U child=field(pivot,8);
    if (child) field(child,4)=node;
    const U parent=field(node,4);
    field(pivot,4)=parent;
    const U parent_now=field(node,4);
    if (node==field(parent_now,8)) field(parent_now,8)=pivot;
    else field(parent_now,12)=pivot;
    field(pivot,8)=node;
    field(node,4)=pivot;
}
void rotate_right(U node) {
    const U pivot=field(node,8);
    field(node,8)=field(pivot,12);
    const U child=field(pivot,12);
    if (child) field(child,4)=node;
    const U parent=field(node,4);
    field(pivot,4)=parent;
    const U parent_now=field(node,4);
    if (node==field(parent_now,8)) field(parent_now,8)=pivot;
    else field(parent_now,12)=pivot;
    field(pivot,12)=node;
    field(node,4)=pivot;
}
U __cdecl insert_car_node(U tree,U node,const volatile U* key) {
    const U sentinel=tree+4;
    U parent=sentinel;
    bool left=true;
    field(node,16)=*key;
    U cursor=field(tree,12);
    if (cursor) {
        const U value=*key;
        do {
            const U current_key=field(cursor,16);
            parent=cursor;
            if (value<current_key) { cursor=field(cursor,8);left=true; }
            else { cursor=field(cursor,12);left=false; }
        } while (cursor);
    }
    field(node,4)=parent;
    if (left) field(parent,8)=node;
    else field(parent,12)=node;
    field(node)=1;
    U current=node,parent_slot=node+4;
    while (field(parent_slot)!=sentinel) {
        U parent_now=field(parent_slot);
        if (field(parent_now)!=1) break;
        const U grandparent=field(parent_now,4);
        U uncle=field(grandparent,8);
        const bool parent_is_left=parent_now==uncle;
        if (parent_is_left) uncle=field(grandparent,12);
        if (uncle && field(uncle)==1) {
            field(parent_now)=0;
            field(uncle)=0;
            const U parent_again=field(parent_slot);
            const U grandparent_again=field(parent_again,4);
            field(grandparent_again)=1;
            current=field(field(parent_slot),4);
        } else {
            if (parent_is_left) {
                if (current==field(parent_now,12)) {
                    current=parent_now;
                    parent_slot=current+4;
                    rotate_left(current);
                }
            } else if (current==field(parent_now,8)) {
                current=parent_now;
                parent_slot=current+4;
                rotate_right(current);
            }
            parent_now=field(parent_slot);
            field(parent_now)=0;
            const U parent_again=field(parent_slot);
            const U grandparent_again=field(parent_again,4);
            field(grandparent_again)=1;
            const U rotate_node=field(field(parent_slot),4);
            if (parent_is_left) rotate_right(rotate_node);
            else rotate_left(rotate_node);
        }
        parent_slot=current+4;
    }
    return field(tree,12);
}
}
// Main 0059CF40, 534 bytes. Keep the caller homes and the original allocator packet.
__declspec(naked) U* __fastcall insert_background_car_tree_0059cf40(void*,void*,U*,const U*) {
    __asm {
        push ebx
        push ebp
        mov ebp,ecx
        call background_tree_pool_0059d450
        push offset menus::node_allocation_name_0073473c
        push 1
        push 14h
        lea ecx,[eax+14h]
        call menus::ResourceNodeAllocator::allocate_0045baa0
        mov ebx,eax
        test ebx,ebx
        jz failed
        push esi
        push edi
        mov ecx,ebx
        call menus::initialize_node_base_0045b1f0
        mov edi,[esp+18h]
        // The allocator's lowest published operation word is S-80.
        sub esp,40h
        push edi
        push ebx
        push ebp
        call insert_car_node
        add esp,4ch
        mov ecx,eax
        pop edi
        pop esi
        mov dword ptr [ecx],0
        mov eax,[ebp]
        inc eax
        mov [ebp],eax
        mov eax,[esp+0ch]
        pop ebp
        mov [eax],ebx
        pop ebx
        ret 8
    failed:
        mov eax,[esp+0ch]
        add ebp,4
        mov [eax],ebp
        pop ebp
        pop ebx
        ret 8
    }
}
}
