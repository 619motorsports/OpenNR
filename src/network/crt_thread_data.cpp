#include "crt_thread.h"

namespace nr2003::core {

DWORD crt_tls_index_0075d74c = TLS_OUT_OF_INDEXES;
std::int32_t crt_fp_action_first_0075da50 = 3;
std::int32_t crt_fp_action_count_0075da54 = 7;
std::int32_t crt_action_count_0075da5c = 10;
ThreadHook crt_thread_begin_hook_0075cb9c = crt_empty_thread_hook_006c4e79;
ThreadHook crt_thread_end_hook_0075cba0 = crt_empty_thread_hook_006c4e79;
ThreadExceptionAction crt_default_actions_0075d9d8[10] = {
    {0xC0000005UL, 11, 0},
    {0xC000001DUL, 4, 0},
    {0xC0000096UL, 4, 0},
    {0xC000008DUL, 8, 0},
    {0xC000008EUL, 8, 0},
    {0xC000008FUL, 8, 0},
    {0xC0000090UL, 8, 0},
    {0xC0000091UL, 8, 0},
    {0xC0000092UL, 8, 0},
    {0xC0000093UL, 8, 0},
};
const ThreadErrorMap crt_error_map_0075d870[45] = {
    {1, 22},
    {2, 2},
    {3, 2},
    {4, 24},
    {5, 13},
    {6, 9},
    {7, 12},
    {8, 12},
    {9, 12},
    {10, 7},
    {11, 8},
    {12, 22},
    {13, 22},
    {15, 2},
    {16, 13},
    {17, 18},
    {18, 2},
    {33, 13},
    {53, 2},
    {65, 13},
    {67, 2},
    {80, 17},
    {82, 13},
    {83, 13},
    {87, 22},
    {89, 11},
    {108, 13},
    {109, 32},
    {112, 28},
    {114, 9},
    {6, 22},
    {128, 10},
    {129, 10},
    {130, 9},
    {131, 22},
    {132, 13},
    {145, 41},
    {158, 13},
    {161, 2},
    {164, 11},
    {167, 13},
    {183, 17},
    {206, 2},
    {215, 11},
    {1816, 12},
};

}

