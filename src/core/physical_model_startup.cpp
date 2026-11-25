#include "physical_model_startup.h"
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "crt_startup.h"
#include "game_server_session_initialize.h"
#include "protected_integer_lifecycle_internal.h"
#include "svcar_descriptor.h"
#include "network/context_protocol.h"
#include "physics/model_damage_totals.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

// Main 004F55C0, 10 bytes; original CRT slot 0071CE80.
void __cdecl initialize_physical_model_storage_004f55c0() {
    construct_physical_models_004f55d0();
    register_physical_model_exit_004f56a0();
}

// Main 004F55D0, 203 bytes. Publish each table after all protected constructors.
void __cdecl construct_physical_models_004f55d0() {
    for(U index=0;index<48;++index) {
        auto* object=nr::physics::model_records_00acca30[index];
        auto* field=object+0x4b0;
        word(object,8)=0;
        word(object,4)=0;
        network::initialize_protected_storage_004f67d0(field);
        word(field,8)=reinterpret_cast<U>(network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
        word(field)=reinterpret_cast<U>(network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
        word(field,4)=reinterpret_cast<U>(network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
        auto* key=reinterpret_cast<void*>(word<U>(field,8));
        network::refill_key_004f68c0(field,nullptr,key,4);
        key=reinterpret_cast<void*>(word<U>(field,8));
        auto* encoded=reinterpret_cast<void*>(word<U>(field));
        word(encoded)=word<U>(key);
        encoded=reinterpret_cast<void*>(word<U>(field));
        auto* checked=reinterpret_cast<void*>(word<U>(field,4));
        network::xor_bytes_00425e80(field,nullptr,checked,encoded,&network::protected_mask_00f72118,4);
        auto* lock_address=field+12;
        // The native second word remains pending at the Win32 lock initializer.
        __asm {
            push 20h
            push lock_address
            call network::initialize_protected_lock_005f5870
            add esp,8
        }
        initialize_session_float_record_004f6320(object+0x4e0);
        construct_protected_double_record_004f6560(object+0x518);
        word(object,0x131b)=0xffffffffu;
        word(object,0x131f)=0xffffffffu;
        for(U offset=0;offset<26*4;offset+=4)word(object,0x1327+offset)=0;
        word(object)=reinterpret_cast<U>(&svcar_embedded_table_006f3dc4);
    }
}

// Main 004F56A0, 12 bytes.
std::int32_t __cdecl register_physical_model_exit_004f56a0() {
    return register_exit_006c4f40(destroy_physical_models_004f56b0);
}

// Main 004F56B0, 647 bytes. Return fields in reverse record and member order.
void __cdecl destroy_physical_models_004f56b0() {
    for(U remaining=48;remaining!=0;--remaining) {
        auto* object=nr::physics::model_records_00acca30[remaining-1];
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,reinterpret_cast<U*>(word<U>(object,0x520)));
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,reinterpret_cast<U*>(word<U>(object,0x518)));
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,reinterpret_cast<U*>(word<U>(object,0x51c)));
        network::destroy_protected_lock_005f5880(object+0x524);
        auto* pool=&network::protected_pool_00f6eafc;
        auto count=word<std::int32_t>(pool,4);
        auto* cell=reinterpret_cast<U*>(word<U>(object,0x4e8));
        integer_lifecycle_detail::free_cell(pool,cell,0x600,count);
        network::free_protected_cell_004f69a0(pool,nullptr,reinterpret_cast<U*>(word<U>(object,0x4e0)));
        network::free_protected_cell_004f69a0(pool,nullptr,reinterpret_cast<U*>(word<U>(object,0x4e4)));
        network::destroy_protected_lock_005f5880(object+0x4ec);
        cell=reinterpret_cast<U*>(word<U>(object,0x4b8));
        count=word<std::int32_t>(pool,4);
        integer_lifecycle_detail::free_cell(pool,cell,0x600,count);
        network::free_protected_cell_004f69a0(pool,nullptr,reinterpret_cast<U*>(word<U>(object,0x4b0)));
        network::free_protected_cell_004f69a0(pool,nullptr,reinterpret_cast<U*>(word<U>(object,0x4b4)));
        network::destroy_protected_lock_005f5880(object+0x4bc);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
