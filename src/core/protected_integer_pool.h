#pragma once
#include "../platform/msvc_alias.h"
#include "game_server_session_engine.h"
#include "network/context_protected.h"

namespace nr2003::core {
using IntegerPool=network::ProtectedPool;
void __stdcall refill_integer_key_005a5bf0(void*,std::uint32_t);
std::uint32_t* __fastcall allocate_integer_cell_005a5c30(IntegerPool*);
std::uint32_t* __fastcall free_integer_cell_005a5cd0(IntegerPool*,void*,std::uint32_t*);
std::uint32_t __fastcall initialize_integer_pool_005a5db0(IntegerPool*,void*,void*,std::int32_t,std::int32_t);
extern IntegerPool integer_pool_00f6eaf0;
alignas(4) extern std::uint8_t integer_pool_storage_00f6eb08[0x600];
extern std::uint32_t integer_mask_00f7211c;
extern std::uint8_t integer_pool_ready_00f72129;
NR_ASSERT_LAYOUT_32((sizeof(integer_pool_00f6eaf0)==12), "");
NR_ASSERT_LAYOUT_32((sizeof(integer_pool_storage_00f6eb08)==0x600), "");
}
