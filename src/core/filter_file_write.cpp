#include "filter_startup.h"
#include "../runtime/rts.h"

namespace nr2003::core {

// NR2003.exe 005CFD2C: native import boundary, not a recovered filesystem body.
std::int32_t __cdecl file_write_005cfd2c(PapyFile* file, const void* bytes, std::uint32_t size) {
    return static_cast<std::int32_t>(::fileWrite(reinterpret_cast<::PapyFile*>(file), bytes, size));
}

}
