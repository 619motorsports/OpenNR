#include "track_initialization.h"

namespace nr::physics {
using nr2003::menus::mem_free_005cfccc;

// Main 00510B00, 103 bytes. Reload the base only after a nonempty child chain.
void __cdecl free_track_segments_00510b00() {
    using U=std::uint32_t;
    auto* segments=static_cast<std::uint8_t* volatile&>(track_segments_00bcf734);
    if (!segments)return;
    auto limit=static_cast<volatile std::int32_t&>(track_segment_count_00bad920);
    U index=0,offset=0;
    if (limit>0)do {
        auto* head=reinterpret_cast<volatile U*>(reinterpret_cast<U>(segments)+offset+0x1c);
        U node=*head;
        if (node) {
            do {
                const U next=*reinterpret_cast<volatile U*>(node+4u);
                *head=next;
                mem_free_005cfccc(reinterpret_cast<void*>(node));
                node=*head;
            } while (node);
            segments=static_cast<std::uint8_t* volatile&>(track_segments_00bcf734);
        }
        limit=static_cast<volatile std::int32_t&>(track_segment_count_00bad920);
        ++index;offset+=0x1550;
    } while (static_cast<std::int32_t>(index)<limit);
    mem_free_005cfccc(segments);
    static_cast<std::uint8_t* volatile&>(track_segments_00bcf734)=nullptr;
}

}

