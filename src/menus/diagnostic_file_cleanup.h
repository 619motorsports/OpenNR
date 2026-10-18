#pragma once

#include <cstdint>

namespace nr2003::menus {
extern unsigned char diagnostic_file_cleanup_table_006fcbc4[];

// ABI-only receiver. This is not the original C++ prototype or storage type.
struct DiagnosticFileCleanupOpaque {
    std::uint32_t __thiscall cleanup_006577e0();
};
}

