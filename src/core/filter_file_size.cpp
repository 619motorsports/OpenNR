#include "filter_startup.h"
#include "../runtime/rts.h"

namespace nr2003::core {

// Main 005CFE22: RTS import boundary.
std::uint32_t __cdecl file_size_005cfe22(PapyFile* file) {
    return ::fileSize(reinterpret_cast<::PapyFile*>(file));
}

}
