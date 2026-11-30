#pragma once

#include <cstdint>

namespace nr2003::server {

// The CRT initializer installs protected cells before any row is acquired.
void __cdecl cpp_initializer_005c1b60();
void __fastcall initialize_context_record_005c2120(std::uint8_t*);
std::int32_t __cdecl acquire_alternative_context_005c2450(std::uint8_t**);

// Both attach functions require a socket and its timeouts from the transport owner.
void __cdecl attach_alternative_context_005c24f0(std::uint8_t*, float connect_seconds,
                                                float close_seconds, void* socket);
void __cdecl close_race_context_005c2530(std::uint8_t*);
void __cdecl attach_context_socket_005c2560(std::uint8_t*, float connect_seconds,
                                           float close_seconds, void* socket);
std::int32_t __cdecl context_index_005c2920(const std::uint8_t*);
void __cdecl initialize_context_transfers_005c3bd0(std::uint8_t*);
bool __cdecl submit_context_transfer_005c33c0(std::uint8_t*, std::uint8_t kind, std::uint32_t bytes, const void*);
void __cdecl clear_context_received_005c2ac0(std::uint8_t*);

}
