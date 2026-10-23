#pragma once
#include "rts_memory_raw_transport.h"

namespace nr::physics {
void __cdecl rts_memory_free_from_home(raw_memory_detail::State*, volatile std::uint32_t*);
}
