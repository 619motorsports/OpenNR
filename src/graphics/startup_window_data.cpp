#include "startup_window.h"

namespace nr2003::graphics {

void* startup_window_00986ce4 = nullptr;
const void* const startup_dib_table_006f3810[1] = {
    reinterpret_cast<const void*>(destroy_startup_dib_004e8e10)
};
const char startup_copyright_00748414[14] = "copyright.stp";

// Original inline table uses nine genuine addends into the same complete body.
const void* const startup_format_table_004e8d48[9] = {
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x556,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x5d0,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x65b,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x4a6,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x4d6,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x50d,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x531,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x66b,
    reinterpret_cast<const char*>(nr2003::core::begin_window_004e8450) + 0x66b
};

}
