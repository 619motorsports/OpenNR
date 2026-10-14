#include "rts_native_multibyte.h"

namespace nr::physics {
namespace {

void clear_classification() {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(rts_mbctype);
    for (std::uint32_t i = 0; i < 64; ++i) words[i] = 0;
    reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[256] = 0;
}

}

// rts.dll 0x100217da, 74 bytes (GetCodePage), including the two actual native API tails.
std::uint32_t __cdecl rts_GetCodePage(std::int32_t requested) {
    *reinterpret_cast<volatile std::uint32_t*>(&rts_mbcp_default) &= 0;
    if (requested == -2) {
        rts_mbcp_default = 1;
        return GetOEMCP();
    }
    if (requested == -3) {
        rts_mbcp_default = 1;
        return GetACP();
    }
    if (requested == -4) {
        const auto codepage = rts_locale_codepage;
        rts_mbcp_default = 1;
        return codepage;
    }
    return static_cast<std::uint32_t>(requested);
}

// rts.dll 0x10021824, 51 bytes (CPtoLCID).
std::uint32_t __cdecl rts_CPtoLCID(std::uint32_t codepage) {
    switch (codepage) {
    case 932: return 0x411;
    case 936: return 0x804;
    case 949: return 0x412;
    case 950: return 0x404;
    default: return 0;
    }
}

// rts.dll 0x10021857, 41 bytes (setSBCS). This reset does not clear the separate case-map owner.
void __cdecl rts_setSBCS() {
    clear_classification();
    rts_mbcodepage = 0;
    rts_ismbcodepage = 0;
    rts_mblcid = 0;
    rts_mbulinfo[0] = 0;
    rts_mbulinfo[1] = 0;
    rts_mbulinfo[2] = 0;
}

// rts.dll 0x1002162d, 429 bytes (_setmbcp). Every return releases actual lock twenty-five.
std::int32_t __cdecl rts_setmbcp_1002162d(std::int32_t requested) {
    rts_profile_lock_1001a7ec(25);
    const auto codepage = rts_GetCodePage(requested);
    if (codepage == rts_mbcodepage) {
        rts_profile_unlock_1001a84d(25);
        return 0;
    }
    if (codepage != 0) {
        std::uint32_t record = 0;
        while (record < 5 && reinterpret_cast<volatile RtsCodePageRecord*>(rts_code_page_records)[record].codepage != codepage) ++record;
        if (record < 5) {
            clear_classification();
            for (std::uint32_t group = 0; group < 4; ++group) {
                auto* range = reinterpret_cast<volatile std::uint8_t*>(rts_code_page_records[record].ranges[group]);
                if (range[0] != 0) {
                    do {
                        const auto end = range[1];
                        if (end == 0) break;
                        std::uint32_t character = range[0];
                        if (character <= end) {
                            const auto flags = reinterpret_cast<volatile std::uint8_t*>(rts_mbctype_flags)[group];
                            do {
                                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[character + 1] |= flags;
                                ++character;
                            } while (character <= end);
                        }
                        range += 2;
                    } while (range[0] != 0);
                }
            }
            rts_ismbcodepage = 1;
            rts_mbcodepage = codepage;
            const auto locale = rts_CPtoLCID(codepage);
            auto* info = reinterpret_cast<volatile std::uint32_t*>(rts_code_page_records[record].case_info);
            auto* target = reinterpret_cast<volatile std::uint32_t*>(rts_mbulinfo);
            target[0] = info[0];
            target[1] = info[1];
            *reinterpret_cast<volatile std::uint32_t*>(&rts_mblcid) = locale;
            target[2] = info[2];
        } else {
            CPINFO info;
            if (GetCPInfo(codepage, &info) == 1) {
                *reinterpret_cast<volatile std::uint32_t*>(&rts_mblcid) &= 0;
                clear_classification();
                rts_mbcodepage = codepage;
                if (info.MaxCharSize > 1) {
                    if (info.LeadByte[0] != 0) {
                        auto* range = info.LeadByte + 1;
                        do {
                            const auto end = *range;
                            if (end == 0) break;
                            for (std::uint32_t character = range[-1]; character <= end; ++character) {
                                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[character + 1] |= 4;
                            }
                            range += 2;
                        } while (range[-1] != 0);
                    }
                    for (std::uint32_t character = 1; character < 255; ++character) {
                        reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[character + 1] |= 8;
                    }
                    rts_mblcid = rts_CPtoLCID(codepage);
                    rts_ismbcodepage = 1;
                } else {
                    *reinterpret_cast<volatile std::uint32_t*>(&rts_ismbcodepage) &= 0;
                }
                rts_mbulinfo[0] = 0;
                rts_mbulinfo[1] = 0;
                rts_mbulinfo[2] = 0;
            } else if (rts_mbcp_default == 0) {
                rts_profile_unlock_1001a84d(25);
                return -1;
            } else {
                rts_setSBCS();
            }
        }
    } else {
        rts_setSBCS();
    }
    rts_setSBUpLow();
    rts_profile_unlock_1001a84d(25);
    return 0;
}

// rts.dll 0x10021880, 389 bytes (setSBUpLow). Wrapper failure leaves the original partial local arrays untouched.
void __cdecl rts_setSBUpLow() {
    CPINFO info;
    if (GetCPInfo(rts_mbcodepage, &info) == 1) {
        char input[256];
        char lower[256];
        char upper[256];
        std::uint16_t classification[256];
        for (std::uint32_t i = 0; i < 256; ++i) reinterpret_cast<volatile std::uint8_t*>(input)[i] = static_cast<std::uint8_t>(i);
        input[0] = ' ';
        auto start = info.LeadByte[0];
        if (start != 0) {
            auto* range = info.LeadByte + 1;
            do {
                const auto end = *range;
                if (start <= end) {
                    const auto count = std::uint32_t(end) - start + 1;
                    auto* cursor = input + start;
                    for (std::uint32_t words = count >> 2; words != 0; --words) {
                        *reinterpret_cast<volatile std::uint32_t*>(cursor) = 0x20202020;
                        cursor += 4;
                    }
                    for (std::uint32_t bytes = count & 3; bytes != 0; --bytes) *reinterpret_cast<volatile char*>(cursor++) = ' ';
                }
                range += 2;
                start = range[-1];
            } while (start != 0);
        }
        rts_crtGetStringTypeA(1, input, 256, classification, rts_mbcodepage, rts_mblcid, 0);
        rts_crtLCMapStringA(rts_mblcid, 256, input, 256, lower, 256, rts_mbcodepage, 0);
        rts_crtLCMapStringA(rts_mblcid, 512, input, 256, upper, 256, rts_mbcodepage, 0);
        for (std::uint32_t i = 0; i < 256; ++i) {
            const auto type = reinterpret_cast<volatile std::uint16_t*>(classification)[i];
            if ((type & 1) != 0) {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x10;
                rts_mbcasemap[i] = reinterpret_cast<volatile std::uint8_t*>(lower)[i];
            } else if ((type & 2) != 0) {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x20;
                rts_mbcasemap[i] = reinterpret_cast<volatile std::uint8_t*>(upper)[i];
            } else {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbcasemap)[i] &= 0;
            }
        }
    } else {
        for (std::uint32_t i = 0; i < 256; ++i) {
            if (i >= 'A' && i <= 'Z') {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x10;
                rts_mbcasemap[i] = static_cast<std::uint8_t>(i + 32);
            } else if (i >= 'a' && i <= 'z') {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbctype)[i + 1] |= 0x20;
                rts_mbcasemap[i] = static_cast<std::uint8_t>(i - 32);
            } else {
                reinterpret_cast<volatile std::uint8_t*>(rts_mbcasemap)[i] &= 0;
            }
        }
    }
}

}
