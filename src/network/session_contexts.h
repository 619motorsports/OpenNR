#pragma once

#include "context_protocol.h"

namespace nr2003::network {

extern std::uint8_t context_message_storage_00f406d8[44][0x200];
extern std::uint8_t context_transfer_storage_00f45ef0[44][0xD8];
static_assert(sizeof(context_message_storage_00f406d8) == 0x5800);
static_assert(sizeof(context_transfer_storage_00f45ef0) == 0x2520);
std::int32_t __cdecl acquire_alternative_context_005c2940(std::uint8_t**);
void __cdecl release_primary_context_005c28c0(std::uint8_t*);
void __cdecl release_alternative_context_005c29d0(std::uint8_t*);
void __cdecl request_context_close_005c2ce0(std::uint8_t*);
void __cdecl close_primary_context_005c2910(std::uint8_t*);
void __cdecl close_alternative_context_005c2a20(std::uint8_t*);
void __cdecl initialize_context_transfers_005c40c0(std::uint8_t*);
void check_session_context_primitives();

// The original protected-cell initializer remains a real dependency.
void __fastcall initialize_context_record_005c2610(std::uint8_t*);

}
