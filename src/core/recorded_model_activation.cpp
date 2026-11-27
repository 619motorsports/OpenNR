#include "recorded_model_activation.h"
#include "protected_integer_lifecycle_internal.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "game_server_session_step.h"
#include "game_server_session_transition.h"
#include "recorded_model_startup.h"
#include "server_recorded_model_startup.h"
#include "short_model_reset.h"
#include "menus/resource_objects.h"
#include "network/record_controller_finish.h"
#include "network/recording_playback_reset.h"
#include "game_main.h"
#include "network/session_chat.h"

namespace nr2003::core {
using integer_lifecycle_detail::word;
using U=std::uint32_t;

namespace {
// Main 00566A50 is a stock no-op, not a missing callback.
void __fastcall keep_recorded_model_00566a50(void*) {}

std::uint8_t* auxiliary_record(void* model) {
    return server_selected_auxiliary_00c087a8 + word<U>(model, 0x5b2) * 0x32c;
}

void* __fastcall recorded_model_position_00566a60(void* model) {
    return car_aux_position_005a1430(auxiliary_record(model));
}

void* __fastcall recorded_model_motion_00566a80(void* model) {
    return car_aux_motion_005a1440(auxiliary_record(model));
}

std::uint8_t* __fastcall recorded_model_packet_00566aa0(std::uint8_t* model) {
    return server_model_packet_00592db0(model);
}

std::uint8_t* __fastcall recorded_model_packet_00566ab0(std::uint8_t* model) {
    return server_model_packet_00592db0(model);
}

void __fastcall publish_recorded_model_00566ac0(std::uint8_t* model) {
    network::publish_record_controller_model_00592dc0(model, 1);
}

void* __fastcall recording_auxiliary_position_005aa300(void* model) {
    return car_aux_position_005a1430(network::recording_auxiliary_00e4d4c8 + word<U>(model, 0x5b2) * 0x32c);
}

void* __fastcall recording_auxiliary_motion_005aa320(void* model) {
    return car_aux_motion_005a1440(network::recording_auxiliary_00e4d4c8 + word<U>(model, 0x5b2) * 0x32c);
}

// Main 005AA910 removes the stack argument without changing the row.
void __fastcall ignore_recording_lane_005aa910(void*, void*, U) {}
}

// Main 006F5DC8 and 006F5DEC, nine slots each.
const void* const server_recorded_table_006f5dc8[9] = {
    reinterpret_cast<const void*>(initialize_recorded_model_geometry_00562e80),
    reinterpret_cast<const void*>(recorded_model_packet_00566aa0),
    reinterpret_cast<const void*>(recorded_model_packet_00566ab0),
    reinterpret_cast<const void*>(publish_recorded_model_00566ac0),
    reinterpret_cast<const void*>(keep_recorded_model_00566a50),
    reinterpret_cast<const void*>(embedded_car_false_004f6290),
    reinterpret_cast<const void*>(embedded_car_zero_004f62a0),
    reinterpret_cast<const void*>(recorded_model_position_00566a60),
    reinterpret_cast<const void*>(recorded_model_motion_00566a80),
};

const void* const recorded_base_table_006f5dec[9] = {
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(keep_recorded_model_00566a50),
    reinterpret_cast<const void*>(embedded_car_false_004f6290),
    reinterpret_cast<const void*>(embedded_car_zero_004f62a0),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
};

// Main 006F70E0 and 006F70E8 use the playback auxiliary bank.
const void* const recorded_auxiliary_table_006f70e0[2] = {
    reinterpret_cast<const void*>(ignore_recording_lane_005aa910),
    reinterpret_cast<const void*>(ignore_client_reset_00566ad0),
};

const void* const recorded_model_table_006f70e8[9] = {
    reinterpret_cast<const void*>(initialize_recorded_model_geometry_00562e80),
    reinterpret_cast<const void*>(recorded_model_packet_00566aa0),
    reinterpret_cast<const void*>(recorded_model_packet_00566ab0),
    reinterpret_cast<const void*>(publish_recorded_model_00566ac0),
    reinterpret_cast<const void*>(keep_recorded_model_00566a50),
    reinterpret_cast<const void*>(embedded_car_false_004f6290),
    reinterpret_cast<const void*>(embedded_car_zero_004f62a0),
    reinterpret_cast<const void*>(recording_auxiliary_position_005aa300),
    reinterpret_cast<const void*>(recording_auxiliary_motion_005aa320),
};

// Main 00562E80, 202 bytes. Resolve geometry before the selected-model bank update.
void __fastcall initialize_recorded_model_geometry_00562e80(void* object) {
    auto* client=network::client_model_record_00574370(word<U>(object,0x5b2));
    auto* key=reinterpret_cast<std::uint8_t*>(object)+0x58e;
    word(key)=car_context_004233a0();
    word(object,0x592)=word<U>(client,0x90);
    word(object,0x596)=word<U>(client,0x94);
    auto* geometry=map_car_configuration_00432cf0(key);
    word<void*>(object,0x58a)=geometry;
    word(object,0x582)=word<U>(geometry,0x1bc);
    word(object,0x586)=word<U>(geometry,0x1c0);
    geometry=word<void*>(object,0x58a);
    configure_embedded_car_0051a730(reinterpret_cast<std::uint8_t*>(object)+0xc,nullptr,object,word<U>(geometry),word<U>(geometry,0x98));
    configure_selected_recorded_banks_00550bc0(object,key);
    for(U index=0;index<4;++index)word(object,0x120b+index*4u)=0;
    for(U index=0;index<4;++index)word(object,0x11fb+index*4u)=0;
    for(U index=0;index<4;++index) {
        word(object,0x121b+index*4u)=0x3f800000;
        word(object,0x122b+index*4u)=0;
    }
}

// Main 00550BC0, 128 bytes. Retain the unused second public word.
void __cdecl configure_selected_recorded_banks_00550bc0(void* object,const void*) {
    const U model=word<U>(object,0x5b2);
    if(model!=static_cast<U>(selected_server_model_0055ab00()))return;
    for(U index=0;index<4;++index) {
        auto* geometry=reinterpret_cast<TrackInitialGeometry*>(word<void*>(object,0x58a));
        const U bank=geometry->bank_0056ed60(index);
        configure_recorded_bank_0054c1c0(recorded_banks_00bf3a20+index*0xa39u,nullptr,index,bank);
    }
}
}
