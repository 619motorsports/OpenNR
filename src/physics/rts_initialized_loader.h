#pragma once

#include "rts_deferred_loader.h"

namespace nr::physics {

using RtsSectionDelete = decltype(&RtsProfileOpaque::delete_section_10011ec0);
extern RtsSectionDelete const rts_profile_section_table_1002541c[1];
extern char rts_initialized_first_line_1002bb06[2];
extern char rts_initialized_space_set_1002bb08[7];
extern char rts_initialized_next_line_1002bb10[2];

void* __cdecl rts_find_initialized_value_100112a0(void*, const char*);
void __cdecl rts_parse_profile_text_10011790(std::int32_t, char*, std::uint32_t);
void* __cdecl rts_parse_initialized_section_10011910(void*, char*);
void __cdecl rts_parse_initialized_assignment_10011a50(void*, char*, std::uint32_t);

}
