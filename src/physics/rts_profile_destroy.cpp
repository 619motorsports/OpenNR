#include "rts_profile.h"

namespace nr2003::core {
using namespace nr::physics;

// rts.dll 10012810. Restore the base table before unregistering the value.
void __thiscall SeriesProfileValue::destroy_rts_10012810() {
    auto* const base = const_cast<std::uint32_t*>(rts_profile_value_table_100251e8);
    static_cast<volatile SeriesProfileValue*>(this)->table = reinterpret_cast<void**>(base);
    rts_unregister_profile_10010a20(this);
}

}
