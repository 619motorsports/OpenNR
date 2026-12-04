#pragma once

#include "address_enumeration.h"

namespace nr2003::network {

int __cdecl format_ipx_005c8320(char*, char*, const std::uint8_t*);
int __cdecl format_hex_bytes_005c8370(char*, const std::uint8_t*, std::int32_t);
int __cdecl format_hex_digit_005c83d0(char*, std::int32_t);
void check_adapter_formatters();

}
