#pragma once

#include "rts_profile_selector.h"

namespace nr::physics {

extern char rts_deferred_first_line_1002baf8[2];
extern char rts_deferred_space_set_1002bafc[7];
extern char rts_deferred_next_line_1002bb04[2];

using RtsProfileValue = nr2003::core::SeriesProfileValue;
RtsProfileValue* __cdecl rts_find_deferred_file_10011070(RtsProfileValue*, std::int32_t);
RtsProfileValue* __cdecl rts_find_deferred_section_100110a0(RtsProfileValue*, std::int32_t, const char*);
RtsProfileValue* __cdecl rts_find_deferred_value_10011310(RtsProfileValue*, std::int32_t, const char*, const char*);
void __cdecl rts_parse_deferred_text_100116c0(std::int32_t, char*, std::uint32_t);
RtsProfileValue* __cdecl rts_parse_deferred_section_10011870(RtsProfileValue*, std::int32_t, char*);
void __cdecl rts_parse_deferred_assignment_100119a0(RtsProfileValue*, char*, std::uint32_t);
char* __cdecl rts_strtok_10017b04(char*, const char*);
std::uint32_t __cdecl rts_strspn_10017bb0(const char*, const char*);

}
