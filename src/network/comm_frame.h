#pragma once

#include <cstdint>
#include "core/crt_strings.h"

namespace nr2003::network {

void __fastcall discard_comm_bytes_005cbf00(std::uint8_t*, void*, std::uint8_t*);
std::int32_t __fastcall encode_comm_frame_005cbe30(std::uint8_t*, void*, const std::uint8_t*, std::uint32_t);
std::int32_t __fastcall decode_comm_frame_005cbf50(std::uint8_t*, void*,
    std::uint32_t*, std::uint8_t*, std::uint32_t);
void __fastcall advance_comm_frame_005cc0b0(std::uint8_t*, void*, std::uint32_t);
void __fastcall select_comm_frame_005cc1a0(std::uint8_t*, void*, std::uint8_t*, std::uint8_t*);
std::uint16_t __cdecl crc16_005f7610(const std::uint8_t*, std::uint32_t, std::uint32_t);
extern const std::uint16_t crc16_table_006f8b90[256];
void check_comm_frame();

}
