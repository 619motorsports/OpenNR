#include "ogl_codepage.h"

namespace nr::graphics {

// The producer scans five 48-byte records and four eight-byte range groups.
std::uint8_t ogl_multibyte_masks_10075138[4] = {1, 2, 4, 8};
OglCodepageRecord ogl_codepages_10075140[5] = {
    {932, {0x82798260, 0x00000021, 0}, {
        {0xa6,0xdf,0,0,0,0,0,0}, {0xa1,0xa5,0,0,0,0,0,0},
        {0x81,0x9f,0xe0,0xfc,0,0,0,0}, {0x40,0x7e,0x80,0xfc,0,0,0,0}}},
    {936, {0xa3daa3c1, 0x00000020, 0}, {
        {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
        {0x81,0xfe,0,0,0,0,0,0}, {0x40,0xfe,0,0,0,0,0,0}}},
    {949, {0xa3daa3c1, 0x00000020, 0}, {
        {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
        {0x81,0xfe,0,0,0,0,0,0}, {0x41,0xfe,0,0,0,0,0,0}}},
    {950, {0xa2e4a2cf, 0xa2e5001a, 0x005ba2e8}, {
        {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
        {0x81,0xfe,0,0,0,0,0,0}, {0x40,0x7e,0xa1,0xfe,0,0,0,0}}},
    {1361, {0xda5eda51, 0xda5f0020, 0x0032da6a}, {
        {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
        {0x81,0xd3,0xd8,0xde,0xe0,0xf9,0,0}, {0x31,0x7e,0x81,0xfe,0,0,0,0}}}
};

volatile std::uint32_t ogl_codepage_default_1017ab64 = 0;
volatile std::uint32_t ogl_multibyte_codepage_101941a0 = 0;
volatile std::uint32_t ogl_multibyte_fullwidth_101941b0[3] = {};
volatile std::uint32_t ogl_multibyte_active_101941bc = 0;
volatile std::uint8_t ogl_multibyte_case_101941c0[256] = {};
alignas(4) volatile std::uint8_t ogl_multibyte_types_101942c0[257] = {};
volatile std::uint32_t ogl_multibyte_locale_101943c4 = 0;

}
