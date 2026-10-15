#include "rts_tree_lifecycle.h"

namespace nr::physics {

// rts.dll 10010350 writes all five words. Native BSS contains zero initial values.
std::uint32_t rts_profile_file_tree_storage_1004ce58[5]{};
std::uint8_t rts_profile_file_tree_guard_1004ce6c{};
std::uint8_t rts_profile_file_pool_guard_10058f35{};
std::uint8_t rts_profile_node_pool_guard_10058f37{};

}
