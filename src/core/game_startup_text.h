#pragma once

#include "game_session_lifecycle.h"
#include "task_scheduler.h"

namespace nr2003::core {
extern std::uint8_t modem_disabled_00c081a8;

// Native views. Complete buffer extents remain unproven.
extern volatile LONG startup_log_signal_007566fc[];
extern char startup_log_name_00f78698[];
extern char startup_log_directory_00f78868[];
extern std::uint16_t startup_log_wide_name_00f85188[];
extern const std::uint16_t startup_log_format_007567f0[];

char* __cdecl startup_product_name_0061cde0();
}
