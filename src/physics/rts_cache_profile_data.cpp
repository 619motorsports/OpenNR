#include "rts_cache_profile.h"

namespace nr::physics {
// Exact writable cache scalar and packed profile object.
alignas(4) std::uint8_t rts_archive_cache_limit_1002b198[4] = {0, 0, 0x40, 0};
alignas(4) SeriesIntegerProfile rts_archive_cache_profile_1002fdd8{};
char rts_cache_description_1002b19c[45] = "Bytes of DAT file LRU Cache size to allocate";
char rts_cache_key_1002b1cc[10] = "CacheSize";
char rts_cache_section_1002b1d8[13] = "FileLRUCache";
char rts_integer_format_1002b1e8[3] = "%d";

}
