#include "rts_profile.h"

namespace nr2003::core {

// rts.dll 0x10002f50, 34 bytes. This is the native scalar deleting destructor.
SeriesProfileValue* __thiscall SeriesProfileValue::delete_rts_10002f50(std::uint8_t flags) {
    destroy_rts_10012810();
    if ((flags & 1) != 0 && this != nullptr) {
        nr::physics::rts_memory_free_1000c5b0(this);
    }
    return this;
}

}
