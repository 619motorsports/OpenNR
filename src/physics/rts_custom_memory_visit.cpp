#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 1000B890, 33 bytes.
void __cdecl rts_custom_visit_regions_1000b890() {
    for (auto& region : rts_custom_regions_1003f010) {
        if (region.begin != nullptr) region.visit_memory_1000bec0();
    }
}

// rts.dll 1000BEC0, one byte. The complete native body is RET.
void __thiscall RtsCustomRegion::visit_memory_1000bec0() {
}

}
