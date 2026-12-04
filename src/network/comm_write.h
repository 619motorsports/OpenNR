#pragma once

#include "tapi_pool.h"

namespace nr2003::network {

extern std::uint32_t comm_encoded_size_00f5a210;
extern std::uint32_t comm_payload_word_00f5a224;
extern const char comm_nonidentity_00753a3c[17];
bool __cdecl write_comm_frame_005cb390(std::uint8_t*, SocketObject*, std::uint32_t, const std::uint8_t*);

}
