#include "track_fields.h"

namespace nr::physics {

// NR2003.exe 0x00579D60 through 0x00579DEC, both original dispatch domains.
std::uint32_t __cdecl map_track_material_00579d60(std::int32_t input) {
    switch (input) {
    case 1: return 1;
    case 2:
    case 9:
    case 0x801:
    case 0x809: return 2;
    case 12: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 8: return 9;
    case 0x802:
    case 0x80B: return 10;
    case 0x803: return 11;
    case 0x804: return 12;
    case 0x805:
    case 0x80A: return 13;
    case 0x806: return 14;
    case 0x807: return 15;
    case 0x808: return 16;
    default: return 0;
    }
}

}
