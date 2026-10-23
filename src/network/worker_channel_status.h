#pragma once
#include <cstdint>
#include "worker_packet_protocol_dependencies.h"
namespace nr2003::network {
void __cdecl process_worker_channels_00626030();
std::uint32_t __cdecl worker_channels_enabled_006234d0();
std::uint32_t __cdecl worker_channel_remaining_006234f0();
std::uint32_t __fastcall worker_channel_ready_00665820(void*,void*);
std::uint32_t __fastcall worker_channel_time_left_00665880(void*,void*);
std::uint32_t __fastcall worker_channel_expired_relative_006657e0(void*,void*,std::uint32_t);
std::uint8_t __fastcall worker_channel_ready_byte_006a0690(void*,void*);
}
