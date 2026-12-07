#include "../platform/msvc_alias.h"
#include "model_drafting.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define DRAFTING_NAMESPACE nr2003::server
#define DRAFTING_TABLE drafting_table_006f6228
#define DRAFTING_BANDS drafting_bands_006f6334
#else
#define DRAFTING_NAMESPACE nr::physics
#define DRAFTING_TABLE drafting_table_006f7228
#define DRAFTING_BANDS drafting_bands_006f7334
#endif

namespace DRAFTING_NAMESPACE {
// Main 006F7228 / Server 006F6228: identical header and 32 rows of two raw binary32 words.
const std::uint32_t DRAFTING_TABLE[67] = {
    0xc2340000u,0x3e088889u,0x0002001eu,
    0x00000000u,0x00000000u,
    0x00000000u,0x00000000u,
    0xbcac0831u,0xbbe56041u,
    0xbd73b646u,0xbcac0831u,
    0xbda4dd2fu,0xbca0902eu,
    0xbdc8b439u,0xbc83e426u,
    0xbdf3b646u,0xbcac0831u,
    0xbe010625u,0xbce56041u,
    0xbdf97247u,0xbd0f5c29u,
    0xbdf0d844u,0xbd2ee632u,
    0xbde83e42u,0xbd4e703au,
    0xbddfa440u,0xbd5fa440u,
    0xbdd59b3du,0xbd628241u,
    0xbdcb923au,0xbd628241u,
    0xbdbeab36u,0xbd5fa440u,
    0xbdb33333u,0xbd5cc63fu,
    0xbda64c2fu,0xbd542c3du,
    0xbd9ad42cu,0xbd4b923au,
    0xbd8c7e28u,0xbd3d3c36u,
    0xbd810625u,0xbd2ee632u,
    0xbd6b1c43u,0xbd1db22du,
    0xbd542c3du,0xbd09a027u,
    0xbd401a37u,0xbcf0d844u,
    0xbd2c0831u,0xbcc8b439u,
    0xbd17f62bu,0xbca64c2fu,
    0xbd03e426u,0xbc83e426u,
    0xbcd42c3du,0xbc4e703au,
    0xbca64c2fu,0xbc15182bu,
    0xbc656041u,0xbbb78035u,
    0xbbfc5048u,0xbb378035u,
    0x00000000u,0x00000000u,
    0x00000000u,0x00000000u,
};
// Main 006F7334 / Server 006F6334: the two lateral band origins.
const std::uint32_t DRAFTING_BANDS[2] = {0,0x40600000u};
NR_ASSERT_LAYOUT_32((sizeof(DRAFTING_TABLE)==268), "");
NR_ASSERT_LAYOUT_32((sizeof(DRAFTING_BANDS)==8), "");
}
