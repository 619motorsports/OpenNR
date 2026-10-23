#include "recorded_model_activation.h"
#include "recorded_model_startup.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_server_session_initialize.h"
#include "game_server_session_shutdown.h"
#include "crt_startup.h"
#include "menus/startup_audio.h"
#include "network/context_protocol.h"
#include <initializer_list>

namespace nr2003::core {
using integer_lifecycle_detail::word;
using U=std::uint32_t;

extern "C" void __cdecl recorded_lock_packet_005f5870(void*,U);
#pragma comment(linker, "/alternatename:_recorded_lock_packet_005f5870=?initialize_protected_lock_005f5870@network@nr2003@@YAXPAX@Z")

// Main 0054BDE0, 511 bytes. The third field uses the actual guarded initializer.
void __cdecl construct_recorded_banks_0054bde0() {
    for(U index=0;index<4;++index) {
        auto* record=recorded_banks_00bf3a20+index*0xa39u;
        for(U offset:{0x74u,0xa0u,0xdcu}) {
            auto* field=record+offset;
            if(offset==0xdc)network::initialize_protected_storage_004f67d0(field);
            else if(network::protected_pool_ready_00f7212a==0) {
                network::initialize_protected_pool_004f6a80(&network::protected_pool_00f6eafc,nullptr,network::protected_pool_storage_00f70918,0x1800,5);
                network::protected_pool_ready_00f7212a=1;
                network::refill_key_004f68c0(field,nullptr,&network::protected_mask_00f72118,4);
            }
            word<U*>(field,8)=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
            word<U*>(field)=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
            word<U*>(field,4)=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
            network::refill_key_004f68c0(field,nullptr,word<U*>(field,8),4);
            auto* key=word<U*>(field,8);
            auto* encoded=word<U*>(field);
            word(encoded)=word<U>(key);
            encoded=word<U*>(field);
            auto* checked=word<U*>(field,4);
            network::xor_bytes_00425e80(field,nullptr,checked,encoded,&network::protected_mask_00f72118,4);
            recorded_lock_packet_005f5870(field+12,0x20);
        }
        initialize_session_float_record_004f6320(record+0x108);
        initialize_session_float_record_004f6320(record+0x134);
        auto* callback=reinterpret_cast<void*>(&initialize_session_float_record_004f6320);
        menus::construct_sound_sample_array_00401fc0(record+0x160,0x2c,3,callback);
        menus::construct_sound_sample_array_00401fc0(record+0x1e4,0x2c,3,callback);
        initialize_session_float_record_004f6320(record+0x26c);
    }
}

// Main 0054BFF0, 456 bytes. Return each field's key before its encoded and checked cells.
void __cdecl destroy_recorded_banks_0054bff0() {
    auto* pool=&network::protected_pool_00f6eafc;
    for(U remaining=4;remaining!=0;--remaining) {
        auto* record=recorded_banks_00bf3a20+(remaining-1u)*0xa39u;
        network::free_protected_cell_004f69a0(pool,nullptr,word<U*>(record,0x274));
        network::free_protected_cell_004f69a0(pool,nullptr,word<U*>(record,0x26c));
        network::free_protected_cell_004f69a0(pool,nullptr,word<U*>(record,0x270));
        network::destroy_protected_lock_005f5880(record+0x278);
        auto* callback=reinterpret_cast<void*>(&destroy_session_float_record_0054f880);
        destroy_object_array_00401f80(record+0x1e4,0x2c,3,callback);
        destroy_object_array_00401f80(record+0x160,0x2c,3,callback);
        for(U offset:{0x134u,0x108u,0xdcu,0xa0u,0x74u}) {
            network::free_protected_cell_004f69a0(pool,nullptr,word<U*>(record,offset+8));
            network::free_protected_cell_004f69a0(pool,nullptr,word<U*>(record,offset));
            network::free_protected_cell_004f69a0(pool,nullptr,word<U*>(record,offset+4));
            network::destroy_protected_lock_005f5880(record+offset+12);
        }
    }
}

// Main 0054BFE0, 12 bytes. Register the actual four-record destructor.
std::int32_t __cdecl register_recorded_banks_exit_0054bfe0() {
    return register_exit_006c4f40(destroy_recorded_banks_0054bff0);
}

// Main 0054BDD0, ten bytes. Return the actual registration result.
std::int32_t __cdecl initialize_recorded_banks_0054bdd0() {
    construct_recorded_banks_0054bde0();
    return register_recorded_banks_exit_0054bfe0();
}
}
