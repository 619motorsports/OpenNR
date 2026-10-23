#include "rts_profile_collection.h"

namespace nr::physics {
// RTS 10048B70..10049B1F: four control words and sixteen 250-byte nodes.
alignas(4) std::uint8_t rts_collection_pool_10048b70[4016]{};
}
