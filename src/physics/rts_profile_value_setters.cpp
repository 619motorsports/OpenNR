#include "rts_profile.h"

#include <cstring>

namespace nr2003::core {

// rts.dll 0x10002ea0, 10 bytes. The original stores only the low argument byte.
void __thiscall SeriesProfileValue::set_found_in_file_rts_10002ea0(bool found) {
    reinterpret_cast<std::uint8_t*>(this)[0x1c] = found;
}

// rts.dll 0x10002eb0, 10 bytes.
void __thiscall SeriesProfileValue::set_found_on_command_line_rts_10002eb0(bool found) {
    reinterpret_cast<std::uint8_t*>(this)[0x1d] = found;
}

// Keep the original flag setters above under their existing compiler settings.
#pragma optimize("gty", on)
#pragma runtime_checks("", off)
#pragma intrinsic(memcpy)

// rts.dll 0x10002ec0..0x10002f40: each body is a single load and RET.
// Copies avoid typed access to packed storage, including the pointer at +0x1e.
std::int32_t __thiscall SeriesProfileValue::file_id_rts_10002ec0() const {
    std::int32_t value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x04, sizeof(value));
    return value;
}

const char* __thiscall SeriesProfileValue::section_name_rts_10002ed0() const {
    const char* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x08, sizeof(value));
    return value;
}

const char* __thiscall SeriesProfileValue::key_name_rts_10002ee0() const {
    const char* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x0c, sizeof(value));
    return value;
}

const char* __thiscall SeriesProfileValue::comment_rts_10002ef0() const {
    const char* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x10, sizeof(value));
    return value;
}

std::int32_t __thiscall SeriesProfileValue::value_option_rts_10002f00() const {
    std::int32_t value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x14, sizeof(value));
    return value;
}

std::int32_t __thiscall SeriesProfileValue::default_option_rts_10002f10() const {
    std::int32_t value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x18, sizeof(value));
    return value;
}

// Original boolean exports use AL. Preserve every byte and leave upper EAX alone.
std::uint8_t __thiscall SeriesProfileValue::found_in_file_rts_10002f20() const {
    return reinterpret_cast<const std::uint8_t*>(this)[0x1c];
}

std::uint8_t __thiscall SeriesProfileValue::found_on_command_line_rts_10002f30() const {
    return reinterpret_cast<const std::uint8_t*>(this)[0x1d];
}

SeriesProfileValue* __thiscall SeriesProfileValue::next_value_rts_10002f40() const {
    SeriesProfileValue* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x1e, sizeof(value));
    return value;
}

#pragma runtime_checks("", restore)
#pragma optimize("", on)

}
