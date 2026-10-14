#include "rts_profile_construction.h"

namespace nr::physics {

// rts.dll 0x10012760, ProfileValue::ProfileValue with six native stack arguments.
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_construct(
    nr2003::core::SeriesProfileValue* value, void*, std::int32_t file,
    const char* section, const char* key, const char* description,
    std::int32_t valueOption, std::int32_t defaultOption) {
    auto* bytes = reinterpret_cast<unsigned char*>(value);
    *reinterpret_cast<std::int32_t*>(bytes + 0x04) = file;
    *reinterpret_cast<const char**>(bytes + 0x08) = section;
    *reinterpret_cast<const char**>(bytes + 0x0c) = key;
    *reinterpret_cast<const char**>(bytes + 0x10) = description;
    *reinterpret_cast<std::int32_t*>(bytes + 0x14) = valueOption;
    *reinterpret_cast<std::int32_t*>(bytes + 0x18) = defaultOption;
    bytes[0x1c] = 0;
    bytes[0x1d] = 0;
    *reinterpret_cast<nr2003::core::SeriesProfileValue**>(bytes + 0x1e) = nullptr;
    value->table = reinterpret_cast<void**>(const_cast<std::uint32_t*>(rts_profile_value_table_100251e8));
    rts_register_profile_10010500(value);
    return value;
}

}
