#include "rts_native_lowio.h"

namespace nr::physics {

RtsOsError rts_os_error_map_1002cba0[45] = {
    {1,22}, {2,2}, {3,2}, {4,24}, {5,13}, {6,9}, {7,12}, {8,12}, {9,12},
    {10,7}, {11,8}, {12,22}, {13,22}, {15,2}, {16,13}, {17,18}, {18,2},
    {33,13}, {53,2}, {65,13}, {67,2}, {80,17}, {82,13}, {83,13}, {87,22},
    {89,11}, {108,13}, {109,32}, {112,28}, {114,9}, {6,22}, {128,10},
    {129,10}, {130,9}, {131,22}, {132,13}, {145,41}, {158,13}, {161,2},
    {164,11}, {167,13}, {183,17}, {206,2}, {215,11}, {1816,12}
};

// rts.dll 0x1001a931, 115 bytes (_dosmaperr). The duplicate error-six entry stays in place.
void __cdecl rts_dosmaperr(std::uint32_t error) {
    *rts_doserrno() = error;
    for (std::uint32_t index = 0; index < 45; ++index) {
        if (error == rts_os_error_map_1002cba0[index].os_error) {
            auto* slot = rts_errno();
            const auto mapped = rts_os_error_map_1002cba0[index].c_error;
            *slot = mapped;
            return;
        }
    }
    if (error >= 19 && error <= 36) *rts_errno() = 13;
    else if (error >= 188 && error <= 202) *rts_errno() = 8;
    else *rts_errno() = 22;
}

}
