#include "../platform/ptr32.h"
#include "recorded_model_startup.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_main.h"
#include "game_server_track_dependencies.h"
#include "game_server_track_initialize.h"
#include "menus/startup_audio.h"
#include "network/context_protocol.h"
#include "network/recording_playback_reset.h"
#include "network/session_transition.h"

namespace nr2003::core {
using integer_lifecycle_detail::word;
using integer_lifecycle_detail::load_cell;
using integer_lifecycle_detail::store_cell;
using U=std::uint32_t;

// Main 005AAAE0, 239 bytes. Keep fresh pool reads around each linked-cell update.
void __cdecl initialize_recorded_double_pool_005aaae0() {
    if (network::protected_double_ready_00f7212b!=0) return;
#ifndef _WIN32
    network::lp64_protected_pool::init(&network::protected_double_pool_00f6f108,
        network::protected_double_storage_00f6f118, 0x1800, 5, 8);
    network::protected_double_ready_00f7212b=1;
    for (U index=0;index<2;++index)
        word(network::protected_double_mask_00f72120,index*4u)=static_cast<U>(rdtsc_005cfcfc());
#else
    auto* pool=&network::protected_double_pool_00f6f108;
    word(pool)=8;
    word<void*>(pool,8)=network::protected_double_storage_00f6f118;
    word(pool,4)=5;
    U index=0,offset=0;
    do {
        ++index;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset)=0xffffffffu;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=0;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+4)=0;
        const auto count=word<std::int32_t>(pool,4);
        offset+=12;
        if (static_cast<std::int32_t>(index)>=count) break;
    } while (true);
    const auto width=word<std::int32_t>(pool);
    const U used=static_cast<U>((0x17c4/width)*width);
    U cursor=nr::platform::ptr_to_u32(network::protected_double_storage_00f6f118)+0x3c;
    const U end=cursor+used;
    index=0;
    while (cursor<end) {
        offset=index*12u;
        const auto next=word<U>(reinterpret_cast<void*>(word<U>(pool,8)),offset+8);
        word(reinterpret_cast<void*>(cursor))=next;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=cursor;
        auto* buckets=reinterpret_cast<void*>(word<U>(pool,8));
        const auto remaining=word<U>(buckets,offset+4)+1u;
        word(buckets,offset+4)=remaining;
        const auto advance=word<U>(pool);
        const auto count=word<U>(pool,4);
        cursor+=advance;
        ++index;
        if (index==count) index=0;
    }
    network::protected_double_ready_00f7212b=1;
    for (U index=0;index<2;++index)
        word(network::protected_double_mask_00f72120,index*4u)=static_cast<U>(rdtsc_005cfcfc());
#endif
}

// Main 005AA920, 439 bytes. The first protected check uses the native inline XOR.
void* __fastcall initialize_recorded_model_base_005aa920(void* object) {
    word(object,8)=0;
    word(object,4)=0;
    auto* obj_bytes=static_cast<std::uint8_t*>(object);
    auto* record=obj_bytes+0x4b0;
    if (network::protected_pool_ready_00f7212a==0) {
        network::initialize_protected_pool_004f6a80(&network::protected_pool_00f6eafc,nullptr,network::protected_pool_storage_00f70918,0x1800,5);
        network::protected_pool_ready_00f7212a=1;
        network::refill_key_004f68c0(record,nullptr,&network::protected_mask_00f72118,4);
    }
    store_cell(record,8,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
    store_cell(record,0,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
    store_cell(record,4,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
    auto* key=load_cell(record,8);
    word(key)=static_cast<U>(rdtsc_005cfcfc());
    key=load_cell(record,8);
    auto* encoded=load_cell(record,0);
    word(encoded)=word<U>(key);
    encoded=load_cell(record,0);
    auto* checked=load_cell(record,4);
    const U mask=*static_cast<volatile U*>(&network::protected_mask_00f72118);
    const U value=word<U>(encoded);
    word(checked)=value^mask;
    network::initialize_protected_lock_005f5870(record+12,0x20);

    record=obj_bytes+0x4e0;
    if (network::protected_pool_ready_00f7212a==0) {
        network::initialize_protected_pool_004f6a80(&network::protected_pool_00f6eafc,nullptr,network::protected_pool_storage_00f70918,0x1800,5);
        network::protected_pool_ready_00f7212a=1;
        network::refill_key_004f68c0(record,nullptr,&network::protected_mask_00f72118,4);
    }
    store_cell(record,8,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
    store_cell(record,0,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
    store_cell(record,4,network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc));
    key=load_cell(record,8);
    word(key)=static_cast<U>(rdtsc_005cfcfc());
    key=load_cell(record,8);
    encoded=load_cell(record,0);
    word(encoded)=word<U>(key);
    encoded=load_cell(record,0);
    checked=load_cell(record,4);
    network::xor_bytes_00425e80(record,nullptr,checked,encoded,&network::protected_mask_00f72118,4);
    network::initialize_protected_lock_005f5870(record+12,0x20);

    record=obj_bytes+0x518;
    initialize_recorded_double_pool_005aaae0();
    store_cell(record,8,allocate_background_double_cell_0040c090(&network::protected_double_pool_00f6f108));
    store_cell(record,0,allocate_background_double_cell_0040c090(&network::protected_double_pool_00f6f108));
    store_cell(record,4,allocate_background_double_cell_0040c090(&network::protected_double_pool_00f6f108));
    key=load_cell(record,8);
    network::fill_double_cycles_0040c050(key,8);
    key=load_cell(record,8);
    encoded=load_cell(record,0);
    word(encoded)=word<U>(key);
    word(encoded,4)=word<U>(key,4);
    encoded=load_cell(record,0);
    checked=load_cell(record,4);
    read_protected_words_0040e980(checked,encoded,network::protected_double_mask_00f72120,8);
    network::initialize_protected_lock_005f5870(record+12,0x20);
    word(object)=nr::platform::ptr_to_u32(recorded_base_table_006f5dec);
    return object;
}

// Main 005AA010, 163 bytes. Publish each derived table after all holder constructors.
void* __cdecl initialize_recorded_arrays_005aa010() {
    for (U index=0;index<48;++index) {
        auto* record=network::recording_models_00e0c238+index*0x15b8u;
        initialize_recorded_model_base_005aa920(record);
        auto* holder=reinterpret_cast<void*>(&network::clear_session_object_holder_004ed0c0);
        menus::construct_sound_sample_array_00401fc0(record+0x1186,4,4,holder);
        menus::construct_sound_sample_array_00401fc0(record+0x11a6,4,4,holder);
        menus::construct_sound_sample_array_00401fc0(record+0x11bb,4,4,holder);
        network::clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(record+0x13af));
        word(record)=nr::platform::ptr_to_u32(recorded_model_table_006f70e8);
    }
    for (U index=0;index<48;++index)
        word(network::recording_auxiliary_00e4d4c8,index*0x32cu)=nr::platform::ptr_to_u32(recorded_auxiliary_table_006f70e0);
    auto* grid=reinterpret_cast<network::RecordedGridView*>(network::recording_grid_00e56d28);
    return grid->initialize_005433c0(recorded_grid_rows_00e56d6c,recorded_grid_columns_00e6ed6c,recorded_grid_times_00e6f06c,48,0x200);
}
}
