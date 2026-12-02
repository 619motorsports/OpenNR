#include "ogl_codepage.h"
#include "ogl_texture_interface.h"
#include <windows.h>
#include "ogl_texture_runtime.h"
#include "ogl_text_wrappers.h"

// === src/graphics/ogl_codepage.cpp ===
namespace nr::graphics {

// rend_ogl.dll 0x10062b9b, 429 bytes.
int __cdecl set_ogl_multibyte_codepage_10062b9b(std::int32_t requested) {
    lock_ogl_locale_1005b7e6(25);
    const auto codepage = resolve_ogl_codepage_10062d48(requested);
    int result = 0;
    if (codepage != ogl_multibyte_codepage_101941a0) {
        if (codepage == 0) {
            reset_ogl_multibyte_10062dc5();
        } else {
            unsigned record = 0;
            while (record != 5 && ogl_codepages_10075140[record].codepage != codepage) ++record;
            if (record != 5) {
                auto words = reinterpret_cast<volatile std::uint32_t*>(ogl_multibyte_types_101942c0);
                for (unsigned i = 0; i != 64; ++i) words[i] = 0;
                ogl_multibyte_types_101942c0[256] = 0;
                const auto& entry = ogl_codepages_10075140[record];
                for (unsigned group = 0; group != 4; ++group) {
                    const auto* range = entry.ranges[group];
                    while (range[0] != 0 && range[1] != 0) {
                        for (unsigned c = range[0]; c <= range[1]; ++c) {
                            ogl_multibyte_types_101942c0[c + 1] |= ogl_multibyte_masks_10075138[group];
                        }
                        range += 2;
                    }
                }
                ogl_multibyte_active_101941bc = 1;
                ogl_multibyte_codepage_101941a0 = codepage;
                const auto locale = ogl_codepage_locale_10062d92(codepage);
                ogl_multibyte_fullwidth_101941b0[0] = entry.fullwidth[0];
                ogl_multibyte_fullwidth_101941b0[1] = entry.fullwidth[1];
                ogl_multibyte_locale_101943c4 = locale;
                ogl_multibyte_fullwidth_101941b0[2] = entry.fullwidth[2];
            } else {
                CPINFO info;
                if (GetCPInfo(codepage, &info) == 1) {
                    ogl_multibyte_locale_101943c4 = 0;
                    auto words = reinterpret_cast<volatile std::uint32_t*>(ogl_multibyte_types_101942c0);
                    for (unsigned i = 0; i != 64; ++i) words[i] = 0;
                    ogl_multibyte_types_101942c0[256] = 0;
                    ogl_multibyte_codepage_101941a0 = codepage;
                    if (info.MaxCharSize > 1) {
                        auto range = info.LeadByte;
                        while (range[0] != 0 && range[1] != 0) {
                            for (unsigned c = range[0]; c <= range[1]; ++c) ogl_multibyte_types_101942c0[c + 1] |= 4;
                            range += 2;
                        }
                        for (unsigned c = 1; c != 255; ++c) ogl_multibyte_types_101942c0[c + 1] |= 8;
                        ogl_multibyte_locale_101943c4 = ogl_codepage_locale_10062d92(codepage);
                        ogl_multibyte_active_101941bc = 1;
                    } else {
                        ogl_multibyte_active_101941bc = 0;
                    }
                    for (unsigned i = 0; i != 3; ++i) ogl_multibyte_fullwidth_101941b0[i] = 0;
                } else if (ogl_codepage_default_1017ab64 == 0) {
                    result = -1;
                } else {
                    reset_ogl_multibyte_10062dc5();
                }
            }
        }
        if (result == 0) initialize_ogl_multibyte_case_10062dee();
    }
    unlock_ogl_locale_1005b847(25);
    return result;
}

}

// === src/graphics/ogl_codepage_case.cpp ===
namespace nr::graphics {

// rend_ogl.dll 0x10062dee, 389 bytes. Failed native output buffers remain untouched.
void __cdecl initialize_ogl_multibyte_case_10062dee() {
    CPINFO info;
    if (GetCPInfo(ogl_multibyte_codepage_101941a0, &info) == 1) {
        WORD types[256];
        char lower[256], upper[256], input[256];
        for (unsigned c = 0; c != 256; ++c) input[c] = static_cast<char>(c);
        input[0] = ' ';
        auto range = info.LeadByte;
        while (range[0] != 0) {
            for (unsigned c = range[0]; c <= range[1]; ++c) input[c] = ' ';
            range += 2;
        }
        const auto classify_locale = ogl_multibyte_locale_101943c4;
        const auto classify_codepage = ogl_multibyte_codepage_101941a0;
        classify_ogl_text_100624f9(1, input, 256, types, classify_codepage, classify_locale, 0);
        const auto lower_codepage = ogl_multibyte_codepage_101941a0;
        const auto lower_locale = ogl_multibyte_locale_101943c4;
        map_ogl_characters_10063234(lower_locale, 0x100, input, 256, lower, 256, lower_codepage, 0);
        const auto upper_codepage = ogl_multibyte_codepage_101941a0;
        const auto upper_locale = ogl_multibyte_locale_101943c4;
        map_ogl_characters_10063234(upper_locale, 0x200, input, 256, upper, 256, upper_codepage, 0);
        for (unsigned c = 0; c != 256; ++c) {
            if ((types[c] & 1) != 0) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x10;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(lower[c]);
            } else if ((types[c] & 2) != 0) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x20;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(upper[c]);
            } else {
                ogl_multibyte_case_101941c0[c] = 0;
            }
        }
    } else {
        for (unsigned c = 0; c != 256; ++c) {
            if (c >= 0x41 && c <= 0x5a) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x10;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(c + 0x20);
            } else if (c >= 0x61 && c <= 0x7a) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x20;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(c - 0x20);
            } else {
                ogl_multibyte_case_101941c0[c] = 0;
            }
        }
    }
}

}

// === src/graphics/ogl_codepage_resolve.cpp ===
namespace nr::graphics {

// rend_ogl.dll 0x10062d48, 74 bytes.
std::uint32_t __cdecl resolve_ogl_codepage_10062d48(std::int32_t codepage) {
    ogl_codepage_default_1017ab64 = 0;
    if (codepage == -2) {
        ogl_codepage_default_1017ab64 = 1;
        return GetOEMCP();
    }
    if (codepage == -3) {
        ogl_codepage_default_1017ab64 = 1;
        return GetACP();
    }
    if (codepage == -4) {
        const auto result = ogl_locale_codepage_1017abac;
        ogl_codepage_default_1017ab64 = 1;
        return result;
    }
    return static_cast<std::uint32_t>(codepage);
}

// rend_ogl.dll 0x10062d92, 51 bytes.
std::uint32_t __cdecl ogl_codepage_locale_10062d92(std::uint32_t codepage) {
    if (codepage == 932) return 0x411;
    if (codepage == 936) return 0x804;
    if (codepage == 949) return 0x412;
    if (codepage == 950) return 0x404;
    return 0;
}

// rend_ogl.dll 0x10062dc5, 41 bytes. The case map is not part of this reset.
void __cdecl reset_ogl_multibyte_10062dc5() {
    auto words = reinterpret_cast<volatile std::uint32_t*>(ogl_multibyte_types_101942c0);
    for (unsigned i = 0; i != 64; ++i) words[i] = 0;
    ogl_multibyte_types_101942c0[256] = 0;
    ogl_multibyte_codepage_101941a0 = 0;
    ogl_multibyte_active_101941bc = 0;
    ogl_multibyte_locale_101943c4 = 0;
    for (unsigned i = 0; i != 3; ++i) ogl_multibyte_fullwidth_101941b0[i] = 0;
}

}

// === src/graphics/ogl_codepage_data.cpp ===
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
