#include "filter_startup.h"
#include "../runtime/rts.h"

// === src/core/filter_file_read.cpp ===
namespace nr2003::core {

// Main 005CFDB6: RTS import boundary.
std::int32_t __cdecl file_read_exact_005cfdb6(PapyFile* file, void* bytes, std::uint32_t size) {
    return static_cast<std::int32_t>(::_fileReadExact(reinterpret_cast<::PapyFile*>(file), bytes, size));
}

}

// === src/core/filter_file_write.cpp ===
namespace nr2003::core {

// NR2003.exe 005CFD2C: native import boundary, not a recovered filesystem body.
std::int32_t __cdecl file_write_005cfd2c(PapyFile* file, const void* bytes, std::uint32_t size) {
    return static_cast<std::int32_t>(::fileWrite(reinterpret_cast<::PapyFile*>(file), bytes, size));
}

}

// === src/core/filter_file_size.cpp ===
namespace nr2003::core {

// Main 005CFE22: RTS import boundary.
std::uint32_t __cdecl file_size_005cfe22(PapyFile* file) {
    return ::fileSize(reinterpret_cast<::PapyFile*>(file));
}

}
