#include "recorded_model_activation.h"
#include "protected_integer_lifecycle_internal.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "game_main.h"
#include "network/session_chat.h"

namespace nr2003::core {
using integer_lifecycle_detail::word;
using U=std::uint32_t;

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
