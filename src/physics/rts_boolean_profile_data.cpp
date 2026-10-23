#include "rts_boolean_memory_profile.h"

namespace nr::physics {
// RTS 1003DF30: packed 40-byte Boolean profile.
RtsBooleanProfile rts_statistics_profile_1003df30{};
// RTS 10045120: one writable loader-zero byte.
std::uint8_t rts_memory_report_peak_10045120[1]{};
// RTS 1002B54C: complete native string.
char rts_statistics_description_1002b54c[32] = "show memory statistics on exit?";
// RTS 1002B56C: complete native string.
char rts_statistics_key_1002b56c[13] = "ShowMemStats";
// RTS 1002B57C: complete native string.
char rts_statistics_section_1002b57c[7] = "Memory";
}
