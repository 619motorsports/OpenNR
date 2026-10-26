#pragma once
#include <cstdint>

namespace nr2003::network {
// Byte and WORD readers retain the other native EAX bits.
void* __fastcall construct_protocol_reader_006514b0(void*, void*, const void*, std::uint32_t);
std::uint32_t __fastcall reset_protocol_reader_006514d0(void*, void*, const void*, std::uint32_t);
void* __fastcall take_protocol_bytes_006514f0(void*, void*, std::uint32_t);
std::uint32_t __fastcall read_protocol_byte_00651630(void*, void*);
std::uint32_t __fastcall read_protocol_word_00651640(void*, void*);
std::uint32_t __fastcall read_protocol_dword_00651650(void*, void*);
void __fastcall rewind_protocol_reader_006519a0(void*, void*);
}
