#include "../platform/ptr32.h"
#include "physical_model_tree_operations.h"
#include "physical_model_tree_pool_access.h"
#include "physical_model_tree_cleanup.h"
#include "crt_startup.h"
#include "menus/resource_manager.h"
#include "menus/bff_tree.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U=std::uint32_t;
volatile U& word(U address,U offset=0) {
    return *reinterpret_cast<volatile U*>(address+offset);
}
void rotate_left(U node) {
    const U pivot=word(node,12);
    word(node,12)=word(pivot,8);
    const U child=word(pivot,8);
    if(child)word(child,4)=node;
    const U parent=word(node,4);
    word(pivot,4)=parent;
    const U parent_now=word(node,4);
    if(node==word(parent_now,8))word(parent_now,8)=pivot;
    else word(parent_now,12)=pivot;
    word(pivot,8)=node;
    word(node,4)=pivot;
}
void rotate_right(U node) {
    const U pivot=word(node,8);
    word(node,8)=word(pivot,12);
    const U child=word(pivot,12);
    if(child)word(child,4)=node;
    const U parent=word(node,4);
    word(pivot,4)=parent;
    const U parent_now=word(node,4);
    if(node==word(parent_now,8))word(parent_now,8)=pivot;
    else word(parent_now,12)=pivot;
    word(pivot,12)=node;
    word(node,4)=pivot;
}
}

// Main 005196B0 and 005196D0, 19 bytes each. Copies remain sequential under overlap.
void* __fastcall copy_physical_tree_value_005196b0(void* object,void*,const void* source) {
    const U input=nr::platform::ptr_to_u32(source),output=nr::platform::ptr_to_u32(object);
    word(output)=word(input);
    word(output,4)=word(input,4);
    return object;
}
void* __fastcall copy_physical_tree_key_005196d0(void* object,void*,const void* source) {
    const U input=nr::platform::ptr_to_u32(source),output=nr::platform::ptr_to_u32(object);
    word(output)=word(input);
    word(output,4)=word(input,4);
    return object;
}

// Main 005197F0 and 00519800, 12 bytes each. Return the actual output pointer.
void* __fastcall physical_tree_end_005197f0(void* object,void*,void* output) {
    word(nr::platform::ptr_to_u32(output))=nr::platform::ptr_to_u32(object)+4u;
    return output;
}
void* __fastcall physical_tree_end_00519800(void* object,void*,void* output) {
    word(nr::platform::ptr_to_u32(output))=nr::platform::ptr_to_u32(object)+4u;
    return output;
}

// Main 00519810, 103 bytes. The second key word uses a signed comparison.
void* __fastcall find_physical_tree_node_00519810(void* object,void*,void*,const void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U tree=nr::platform::ptr_to_u32(object);
    U cursor=word(tree,12),found=0;
    if(cursor) {
        const U key=home[1];
        const U first=word(key);
        do {
            const U candidate=word(cursor,16);
            bool less=candidate<first;
            if(candidate==first) {
                const auto second=static_cast<std::int32_t>(word(cursor,20));
                const auto wanted=static_cast<std::int32_t>(word(key,4));
                less=second<wanted;
            }
            if(less)cursor=word(cursor,12);
            else {found=cursor;cursor=word(cursor,8);}
        } while(cursor);
        if(found) {
            const U candidate=word(found,16);
            bool accept=first>candidate;
            if(first==candidate) {
                const auto wanted=static_cast<std::int32_t>(word(key,4));
                const auto second=static_cast<std::int32_t>(word(found,20));
                accept=wanted>=second;
            }
            if(accept) {
                const U output=home[0];
                word(output)=found;
                return reinterpret_cast<void*>(output);
            }
        }
    }
    const U output=home[0];
    word(output)=tree+4u;
    return reinterpret_cast<void*>(output);
}

// Main 00519AC0, 42 bytes. AL changes without clearing the upper result bytes.
U __fastcall compare_physical_tree_payload_00519ac0(const void* left,void*,const void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    U result=word(nr::platform::ptr_to_u32(left));
    const U right=home[0];
    const U other=word(right);
    if(result<other)return (result&0xffffff00u)|1u;
    if(result>other)return result&0xffffff00u;
    result=word(nr::platform::ptr_to_u32(left),4);
    const U second=word(right,4);
    const U less=static_cast<std::int32_t>(result)<static_cast<std::int32_t>(second);
    return (result&0xffffff00u)|less;
}

// Main 00519880, 574 bytes. Public words remain live across the actual helpers.
void* __fastcall insert_physical_tree_node_00519880(void* object,void*,void**,const void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U tree=nr::platform::ptr_to_u32(object);
    const U cells=nr::platform::ptr_to_u32(acquire_tree_pool_storage_00519ca0());
    const U node=nr::platform::ptr_to_u32(pop_tree_pool_cell_00519af0(
        reinterpret_cast<void*>(cells+0x4800),nullptr,0x20,1,
        nr::platform::ptr_to_u32(menus::node_allocation_name_0073473c)));
    if(!node) {
        const U output=home[0];
        word(output)=tree+4;
        return reinterpret_cast<void*>(output);
    }
    menus::initialize_node_base_0045b1f0(reinterpret_cast<menus::ResourceNodeBase*>(node));
    const U source=home[1];
    copy_tree_payload_00519c80(reinterpret_cast<void*>(node+16),nullptr,
        reinterpret_cast<void*>(source));
    U cursor=word(tree,12),parent=tree+4;
    U current=node;
    bool left=true;
    while(cursor) {
        const U existing_payload=cursor+16;
        parent=cursor;
        const U fresh_source=home[1];
        if(compare_physical_tree_payload_00519ac0(reinterpret_cast<void*>(fresh_source),nullptr,
                reinterpret_cast<void*>(existing_payload))&0xffu) {
            cursor=word(cursor,8);
            left=true;
        }else {
            cursor=word(cursor,12);
            left=false;
        }
    }
    U parent_slot=node+4;
    word(parent_slot)=parent;
    if(left)word(parent,8)=node;
    else word(parent,12)=node;
    word(node)=1;
    const U sentinel=tree+4;
    while(word(parent_slot)!=sentinel) {
        U p=word(parent_slot);
        if(word(p)!=1)break;
        const U grandparent=word(p,4);
        U uncle=word(grandparent,8);
        const bool parent_is_left=p==uncle;
        if(parent_is_left)uncle=word(grandparent,12);
        if(uncle&&word(uncle)==1) {
            word(p)=0;
            word(uncle)=0;
            p=word(parent_slot);
            const U grandparent_again=word(p,4);
            word(grandparent_again)=1;
            current=word(word(parent_slot),4);
        }else {
            if(parent_is_left) {
                if(current==word(p,12)) {
                    current=p;
                    parent_slot=current+4;
                    rotate_left(current);
                }
            }else if(current==word(p,8)) {
                current=p;
                parent_slot=current+4;
                rotate_right(current);
            }
            p=word(parent_slot);
            word(p)=0;
            p=word(parent_slot);
            const U grandparent_again=word(p,4);
            word(grandparent_again)=1;
            const U rotate_node=word(word(parent_slot),4);
            if(parent_is_left)rotate_right(rotate_node);
            else rotate_left(rotate_node);
        }
        parent_slot=current+4;
    }
    const U root=word(tree,12);
    word(root)=0;
    const U count=word(tree);
    word(tree)=count+1;
    const U output=home[0];
    word(output)=node;
    return reinterpret_cast<void*>(output);
}

// Main 00519B10, 237 bytes. The node home is not read for an empty tree.
void* __fastcall erase_physical_tree_node_00519b10(void* object,void*,void**,void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U tree=nr::platform::ptr_to_u32(object);
    if(!word(tree)) {
        const U output=home[0];
        word(output)=tree+4;
        return reinterpret_cast<void*>(output);
    }
    const U node=home[1];
    U successor=word(node,12);
    if(successor) {
        successor=nr::platform::ptr_to_u32(menus::bff_minimum_004712e0(
            reinterpret_cast<menus::ResourceNodeBase*>(successor)));
    }else {
        successor=word(node,4);
        U cursor=node;
        while(cursor==word(successor,12)) {
            cursor=successor;
            successor=word(successor,4);
        }
    }
    const U count=word(tree);
    word(tree)=count-1;
    reinterpret_cast<menus::ResourceNodeBase*>(tree+4)->remove_10012af0(
        reinterpret_cast<menus::ResourceNodeBase*>(node));
    word(node,8)=0;
    word(node,12)=0;
    word(node,4)=0;
    const auto first=tree_pool_allocation_guard_00fa9d51;
    if(!(first&1u)) {
        tree_pool_allocation_guard_00fa9d51=first|1u;
        auto* pool=&physical_model_tree_pool_00fae560;
        construct_tree_pool_00519c00(pool,nullptr,physical_model_tree_cells_00fa9d60,0x20);
        register_exit_006c4f40(finish_physical_model_tree_pool_00519d10);
        const auto second=tree_pool_allocation_guard_00fa9d51;
        if(!(second&1u)) {
            word(nr::platform::ptr_to_u32(pool),4)=nr::platform::ptr_to_u32(physical_model_tree_cells_00fa9d60);
            tree_pool_allocation_guard_00fa9d51=second|1u;
            word(nr::platform::ptr_to_u32(pool),8)=0x4800;
            word(nr::platform::ptr_to_u32(pool),12)=0x20;
            initialize_physical_model_tree_pool_00519c50(pool);
            register_exit_006c4f40(finish_physical_model_tree_pool_00519d10);
        }
    }
    auto* pool=&physical_model_tree_pool_00fae560;
    const U previous=word(nr::platform::ptr_to_u32(pool));
    word(node)=previous;
    const U output=home[0];
    word(nr::platform::ptr_to_u32(pool))=node;
    word(output)=successor;
    return reinterpret_cast<void*>(output);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
