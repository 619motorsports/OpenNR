#include "rts_profile_construction.h"

namespace nr::physics {

// rts.dll 0x10002e80, ProfileValue::ProfileValue without registration.
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_default_construct(
    nr2003::core::SeriesProfileValue* value, void*) {
    auto* bytes = reinterpret_cast<unsigned char*>(value);
    *reinterpret_cast<const char**>(bytes + 0x08) = nullptr;
    *reinterpret_cast<const char**>(bytes + 0x0c) = nullptr;
    *reinterpret_cast<const char**>(bytes + 0x10) = nullptr;
    bytes[0x1c] = 0;
    bytes[0x1d] = 0;
    *reinterpret_cast<nr2003::core::SeriesProfileValue**>(bytes + 0x1e) = nullptr;
    value->table = reinterpret_cast<void**>(const_cast<std::uint32_t*>(rts_profile_value_table_100251e8));
    return value;
}

}
