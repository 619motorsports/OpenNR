#pragma once
#include "../platform/msvc_alias.h"

#include "rts_native_crt_startup.h"
#include "rts_profile_locale_wrappers.h"
#include <cstddef>

namespace nr::physics {

struct RtsCodePageRecord {
    std::uint32_t codepage;
    std::uint32_t case_info[3];
    std::uint8_t ranges[4][8];
};
NR_ASSERT_LAYOUT_32((sizeof(RtsCodePageRecord) == 48 && offsetof(RtsCodePageRecord, ranges) == 16), "");
NR_ASSERT_LAYOUT_32((sizeof(CPINFO) == 20 && offsetof(CPINFO, LeadByte) == 6), "");

extern std::uint32_t rts_mbcodepage;
extern std::uint32_t rts_mbulinfo[3];
extern std::uint32_t rts_ismbcodepage;
extern std::uint8_t rts_mbcasemap[256];
extern std::uint32_t rts_mblcid;
extern std::uint32_t rts_mbcp_default;
extern std::uint8_t rts_mbctype_flags[4];
extern RtsCodePageRecord rts_code_page_records[5];

std::uint32_t __cdecl rts_GetCodePage(std::int32_t);
std::uint32_t __cdecl rts_CPtoLCID(std::uint32_t);
void __cdecl rts_setSBCS();
void __cdecl rts_setSBUpLow();
void __cdecl rts_initialize_onexit_100167cb();

}
