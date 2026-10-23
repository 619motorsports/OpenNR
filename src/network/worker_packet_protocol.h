#pragma once
#include <cstdint>
namespace nr2003::network {
std::uint32_t __fastcall decode_worker_packet_0066c940(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall accept_worker_greeting_0066c210(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall finish_worker_protocol_reply_0066c490(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall accept_worker_payload_0066c7b0(void*, void*, std::uint32_t, std::uint32_t);
}
