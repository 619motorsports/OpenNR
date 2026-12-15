#include "../platform/ptr32.h"
#include "server_recorded_model_startup.h"
#include "recorded_model_startup.h"
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_server_session_transition.h"
#include "game_main.h"
#include "crt_startup.h"
#include "menus/startup_audio.h"
#include "network/context_protocol.h"
#include "network/session_transition.h"

namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;
using integer_lifecycle_detail::load_cell;
using integer_lifecycle_detail::store_cell;

// Main 00562530, 457 bytes. The two float keys have different initialization paths.
void __cdecl initialize_server_recorded_array_00562530() {
    for (U index=0;index<48;++index) {
        auto* object=server_model_interfaces_00c12030+index*0x15b8u;
        word(object,8)=0;
        word(object,4)=0;
        auto* record=object+0x4b0;
        if (network::protected_pool_ready_00f7212a==0) {
            network::initialize_protected_pool_004f6a80(&network::protected_pool_00f6eafc,nullptr,network::protected_pool_storage_00f70918,0x1800,5);
            network::protected_pool_ready_00f7212a=1;
            network::refill_key_004f68c0(record,nullptr,&network::protected_mask_00f72118,4);
        }
        store_cell(record,8,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
        store_cell(record,0,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
        const auto check=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
        auto* key=load_cell(record,8);
        store_cell(record,4,check);
        word(key)=static_cast<U>(rdtsc_005cfcfc());
        key=load_cell(record,8);
        auto* encoded=load_cell(record,0);
        word(encoded)=word<U>(key);
        encoded=load_cell(record,0);
        auto* checked=load_cell(record,4);
        network::xor_bytes_00425e80(record,nullptr,checked,encoded,&network::protected_mask_00f72118,4);
        network::initialize_protected_lock_005f5870(record+12,0x20);

        record=object+0x4e0;
        if (network::protected_pool_ready_00f7212a==0) {
            network::initialize_protected_pool_004f6a80(&network::protected_pool_00f6eafc,nullptr,network::protected_pool_storage_00f70918,0x1800,5);
            network::protected_pool_ready_00f7212a=1;
            network::refill_key_004f68c0(record,nullptr,&network::protected_mask_00f72118,4);
        }
        store_cell(record,8,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
        store_cell(record,0,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
        const auto second_check=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
        key=load_cell(record,8);
        store_cell(record,4,second_check);
        network::refill_key_004f68c0(record,nullptr,key,4);
        key=load_cell(record,8);
        encoded=load_cell(record,0);
        word(encoded)=word<U>(key);
        encoded=load_cell(record,0);
        checked=load_cell(record,4);
        network::xor_bytes_00425e80(record,nullptr,checked,encoded,&network::protected_mask_00f72118,4);
        network::initialize_protected_lock_005f5870(record+12,0x20);

        construct_protected_double_record_004f6560(object+0x518);
        word(object)=nr::platform::ptr_to_u32(recorded_base_table_006f5dec);
        auto* holder=reinterpret_cast<void*>(&network::clear_session_object_holder_004ed0c0);
        menus::construct_sound_sample_array_00401fc0(object+0x1186,4,4,holder);
        menus::construct_sound_sample_array_00401fc0(object+0x11a6,4,4,holder);
        menus::construct_sound_sample_array_00401fc0(object+0x11bb,4,4,holder);
        network::clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(object+0x13af));
        word(object)=nr::platform::ptr_to_u32(server_recorded_table_006f5dc8);
    }
}

// Main 00562710, 500 bytes. The second float key uses the native inline bucket return.
void __cdecl destroy_server_recorded_array_00562710() {
    for (U remaining=48;remaining!=0;--remaining) {
        auto* object=server_model_interfaces_00c12030+(remaining-1u)*0x15b8u;
        network::release_session_object_holder_004ed160(reinterpret_cast<void**>(object+0x13af));
        auto* callback=reinterpret_cast<void*>(&network::release_session_object_holder_004ed160);
        destroy_object_array_00401f80(object+0x11bb,4,4,callback);
        destroy_object_array_00401f80(object+0x11a6,4,4,callback);
        destroy_object_array_00401f80(object+0x1186,4,4,callback);
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,load_cell(object,0x520));
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,load_cell(object,0x518));
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,load_cell(object,0x51c));
        network::destroy_protected_lock_005f5880(object+0x524);

        auto* pool=&network::protected_pool_00f6eafc;
        auto count=word<std::int32_t>(pool,4);
        auto* cell=load_cell(object,0x4e8);
#ifndef _WIN32
        integer_lifecycle_detail::free_cell(pool,cell,0x600,count);
#else
        U index=0,chosen=0,offset=0;
        std::int32_t minimum=0x600;
        while (static_cast<std::int32_t>(index)<count) {
            const bool locked=integer_lifecycle_detail::acquire(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
            auto* base=reinterpret_cast<void*>(word<U>(pool,8));
            if (locked && word<std::int32_t>(base,offset+4)<minimum) {
                minimum=word<std::int32_t>(base,offset+4);
                chosen=index;
            }
            integer_lifecycle_detail::release(reinterpret_cast<void*>(nr::platform::ptr_to_u32(base)+offset),nullptr);
            count=word<std::int32_t>(pool,4);
            ++index;
            offset+=12;
        }
        for (;;) {
            offset=chosen*12u;
            if (integer_lifecycle_detail::acquire(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr)) break;
            integer_lifecycle_detail::release(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
            chosen=static_cast<U>(static_cast<std::int32_t>(chosen+1u)%word<std::int32_t>(pool,4));
        }
        auto* base=reinterpret_cast<void*>(word<U>(pool,8));
        const U next=word<U>(base,offset+8);
        word(cell)=next;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=nr::platform::ptr_to_u32(cell);
        base=reinterpret_cast<void*>(word<U>(pool,8));
        const U free_count=word<U>(base,offset+4)+1u;
        word(base,offset+4)=free_count;
        integer_lifecycle_detail::release(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
#endif
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(object,0x4e0));
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(object,0x4e4));
        network::destroy_protected_lock_005f5880(object+0x4ec);
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(object,0x4b8));
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(object,0x4b0));
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(object,0x4b4));
        network::destroy_protected_lock_005f5880(object+0x4bc);
    }
}

// Main 00562700, 12 bytes.
std::int32_t __cdecl register_server_recorded_exit_00562700() {
    return register_exit_006c4f40(destroy_server_recorded_array_00562710);
}

// Main 00562520, ten bytes.
std::int32_t __cdecl initialize_server_recorded_storage_00562520() {
    initialize_server_recorded_array_00562530();
    return register_server_recorded_exit_00562700();
}
}
