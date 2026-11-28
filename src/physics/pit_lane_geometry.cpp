#include "pit_lane_query.h"
#include "track_frame.h"
#include "track_coordinates.h"
#include "track_edges.h"
#include <intrin.h>
namespace nr::physics {
// Main 00536660..00536683, 36 bytes. Read the state home only after the actual entry call.
__declspec(noinline) std::uint8_t __thiscall PitLaneMap::contains_00536660(void*, std::int32_t, std::uint8_t*) {
    using Word = std::uint32_t;
    auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = home[2];
    const Word index = home[1];
    float* entry = entry_00536280(static_cast<std::int32_t>(index));
    const Word state = home[0];
    return contains_entry_00536760(reinterpret_cast<void*>(state), entry,
        static_cast<std::int32_t>(index), reinterpret_cast<std::uint8_t*>(output));
}


}
