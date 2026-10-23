#include "rts_directory_find.h"
namespace nr::physics {
// rts.dll 1003BD78..1003BD80: two pointer fields; pointees are constructed separately.
alignas(4) std::uint8_t rts_directory_finder_1003bd78[8] = {};
static_assert(sizeof(rts_directory_finder_1003bd78) == 8);
}
