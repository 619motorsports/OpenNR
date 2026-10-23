#pragma once
#include <cstdint>
#include "worker_packet_protocol_dependencies.h"
namespace nr2003::network {
std::uint32_t __fastcall encrypt_protocol_key_block_0069f100(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t);
extern "C" const std::uint8_t protocol_key_seed_006fd050[];
extern "C" const std::uint8_t protocol_key_seed_006fd098[];
}
