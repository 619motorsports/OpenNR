#pragma once

#include "session_transfer_queries.h"

namespace nr2003::network {

std::uint32_t __cdecl submit_context_transfer_005c38b0(std::uint8_t*, std::uint8_t, std::uint32_t, const void*);
std::uint32_t __cdecl next_context_transfer_tag_005c4140(std::uint8_t*);

}
