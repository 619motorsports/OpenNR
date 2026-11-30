#pragma once

#include <cstdint>

namespace nr2003::menus {
extern const float registry_timing_threshold_006ef604[];
}
namespace nr2003::core {
extern const float session_cpu_thresholds_006efb3c[];
extern const float session_cpu_base_006efb38[];
extern const float session_cpu_scale_006efb34[];
extern const float session_gpu_base_006efb30[];
extern const float session_gpu_scale_006efb2c[];
extern const double session_cpu_exponent_006ef7a8[];
extern const double session_gpu_exponent_006efb20[];
extern char session_profile_keys_008a39f8[];
extern char session_profile_strings_008a41f8[];
extern std::uint8_t session_string_profiles_008a81f8[];
extern volatile std::int32_t session_speed_thresholds_007336e8[];
extern volatile std::uint32_t session_system_defaults_00733700[];
extern const char session_speed_key_format_00734254[];
extern const char session_speed_section_00734260[];
extern const char session_speed_filename_00734268[];
extern const char session_speed_scan_format_00734278[];
extern const char session_system_key_format_0073427c[];
extern const char session_system_section_00734288[];
extern const char session_system_filename_00734290[];
extern const char session_system_scan_format_007342a0[];

std::uint32_t __cdecl session_total_physical_005cfd6e();
void __cdecl prepare_session_profile_00454db0();
}

namespace nr2003::server {
extern volatile std::int32_t session_speed_thresholds_007326e8[];
extern volatile std::uint32_t session_system_defaults_00732700[];
extern const char session_speed_key_format_00733254[];
extern const char session_speed_section_00733260[];
extern const char session_speed_filename_00733268[];
extern const char session_speed_scan_format_00733278[];
extern const char session_system_key_format_0073327c[];
extern const char session_system_section_00733288[];
extern const char session_system_filename_00733290[];
extern const char session_system_scan_format_007332a0[];

void __cdecl prepare_session_profile_00454db0();
}
