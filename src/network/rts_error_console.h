#pragma once

#include "rts_runtime_startup.h"

namespace nr2003::network {
extern volatile std::uint32_t rts_console_base_1002bcc2;
extern volatile std::uint32_t rts_console_end_1002bcc6;
extern std::uint8_t rts_error_device_1002b234[];

std::uint32_t __cdecl rts_console_get_memory_10015011();
void __cdecl rts_console_set_attribute_100153ba(std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl rts_console_xy_attribute_100153da(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl rts_console_xy_character_10015408(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl rts_console_xy_character_attribute_10015435(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
}
