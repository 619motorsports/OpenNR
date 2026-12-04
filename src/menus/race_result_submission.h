#pragma once
#include <cstdint>

namespace nr2003::menus {
void __cdecl submit_race_result_packet_00625c80(const void*);
std::uint32_t __cdecl write_race_result_report_0061ce50(const char*);
extern char race_result_busy_00756c68[92];
extern std::uint8_t race_result_queue_00f78594[];
extern std::uint8_t race_result_packet_00f95254[];
extern std::uint8_t race_result_progress_00f95240[];
extern std::uint8_t race_result_result_00f95248[];
}
