#pragma once

#include "session_queues.h"

namespace nr2003::network {

std::uint32_t __cdecl context_transfer_pending_005c39b0(std::uint8_t*);
std::uint32_t __cdecl query_context_transfer_005c3a60(std::uint8_t*, std::uint8_t*, std::uint32_t*);
std::uint32_t __cdecl take_context_transfer_005c3ae0(std::uint8_t*, std::uint8_t*, std::uint32_t*, std::uint32_t*);
std::uint32_t __cdecl context_close_reason_005c3150(std::uint8_t*);

}
