#include "rts_profile_heap.h"

namespace nr::physics {

std::uint32_t rts_profile_small_heap_threshold_10059244{};
HANDLE rts_profile_heap_handle_10059248{};
std::int32_t rts_profile_heap_mode_1005924c{};
std::uint32_t rts_profile_old_heap_threshold_1002ef44 = 0x1e0;
const nr2003::core::CrtSehScope rts_profile_allocate_scopes_10025598[2] = {
    {-1, nullptr, reinterpret_cast<char*>(rts_profile_allocate_heap_100191fc) + 0x67},
    {-1, nullptr, reinterpret_cast<char*>(rts_profile_allocate_heap_100191fc) + 0xc3}
};
const nr2003::core::CrtSehScope rts_profile_free_scopes_10025600[2] = {
    {-1, nullptr, reinterpret_cast<char*>(rts_profile_crt_free_1001a9b6) + 0x6a},
    {-1, nullptr, reinterpret_cast<char*>(rts_profile_crt_free_1001a9b6) + 0xc2}
};

}
