#include "../platform/ptr32.h"
#include "physical_model_tree_cleanup.h"
#include "crt_startup.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& field(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(nr::platform::ptr_to_u32(p)+offset);
}
}

// Main 00519C50, 47 bytes. Bounds and stride are unsigned native words.
void* __fastcall initialize_physical_model_tree_pool_00519c50(void* object) {
    U cursor=field(object,4);
    const U end=cursor+field<U>(object,8);
    if(cursor<end) {
        U stride=field(object,12);
        do {
            field(reinterpret_cast<void*>(cursor))=cursor+stride;
            stride=field(object,12);
            cursor+=stride;
        }while(cursor<end);
    }
    const U stride=field(object,12);
    field(reinterpret_cast<void*>(cursor-stride))=0;
    const U first=field(object,4);
    field(object)=first;
    return reinterpret_cast<void*>(first);
}

// Main 00519D10 is the complete one-byte RET callback, not a placeholder.
void __cdecl finish_physical_model_tree_pool_00519d10() {}

// Main 00579AB0, 265 bytes. Keep the right-child capture before clearing the left.
void __fastcall destroy_physical_model_bank_tree_00579ab0(void* count,void*,void* node) {
    if(!node)return;
    auto* left=reinterpret_cast<void*>(field<U>(node,8));
    if(left)destroy_physical_model_bank_tree_00579ab0(count,nullptr,left);
    auto* right=reinterpret_cast<void*>(field<U>(node,12));
    field(node,8)=0;
    if(right)destroy_physical_model_bank_tree_00579ab0(count,nullptr,right);
    field(node,12)=0;
    auto* pool=&physical_model_tree_pool_00fae560;
    const auto first=physical_model_tree_guard_00fa9d1a;
    if(!(first&1u)) {
        field(pool,4)=nr::platform::ptr_to_u32(physical_model_tree_cells_00fa9d60);
        physical_model_tree_guard_00fa9d1a=first|1u;
        field(pool,8)=0x4800;
        field(pool,12)=0x20;
        initialize_physical_model_tree_pool_00519c50(pool);
        register_exit_006c4f40(finish_physical_model_tree_pool_00519d10);
        const auto second=physical_model_tree_guard_00fa9d1a;
        if(!(second&1u)) {
            physical_model_tree_guard_00fa9d1a=second|1u;
            field(pool,4)=nr::platform::ptr_to_u32(physical_model_tree_cells_00fa9d60);
            field(pool,8)=0x4800;
            field(pool,12)=0x20;
            U cursor=nr::platform::ptr_to_u32(physical_model_tree_cells_00fa9d60),stride=0x20;
            const U end=nr::platform::ptr_to_u32(pool);
            do {
                field(reinterpret_cast<void*>(cursor))=cursor+stride;
                stride=field(pool,12);
                cursor+=stride;
            }while(cursor<end);
            field(reinterpret_cast<void*>(cursor-stride))=0;
            const U base=field(pool,4);
            field(pool)=base;
            register_exit_006c4f40(finish_physical_model_tree_pool_00519d10);
        }
    }
    const U previous=field(pool);
    field(node)=previous;
    field(pool)=nr::platform::ptr_to_u32(node);
    field(count)=field<U>(count)-1u;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
