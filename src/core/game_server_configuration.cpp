#include "game_server_configuration.h"
#include "../network/socket_startup.h"
#include "../network/communication.h"
#include "../network/socket_service.h"
#include <cstring>
#include <intrin.h>

namespace nr2003::core {

// Main .rdata [006F3E64, 006F3E7C). The catalog publishes track types 0 through 5.
#pragma section(".rdata", read)
__declspec(allocate(".rdata")) const float configuration_duration_weights_006f3e64[]{
    19.0f, 29.0f, 29.0f, 45.0f, 45.0f, 72.0f,
};

namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint8_t* context(std::uint32_t value) {return reinterpret_cast<std::uint8_t*>(value);}
std::uint32_t* writable(volatile std::uint32_t* home) {return const_cast<std::uint32_t*>(home);}
void copy_configuration(void* source) {
    for (std::uint32_t offset=0;offset<172;offset+=4)
        field(game_server_session_00bebd38,offset)=field(source,offset);
    field<std::uint8_t>(game_server_session_00bebd38,172)=field<std::uint8_t>(source,172);
}
void duration_sum(void* configuration,std::uint32_t kind,volatile std::uint32_t* home) {
    const auto count=field<std::int32_t>(configuration,0x67);
    auto row=reinterpret_cast<std::uintptr_t>(configuration)+0x6fu;
    double sum=static_cast<double>(nr::physics::track_zero_006ea454);
    float stored=static_cast<float>(sum);
    std::memcpy(const_cast<std::uint32_t*>(home),&stored,sizeof(stored));
    if (count<=0) return;
    for (std::int32_t i=0;i<count;++i,row+=8) {
        if (*reinterpret_cast<const std::int16_t*>(row-4)!=4) continue;
        if (*reinterpret_cast<const std::uint32_t*>(row)==0x4913a800u) {
            const auto laps=static_cast<std::int32_t>(*reinterpret_cast<const std::int16_t*>(row-2));
            if (laps!=0x7fff) {
                sum+=static_cast<double>(laps)*static_cast<double>(configuration_duration_weights_006f3e64[kind]);
            }
        } else {
            sum+=static_cast<double>(*reinterpret_cast<const float*>(row));
        }
    }
    stored=static_cast<float>(sum);
    std::memcpy(const_cast<std::uint32_t*>(home),&stored,sizeof(stored));
}
using network::format_network_message_00619640;
using network::submit_context_transfer_005c38b0;
}

// Main 004F9780..004F9838, 185 bytes. The iterator uses the actual first public word.
__declspec(noinline) void __cdecl apply_server_configuration_004f9780(void*,std::uint32_t*) {
    auto* homes=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* output=pointer(homes[1]);
    auto* configuration=pointer(homes[0]);
    if (!field(output)) {
        copy_configuration(configuration);
        field(game_server_session_00bebd38,0x40)=next_server_sequence_00544bc0();
    } else {
        if (field(game_server_session_00bebd38,0x40)==field(configuration,0x40)) {
            homes[0]=0;
            auto** cursor=reinterpret_cast<std::uint8_t**>(writable(homes));
            while (network::next_state_context_005c2db0(cursor)) {
                if (network::context_state_005c2d40(context(homes[0]))==2) {
                    const auto index=network::context_index_005c2e10(context(homes[0]));
                    field<std::uint8_t>(game_server_records_00be11a7,index*1004u+5u)=1;
                }
            }
        }
        copy_configuration(configuration);
    }
    field(game_server_session_00bebd38,0xad)=field(output);
}

// Main 004F9E70..004F9EBB, 76 bytes.
std::uint32_t __cdecl report_server_model_004f9e70(std::uint8_t* target,std::uint32_t kind,std::uint32_t message_id,const char* arg) {
    struct ServerMessagePacket {
        std::uint32_t kind;
        char text[80];
    } packet;
    packet.kind=kind;
    format_network_message_00619640(packet.text,0x50,message_id,arg);
    return submit_context_transfer_005c38b0(target,0x41u,static_cast<std::uint32_t>(std::strlen(packet.text)+5u),&packet);
}

// Main 004F9EC0..004F9F93, 212 bytes.
__declspec(noinline) std::uint32_t __cdecl validate_server_configuration_004f9ec0(void*,std::uint32_t*) {
    auto* homes=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* output=pointer(homes[1]);
    field(output)=0;
    const auto limit=server_slot_limit_0056e1b0();
    auto* configuration=pointer(homes[0]);
    if (limit) {
        const auto current_limit=server_slot_limit_0056e1b0();
        if (field<std::int32_t>(configuration,0x60)>current_limit) {
            field(output)=0x88d;return 0;
        }
    }
    if (!server_duration_limit_0056e190()) return 1;
    const auto kind=configuration_track_kind_00595670(configuration);
    duration_sum(configuration,kind,homes+1);
    const auto limit_seconds=static_cast<std::int32_t>(server_duration_limit_0056e190()*60u);
    float sum_seconds=0.0f;
    std::memcpy(&sum_seconds,const_cast<std::uint32_t*>(homes+1),sizeof(sum_seconds));
    if (static_cast<float>(limit_seconds)<sum_seconds) {field(output)=0x88e;return 0;}
    return 1;
}

// Main 004F9FA0..004FA068, 201 bytes. The legacy chat name identifies a configuration request.
__declspec(noinline) void __cdecl receive_server_chat_004f9fa0(std::uint8_t*,void*) {
    auto* homes=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* sender=context(homes[0]);
    auto index=network::context_index_005c2e10(sender);
    auto* record=pointer(field(game_server_records_00be11a7,index*1004u));
    if (!(field<std::uint8_t>(record,0x1234)&1)) return;
    auto* configuration=pointer(homes[1]);
    if (static_cast<std::int32_t>(configuration_track_index_005954d0(configuration))<0) {
        report_server_model_004f9e70(sender,2,0x890,static_cast<const char*>(configuration));
    } else {
        index=network::context_index_005c2e10(sender);
        record=pointer(field(game_server_records_00be11a7,index*1004u));
        if (!(field<std::uint8_t>(record,0x1234)&2)
            && server_configuration_limits_enabled_0056e130()
            && !validate_server_configuration_004f9ec0(configuration,writable(homes))) {
            report_server_model_004f9e70(sender,2,homes[0],nullptr);
        } else {
            if (game_server_phase_00544e60()!=1) return;
            homes[0]=0;
            apply_server_configuration_004f9780(configuration,writable(homes));
            return;
        }
    }
    field(game_server_session_00bebd38,0x40)=next_server_sequence_00544bc0();
}
}
