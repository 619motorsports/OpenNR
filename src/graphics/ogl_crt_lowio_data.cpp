#include "ogl_crt_lowio.h"

namespace nr::graphics {

OglDescriptorEntry* volatile ogl_descriptor_blocks_10194400[64]{};
volatile std::uint32_t ogl_descriptor_limit_10194500;
OglDescriptorEntry ogl_bad_descriptor_10072968{INVALID_HANDLE_VALUE, 0, 10, {}, 0, {}};
volatile OglWin32Error ogl_win32_errors_10074f40[45] = {
    {1, 22}, {2, 2}, {3, 2}, {4, 24}, {5, 13}, {6, 9}, {7, 12}, {8, 12}, {9, 12},
    {10, 7}, {11, 8}, {12, 22}, {13, 22}, {15, 2}, {16, 13}, {17, 18}, {18, 2},
    {33, 13}, {53, 2}, {65, 13}, {67, 2}, {80, 17}, {82, 13}, {83, 13}, {87, 22},
    {89, 11}, {108, 13}, {109, 32}, {112, 28}, {114, 9}, {6, 22}, {128, 10},
    {129, 10}, {130, 9}, {131, 22}, {132, 13}, {145, 41}, {158, 13}, {161, 2},
    {164, 11}, {167, 13}, {183, 17}, {206, 2}, {215, 11}, {1816, 12}
};

}
