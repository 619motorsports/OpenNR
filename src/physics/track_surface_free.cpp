#include "track_initialization.h"

namespace nr::physics {
using nr2003::menus::mem_free_005cfccc;

// Main 00510A80, 120 bytes. Reload the base and count at their native callback epochs.
void __cdecl free_track_surface_samples_00510a80() {
    using U=std::uint32_t;
    if (!static_cast<std::uint8_t* volatile&>(track_segments_00bcf734))return;
    auto limit=static_cast<volatile std::int32_t&>(track_segment_count_00bad920);
    if (limit<=0)return;
    U index=0,offset=0;
    do {
        const auto base=static_cast<std::uint8_t* volatile&>(track_segments_00bcf734);
        const U segment=reinterpret_cast<U>(base)+offset;
        const U samples=*reinterpret_cast<volatile U*>(segment+0x1544);
        if (samples)mem_free_005cfccc(reinterpret_cast<void*>(samples));
        const U secondary=*reinterpret_cast<volatile U*>(segment+0x154c);
        *reinterpret_cast<volatile U*>(segment+0x1544)=0;
        *reinterpret_cast<volatile U*>(segment+0x1540)=0;
        if (secondary)mem_free_005cfccc(reinterpret_cast<void*>(secondary));
        *reinterpret_cast<volatile U*>(segment+0x154c)=0;
        *reinterpret_cast<volatile U*>(segment+0x1548)=0;
        limit=static_cast<volatile std::int32_t&>(track_segment_count_00bad920);
        ++index;offset+=0x1550;
    } while (static_cast<std::int32_t>(index)<limit);
}

}

