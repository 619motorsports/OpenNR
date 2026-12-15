#pragma once
#include "../platform/ptr32.h"
#include "game_server_session_advance.h"
#include "random.h"
#include "task_clock_math.h"
#include "platform_input.h"
#include "network/context_protocol.h"
#include "physics/track_edges.h"
#include "physics/track_initialization.h"
#include "physics/track_links.h"

namespace nr2003::core::session_advance_detail {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
}
