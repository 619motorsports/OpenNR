#pragma once
#include "network/session_protected_double.h"

namespace nr2003::core {
void __fastcall initialize_background_double_pool_0040c1f0(network::ProtectedPool*,void*,void*,std::uint32_t,std::uint32_t);
void* __fastcall construct_protected_double_record_004f6560(void*);
namespace double_initialize_detail {
void __cdecl initialize_from_home(network::ProtectedPool*,volatile std::uint32_t*,std::uint32_t,std::uint32_t);
}
}
