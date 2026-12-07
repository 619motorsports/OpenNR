#include "../platform/ptr32.h"
#include "physical_model_tree_pool_access.h"
#include "physical_model_tree_cleanup.h"
#include "crt_startup.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U=std::uint32_t;
volatile U& word(void* object,U offset=0) {
    return *reinterpret_cast<volatile U*>(nr::platform::ptr_to_u32(object)+offset);
}
}

// Main 00519C00, 70 bytes. Capture both original public words before stores.
void* __fastcall construct_tree_pool_00519c00(void* object,void*,void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U base=home[0];
    const U initial_stride=home[1];
    const U bytes=initial_stride*576u;
    word(object,4)=base;
    word(object,8)=bytes;
    word(object,12)=initial_stride;
    U cursor=base;
    const U end=base+bytes;
    if(cursor<end) {
        U stride=initial_stride;
        do {
            word(reinterpret_cast<void*>(cursor))=cursor+stride;
            stride=word(object,12);
            cursor+=stride;
        }while(cursor<end);
    }
    const U stride=word(object,12);
    word(reinterpret_cast<void*>(cursor-stride))=0;
    const U first=word(object,4);
    word(object)=first;
    return object;
}

// Main 00519C80, 31 bytes. The native caller copies a node payload.
void* __fastcall copy_tree_payload_00519c80(void* output,void*,const void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* input=reinterpret_cast<void*>(home[0]);
    for(U offset=0;offset!=16;offset+=4) {
        const U value=word(input,offset);
        word(output,offset)=value;
    }
    return output;
}

// Main 00519CA0, 107 bytes. This returns storage, not a popped cell.
void* __cdecl acquire_tree_pool_storage_00519ca0() {
    const auto guard=tree_pool_allocation_guard_00fa9d51;
    if(!(guard&1u)) {
        tree_pool_allocation_guard_00fa9d51=guard|1u;
        const U base=nr::platform::ptr_to_u32(physical_model_tree_cells_00fa9d60);
        auto* pool=&physical_model_tree_pool_00fae560;
        word(pool,4)=base;
        word(pool,8)=0x4800;
        word(pool,12)=0x20;
        U cursor=base,stride=0x20;
        const U end=nr::platform::ptr_to_u32(pool);
        do {
            word(reinterpret_cast<void*>(cursor))=cursor+stride;
            stride=word(pool,12);
            cursor+=stride;
        }while(cursor<end);
        word(reinterpret_cast<void*>(cursor-stride))=0;
        const U first=word(pool,4);
        word(pool)=first;
        register_exit_006c4f40(finish_physical_model_tree_pool_00519d10);
    }
    return physical_model_tree_cells_00fa9d60;
}

// Main 00519AF0, 18 bytes. All three pending public words are callee-cleaned.
void* __fastcall pop_tree_pool_cell_00519af0(void* pool,void*,U,U,U) {
    const U head=word(pool);
    if(head) {
        const U next=word(reinterpret_cast<void*>(head));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(head);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
