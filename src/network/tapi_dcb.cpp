#include "tapi_connection_begin.h"

namespace nr2003::network {

// NR2003.exe 005C9F60, 266 bytes. Failed validation retains the original preceding stores.
std::int32_t __cdecl set_tapi_dcb_005c9f60(const std::uint8_t* parameters, std::uint8_t* dcb) {
    dcb[0x12] = 8;
    switch (read_tapi_field<std::uint32_t>(parameters, 4)) {
    case 0x5460: case 0x5DC0: case 0x6720: case 0x7080: case 0x79E0:
    case 0x8340: case 0x9600: case 0xE100: case 0x1C200: break;
    default: return 0;
    }
    auto flags = read_tapi_field<std::uint32_t>(dcb, 8) & 0xFFFFFC97u;
    const auto flow = read_tapi_field<std::uint32_t>(parameters, 8);
    write_tapi_field(dcb, 4, std::uint32_t{0x9600});
    flags |= 0x10;
    write_tapi_field(dcb, 8, flags);
    if (flow == 2) flags = (flags & ~0x1000u) | 0x2004;
    else if (flow == 1) flags = (flags & ~0x2004u) | 0x1000;
    else return 0;
    write_tapi_field(dcb, 8, flags);
    flags &= ~2u;
    write_tapi_field(dcb, 8, flags);
    switch (read_tapi_field<std::uint32_t>(parameters, 0xC)) {
    case 1: dcb[0x13] = 2; break;
    case 2: dcb[0x13] = 3; break;
    case 4: dcb[0x13] = 0; break;
    case 8: dcb[0x13] = 1; break;
    default: return 0;
    }
    std::uint8_t stop;
    switch (read_tapi_field<std::uint32_t>(parameters, 0x10)) {
    case 1: stop = 0; break;
    case 2: stop = 1; break;
    case 4: stop = 2; break;
    default: return 0;
    }
    write_tapi_field(dcb, 8, flags | 0x4000);
    dcb[0x14] = stop;
    return 1;
}

}
