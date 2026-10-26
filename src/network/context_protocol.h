#pragma once

#include "communication.h"
#include "core/random.h"

namespace nr2003::network {

void __cdecl set_context_phase_005c34a0(std::uint8_t*, std::int32_t);
void __cdecl set_context_error_005c3160(std::uint8_t*, std::int32_t);
void __cdecl report_context_005c30f0(std::uint8_t*, int, const char*);
void __cdecl set_packet_count_005c3670(std::uint8_t*, std::uint32_t);
bool __cdecl context_send_fault_005c4090(std::uint8_t*);
bool __cdecl context_receive_fault_005c40a0(std::uint8_t*);
void __cdecl reset_context_rates_005ce4d0(std::uint8_t*);
bool __cdecl check_context_rates_005ce510(std::uint8_t*);

// These are original game dependencies, not replacement handlers.
bool __cdecl decode_context_packet_005ce720(std::uint8_t*);
void __cdecl process_context_packet_005cea70(std::uint8_t*);
void __cdecl build_context_packet_005cded0(std::uint8_t*, std::uint8_t*, std::uint32_t*, std::int32_t*);
void __cdecl flush_context_copy_005c3e60(std::uint8_t*);
std::int32_t __cdecl server_count_005f7cc0();
using nr2003::core::random_uniform_005f56b0;
void __cdecl lock_protected_005f5890(void*);
void __cdecl unlock_protected_005f58a0(void*);
void* __fastcall xor_bytes_00425e80(void*, void*, void*, const void*, const void*, std::uint32_t);
void __fastcall refill_key_004f68c0(void*, void*, void*, std::uint32_t);
void* __fastcall relocate_protected_0051c5d0(void*, void*, void*);
double __fastcall store_protected_float_0051c3f0(void*, void*, const float*);
extern std::uint32_t protected_mask_00f72118;
extern std::uint32_t protected_fault_00f7212c;
void check_context_protocol_primitives();

}
