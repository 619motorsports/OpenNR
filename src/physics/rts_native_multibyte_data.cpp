#include "rts_native_multibyte.h"

namespace nr::physics {

// rts.dll 0x10059000/0x10059010/0x1005901c/0x10059020/0x10059224/0x10058dc4, actual zero/BSS owners.
std::uint32_t rts_mbcodepage{};
std::uint32_t rts_mbulinfo[3]{};
std::uint32_t rts_ismbcodepage{};
std::uint8_t rts_mbcasemap[256]{};
std::uint32_t rts_mblcid{};
std::uint32_t rts_mbcp_default{};

// rts.dll 0x1002f790, four actual writable classification flags.
std::uint8_t rts_mbctype_flags[4] = {1, 2, 4, 8};
// rts.dll 0x1002f798..0x1002f888, five complete writable forty-eight-byte records.
RtsCodePageRecord rts_code_page_records[5] = {
    {932, {0x82798260, 0x21, 0}, {
        {0xa6, 0xdf, 0, 0, 0, 0, 0, 0}, {0xa1, 0xa5, 0, 0, 0, 0, 0, 0},
        {0x81, 0x9f, 0xe0, 0xfc, 0, 0, 0, 0}, {0x40, 0x7e, 0x80, 0xfc, 0, 0, 0, 0}}},
    {936, {0xa3daa3c1, 0x20, 0}, {
        {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        {0x81, 0xfe, 0, 0, 0, 0, 0, 0}, {0x40, 0xfe, 0, 0, 0, 0, 0, 0}}},
    {949, {0xa3daa3c1, 0x20, 0}, {
        {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        {0x81, 0xfe, 0, 0, 0, 0, 0, 0}, {0x41, 0xfe, 0, 0, 0, 0, 0, 0}}},
    {950, {0xa2e4a2cf, 0xa2e5001a, 0x005ba2e8}, {
        {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        {0x81, 0xfe, 0, 0, 0, 0, 0, 0}, {0x40, 0x7e, 0xa1, 0xfe, 0, 0, 0, 0}}},
    {1361, {0xda5eda51, 0xda5f0020, 0x0032da6a}, {
        {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        {0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9, 0, 0}, {0x31, 0x7e, 0x81, 0xfe, 0, 0, 0, 0}}}
};

}
